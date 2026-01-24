#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/types.h>

#define VERSION "version: 0.0.1"
#define TAB_STOP 4
#define CTRL_KEY(k) ((k) & 0x1f)

// 数据 ----------------------------------------------------------------------

enum editorKey {
    BACKSPACE = 127,
    ARROW_LEFT = 1000,
    ARROW_RIGHT,
    ARROW_UP,
    ARROW_DOWN,
    DEL_KEY,
    PAGE_UP,
    PAGE_DOWN
};

typedef struct erow {
    int size;        // 该行的字符数，不包括 \0
    int rsize;       // 渲染后的字符长度
    char *chars;     // 指向该行原始字符数据的指针
    char *render;    // 渲染后的字符串
} erow;

typedef struct editorConfig {
    struct termios orig_termios;    // 原始终端备份（用于程序退出时恢复）
    erow *row;                      // 编辑器的行
    int cx;                         // 光标的列位置
    int cy;                         // 光标的行位置
    int rx;                         // 渲染列位置
    int screenrows;                 // 屏幕可见的行数
    int screencols;                 // 屏幕可见的列数
    int numrows;                    // 文件的总行数
    int rowoff;                     // 行偏移
    int coloff;                     // 列偏移
    int dirty;                      // 检测文件是否被修改
    char *filename;                 // 文件名字
    char statusmsg[80];             // 显示通知消息
    time_t statusmsg_time;          // 消息显示时长
} editorConfig;

typedef struct abuf {
    char *b;    // 缓冲区指针
    int len;    // 缓冲区当前长度
} abuf;

editorConfig E;

// 终端 ----------------------------------------------------------------------

// 错误处理
static void die(const char *str) {
    write(STDOUT_FILENO, "\x1b[2J", 4);    // 清除整个屏幕
    write(STDOUT_FILENO, "\x1b[H", 3);     // 移动光标到左上角(1,1)

    perror(str);
    exit(1);
}

// 关闭 raw 模式
static void disableRawMode() { if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &E.orig_termios) == -1) die("终端恢复失败"); }

// 开启 raw 模式
static void enableRawMode() {
    if (tcgetattr(STDIN_FILENO, &E.orig_termios) == -1) die("无法读取终端设置");

    atexit(disableRawMode);

    struct termios raw = E.orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 10;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) die("无法启用 raw 模式");
}

// 读取用户按下的单个键
static int editorReadKey() {
    char c;
    int nread = read(STDIN_FILENO, &c, 1);
    if (nread <= 0) return -1;

    if (c == '\x1b') {    // 判断读取的按键是否是功能键
        char seq[3];      // 用于存储 ESC 后面的字符序列
                          
        if (read(STDIN_FILENO, &seq[0], 1) != 1) return '\x1b';
        if (read(STDIN_FILENO, &seq[1], 1) != 1) return '\x1b';

        if (seq[0] == '[') {             // 判断是否是方向键序列
            if (seq[1] >= '0' && seq[1] <= '9') {
                if (read(STDIN_FILENO, &seq[2], 1) != 1) return '\x1b';
                if (seq[2] == '~') {
                    switch (seq[1]) {
                        case '3': return DEL_KEY;
                        case '5': return PAGE_UP;
                        case '6': return PAGE_DOWN;
                    }
                }
            }
            else {
                switch (seq[1]) {
                    case 'A': return ARROW_UP;       // 上箭头
                    case 'B': return ARROW_DOWN;     // 下箭头
                    case 'C': return ARROW_RIGHT;    // 右箭头
                    case 'D': return ARROW_LEFT;     // 左箭头
                }
            }
        }

        return '\x1b';                           // 如果不是方向键序列，返回原始的 ESC 字符
    } 
    else
        return c;
}

// 获取窗口大小
static void getWindowSize(int *rows, int *cols) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0) die("获取窗口大小失败");

    *cols = ws.ws_col;
    *rows = ws.ws_row;
}

// 行操作 ---------------------------------------------------------------------

// 考虑 Tab 展开
static int editorRowCxToRx(erow *row, int cx) {
    int rx = 0;
    for (int j = 0; j < cx; j++) {
        if (row->chars[j] == '\t') rx += (TAB_STOP - 1) - (rx % TAB_STOP);    // 计算Tab需要的额外空格
        rx++;    // 每个字符（包括Tab）至少占一列
    }

    return rx;
}

// 更新渲染后的行
static void editorUpdateRow(erow *row) {
    int tabs = 0;
    for (int j = 0; j < row->size; j++) if (row->chars[j] == '\t') tabs++;

    free(row->render);
    row->render = malloc(row->size + tabs * (TAB_STOP - 1) + 1);

    int idx = 0;
    for (int j = 0; j < row->size; j++) {
        if (row->chars[j] == '\t') {
            row->render[idx++] = ' ';
            while (idx % TAB_STOP != 0) row->render[idx++] = ' ';
        } else row->render[idx++] = row->chars[j];
    }

    row->render[idx] = '\0';
    row->rsize = idx;
}

// 向编辑器添加一个新行
static void editorInsertRow(int at, char *s, size_t len) {
    if (at < 0 || at > E.numrows) return;    // 确保插入位置在有效范围内
    E.row = realloc(E.row, sizeof(erow) * (E.numrows + 1));    // 重新分配行数组的内存空间
    memmove(&E.row[at + 1], &E.row[at], sizeof(erow) * (E.numrows - at));    // 移动现有行，为插入腾出空间

    E.row[at].size = len;                 // 设置新行的大小
    E.row[at].chars = malloc(len + 1);    // 为新行的内容分配内存
    memcpy(E.row[at].chars, s, len);      // 确定当前行的内容
    E.row[at].chars[len] = '\0';          // 结尾添加 \0
    
    E.row[at].rsize = 0;                  // 渲染的当前行为 0
    E.row[at].render = NULL;              // 渲染的字符串为空
    editorUpdateRow(&E.row[at]);

    E.numrows++;    // 增加总行数
}

static void editorDelRow(int at) {
    if (at < 0 || at >= E.numrows) return;
    free(E.row[at].render);
    free(E.row[at].chars);
    memmove(&E.row[at], &E.row[at + 1], sizeof(erow) * (E.numrows - at - 1));
    E.numrows--;
    E.dirty++;
}

// 指定位置插入一个字符
static void editorRowInsertChar(erow *row, int at, int c) {
    if (at < 0 || at > row->size) at = row->size;       // 如果位置无效，修正为在行末插入
    row->chars = realloc(row->chars, row->size + 2);    // 重新分配行内容的内存空间
    memmove(&row->chars[at + 1], &row->chars[at], row->size - at + 1);    // 移动现有字符，为插入腾出空间
    row->size++;           // 增加行的大小计数器
    row->chars[at] = c;    // 在腾出的位置插入新字符
    
    editorUpdateRow(row);
}

static void editorRowAppendString(erow *row, char *s, size_t len) {
    row->chars = realloc(row->chars, row->size + len + 1);
    memcpy(&row->chars[row->size], s, len);
    row->size += len;
    row->chars[row->size] = '\0';
    editorUpdateRow(row);
    E.dirty++;
}

// 指定位置删除一个字符
static void editorRowDelChar(erow *row, int at) {
    if (at < 0 || at >= row->size) return;
    memmove(&row->chars[at], &row->chars[at + 1], row->size - at);
    row->size--;
    editorUpdateRow(row);

    E.dirty++;
}

// 插入字符
static void editorInsertChar(int c) {
    if (E.cy == E.numrows) editorInsertRow(E.numrows, "", 0);

    editorRowInsertChar(&E.row[E.cy], E.cx, c);
    E.cx++;

    E.dirty++;    // 文件被修改
}

static void editorInsertNewline() {
    if (E.cx == 0) editorInsertRow(E.cy, "", 0);
    else {
        erow *row = &E.row[E.cy];
        editorInsertRow(E.cy + 1, &row->chars[E.cx], row->size - E.cx);
        row = &E.row[E.cy];
        row->size = E.cx;
        row->chars[row->size] = '\0';
        editorUpdateRow(row);
    }
    E.cy++;
    E.cx = 0;
}

// 删除字符
static void editorDelChar() {
    if (E.cy == E.numrows) return;
    if (E.cx == 0 && E.cy == 0) return;

    erow *row = &E.row[E.cy];
    if (E.cx > 0) {
        editorRowDelChar(row, E.cx - 1);
        E.cx--;
    } else {
        E.cx = E.row[E.cy - 1].size;
        editorRowAppendString(&E.row[E.cy - 1], row->chars, row->size);
        editorDelRow(E.cy);
        E.cy--;
    }
}

// 文件操作 ---------------------------------------------------------------------------

// 打开文件
static void editorOpen(const char *filename) {
    free(E.filename);
    E.filename = strdup(filename);

    FILE *fp = fopen(filename, "r");
    if (!fp) die("打开失败");

    char *line = NULL;
    size_t linecap = 0;    // 文件每行的字符数
    ssize_t linelen;
    while ((linelen = getline(&line, &linecap, fp)) != -1) {
        while (linelen > 0 && (line[linelen - 1] == '\n' || line[linelen - 1] == '\r'))
            linelen--;    // 确保最后一字符不是 \n 或者 \r

        editorInsertRow(E.numrows, line, linelen);
    }

    free(line);
    fclose(fp);
}

// 缓冲区拼接
static void abAppend(abuf *ab, const char *str, int len) {
    char *new = realloc(ab->b, ab->len + len);    // 扩展缓冲区大小：原长度 + 新数据长度
    if (new == NULL) return;

    memcpy(&new[ab->len], str, len);
    ab->b = new;
    ab->len += len;
}

// 输出 ----------------------------------------------------------------------

// 自动调整滚动位置
static void editorScroll() {
    E.rx = 0;
    if (E.cy < E.numrows) E.rx = editorRowCxToRx(&E.row[E.cy], E.cx);

    if (E.cy < E.rowoff) E.rowoff = E.cy;
    if (E.cy >= E.rowoff + E.screenrows) E.rowoff = E.cy - E.screenrows + 1;
    if (E.rx < E.coloff) E.coloff = E.rx;
    if (E.rx >= E.coloff + E.screencols) E.coloff = E.rx - E.screencols + 1;
}

// 绘制正在编辑的文本缓冲区的每一行
static void editorDrawRows(abuf *ab) {
    for (int y = 0; y < E.screenrows; y++) {
        int filerow = y + E.rowoff;
        if (filerow >= E.numrows) abAppend(ab, "~", 1);            // 超出文件总行数的时候显示 ~
        else {
            int len = E.row[filerow].rsize - E.coloff;              // 计算从水平滚动位置开始的可见长度
            if (len < 0) len = 0;                                  // 如果结果为负，说明滚动已超过行尾
            if (len > E.screencols) len = E.screencols;            // 如果长度超过屏幕的宽度就截断
            abAppend(ab, &E.row[filerow].render[E.coloff], len);    // 只显示从 coloff 开始的 len 个字符
        }

        abAppend(ab, "\x1b[K", 3);    // 清除光标位置所在行的所有字符
                                      
        abAppend(ab, "\r\n", 2);
    }
}

// 绘制状态栏
static void editorDrawStatusBar(struct abuf *ab) {
    abAppend(ab, "\x1b[7m", 4);    // 开启反白显示
                                   //
    char status[80];               // 状态栏左侧文本缓冲区
    char rstatus[80];              // 状态栏右侧文本缓冲区
    int len = snprintf(status, sizeof(status), " UCAS %s", E.dirty ? "[modified]" : "");
    int rlen = snprintf(rstatus, sizeof(rstatus), "%d:%d ", E.cy + 1, E.numrows);
    if (len > E.screencols) len = E.screencols;    // 确保显示长度不超过屏幕宽度
    abAppend(ab, status, len);     // 状态栏显示格式化后的信息
    while (len < E.screencols) {
        if (E.screencols - len == rlen) {
            abAppend(ab, rstatus, rlen);    // 屏幕的总宽度减去已用长度等于右侧状态内容的长度就在当前位置显示右侧状态内容
            break;
        } else {
            abAppend(ab, " ", 1);      // 填充状态栏内容
            len++;
        }
    }

    abAppend(ab, "\x1b[m", 3);     // 恢复正常颜色，如果不重置，之后的所有输出都会是反白的
    abAppend(ab, "\r\n", 2);       // 准备在最后的消息行打印信息
}

// 显示消息
static void editorDrawMessageBar(struct abuf *ab) {
    abAppend(ab, "\x1b[K", 3);                           // 清除从当前光标位置到行尾的所有内容
    int msglen = strlen(E.statusmsg);                    // 计算状态消息的字符串长度
    if (msglen > E.screencols) msglen = E.screencols;    // 超过截断到屏幕宽度，防止显示溢出
    if (msglen && time(NULL) - E.statusmsg_time < 5) abAppend(ab, E.statusmsg, msglen);    // 超过 3 秒下次刷新是关闭当前消息
}

// 重绘界面
static void editorRefreshScreen() {
    editorScroll();

    abuf ab = {NULL, 0};

    abAppend(&ab, "\x1b[?25l", 6);         // 隐藏终端光标
    abAppend(&ab, "\x1b[H", 3);            // 移动光标到左上角(1,1)

    editorDrawRows(&ab);
    editorDrawStatusBar(&ab);
    editorDrawMessageBar(&ab);

    char buf[32];                          // 32字节足够存储任何光标位置命令
    snprintf(buf, sizeof(buf), "\x1b[%d;%dH", (E.cy - E.rowoff) + 1, (E.rx - E.coloff) + 1);
    abAppend(&ab, buf, strlen(buf));       // 把光标移动到指定行和列

    abAppend(&ab, "\x1b[?25h", 6);         // 显示光标

    write(STDOUT_FILENO, ab.b, ab.len);    // 最终拼接好的打印在屏幕上
    free(ab.b);
}

// 编辑需要显示的消息
static void editorSetStatusMessage(const char *fmt, ...) {
    va_list ap;                       // 定义一个可变参数列表
    va_start(ap, fmt);                // 让 ap 指向 fmt 后面的第一个可变参数
    vsnprintf(E.statusmsg, sizeof(E.statusmsg), fmt, ap);    // 生成最终显示的字符串
    va_end(ap);                       // 清理va_list
    E.statusmsg_time = time(NULL);    // 记录当前时间戳
}

// 输入 ----------------------------------------------------------------------

// 移动光标
static void editorMoveCursor(int key) {
    erow *row = (E.cy >= E.numrows) ? NULL : &E.row[E.cy];    // 安全地获取光标所在行的指针，防止访问无效行

    switch (key) {
        case ARROW_LEFT:
            if (E.cx != 0) E.cx--;
            else if (E.cy > 0) {
                E.cy--;
                E.cx = E.row[E.cy].size;
            }
            break;
        case ARROW_RIGHT:
            if (row && E.cx < row->size) E.cx++;    // 如果光标不在行末，就向右移动一格
            else if (row && E.cx == row->size) {
                E.cy++;
                E.cx = 0;
            }
            break;
        case ARROW_UP:
            if (E.cy != 0) E.cy--;
            break;
        case ARROW_DOWN:
            if (E.cy < E.numrows) E.cy++;
            break;
    }

    row = (E.cy >= E.numrows) ? NULL : &E.row[E.cy];    // 安全获取当前行的指针
    int rowlen = row ? row->size : 0;                   // 获取当前行的长度，如果行不存在则长度为 0
    if (E.cx > rowlen) E.cx = rowlen;                   // 如果光标位置超过行长度，则将其修正到行末
}

// 处理键盘输入
static void editorProcessKeypress() {
    int ch = editorReadKey();

    switch (ch) {
        case -1:
            break;
        case '\r':
            editorInsertNewline();
            break;
        case CTRL_KEY('c'):    // 退出程序
            write(STDOUT_FILENO, "\x1b[2J", 4);    // 清除整个屏幕
            write(STDOUT_FILENO, "\x1b[H", 3);     // 移动光标到左上角(1,1)
            exit(0);
            break;
        case BACKSPACE:
        case DEL_KEY:
            if (ch == DEL_KEY) editorMoveCursor(ARROW_RIGHT);
            editorDelChar();
            break;
        case CTRL_KEY('h'):
            editorSetStatusMessage(" Ctrl-H help | Ctrl-C close | Ctrl-S push");
            break;
        case PAGE_UP:
        case PAGE_DOWN:
            {
                if (ch == PAGE_UP) E.cy = E.rowoff;
                else if (ch == PAGE_DOWN) {
                    E.cy = E.rowoff + E.screenrows - 1;
                    if (E.cy > E.numrows) E.cy = E.numrows;
                }
                int times = E.screenrows;
                while (times--) editorMoveCursor(ch == PAGE_UP ? ARROW_UP : ARROW_DOWN);
            }
            break;
        case ARROW_UP:
        case ARROW_DOWN:
        case ARROW_LEFT:
        case ARROW_RIGHT:
            editorMoveCursor(ch);
            break;
        case CTRL_KEY('l'):
            case '\x1b':
            break;
        default:
            editorInsertChar(ch);
            break;
    }
}

// 初始化 --------------------------------------------------------------------

// 初始化编辑器属性
static void initEditor() {
    E.cx = 0;
    E.cy = 0;
    E.rx = 0;
    E.rowoff = 0;
    E.coloff = 0;
    E.numrows = 0;
    E.dirty = 0;
    E.row = NULL;
    E.filename = NULL;
    E.statusmsg[0] = '\0';
    E.statusmsg_time = 0;

    getWindowSize(&E.screenrows, &E.screencols);
    E.screenrows -= 2;
}

int main(int argc, char *argv[]) {
    if (argc != 2) die("格式错误，请输入 skyvim file");
    char *filename = argv[1];

    enableRawMode();
    initEditor();
    editorOpen(filename);

    editorSetStatusMessage(" Ctrl-H help | Ctrl-C close | Ctrl-S push");

    while (1) {
        editorRefreshScreen();
        editorProcessKeypress();
    }

    return 0;
}
