#if defined(__APPLE__)    // macOS 使用 Darwin 扩展接口
#define _DARWIN_C_SOURCE    // 声明 POSIX 和 Darwin 的扩展函数
#elif defined(__linux__)    // Linux 使用 GNU 扩展接口
#define _GNU_SOURCE    // 声明 GNU/POSIX 扩展函数
#else    // 其他 POSIX 平台使用标准接口
#define _POSIX_C_SOURCE 200809L    // 启用 POSIX.1-2008 接口
#endif    // 结束平台宏选择

#include <stdio.h>    // 标准输入输出、文件流及格式化函数
#include <stdlib.h>    // 内存分配、程序退出及通用函数
#include <strings.h>    // POSIX 大小写无关的文件扩展名比较
#include <string.h>    // 字符串和内存复制函数
#include <stdarg.h>    // 可变参数处理
#include <unistd.h>    // POSIX 读写及文件操作接口
#include <time.h>    // 时间戳及时间函数
#include <termios.h>    // 终端属性与 Raw Mode 接口
#include <sys/ioctl.h>    // 终端窗口大小查询接口
#include <sys/types.h>    // POSIX 数据类型定义
#include <errno.h>    // 系统调用错误码
#include <limits.h>    // 整数及系统写入长度上限
#include <stdint.h>    // 固定宽度整数及 SIZE_MAX
#include <fcntl.h>    // 文件描述符及打开文件标志
#include <sys/stat.h>    // 文件类型、权限与属性接口
#include <locale.h>    // 字符分类和 locale 环境设置
#include <wchar.h>    // 宽字符及 wcwidth 显示宽度接口
#include <signal.h>    // 安全接收终止信号
#include <poll.h>    // 等待终端输入，避免空闲时反复读取和重绘
#include <tree_sitter/api.h>    // Tree-sitter 解析器、语法树及 Query 的 C 接口
#if defined(__APPLE__)    // macOS 使用系统原生电源管理接口
#include <CoreFoundation/CoreFoundation.h>    // Core Foundation 字典、数组及数值接口
#include <IOKit/ps/IOPowerSources.h>    // 获取系统电源及电池状态
#include <IOKit/ps/IOPSKeys.h>    // 电池容量及类型对应的字典键
#include <mach/mach.h>    // 系统 CPU 累计时间与虚拟内存统计
#include <sys/sysctl.h>    // 查询物理内存总量
#include <copyfile.h>    // 复制 macOS 扩展属性及 ACL
#include <IOKit/IOKitLib.h>    // 读取 AppleSmartBattery 的电压与电流
#elif defined(__linux__)    // Linux 使用 sysfs 电源设备信息
#include <sys/xattr.h>    // Linux 扩展属性及 ACL 数据接口
#include <glob.h>    // 查找系统提供的电池设备目录
#endif    // 结束平台相关头文件

extern const TSLanguage *tree_sitter_c(void);    // 声明由 C 语言 grammar 提供的语法对象入口

#define TAB_STOP 4    // 设置制表位间距为四个显示列
#define MOUSE_SCROLL_LINES 1    // 每个滚轮报告移动一行，减小视觉跳跃
#define FRAME_INTERVAL_MS 16    // 两次绘制之间至少间隔 16 毫秒，约 60 FPS
#define INPUT_BATCH_MAX 256    // 每轮最多处理的输入事件数，防止输入持续到达时饿死绘制
#define INPUT_IDLE_MS 100    // 空闲时等待输入并定期检查窗口、时间和消息过期
#define STATUS_INTERVAL_MS 1000    // CPU、RAM、电量及电池功率每隔一秒采样一次
#ifndef NERD_BATTERY_ICONS    // 允许通过编译参数关闭 Nerd Fonts 图标
#define NERD_BATTERY_ICONS 1    // 默认使用 Nerd Fonts 3.x 电池图标
#endif    // 结束图标开关定义
#ifndef NERD_BATTERY_ICON_WIDTH    // 允许非 Mono 字体手动指定电池图标列宽
#define NERD_BATTERY_ICON_WIDTH 1    // 默认 Nerd Font Mono 占一列
#endif    // 结束图标宽度配置
#if NERD_BATTERY_ICON_WIDTH != 1 && NERD_BATTERY_ICON_WIDTH != 2    // 仅支持合法的一列或两列宽度
#error "NERD_BATTERY_ICON_WIDTH must be 1 or 2"    // 无效宽度在编译阶段报错
#endif    // 结束宽度检查
#ifndef NERD_FILE_ICONS    // 允许无 Nerd Fonts 的终端关闭文件图标
#define NERD_FILE_ICONS 1    // 默认显示 Nerd Fonts 3.x 文件图标
#endif    // 结束文件图标开关
#ifndef NERD_FILE_ICON_WIDTH    // 根据字体配置文件图标显示列宽
#define NERD_FILE_ICON_WIDTH NERD_BATTERY_ICON_WIDTH    // 默认沿用电池图标列宽
#endif    // 结束文件图标宽度配置
#if NERD_FILE_ICON_WIDTH != 1 && NERD_FILE_ICON_WIDTH != 2    // 只接受一列或两列
#error "NERD_FILE_ICON_WIDTH must be 1 or 2"    // 防止无效宽度破坏状态栏
#endif    // 结束文件图标宽度检查
#ifndef NERD_STATUS_ICONS    // 允许关闭时钟与功率的 Nerd Fonts 图标
#define NERD_STATUS_ICONS 1    // 默认启用状态信息图标
#endif    // 结束状态图标开关
#ifndef NERD_STATUS_ICON_WIDTH    // 允许配置状态图标占用的终端列数
#define NERD_STATUS_ICON_WIDTH NERD_FILE_ICON_WIDTH    // 默认沿用文件图标列宽
#endif    // 结束状态图标宽度配置
#if NERD_STATUS_ICON_WIDTH != 1 && NERD_STATUS_ICON_WIDTH != 2    // 仅支持一列或两列宽度
#error "NERD_STATUS_ICON_WIDTH must be 1 or 2"    // 防止状态栏计算错误
#endif    // 结束状态图标宽度检查
#define ESC_TIMEOUT_MS 100    // 等待 ESC 后续字节的最长时间（毫秒）
#define SYNTAX_MAX_BYTES (4u * 1024u * 1024u)    // 全量解析最多处理 4 MiB 文本，避免大文件频繁解析

// Catppuccin Mocha 主题 -------------------------------------------------------
// 采用官方 Mocha RGB 调色板；38;2 表示前景真彩色，48;2 表示背景真彩色。
#define MOCHA_TEXT "\x1b[38;2;205;214;244m"    // Text #cdd6f4：普通文本
#define MOCHA_SUBTEXT "\x1b[38;2;166;173;200m"    // Subtext0 #a6adc8：辅助文本
#define MOCHA_OVERLAY "\x1b[38;2;127;132;156m"    // Overlay1 #7f849c：注释与波浪号
#define MOCHA_MAUVE "\x1b[38;2;203;166;247m"    // Mauve #cba6f7：关键字
#define MOCHA_GREEN "\x1b[38;2;166;227;161m"    // Green #a6e3a1：字符串
#define MOCHA_PEACH "\x1b[38;2;250;179;135m"    // Peach #fab387：数字和常量
#define MOCHA_YELLOW "\x1b[38;2;249;226;175m"    // Yellow #f9e2af：类型
#define MOCHA_BLUE "\x1b[38;2;137;180;250m"    // Blue #89b4fa：函数
#define MOCHA_PINK "\x1b[38;2;245;194;231m"    // Pink #f5c2e7：预处理指令
#define MOCHA_TEAL "\x1b[38;2;148;226;213m"    // Teal #94e2d5：成员
#define MOCHA_SKY "\x1b[38;2;137;220;235m"    // Sky #89dceb：运算符
#define MOCHA_RED "\x1b[38;2;243;139;168m"    // Red #f38ba8：错误或修改提示
#define MOCHA_DARK "\x1b[38;2;17;17;27m"    // Crust #11111b：浅色标签上的深色文字
#define MOCHA_BASE_BG "\x1b[48;2;30;30;46m"    // Base #1e1e2e：编辑区背景
#define MOCHA_MANTLE_BG "\x1b[48;2;24;24;37m"    // Mantle #181825：消息栏背景
#define MOCHA_SURFACE_BG "\x1b[48;2;49;50;68m"    // Surface0 #313244：状态栏背景
#define MOCHA_SEARCH_BG "\x1b[48;2;249;226;175m"    // Yellow：普通搜索匹配背景
#define MOCHA_CURRENT_MATCH_BG "\x1b[48;2;250;179;135m"    // Peach：当前搜索匹配背景
#define MOCHA_MAUVE_BG "\x1b[48;2;203;166;247m"    // Mauve：命令模式标签背景
#define MOCHA_GREEN_BG "\x1b[48;2;166;227;161m"    // Green：插入模式标签背景
#define MOCHA_BLUE_BG "\x1b[48;2;137;180;250m"    // Blue：光标位置标签背景
#define MOCHA_RESOURCE_BG "\x1b[48;2;43;63;76m"    // 蓝青色深背景：CPU 与 RAM 共享同一资源区
#define MOCHA_ENERGY_BG "\x1b[48;2;48;66;57m"    // 深绿色背景：电池电量与功耗共享同一电源区
#define MOCHA_FILE_INFO_BG "\x1b[48;2;59;53;78m"    // 深紫灰色 #3b354e：位置、编码与文件大小共享背景
#define MOCHA_EDITOR_STYLE "\x1b[0m" MOCHA_BASE_BG MOCHA_TEXT    // 先重置属性，再恢复编辑区前景及背景

// 数据 ----------------------------------------------------------------------

enum editorKey {    // 定义终端特殊键的内部编号
    BACKSPACE = 127,    // 退格键对应 ASCII DEL
    ARROW_LEFT = 0x110000,    // 从 Unicode 最大码点之后开始编号，避免与汉字冲突
    ARROW_RIGHT,    // 右方向键编号
    ARROW_UP,    // 上方向键编号
    ARROW_DOWN,    // 下方向键编号
    DEL_KEY,    // 向前删除键编号
    PAGE_UP,    // 向上翻页键编号
    PAGE_DOWN,    // 向下翻页键编号
    MOUSE_CLICK,  // 鼠标左键按下
    MOUSE_UP,     // 鼠标滚轮向上
    MOUSE_DOWN,    // 鼠标滚轮向下
    PASTE_BEGIN,    // 括号粘贴开始事件
    PASTE_END    // 括号粘贴结束事件
};    // 结束特殊键枚举

// Vim 风格的编辑模式
enum editorMode {    // 定义编辑器支持的三种操作模式
    MODE_NORMAL = 0,    // 普通模式：允许导航和保存，禁止修改文本
    MODE_INSERT,        // 插入模式：允许输入、换行和删除文本
    MODE_COMMAND,       // 命令模式：在底部输入命令，不修改正文
    MODE_SEARCH         // 搜索模式：输入 UTF-8 查询并实时定位匹配
};    // 结束编辑模式枚举

// 文件中每行实际使用的换行符
enum editorEol {    // 定义文件行尾的换行类型
    EOL_NONE,    // 当前行末尾没有换行符
    EOL_LF,    // Unix/macOS 常用的 LF 换行
    EOL_CRLF    // Windows 常用的 CRLF 换行
};    // 结束换行类型枚举

// 语法高亮类型：数值越大，重叠范围中的优先级越高
enum editorHighlight {    // 将 Tree-sitter 捕获类型映射为编辑器颜色编号
    HL_NORMAL = 0,    // 普通文本，使用终端默认颜色
    HL_OPERATOR,      // 运算符
    HL_PROPERTY,      // 结构体或联合体成员
    HL_KEYWORD,       // C 语言关键字
    HL_TYPE,          // 基本类型及自定义类型
    HL_CONSTANT,      // 常量或宏名
    HL_FUNCTION,      // 函数声明、定义及调用
    HL_PREPROCESSOR,  // 预处理指令
    HL_NUMBER,        // 数字字面量
    HL_BRACKET,       // 真实括号候选，优先级低于字符串和注释
    HL_STRING,        // 字符串、字符字面量和头文件路径
    HL_COMMENT,       // Query 着色阶段注释优先级最高
    HL_RAINBOW_0,     // 第一层括号：黄色
    HL_RAINBOW_1,     // 第二层括号：紫色
    HL_RAINBOW_2,     // 第三层括号：蓝色
    HL_RAINBOW_3,     // 第四层括号：绿色
    HL_RAINBOW_4,     // 第五层括号：桃色
    HL_RAINBOW_5,     // 第六层括号：粉色
    HL_RAINBOW_COUNT  // 彩虹颜色编号结束边界
};    // 结束语法高亮类型枚举

// 原始字节的编码分类（不改变文件保存格式）
enum editorEncoding {    // 定义编辑器可以验证的三种字节状态
    ENCODING_ASCII = 0,    // 该行全部为 ASCII 字节，同时兼容 UTF-8
    ENCODING_UTF8,         // 该行含有合法的非 ASCII UTF-8 字节
    ENCODING_INVALID,      // 该行存在不符合 UTF-8 规范的字节序列
    ENCODING_COUNT         // 编码分类数量，用于统计数组长度
};    // 结束编码分类枚举

typedef struct erow {    // 定义一行文本的数据结构
    size_t capacity;    // 原始文本的已分配字节数
    size_t hlCapacity;    // 复用语法高亮缓冲区容量
    int size;        // 原始 UTF-8 字节数，不包括 \0
    char *chars;     // 指向该行原始字符数据的指针
    int simpleAscii;    // 全部为可打印 ASCII 时直接映射字节与显示列
    unsigned char *hl;    // 每个原始 UTF-8 字节的高亮类型，NULL 表示普通文本
    int eol;         // 该行末尾的换行符类型
    enum editorEncoding encoding;    // 缓存本行原始字节的编码分类
} erow;    // 结束行结构体并定义类型别名

typedef struct editorConfig {    // 定义整个编辑器的运行状态
    erow *row;                      // 编辑器的行
    int cx;                         // 光标在原始行中的字节偏移（字符边界）
    int cy;                         // 光标的行位置
    int rx;                         // 光标对应的终端显示列位置
    int numrows;                    // 文件的总行数
    int rowoff;                     // 行偏移
    int coloff;                     // 列偏移
    enum editorMode mode;           // 当前编辑模式，决定输入行为和光标样式
    char command[PATH_MAX + 16];               // 命令输入缓冲区，不包含冒号，末尾保留 NUL
    int commandLen;                 // 当前命令的 ASCII 字符数量
    int commandCompleteIndex;       // 空命令开始补全时的候选索引，-1 表示未循环补全
    char search[256];               // 当前搜索词，保存原始 UTF-8 字节
    int searchLen;                  // 搜索词的字节数，不包含 NUL
    char previousSearch[256];       // 进入搜索前的查询，用于 Esc 恢复
    int previousSearchLen;          // 进入搜索前的查询字节数
    int matchY, matchX;             // 当前匹配的原始行号与字节位置，-1 表示无匹配
    int previousMatchY, previousMatchX;    // 取消搜索时恢复上次匹配位置
    int searchStartY, searchStartX;  // 搜索开始时的正文光标位置
    int searchStartRowoff, searchStartColoff;    // 搜索开始时的视图偏移
    int searchChanged;              // 搜索颜色变化后请求重绘文本区
    int hexView;                    // 是否使用独立的十六进制视图
    unsigned char *hexData;         // 原始文件字节，允许包含 NUL
    size_t hexLen, hexCapacity;     // 原始字节长度与已分配容量
    size_t hexPos, hexTop;           // 当前字节偏移与首个可见十六进制行
    int hexEditing, hexNibble;      // 编辑状态（1 编辑、0 导航）及未提交的高四位（-1 表示无）
    int hexChanged;                 // 十六进制视图是否需要重新绘制
    char hexSearch[256], hexPreviousSearch[256];    // 独立保存 HEX 查询与取消前的查询
    int hexSearchLen, hexPreviousSearchLen;    // 原始查询的 UTF-8 字节长度
    unsigned char hexPattern[256];    // 解码后的搜索字节，允许包含 NUL
    size_t hexPatternLen;    // 有效搜索模式长度，零表示空查询或无效查询
    int hexPatternInvalid;    // 查询格式是否不完整或非法
    size_t hexSearchStart, hexSearchTop;    // 进入搜索前的字节光标及视图位置
    int leaderPending;              // 普通模式下是否已经按下空格前缀键
    int dirty;                      // 文件修改标记：0 表示未修改，1 表示已修改
    int eol;                        // 新插入的换行符类型（默认 LF）
    char *filename;                 // 文件名字（新文件使用解析后的绝对路径）
    struct stat fileSnapshot;    // 打开或上次保存后的文件身份及修改时间
    int snapshotValid;    // 是否有可比较的文件快照
    TSTree *syntaxTree;    // 缓存上次成功解析的语法树
    char *syntaxSource;    // 缓存上次解析使用的原始字节
    char *syntaxScratch;    // 复用下一次解析的源码拼接缓冲区
    size_t syntaxCapacity, syntaxScratchCapacity;    // 记录双缓冲区已分配容量
    size_t syntaxLength;    // 缓存源码的长度
    int newfile;                    // 新文件标记：1 表示尚未创建到磁盘
    TSParser *parser;               // C 语言 Tree-sitter 解析器
    TSQuery *query;                  // 编译后的 C 语言高亮查询规则
    int syntaxDirty;                 // 文本是否变化，需要重新计算高亮
    int syntaxLimited;               // 是否因为文本过大而暂停高亮
    char statusmsg[80];             // 显示通知消息
    time_t statusmsg_time;          // 最近一次设置消息的时间戳
    int encodingCounts[ENCODING_COUNT];    // 各类编码行数，避免每次刷新扫描整个文件
    size_t textBytes;               // 缓存当前文本保存时的真实字节长度
    size_t rowCapacity;    // 每个缓冲区独立的行数组容量
    char *canonicalPath;    // 用于识别已打开文件的规范路径
#if NERD_FILE_ICONS
    const struct fileIcon *fileIcon;    // 缓存本缓冲区的文件图标
#endif
} editorConfig;    // 结束编辑器状态结构体

typedef struct abuf {    // 定义用于合并终端输出的缓冲区
    char *b;    // 缓冲区指针
    size_t len; // 缓冲区当前长度
    size_t cap; // 已分配的容量，复用内存并按倍数扩容
} abuf;    // 结束输出缓冲区结构体

typedef struct editorGlobal {    // 与文件无关的终端和系统状态
    struct termios orig_termios;    // 原始终端备份（用于程序退出时恢复）
    int screenrows;                 // 文本区域的可见行数，不含标签栏、状态栏和消息栏
    int terminalrows;               // 终端窗口的实际总行数
    int mousex;                     // 最近一次鼠标事件的屏幕列坐标（从 1 开始）
    int mousey;                     // 最近一次鼠标事件的屏幕行坐标（从 1 开始）
    int screencols;                 // 屏幕可见的列数
    char clockText[16];             // 缓存本地时间 HH:MM:SS
    char batteryText[16];           // 缓存电池百分比或不可用标记
    const char *batteryIcon;        // 指向当前电量对应的静态 Nerd Fonts 图标
    int powerDirection;             // 1 充电、-1 放电、0 静止或方向未知
    int resourceUsage[2];            // CPU、RAM 使用率，负数表示不可用
    unsigned resourceRevision;       // 资源数值变化时更新状态栏版本
    char powerText[24];             // 缓存不带正负号的电池功率大小，不可用时显示 --
} editorGlobal;
static editorGlobal G;    // 所有缓冲区共享的系统状态
static editorConfig initialBuffer;    // 初始占位状态，供启动和核心基准测试使用
static editorConfig *activeBuffer = &initialBuffer;    // 当前活动缓冲区指针
#define E (*activeBuffer)    // 原有编辑函数继续直接操作当前缓冲区
static editorConfig **buffers;    // 已打开缓冲区指针数组
static size_t bufferCount, bufferCapacity, activeIndex, tabFirst;    // 缓冲区数量、容量、活动编号及标签视口
static int tabDirty = 1, tabLastDirty = -1;    // 按需重绘标签栏
static int tabRightColumn;    // 上次绘制的右侧滚动箭头所在列
static size_t tabDrawFirst, tabDrawCount;    // 鼠标命中检测使用已绘制的标签范围
static void editorFreeBuffer(void);    // 释放当前缓冲区所有资源
static void initEditor(void);    // 初始化当前缓冲区
static int editorEditBuffer(const char *name);    // 打开或激活文件
static void editorEnsureTabVisible(void);    // 将当前标签滚动到可见范围
static void editorCloseBuffer(size_t index, int force);    // 安全关闭指定缓冲区    // 定义全局编辑器状态，静态存储期自动清零
static int rawActive = 0;    // 标记终端是否需要恢复，防止重复清理
static int kittyColorsActive = 0;    // 标记 Kitty 原有颜色是否已经压栈，便于退出时恢复
static int screenActive = 0;    // 标记是否已请求进入备用屏幕
static int screenChanged = 1;    // 窗口尺寸变化后必须清理旧布局，直到下一次刷新完成
static unsigned char inputBuffer[4096];    // 一次读取多个终端字节，减少系统调用次数
static size_t inputPos = 0;    // 当前输入缓冲区中下一个待读取字节的位置
static size_t inputLen = 0;    // 当前输入缓冲区中实际有效的字节数
static int pasteActive = 0;    // 终端是否正在传输括号粘贴数据
static int pasteCR = 0;    // 用于将粘贴中的 CRLF 合并为一个换行
static volatile sig_atomic_t stopSignal = 0;    // 信号处理函数只写入这个安全标记
static int64_t nextStatusSample = 0;    // 下次系统状态采样的单调时钟期限，供事件循环与状态更新共同使用

// 文件保存需要在文件操作模块中调用消息显示函数
static void editorSetStatusMessage(const char *fmt, ...);    // 提前声明可变参数消息函数，供保存模块调用

// 终端 ----------------------------------------------------------------------

// 将指定长度的数据完整写入文件描述符，处理短写和系统调用中断
static int writeFull(int fd, const char *buf, size_t len) {    // 将一段原始字节完整写入指定文件描述符
    while (len > 0) {    // 只要还有未写入数据就循环
        size_t count = len > (size_t)SSIZE_MAX ? (size_t)SSIZE_MAX : len;    // 限制单次写入长度在 ssize_t 可表示范围
        ssize_t n = write(fd, buf, count);    // 尝试写入剩余数据
        if (n < 0 && errno == EINTR) continue;    // 信号中断时重试当前写入
        if (n <= 0) {    // 处理写入错误或无进展情况
            if (n == 0) errno = EIO;    // 零字节写入转换为 I/O 错误
            return -1;    // 向调用方返回失败状态
        }    // 结束当前代码块
        buf += n;    // 将数据指针前进已写入的字节数
        len -= (size_t)n;    // 扣除已写入的字节数
    }    // 结束当前代码块
    return 0;    // 全部写入后返回成功
}    // 结束当前函数

// 恢复 Raw Mode 前的终端设置
static void disableRawMode(void) {    // 退出时恢复终端属性及原来的 Shell 屏幕
    if (screenActive) {    // 只有进入过备用屏幕才发送对应的退出序列
        screenActive = 0;    // 清除标记，避免退出回调再次执行清理
        const char seq[] = "\x1b[?2026l\x1b[r\x1b[?1000l\x1b[?1006l\x1b[?2004l\x1b[m\x1b[?1049l\x1b[0 q\x1b[?25h";    // 关闭鼠标报告、还原主屏幕及默认光标
        (void)writeFull(STDOUT_FILENO, seq, sizeof(seq) - 1);    // 尽量恢复终端，输出失败也继续清理
    }    // 结束备用屏幕清理
    if (kittyColorsActive) {    // 仅对使用过 Kitty 颜色栈的终端恢复原始配色
        kittyColorsActive = 0;    // 清除标记，避免重复弹栈
        const char seq[] = "\x1b]30101\x1b\\";    // Kitty OSC 30101：弹出进入编辑器前的颜色
        (void)writeFull(STDOUT_FILENO, seq, sizeof(seq) - 1);    // 尽量恢复终端，输出失败也继续清理
    }    // 结束 Kitty 配色恢复
    if (rawActive) {    // 仅在 Raw Mode 已经开启时恢复原始属性
        rawActive = 0;    // 清除 Raw Mode 标记
        if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &G.orig_termios) == -1)    // 恢复原始终端属性
            perror("终端恢复失败");    // 恢复失败只报告错误，不递归退出
    }    // 结束 Raw Mode 清理
}    // 结束当前函数

// 错误处理
static _Noreturn void die(const char *str) {    // 处理无法继续运行的系统错误
    int saved_errno = errno;    // 保存原始错误码，防止终端恢复覆盖它
    disableRawMode();    // 先退出备用屏幕，使错误信息显示在正常 Shell 屏幕上
    errno = saved_errno;    // 恢复最初的系统错误码
    perror(str);    // 输出实际错误原因
    exit(EXIT_FAILURE);    // 退出程序，已清理的终端不会被重复恢复
}    // 结束当前函数

// 统一检查内存分配，避免 realloc 失败后继续访问空指针
static void *xmalloc(size_t size) {    // 分配指定字节数的内存并检查结果
    void *p = malloc(size);    // 调用标准库申请内存
    if (!p) die("malloc");    // 分配失败则安全终止
    return p;    // 返回已分配的内存地址
}    // 结束当前函数

static void *xrealloc(void *ptr, size_t size) {    // 重新调整已有内存块大小并检查结果
    void *p = realloc(ptr, size);    // 用临时指针保存 realloc 的返回值
    if (!p) die("realloc");    // 扩容失败则停止，避免继续使用空指针
    return p;    // 返回新的内存地址
}    // 结束当前函数

// 处理 write 短写和中断
static void writeAll(const char *buf, size_t len) {    // 将输出缓冲区完整写入终端
    if (writeFull(STDOUT_FILENO, buf, len) < 0) die("终端写入失败");    // 普通绘制失败时报告错误并安全退出
}    // 结束当前函数

// 开启 raw 模式
// 接收可捕获的终止信号，由主循环负责正常清理终端
static void editorStopSignal(int signo) {    // 信号上下文中不调用 malloc、stdio 或终端接口
    stopSignal = signo;    // 记录终止原因
}    // 结束信号处理函数

static void editorInstallSignals(void) {    // 在修改终端属性前注册处理函数
    struct sigaction sa = {0};    // 清零信号配置，不启用 SA_RESTART
    sa.sa_handler = editorStopSignal;    // 设置安全的处理函数
    sigemptyset(&sa.sa_mask);    // 初始化信号屏蔽集合
    if (sigaction(SIGTERM, &sa, NULL) < 0 || sigaction(SIGINT, &sa, NULL) < 0 || sigaction(SIGHUP, &sa, NULL) < 0) die("sigaction");    // 注册常见终止信号
    sa.sa_handler = SIG_IGN;    // 输出管道断开时由 write 返回错误，避免直接退出
    if (sigaction(SIGPIPE, &sa, NULL) < 0) die("sigaction SIGPIPE");    // 安装 SIGPIPE 策略
}    // 结束信号注册

static void enableRawMode(void) {    // 将终端切换到适合编辑器的原始输入模式
    if (tcgetattr(STDIN_FILENO, &G.orig_termios) == -1) die("无法读取终端设置");    // 读取并备份终端原始属性

    if (atexit(disableRawMode) != 0) {    // 注册正常退出时的终端恢复函数
        errno = ENOMEM;    // 标记注册失败为内存错误
        die("注册终端恢复函数失败");    // 报告退出回调注册失败
    }    // 结束当前代码块

    struct termios raw = G.orig_termios;    // 复制原始设置，避免直接修改备份
    raw.c_lflag &= (tcflag_t)~(tcflag_t)(ECHO | ICANON | IEXTEN | ISIG);    // 关闭回显、规范输入、扩展处理及信号键
    raw.c_iflag &= (tcflag_t)~(tcflag_t)(BRKINT | ICRNL | INPCK | ISTRIP | IXON);    // 关闭输入转换和软件流控，防止 Ctrl-S 暂停终端输出
    raw.c_oflag &= (tcflag_t)~(tcflag_t)(OPOST);    // 关闭输出后处理，由编辑器控制换行
    raw.c_cflag = (raw.c_cflag & (tcflag_t)~(tcflag_t)CSIZE) | CS8;    // 使用八位数据字符，完整保留 UTF-8 字节
    raw.c_cc[VMIN] = 0;    // 允许没有输入时返回
    raw.c_cc[VTIME] = 0;    // 读取立即返回，由 poll 统一负责输入等待和帧调度

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) die("无法启用 raw 模式");    // 应用 Raw Mode 设置，失败时报告错误
    rawActive = 1;    // Raw Mode 已启用，退出时需要恢复 termios
    screenActive = 1;    // 提前标记备用屏幕，部分写入失败时也会尝试恢复
    const char *term = getenv("TERM");    // 判断是否直接运行在支持颜色栈的 Kitty 中
    if (term && strcmp(term, "xterm-kitty") == 0) {    // 只向 Kitty 发送其专用颜色栈协议
        const char push[] = "\x1b]30001\x1b\\";    // 保存 Kitty 当前前景、背景、光标及其他颜色
        writeAll(push, sizeof(push) - 1);    // 先保存用户原有配色
        kittyColorsActive = 1;    // 确保正常退出或可处理的错误退出时恢复
        const char colors[] = "\x1b]10;#cdd6f4\x1b\\\x1b]11;#1e1e2e\x1b\\\x1b]12;#f5e0dc\x1b\\";    // 设置 Text、Base 和 Rosewater 光标色
        writeAll(colors, sizeof(colors) - 1);    // 让 Kitty 默认背景、边缘和光标也使用 Mocha
    }    // 其他终端仅使用局部 SGR 真彩色，不修改全局配色
    const char seq[] = "\x1b[?1049h\x1b[?1000h\x1b[?1006h\x1b[?2004h\x1b[2 q" MOCHA_EDITOR_STYLE "\x1b[2J\x1b[H";    // 启用备用屏幕、鼠标按键和 SGR 坐标报告及普通模式的静态方块光标
    writeAll(seq, sizeof(seq) - 1);    // 完整发送初始化序列，不输出字符串结尾的 NUL
}    // 结束当前函数

// 获取单调时钟的毫秒数，不受系统时间调整影响
static int64_t editorNowMs(void) {    // 用于限制刷新频率及判断 ESC 序列超时
    struct timespec ts;    // 保存单调时钟的秒和纳秒部分
    if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1) die("读取单调时钟失败");    // 查询系统单调时钟
    return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;    // 将时间换算为整数毫秒
}    // 结束时钟函数

// 读取一个字节，无输入立即返回 -1，保留已经批量读入的其他字节
static int editorReadByte(void) {    // 从终端输入缓冲区获取下一个原始字节
    if (stopSignal) return -1;    // 终止请求到达时不再读取新输入
    if (inputPos == inputLen) {    // 只有缓存全部消费后才再次调用 read
        ssize_t n;    // 保存系统调用实际读取的字节数
        do {    // 在系统调用被中断时重试
            n = read(STDIN_FILENO, inputBuffer, sizeof(inputBuffer));    // 尽量一次取得多条鼠标或键盘报告
        } while (n < 0 && errno == EINTR);    // 处理信号中断
        if (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK) die("读取按键失败");    // 真正的读取错误仍安全退出
        if (n <= 0) return -1;    // 没有输入时立即返回，不能阻塞绘制
        inputPos = 0;    // 从新一批输入的第一个字节开始消费
        inputLen = (size_t)n;    // 保存实际读取的字节数量
    }    // 结束输入缓冲区补充
    return (int)inputBuffer[inputPos++];    // 返回无符号字节并推进输入偏移
}    // 结束当前函数

// 解析 SGR 鼠标报告：ESC [ < 按键编码 ; 列 ; 行 M/m
static int editorParseMouse(const char *seq, size_t len, int final) {    // 解析鼠标报告中的三个十进制参数
    int value[3] = {0, 0, 0};    // 保存按键编码、屏幕列号和屏幕行号
    size_t field = 0;    // 当前正在读取的参数下标
    int digits = 0;    // 标记当前参数是否已经读取数字
    if (len == 0 || seq[0] != '<') return -1;    // 只接受 SGR 鼠标报告
    for (size_t j = 1; j < len; j++) {    // 跳过小于号并逐字节解析数字和分隔符
        int c = (unsigned char)seq[j];    // 取得当前 ASCII 参数字节
        if (c >= '0' && c <= '9') {    // 当前字符是十进制数字
            if (value[field] > (INT_MAX - (c - '0')) / 10) return -1;    // 防止异常坐标导致整数溢出
            value[field] = value[field] * 10 + c - '0';    // 将当前数字追加到参数值
            digits = 1;    // 标记当前参数已经包含数字
        } else if (c == ';' && digits && field < 2) {    // 合法的参数分隔符
            field++;    // 进入下一个参数
            digits = 0;    // 清除数字标记，避免接受空参数
        } else return -1;    // 忽略格式不合法的鼠标报告
    }    // 结束参数解析
    if (field != 2 || !digits || value[1] < 1 || value[2] < 1 || final != 'M') return -1;    // 忽略不完整报告、无效坐标和释放事件
    int button = value[0] & ~(4 | 8 | 16);    // 去除 Shift、Alt 和 Ctrl 修饰键标记
    G.mousex = value[1];    // 保存终端报告的列坐标
    G.mousey = value[2];    // 保存终端报告的行坐标
    if (button == 0) return MOUSE_CLICK;    // 左键按下时定位编辑光标
    if (button == 64) return MOUSE_UP;    // 滚轮向上时滚动文件视图
    if (button == 65) return MOUSE_DOWN;    // 滚轮向下时滚动文件视图
    return -1;    // 忽略右键、鼠标移动和其他按键报告
}    // 结束当前函数

// 读取一个原始字节或解析一个终端特殊键
static int editorReadTerminalKey(void) {    // 使用跨读取调用的状态解析 CSI、SS3 和 SGR 鼠标序列
    static int pending = -1;    // 保存 ESC 后尚未处理的普通字节
    static int state = 0;    // 0 普通输入，1 CSI 参数，2 SS3 参数，3 等待 ESC 前缀
    static int64_t escDeadline = 0;    // 独立 ESC 的判定截止时间
    static char seq[64];    // 缓存功能键参数，足够保存常见鼠标坐标报告
    static size_t len = 0;    // 记录已缓存的参数字节数
    static int overflow = 0;    // 标记超长序列，丢弃到终止字节为止
    static int pasteRead = 0;    // 终端输入解析器内部的粘贴状态
    static size_t pasteMatch = 0;    // 已匹配的粘贴结束序列长度
    static const char endPaste[] = "\x1b[201~";    // 括号粘贴的固定结束标记
    if (pasteRead) {    // 粘贴数据不解析为普通键盘或鼠标命令
        for (;;) {    // 持续读取直到得到普通字节或结束事件
            int byte = editorReadByte();    // 获取下一个粘贴字节
            if (byte < 0) return -1;    // 分段到达时保留匹配状态
            if (byte == (unsigned char)endPaste[pasteMatch]) {    // 检查结束标记
                if (++pasteMatch == sizeof(endPaste) - 1) {    // 完整匹配后退出粘贴状态
                    pasteMatch = 0; pasteRead = 0;    // 重置解析状态
                    return PASTE_END;    // 通知编辑层粘贴结束
                }    // 结束完整标记判断
                continue;    // 不将控制序列写入文件
            }    // 结束标记匹配
            pasteMatch = 0;    // 丢弃不完整的 ESC 控制序列前缀
            if (byte == 27) { pasteMatch = 1; continue; }    // 开始匹配新的结束标记
            return byte;    // 其他字节按原始粘贴内容处理
        }    // 结束粘贴字节读取
    }    // 结束粘贴解析分支
    if (state == 0) {    // 尚未开始读取功能键序列
        int c = pending >= 0 ? pending : editorReadByte();    // 优先处理缓存字节
        pending = -1;    // 清除已取出的缓存
        if (c != '\x1b') return c;    // 普通输入直接交给 UTF-8 解码层
        state = 3;    // 等待后续前缀，允许鼠标和功能键报告分段到达
        escDeadline = editorNowMs() + ESC_TIMEOUT_MS;    // 设置独立 ESC 的等待期限
    }    // 结束普通输入处理
    if (state == 3) {    // 已读到 ESC，尝试继续读取前缀
        int first = editorReadByte();    // 读取 ESC 后的序列前缀
        if (first == -1) {    // 暂时没有后续字节
            if (editorNowMs() < escDeadline) return -1;    // 保留解析状态，下一轮继续读取
            state = 0;    // 超时后恢复普通输入状态
            return '\x1b';    // 将单独的 ESC 交给按键处理函数
        }    // 结束超时处理
        if (first != '[' && first != 'O') {    // 不属于支持的功能键前缀
            state = 0;    // 非功能键前缀时恢复普通状态
            pending = first;    // 保留普通输入字节供下次处理
            return '\x1b';    // 返回独立的 ESC 按键
        }    // 结束功能键前缀判断
        state = first == '[' ? 1 : 2;    // 记录 CSI 或 SS3 类型
        len = 0;    // 清空上一次序列的长度
        overflow = 0;    // 清除上一次序列的超长标记
    }    // 结束序列初始化
    for (;;) {    // 持续读取直到遇到完整的终止字节或超时
        int c = editorReadByte();    // 读取序列中的下一个字节
        if (c == -1) return -1;    // 超时时保留解析状态，避免分段鼠标报告进入文本
        if (c == '\x1b') {    // 新的 ESC 表示放弃上一条未完成序列
            state = 0;    // 重置解析状态
            pending = c;    // 将新 ESC 留给下一次输入处理
            return -1;    // 忽略当前不完整报告
        }    // 结束 ESC 重同步处理
        if (c >= 0x20 && c <= 0x3f) {    // CSI 参数字节或中间字节
            if (len < sizeof(seq)) seq[len++] = (char)c;    // 缓存未超长的参数字节
            else overflow = 1;    // 超长时继续消费但不写出缓冲区
            continue;    // 等待序列终止字节
        }    // 结束参数处理
        int kind = state;    // 保存本次序列的类型
        state = 0;    // 完成或放弃本次序列，恢复普通输入
        if (overflow || c < 0x40 || c > 0x7e) return -1;    // 忽略超长或无效功能键序列
        if (kind == 1 && len > 0 && seq[0] == '<') return editorParseMouse(seq, len, c);    // 解析 SGR 鼠标报告
        if (len == 0) {    // 无参数的普通方向键
            switch (c) {    // 根据序列终止字节识别方向键
                case 'A': return ARROW_UP;    // 上方向键
                case 'B': return ARROW_DOWN;    // 下方向键
                case 'C': return ARROW_RIGHT;    // 右方向键
                case 'D': return ARROW_LEFT;    // 左方向键
            }    // 结束方向键分支
        }    // 结束无参数功能键处理
        if (kind == 1 && len == 3 && c == '~' && memcmp(seq, "200", 3) == 0) {    // 识别括号粘贴开始标记
            pasteRead = 1; pasteMatch = 0;    // 接下来按原始文本读取
            return PASTE_BEGIN;    // 通知编辑层开始粘贴
        }    // 结束粘贴开始判断
        if (kind == 1 && len == 1 && c == '~') {    // 识别原先支持的数字参数功能键
            switch (seq[0]) {    // 根据数字参数选择按键
                case '3': return DEL_KEY;    // 向前删除键
                case '5': return PAGE_UP;    // 向上翻页键
                case '6': return PAGE_DOWN;    // 向下翻页键
            }    // 结束数字参数分支
        }    // 结束数字参数功能键处理
        return -1;    // 忽略未知序列，不将控制字节插入文件
    }    // 结束序列读取循环
}    // 结束当前函数

// 获取窗口大小并检查是否发生变化
static int editorUpdateWindowSize(void) {    // 每轮刷新前查询真实窗口尺寸，兼容 Linux 和 macOS
    struct winsize ws;    // 保存内核返回的终端行列数
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1) {    // 读取当前终端窗口尺寸
        if (errno == EINTR) return 0;    // 被信号中断时保留上一次有效尺寸，下轮重新查询
        die("获取窗口大小失败");    // 报告真正的窗口查询失败
    }    // 结束查询错误处理
    int changed = G.terminalrows != ws.ws_row || G.screencols != ws.ws_col;    // 判断是否需要更新布局
    G.terminalrows = ws.ws_row;    // 更新终端实际行数
    G.screencols = ws.ws_col;    // 更新终端实际列数
    G.screenrows = G.terminalrows > 3 ? G.terminalrows - 3 : 0;    // 预留标签栏、状态栏和消息栏，过小窗口暂不绘制文本
    if (changed) { screenChanged = tabDirty = 1; editorEnsureTabVisible(); }    // 即使在鼠标处理期间发现变化，也保留下一轮重绘标记
    return changed;    // 返回窗口尺寸是否变化
}    // 结束当前函数

// UTF-8 ---------------------------------------------------------------------

// 判断首字节所表示的 UTF-8 序列长度；非法首字节返回 0
static int utf8LeadLength(unsigned char c) {    // 判断首字节所表示的 UTF-8 序列长度；非法首字节返回 0
    if (c < 0x80) return 1;                  // ASCII 使用一个字节
    if (c >= 0xc2 && c <= 0xdf) return 2;     // 合法的双字节序列首字节
    if (c >= 0xe0 && c <= 0xef) return 3;     // 中文等常用字符通常使用三个字节
    if (c >= 0xf0 && c <= 0xf4) return 4;     // 扩展汉字等字符可能使用四个字节
    return 0;                               // 排除续字节、过长编码及超范围首字节
}    // 结束当前函数

// 解码一个 Unicode 码点；非法或不完整序列消耗一个字节，码点设为 -1
static int utf8Decode(const char *s, int len, int *cp) {    // 解码一个 Unicode 码点；非法或不完整序列消耗一个字节，码点设为 -1
    *cp = -1;                               // 默认标记为非法编码
    if (len <= 0) return 0;                  // 没有可供读取的字节
    unsigned char first = (unsigned char)s[0]; // 将首字节按无符号值处理
    int n = utf8LeadLength(first);            // 获得预期的字节数
    if (n == 0 || n > len) return 1;         // 非法或截断序列只消耗首字节
    int value = n == 1 ? first : first & (0x7f >> n); // 提取首字节中的码点有效位
    for (int j = 1; j < n; j++) {             // 依次合并后续字节的有效位
        unsigned char c = (unsigned char)s[j]; // 读取当前续字节
        if ((c & 0xc0) != 0x80) return 1;     // 续字节必须以二进制 10 开头
        value = (value << 6) | (c & 0x3f);   // 左移已有值并拼接低六位
    }    // 结束当前代码块
    if ((n == 2 && value < 0x80) ||          // 拒绝双字节过长编码
        (n == 3 && value < 0x800) ||         // 拒绝三字节过长编码
        (n == 4 && value < 0x10000) ||       // 拒绝四字节过长编码
        (value >= 0xd800 && value <= 0xdfff) || // UTF-16 代理项不是合法码点
        value > 0x10ffff) return 1;          // Unicode 最大码点为 U+10FFFF
    *cp = value;                            // 输出验证后的 Unicode 码点
    return n;                               // 返回原始序列占用的字节数
}    // 结束当前函数

// 将合法的 Unicode 码点编码为 UTF-8，返回写入的字节数
static int utf8Encode(int cp, char out[4]) {    // 将合法的 Unicode 码点编码为 UTF-8，返回写入的字节数
    if (cp < 0 || cp > 0x10ffff || (cp >= 0xd800 && cp <= 0xdfff)) return 0; // 拒绝非法码点
    if (cp < 0x80) {                        // ASCII 直接写入一个字节
        out[0] = (char)cp;                   // 保留原来的七位编码
        return 1;                           // 单字节长度
    }    // 结束当前代码块
    int n = cp < 0x800 ? 2 : cp < 0x10000 ? 3 : 4; // 确定非 ASCII 编码长度
    for (int j = n - 1; j > 0; j--) {         // 从尾部开始写入续字节
        out[j] = (char)(0x80 | (cp & 0x3f)); // 添加续字节前缀 10
        cp >>= 6;                           // 移除已经编码的低六位
    }    // 结束当前代码块
    out[0] = (char)(((0xff << (8 - n)) & 0xff) | cp); // 合并首字节前缀和剩余有效位
    return n;                               // 返回编码后的字节数
}    // 结束当前函数

// 读取完整 Unicode 按键；保留跨读取超时的部分输入，避免中文被拆开插入
static int editorReadKey(void) {    // 读取完整 Unicode 按键；保留跨读取超时的部分输入，避免中文被拆开插入
    static char bytes[4];                   // 缓存尚未完成的 UTF-8 输入
    static int count = 0;                   // 当前已收集的字节数
    static int expected = 0;                // 此字符预期的总字节数
    for (;;) {                              // 直到读到完整按键或发生超时
        int key = editorReadTerminalKey();   // 读取一个原始字节或特殊键编号
        if (key == -1) return -1;            // 超时则保留缓存，交给下次循环继续
        if (count > 0 && key >= 0x80 && key <= 0xbf) { // 正在接收合法形状的续字节
            bytes[count++] = (char)key;      // 将续字节追加到输入缓存
            if (count < expected) continue; // 序列未收齐时继续读取
            int cp;                         // 保存解码后的 Unicode 码点
            utf8Decode(bytes, count, &cp);   // 校验完整 UTF-8 序列
            count = 0;                      // 重置缓存以读取下一字符
            if (cp >= 0) return cp;          // 仅将有效码点交给编辑器
            continue;                       // 丢弃非法键盘输入序列
        }    // 结束当前代码块
        count = 0;                          // 非续字节意味着之前的残缺序列作废
        if (key < 0x80 || key > 0xff) return key; // ASCII 或终端特殊键直接返回
        expected = utf8LeadLength((unsigned char)key); // 判断新的 UTF-8 首字节
        if (expected < 2) continue;          // 忽略孤立续字节或非法首字节
        bytes[count++] = (char)key;          // 缓存新字符的首字节
    }    // 结束当前代码块
}    // 结束当前函数

// 计算码点的终端显示宽度；不可打印或非法字符返回 -1
static int utf8Width(int cp) {    // 计算码点的终端显示宽度；不可打印或非法字符返回 -1
    if (cp < 32 || (cp >= 0x7f && cp <= 0x9f)) return -1; // 禁止直接渲染控制字符
    if (cp >= 32 && cp < 127) return 1;    // 可打印 ASCII 始终占一列，无须查询 locale
    int width = wcwidth((wchar_t)cp);        // 使用当前 UTF-8 locale 的字符宽度表
    if (width < 0 && ((cp >= 0x20000 && cp <= 0x2ffff) || // 兼容部分旧系统的扩展汉字宽度表
                      (cp >= 0x30000 && cp <= 0x323af))) return 2; // 扩展区汉字通常占两列
    return width;                           // 普通英文一列、汉字两列、组合标记零列
}    // 结束当前函数

// 获取一个编辑单元：基础码点与紧随的零宽标记；Tab 独立处理
static int utf8Unit(const char *s, int len, int col, int *width, int *cp) {    // 获取一个编辑单元：基础码点与紧随的零宽标记；Tab 独立处理
    int n = utf8Decode(s, len, cp);          // 先解码基础码点或一个非法字节
    if (n == 0) { *width = 0; return 0; }    // 空输入没有显示宽度
    if (*cp == '\t') {                     // Tab 的宽度取决于当前显示列
        *width = TAB_STOP - col % TAB_STOP;  // 补齐到下一个制表位
        return n;                           // Tab 不吸收后续零宽标记
    }    // 结束当前代码块
    int w = utf8Width(*cp);                  // 取得基础码点的显示宽度
    *width = w > 0 ? w : 1;                 // 非法字符或孤立零宽字符显示为一列占位
    if (w < 0) return n;                     // 非法或控制字符单独处理
    while (n < len) {                        // 查找紧跟基础字符的零宽标记
        int next;                           // 保存下一个 Unicode 码点
        int k = utf8Decode(s + n, len - n, &next); // 解码下一个码点
        if (utf8Width(next) != 0) break;      // 遇到非零宽字符则结束当前单元
        n += k;                             // 将组合标记归入当前编辑单元
    }    // 结束当前代码块
    return n;                               // 返回整个编辑单元所占字节数
}    // 结束当前函数

// 行操作 ---------------------------------------------------------------------

// 将字节偏移转换为终端显示列，Tab 与宽字符按实际列宽计算
static int editorRowCxToRx(erow *row, int cx) {    // 将字节偏移转换为终端显示列，Tab 与宽字符按实际列宽计算
    if (row->simpleAscii) return cx;    // ASCII 字节偏移即显示列
    int rx = 0;                             // 从行首显示列零开始累计
    for (int j = 0; j < cx;) {                // 按编辑单元而非字节遍历
        int width, cp;                      // 保存当前单元的列宽及基础码点
        int n = utf8Unit(row->chars + j, row->size - j, rx, &width, &cp); // 获取单元
        if (j + n > cx) break;               // 不跨过目标字节边界
        rx += width;                        // 累计实际终端列数
        j += n;                             // 跳到下一个编辑单元
    }    // 结束当前代码块
    return rx;                              // 返回真实的屏幕列位置
}    // 结束当前函数

// 将目标显示列映射到合法字节边界，用于上下移动及翻页
static int editorRowRxToCx(erow *row, int target) {    // 将目标显示列映射到合法字节边界，用于上下移动及翻页
    if (row->simpleAscii) return target < 0 ? 0 : target > row->size ? row->size : target;    // 常量时间定位 ASCII 列
    int rx = 0, cx = 0;                     // 从行首同时累计列数和字节数
    while (cx < row->size) {                 // 遍历当前行的全部编辑单元
        int width, cp;                      // 保存当前单元宽度和码点
        int n = utf8Unit(row->chars + cx, row->size - cx, rx, &width, &cp); // 获取单元
        if (width > target - rx) break;      // 目标落在宽字符内部时停在其起点
        rx += width;                        // 更新显示列位置
        cx += n;                            // 更新合法字节边界
    }    // 结束当前代码块
    return cx;                              // 短行自动停在行末
}    // 结束当前函数

// 找到当前字节位置之前的编辑单元起点
static int editorRowPrevCx(erow *row, int cx) {    // 找到当前字节位置之前的编辑单元起点
    if (row->simpleAscii) return cx > 0 ? cx - 1 : 0;    // ASCII 单字符前移
    int pos = 0, rx = 0;                    // 从行首开始，避免误认非法续字节
    while (pos < cx) {                      // 遍历至当前光标附近
        int width, cp;                      // 保存单元的宽度和码点
        int n = utf8Unit(row->chars + pos, row->size - pos, rx, &width, &cp); // 读取单元
        if (pos + n >= cx) return pos;       // 找到紧邻光标的前一个单元
        pos += n;                           // 前进整个单元的字节长度
        rx += width;                        // 累计显示列供 Tab 计算使用
    }    // 结束当前代码块
    return 0;                               // 已在行首时返回零
}    // 结束当前函数

// 将可能落入新组合单元内部的偏移修正到该单元末尾
static int editorRowBoundary(erow *row, int cx) {    // 将可能落入新组合单元内部的偏移修正到该单元末尾
    if (row->simpleAscii) return cx > row->size ? row->size : cx;    // ASCII 每个字节都是合法边界
    int pos = 0, rx = 0;                    // 从行首遍历合法边界
    while (pos < cx && pos < row->size) {    // 直到到达或超过目标偏移
        int width, cp;                      // 获取单元显示信息
        pos += utf8Unit(row->chars + pos, row->size - pos, rx, &width, &cp); // 前进一个单元
        rx += width;                        // 更新显示列
    }    // 结束当前代码块
    return pos;                             // 返回不切断字符的偏移
}    // 结束当前函数

// 更新渲染后的行：原始 UTF-8 不变，Tab 展开，非法字节显示为问号
// 按几何级数扩展缓冲区，减少连续编辑时的重复内存分配
static size_t editorGrowCapacity(size_t current, size_t needed) {    // 返回至少能容纳 needed 字节的容量
    size_t cap = current ? current : 32;    // 新缓冲区从较小容量开始
    while (cap < needed) {    // 仅在容量不足时扩展
        if (cap > SIZE_MAX / 2) return needed;    // 避免翻倍时整数溢出
        cap *= 2;    // 按倍数增加容量
    }    // 结束扩容计算
    return cap;    // 返回可用容量
}    // 结束容量计算

static void editorReserveChars(erow *row, size_t needed) {    // 保证原始行缓冲区足够大
    if (needed <= row->capacity) return;    // 现有容量足够时直接复用
    row->capacity = editorGrowCapacity(row->capacity, needed);    // 计算新容量
    row->chars = xrealloc(row->chars, row->capacity);    // 扩展原始文本内存
}    // 结束原始行扩容

static void editorUpdateRow(erow *row) {    // 更新渲染后的行：原始 UTF-8 不变，Tab 展开，非法字节显示为问号
    if (row->size > (INT_MAX - 1) / TAB_STOP) { // 为最坏的 Tab 展开情况预留空间
        errno = EOVERFLOW;                   // 标记渲染长度超出 int 可表示范围
        die("渲染行过长");                    // 终止以避免内存大小溢出
    }    // 结束当前代码块
    E.syntaxDirty = 1;                      // 原始文本改变后，下一帧重新计算语法高亮
    E.encodingCounts[row->encoding]--;       // 移除本行之前的编码分类统计
    row->encoding = ENCODING_ASCII;          // 重新从纯 ASCII 状态开始检测
    row->simpleAscii = 1;    // 默认行仅含可打印 ASCII
    for (int j = 0; j < row->size;) {    // 只更新编码与快速路径标志，不分配渲染副本
        unsigned char ch = (unsigned char)row->chars[j];    // 检查原始字节
        if (ch >= 32 && ch < 127) { j++; continue; }    // ASCII 快速路径
        row->simpleAscii = 0;    // Tab、控制字符或 Unicode 需要真实显示宽度
        int cp;    // 保存解码后的码点
        int n = utf8Decode(row->chars + j, row->size - j, &cp);    // 校验完整 UTF-8 序列
        if (cp < 0) row->encoding = ENCODING_INVALID;    // 保留非法字节分类
        else if (n > 1 && row->encoding == ENCODING_ASCII) row->encoding = ENCODING_UTF8;    // 记录多字节编码
        j += n;    // 前进到下一码点
    }    // 完成行元数据扫描
    E.encodingCounts[row->encoding]++;       // 记录重新检测后的本行编码类型
}    // 结束当前函数

// 向编辑器添加一个新行
static void editorInsertRow(int at, const char *s, size_t len) {    // 在指定行号插入一行原始字节
    if (at < 0 || at > E.numrows) return;    // 确保插入位置在有效范围内
    if (len >= INT_MAX || E.numrows >= INT_MAX - 1 ||    // 检查行长度及行数是否超出整数上限
        (size_t)E.numrows + 1 > SIZE_MAX / sizeof(erow)) {    // 检查行数组的分配大小是否溢出
        errno = EOVERFLOW;    // 记录大小溢出错误
        die("文件过大");    // 停止无法安全分配的大文件处理
    }    // 结束当前代码块
    size_t required = (size_t)E.numrows + 1;    // 计算插入后需要的行数
    if (required > E.rowCapacity) {    // 容量不足时才扩大行数组
        E.rowCapacity = editorGrowCapacity(E.rowCapacity, required);    // 计算几何增长后的行数
        if (E.rowCapacity > SIZE_MAX / sizeof(erow)) E.rowCapacity = required;    // 防止乘法溢出
        E.row = xrealloc(E.row, sizeof(erow) * E.rowCapacity);    // 分配行数组
    }    // 结束行数组扩容
    if (at < E.numrows)    // 插入位置后方仍有旧行时
        memmove(&E.row[at + 1], &E.row[at], sizeof(erow) * (size_t)(E.numrows - at));    // 将后续行整体向后移动一格

    E.row[at].size = (int)len;                 // 设置新行原始文本的字节数
    E.row[at].capacity = len + 1;    // 记录原始文本实际容量
    E.row[at].hlCapacity = 0;    // 初始没有高亮缓存
    E.row[at].chars = xmalloc(len + 1);    // 为新行分配原始文本空间
    memcpy(E.row[at].chars, s, len);      // 复制新行的全部原始字节
    E.row[at].chars[len] = '\0';          // 结尾添加 \0

    E.row[at].eol = EOL_NONE;              // 新行默认没有换行符
    E.row[at].simpleAscii = 1;    // 初始采用 ASCII 快速路径
    E.row[at].hl = NULL;                  // 新行尚未计算语法高亮
    E.row[at].encoding = ENCODING_ASCII;  // 新行先登记为 ASCII，随后由渲染函数重新检测
    E.encodingCounts[ENCODING_ASCII]++;   // 将新行纳入编码计数，供重新分类使用
    editorUpdateRow(&E.row[at]);    // 根据新行原始文本生成 UTF-8 渲染缓存

    E.numrows++;    // 增加总行数
}    // 结束当前函数

static void editorFreeRow(erow *row) {    // 统一释放一行拥有的内存
    free(row->chars);    // 释放原始 UTF-8 字节
    free(row->hl);    // 释放语法高亮缓存
}    // 结束行资源清理函数

static void editorDelRow(int at) {    // 删除指定行并释放该行内存
    if (at < 0 || at >= E.numrows) return;    // 忽略无效行号
    E.encodingCounts[E.row[at].encoding]--;    // 删除行时同步减少对应编码的行数
    editorFreeRow(&E.row[at]);    // 释放当前行拥有的全部缓冲区
    E.syntaxDirty = 1;    // 删除行会改变其后全部语法节点的位置
    if (at < E.numrows - 1)    // 若删除位置后还有其他行
        memmove(&E.row[at], &E.row[at + 1], sizeof(erow) * (size_t)(E.numrows - at - 1));    // 将后续行向前移一格填补空位
    E.numrows--;    // 减少文件总行数
    E.dirty = 1;    // 标记缓冲区已修改
}    // 结束当前函数

// 指定位置插入完整 UTF-8 字符的字节序列
static void editorRowInsertChar(erow *row, int at, const char *bytes, int n) {    // 指定位置插入完整 UTF-8 字符的字节序列
    if (at < 0 || at > row->size) at = row->size; // 无效位置修正到行末
    if (n > (INT_MAX - 1) / TAB_STOP - row->size) {           // 防止插入后行长度溢出
        errno = EOVERFLOW;                       // 标记整数溢出错误
        die("行过长");                            // 停止不安全的内存分配
    }    // 结束当前代码块
    editorReserveChars(row, (size_t)row->size + (size_t)n + 1);    // 容量不足时才扩展原始文本
    memmove(row->chars + at + n, row->chars + at, (size_t)(row->size - at + 1)); // 移动后续内容及结束符
    memcpy(row->chars + at, bytes, (size_t)n);   // 一次写入完整 UTF-8 字符
    row->size += n;                             // 增加原始字节数
    int simple = row->simpleAscii;    // 原行是否满足 ASCII 快速路径
    for (int i = 0; simple && i < n; i++) {    // 仅检查新插入的字节
        unsigned char c = (unsigned char)bytes[i];    // 获取新字节
        if (c < 32 || c >= 127) simple = 0;    // 非普通 ASCII 需要重新计算元数据
    }    // 完成新增字节检查
    if (simple) E.syntaxDirty = 1;    // ASCII 编码和列映射未改变
    else editorUpdateRow(row);                       // 重新生成渲染文本
}    // 结束当前函数

static void editorRowAppendString(erow *row, const char *s, size_t len) {    // 把指定字节序列追加到一行末尾
    if (len > (size_t)(INT_MAX - 1 - row->size)) {    // 检查拼接后的字节数能否用 int 保存
        errno = EOVERFLOW;    // 标记长度溢出
        die("行过长");    // 报告行过长
    }    // 结束当前代码块
    editorReserveChars(row, (size_t)row->size + len + 1);    // 复用行缓冲区容量
    memcpy(&row->chars[row->size], s, len);    // 在旧行末尾复制追加的原始字节
    row->size += (int)len;    // 累计追加后的字节长度
    row->chars[row->size] = '\0';    // 补上字符串结束符
    editorUpdateRow(row);    // 重新计算拼接后的渲染信息
    E.dirty = 1;    // 标记文件已经修改
}    // 结束当前函数

// 指定位置删除一个字符
static void editorRowDelChar(erow *row, int at) {    // 指定位置删除一个字符
    if (at < 0 || at >= row->size) return;        // 不删除无效位置
    int width, cp;                              // 保存待删除单元的显示信息
    int n = utf8Unit(row->chars + at, row->size - at, editorRowCxToRx(row, at), &width, &cp); // 计算完整单元长度
    memmove(row->chars + at, row->chars + at + n, (size_t)(row->size - at - n + 1)); // 删除完整单元并保留结束符
    row->size -= n;                              // 减少被删除单元的字节数
    if (row->simpleAscii) E.syntaxDirty = 1;    // 删除普通 ASCII 不改变编码或列宽
    else editorUpdateRow(row);    // 重新生成删除后的显示文本

    E.dirty = 1;    // 标记文件已经修改
}    // 结束当前函数

// 插入字符
static void editorInsertChar(int c, int autoPair) {    // 插入字符；仅普通键盘输入允许自动补全括号
    char bytes[4];                              // 保存一个码点的 UTF-8 编码
    int n = utf8Encode(c, bytes);               // 把 Unicode 码点转换成原始字节
    if (n == 0) return;                         // 忽略非法码点
    int advance = n;    // 默认光标越过本次输入的完整 UTF-8 字符
    if (autoPair) {    // 键盘输入括号或引号时自动配对，粘贴时关闭此功能
        if (c == '\'' || c == '"') {    // 单双引号既可作为开始符，也可作为结束符
            int escaped = 0;    // 奇数个连续反斜杠表示当前引号已被转义
            if (E.cy < E.numrows) {    // 只有真实文本行才需要检查前后字符
                erow *row = &E.row[E.cy];    // 获取当前文本行
                for (int i = E.cx; i > 0 && row->chars[i - 1] == '\\'; i--) escaped = !escaped;    // 统计连续反斜杠奇偶性
                if (!escaped && E.cx < row->size && row->chars[E.cx] == c) {    // 已有同类闭引号时直接越过，避免重复插入
                    E.cx = editorRowBoundary(row, E.cx + 1);    // 移动到闭引号之后的合法字符边界
                    return;    // 文本没有变化，不设置修改标志
                }    // 结束跳过闭引号判断
            }    // 结束真实行检查
            if (escaped) autoPair = 0;    // 转义引号仅插入自身，不生成引号对
        }    // 结束引号处理
        char closing = 0;    // 保存匹配的右括号，零表示当前字符不需要配对
        switch (c) {    // 根据左括号确定对应的右括号
            case '(': closing = ')'; break;    // 圆括号配对
            case '[': closing = ']'; break;    // 方括号配对
            case '{': closing = '}'; break;    // 花括号配对
            case '\'': closing = '\''; break;    // 单引号配对
            case '"': closing = '"'; break;    // 双引号配对
            default: break;    // 其他字符继续使用原来的 UTF-8 输入逻辑
        }    // 结束括号类型判断
        if (autoPair && closing) {    // 括号与引号均为单字节 ASCII 字符
            bytes[1] = closing;    // 将右括号紧接在左括号后面
            n = 2;    // 一次插入两个字节，只更新一次文本渲染缓存
            advance = 1;    // 光标仅越过左括号，停在括号对之间
        }    // 结束自动配对处理
    }    // 结束自动补全判断
    if (E.cy == E.numrows) {    // 如果光标位于虚拟末尾行则先创建真实行
        // 在虚拟末尾行输入字符时，先保证上一行与新行之间有换行符
        if (E.numrows > 0 && E.row[E.numrows - 1].eol == EOL_NONE)    // 检查上一行是否尚未包含行尾分隔符
            E.row[E.numrows - 1].eol = E.eol;    // 为上一行补上默认换行符
        editorInsertRow(E.numrows, "", 0);    // 在文件末尾插入空行
    }    // 结束当前代码块

    editorRowInsertChar(&E.row[E.cy], E.cx, bytes, n); // 插入完整编码
    E.cx = editorRowBoundary(&E.row[E.cy], E.cx + advance); // 更新到合法字符边界，自动配对时停在中间

    E.dirty = 1;    // 文件被修改
}    // 结束当前函数

// 插入换行符
static void editorInsertNewline(void) {    // 插入换行符
    if (E.cx == 0) {    // 在行首按回车时插入一个空行
        // 在虚拟末尾行换行时，保证上一行与新行之间有换行符
        if (E.cy == E.numrows && E.numrows > 0 && E.row[E.numrows - 1].eol == EOL_NONE)    // 检查虚拟末尾行之前是否缺少换行符
            E.row[E.numrows - 1].eol = E.eol;    // 为上一行补充默认换行符
        editorInsertRow(E.cy, "", 0);    // 在当前行号插入新的空行
        E.row[E.cy].eol = E.eol;    // 让新空行以默认换行符结尾
    } else {    // 光标位于行中或行末时拆分原有行
        erow *row = &E.row[E.cy];    // 取得当前行的地址
        int eol = row->eol;    // 保存原行末尾的换行符
        editorInsertRow(E.cy + 1, &row->chars[E.cx], (size_t)(row->size - E.cx));    // 将光标之后的全部原始字节复制到下一行
        E.row[E.cy + 1].eol = eol;    // 原换行符交给拆分后的下一行
        row = &E.row[E.cy];    // 行数组可能已重新分配，因此重新取得当前行地址
        row->eol = E.eol;    // 当前行以新插入的换行符结尾
        row->size = E.cx;    // 将原行长度截断到光标字节边界
        row->chars[row->size] = '\0';    // 为截断后的原行添加结束符
        editorUpdateRow(row);    // 更新拆分后的原行渲染缓存
    }    // 结束当前代码块
    E.cy++;    // 光标移动到下一行
    E.cx = 0;    // 光标定位到新行开头
    E.dirty = 1;    // 标记文件已经修改
}    // 结束当前函数

// 删除字符
static void editorDelChar(void) {    // 删除字符
    if (E.cy == E.numrows) {                     // 虚拟末尾行没有自己的文本
        if (E.numrows == 0) return;              // 空文件没有可删除内容
        E.cy--;                                 // 返回最后一条真实行
        E.cx = E.row[E.cy].size;                 // 定位到该行的字节末尾
        if (E.row[E.cy].eol != EOL_NONE) {        // 末尾确有换行符时才删除
            E.row[E.cy].eol = EOL_NONE;          // 删除最后的换行符而非前一个汉字
            E.syntaxDirty = 1;                  // 即使行内文本不变，换行符变化也需要重新解析
            E.dirty = 1;                        // 标记文件已修改
        }    // 结束当前代码块
        return;                                 // 结束虚拟行删除处理
    }    // 结束当前代码块
    if (E.cx == 0 && E.cy == 0) return;          // 文件开头没有前一个字符

    erow *row = &E.row[E.cy];    // 获得当前真实行的地址
    if (E.cx > 0) {    // 光标不在行首时删除前一个完整单元
        E.cx = editorRowPrevCx(row, E.cx);           // 找到前一个完整编辑单元
        editorRowDelChar(row, E.cx);                // 删除整个单元
        E.cx = editorRowBoundary(row, E.cx);        // 删除后重新校正可能合并的单元
    } else {    // 光标在行首时与上一行合并
        E.cx = E.row[E.cy - 1].size;    // 记录上一行原有末尾的字节位置
        editorRowAppendString(&E.row[E.cy - 1], row->chars, (size_t)row->size);    // 将当前行的全部原始字节追加到上一行
        E.row[E.cy - 1].eol = row->eol;    // 合并后保留后一行的换行符
        editorDelRow(E.cy);                          // 释放已经合并的后一行
        E.cy--;                                     // 返回合并后的行
        E.cx = editorRowBoundary(&E.row[E.cy], E.cx); // 校正拼接处的字符边界
    }    // 结束当前代码块
}    // 结束当前函数

// 删除普通模式光标所在的单个字符，不跨行删除
static void editorDeleteCurrentChar(void) {    // 复用原有 UTF-8 字符删除逻辑
    if (E.cy >= E.numrows) return;    // 虚拟末尾行没有可删除字符
    erow *row = &E.row[E.cy];    // 获取当前文本行
    if (E.cx >= row->size) return;    // 空行或行尾不删除换行符
    editorRowDelChar(row, E.cx);    // 删除当前完整 UTF-8 编辑单元并更新修改状态
    E.cx = editorRowBoundary(row, E.cx);    // 保证删除后的光标仍位于合法字符边界
}    // 结束单字符删除函数

// 文件操作 ---------------------------------------------------------------------------

// 解析新文件路径（文件本身尚不存在，因此只解析父目录）
static char *editorNewFilePath(const char *filename) {    // 返回待创建文件的绝对路径，失败时返回 NULL
    const char *slash = strrchr(filename, '/');    // 查找最后一个路径分隔符
    const char *name = slash ? slash + 1 : filename;    // 获取最终文件名部分
    if (!*name || strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {    // 拒绝空文件名及目录名称
        errno = EINVAL;    // 设置无效参数错误码
        return NULL;    // 不生成无效文件路径
    }    // 结束文件名检查
    char *dir;    // 保存父目录路径的动态字符串
    if (!slash) dir = strdup(".");    // 不包含斜杠时使用当前目录
    else if (slash == filename) dir = strdup("/");    // 根目录下的文件使用根目录作为父目录
    else dir = strndup(filename, (size_t)(slash - filename));    // 复制最后一个斜杠之前的父目录
    if (!dir) return NULL;    // 父目录字符串分配失败时返回错误
    char *parent = realpath(dir, NULL);    // 解析真实父目录，确保目录存在
    int saved_errno = errno;    // 记录路径解析的错误码
    free(dir);    // 释放临时父目录字符串
    if (!parent) {    // 检查父目录是否解析成功
        errno = saved_errno;    // 恢复路径解析错误码
        return NULL;    // 不自动创建缺失的父目录
    }    // 结束父目录解析检查
    struct stat st;    // 声明用于检查父目录及目标文件的结构体
    if (stat(parent, &st) == -1) {    // 查询父目录属性
        saved_errno = errno;    // 保存查询失败的原因
        free(parent);    // 释放已解析的父目录
        errno = saved_errno;    // 恢复查询失败的错误码
        return NULL;    // 返回失败
    }    // 结束父目录属性查询
    if (!S_ISDIR(st.st_mode)) {    // 确保父路径确实是目录
        free(parent);    // 释放父目录路径
        errno = ENOTDIR;    // 设置父路径不是目录的错误码
        return NULL;    // 返回失败
    }    // 结束父目录类型检查
    size_t dirlen = strlen(parent);    // 获取真实父目录的字节长度
    size_t namelen = strlen(name);    // 获取文件名的 UTF-8 字节长度
    if (dirlen > SIZE_MAX - 2 || namelen > SIZE_MAX - dirlen - 2) {    // 防止拼接路径时长度计算溢出
        free(parent);    // 释放父目录路径
        errno = EOVERFLOW;    // 设置长度溢出错误码
        return NULL;    // 返回失败
    }    // 结束路径长度检查
    char *path = malloc(dirlen + namelen + 2);    // 为父目录、斜杠、文件名及结束符分配空间
    if (!path) {    // 检查路径内存分配是否成功
        saved_errno = errno;    // 保存内存分配错误码
        free(parent);    // 释放父目录路径
        errno = saved_errno;    // 恢复错误码
        return NULL;    // 返回失败
    }    // 结束路径内存检查
    memcpy(path, parent, dirlen);    // 复制绝对父目录路径
    if (path[dirlen - 1] != '/') path[dirlen++] = '/';    // 必要时添加路径分隔符
    memcpy(path + dirlen, name, namelen + 1);    // 拼接文件名及字符串结束符
    free(parent);    // 拼接完成后释放父目录路径
    if (lstat(path, &st) == 0) {    // 检查目标路径是否已经存在（包括失效的符号链接）
        free(path);    // 释放不能用于新建的路径
        errno = EEXIST;    // 设置目标已经存在的错误码
        return NULL;    // 避免覆盖已存在的目录项
    }    // 结束目标存在性检查
    if (errno != ENOENT) {    // 区分文件不存在与其他系统错误
        saved_errno = errno;    // 保存实际查询错误码
        free(path);    // 释放目标路径
        errno = saved_errno;    // 恢复系统错误码
        return NULL;    // 返回失败
    }    // 结束目标错误检查
    return path;    // 返回尚不存在的文件绝对路径，交由编辑器管理
}    // 结束当前函数

// 打开文件
// 比较文件身份、长度及纳秒级修改时间，检测其他程序的修改
static int editorSameFile(const struct stat *a, const struct stat *b) {    // 相同返回 1，不同返回 0
    if (a->st_dev != b->st_dev || a->st_ino != b->st_ino || a->st_size != b->st_size) return 0;    // 文件替换或长度变化
#if defined(__APPLE__)    // Darwin 的纳秒字段命名
    return a->st_mtimespec.tv_sec == b->st_mtimespec.tv_sec && a->st_mtimespec.tv_nsec == b->st_mtimespec.tv_nsec &&    // 比较修改时间
           a->st_ctimespec.tv_sec == b->st_ctimespec.tv_sec && a->st_ctimespec.tv_nsec == b->st_ctimespec.tv_nsec;    // 比较元数据变化时间
#else    // Linux/POSIX 的纳秒字段命名
    return a->st_mtim.tv_sec == b->st_mtim.tv_sec && a->st_mtim.tv_nsec == b->st_mtim.tv_nsec &&    // 比较修改时间
           a->st_ctim.tv_sec == b->st_ctim.tv_sec && a->st_ctim.tv_nsec == b->st_ctim.tv_nsec;    // 比较元数据变化时间
#endif    // 结束平台选择
}    // 结束快照比较

// 将旧文件的扩展属性及 ACL 复制到临时文件，失败时停止保存
static int editorCopyMetadata(int src, int dst) {    // 返回 0 表示成功，-1 表示失败
#if defined(__APPLE__)    // macOS 使用系统复制接口
    return fcopyfile(src, dst, NULL, COPYFILE_XATTR | COPYFILE_ACL);    // 仅复制扩展属性与 ACL，不覆盖正文
#elif defined(__linux__)    // Linux 的 ACL 也通过系统扩展属性保存
    ssize_t size = flistxattr(src, NULL, 0);    // 查询扩展属性名称列表长度
    if (size < 0) return errno == ENOTSUP ? 0 : -1;    // 不支持扩展属性的文件系统无需复制
    if (size == 0) return 0;    // 文件没有扩展属性
    char *names = malloc((size_t)size);    // 分配名称列表空间
    if (!names) return -1;    // 内存不足时中止保存
    ssize_t used = flistxattr(src, names, (size_t)size);    // 读取实际名称列表
    if (used < 0) { free(names); return -1; }    // 读取失败时释放空间
    int result = 0;    // 记录复制结果
    for (ssize_t pos = 0; pos < used;) {    // 逐项复制扩展属性
        const char *name = names + pos;    // 当前属性名称
        pos += (ssize_t)strlen(name) + 1;    // 移动到下一个名称
        ssize_t n = fgetxattr(src, name, NULL, 0);    // 查询属性数据长度
        if (n < 0) { result = -1; break; }    // 属性读取失败
        void *value = malloc(n ? (size_t)n : 1);    // 零长度属性也分配有效指针
        if (!value) { result = -1; break; }    // 内存不足时中止
        ssize_t actual = fgetxattr(src, name, value, (size_t)n);    // 读取完整属性值
        if (actual != n) { if (actual >= 0) errno = EAGAIN; result = -1; }    // 属性并发变化时中止
        else if (fsetxattr(dst, name, value, (size_t)n, 0) < 0) result = -1;    // 将原值写入临时文件
        int err = errno;    // 保留系统错误码
        free(value);    // 释放属性值空间
        errno = err;    // 恢复错误码
        if (result < 0) break;    // 任一属性复制失败就中止保存
    }    // 结束属性遍历
    int err = errno;    // 保存最终错误码
    free(names);    // 释放名称列表
    errno = err;    // 恢复最终错误码
    return result;    // 返回复制结果
#else    // 其他平台没有实现元数据复制
    (void)src; (void)dst;    // 避免未使用参数警告
    errno = ENOTSUP;    // 不静默丢失未知元数据
    return -1;    // 拒绝不安全的替换
#endif    // 结束平台实现
}    // 结束元数据复制函数

// 十六进制文件缓冲区 --------------------------------------------------------
static void editorHexReserve(size_t needed) {    // 扩展原始字节缓冲区
    if (needed <= E.hexCapacity) return;    // 容量足够时直接复用
    E.hexCapacity = editorGrowCapacity(E.hexCapacity, needed);    // 几何扩容
    E.hexData = xrealloc(E.hexData, E.hexCapacity);    // 保留原始文件字节
}    // 结束容量管理

static int editorBytesAreText(void) {    // 判断原始字节是否适合 UTF-8 文本编辑
    for (size_t i = 0; i < E.hexLen;) {    // 检查整个文件而非仅检查文件头
        int cp;    // 保存解码后的 Unicode 码点
        size_t remain = E.hexLen - i;    // 计算剩余字节数
        int n = utf8Decode((const char *)E.hexData + i, remain > 4 ? 4 : (int)remain, &cp);    // 验证完整 UTF-8 序列
        if (cp < 0 || (cp < 32 && cp != '\t' && cp != '\n' && cp != '\r') || (cp >= 127 && cp <= 159)) return 0;    // 非法编码和二进制控制字节进入 HEX
        i += (size_t)n;    // 前进一个有效码点
    }    // 结束字节扫描
    return 1;    // 所有字节均可作为 UTF-8 文本处理
}    // 结束文本判定

static int editorBinaryExtension(void) {    // 识别常见的二进制文件扩展名
    const char *name = strrchr(E.filename, '/');    // 跳过父目录
    const char *ext = strrchr(name ? name + 1 : E.filename, '.');    // 提取最后一个扩展名
    static const char *const types[] = {".bin", ".img", ".iso", ".rom", ".elf", ".exe", ".dll", ".so", ".dylib", ".o", ".a", ".obj", ".wasm", ".com", ".class", ".zip", ".gz", ".png", ".jpg", ".jpeg", ".pdf"};    // 明确的常见二进制格式
    if (!ext) return 0;    // 无扩展名时仍依赖字节检测
    for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++) {    // 遍历静态扩展名表
        if (strcasecmp(ext, types[i]) == 0) return 1;    // 忽略扩展名大小写
    }    // 结束匹配
    return 0;    // 其他格式根据实际字节判断
}    // 结束扩展名判定

static int editorHexTextFits(void) {    // 检查文本行是否超出原有编辑器的整数上限
    size_t start = 0, rows = 0;    // 统计每行的原始长度及行数
    for (size_t i = 0; i < E.hexLen; i++) {    // 逐字节检查换行边界
        if (i - start > (size_t)(INT_MAX - 1) / TAB_STOP) return 0;    // 避免渲染缓冲区的整数溢出
        if (E.hexData[i] == '\n') { start = i + 1; rows++; }    // 记录一条完整文本行
        if (rows >= INT_MAX - 1) return 0;    // 保留虚拟末尾行空间
    }    // 结束长度检查
    return E.hexLen - start <= (size_t)(INT_MAX - 1) / TAB_STOP;    // 检查没有末尾换行的最后一行
}    // 结束文本容量检查

static void editorBuildTextFromHex(void) {    // 按原始 LF/CRLF 字节重建文本缓冲区
    size_t start = 0;    // 当前行的起始字节位置
    size_t cursor = E.hexPos;    // 保存希望恢复的原始字节偏移
    int foundEol = 0, foundCursor = 0;    // 记录默认换行和光标是否已经确定
    E.cx = E.cy = E.rowoff = E.coloff = 0;    // 重置文本视图位置
    E.eol = EOL_LF;    // 新行默认使用 LF
    while (start < E.hexLen) {    // 逐行重建原始内容
        const unsigned char *lf = memchr(E.hexData + start, '\n', E.hexLen - start);    // 查找真实 LF 字节
        size_t end = lf ? (size_t)(lf - E.hexData) : E.hexLen;    // 确定行尾位置
        int eol = lf ? EOL_LF : EOL_NONE;    // 记录实际换行类型
        if (lf && end > start && E.hexData[end - 1] == '\r') { end--; eol = EOL_CRLF; }    // 识别 CRLF 而不丢失原始格式
        editorInsertRow(E.numrows, (const char *)E.hexData + start, end - start);    // 复制真实的行内容
        erow *row = &E.row[E.numrows - 1];    // 获取刚建立的行
        row->eol = eol;    // 保存准确的换行类型
        if (!foundEol && eol != EOL_NONE) { E.eol = eol; foundEol = 1; }    // 沿用第一次出现的换行格式
        size_t next = lf ? (size_t)(lf - E.hexData) + 1 : E.hexLen;    // 计算下一行的起点
        if (!foundCursor && (cursor < next || (!lf && cursor == next))) {    // 定位原光标所在行
            E.cy = E.numrows - 1;    // 恢复真实文本行号
            E.cx = editorRowBoundary(row, (int)(cursor > end ? end - start : cursor - start));    // 将换行或续字节位置修正为合法编辑边界
            foundCursor = 1;    // 防止后续行重复修改光标
        }    // 结束光标转换
        start = next;    // 继续处理下一行
    }    // 结束文本重建
    if (!foundCursor) { E.cy = E.numrows; E.cx = 0; }    // 空文件或末尾换行使用虚拟末尾行
    free(E.hexData);    // 文本行已拥有原始字节副本
    E.hexData = NULL; E.hexLen = E.hexCapacity = 0;    // 清空独立字节缓冲区
    E.hexView = E.hexEditing = 0; E.hexNibble = -1;    // 恢复文本视图状态
    E.syntaxDirty = E.searchChanged = 1;    // 请求重新计算语法和搜索高亮
}    // 结束文本重建

static int editorOpen(const char *filename) {    // 读取文件，普通打开错误不终止整个编辑器
    E.filename = strdup(filename);    // 保留打开路径，保存时仍检查原始路径
    if (!E.filename) return -1;    // 报告内存不足
    int fd = open(filename, O_RDONLY | O_NONBLOCK);    // 非阻塞打开，随后检查普通文件类型
    if (fd < 0) {    // 处理新文件或错误
        if (errno != ENOENT) return -1;    // 权限等错误由调用者显示
        char *path = editorNewFilePath(filename);    // 验证新文件的父目录
        if (!path) return -1;    // 父目录不存在或名称无效
        free(E.filename);    // 释放原路径
        E.filename = path;    // 新文件使用规范绝对路径
        E.newfile = 1;    // 保存时安全创建文件
        E.hexView = editorBinaryExtension();    // 根据扩展名选择初始视图
        return 0;    // 新文件缓冲区已经准备好
    }
    int error = 0;    // 保存最初的读取错误
    if (fstat(fd, &E.fileSnapshot) < 0) error = errno;    // 获取文件元数据
    else if (!S_ISREG(E.fileSnapshot.st_mode)) error = ENOTSUP;    // 拒绝目录、管道等特殊文件
    if (error) { close(fd); errno = error; return -1; }    // 保留失败原因
    E.snapshotValid = 1;    // 保存时使用读取快照检测外部修改
    unsigned char chunk[65536];    // 分块读取原始字节
    for (;;) {    // 持续读取到文件末尾
        ssize_t n = read(fd, chunk, sizeof(chunk));    // 获取下一块数据
        if (n < 0 && errno == EINTR) continue;    // 重试被信号中断的读取
        if (n < 0) { error = errno; break; }    // 记录读取错误
        if (!n) break;    // 文件结束
        if ((size_t)n >= SIZE_MAX - E.hexLen) { error = EOVERFLOW; break; }    // 防止长度溢出
        editorHexReserve(E.hexLen + (size_t)n);    // 扩容字节缓冲区
        memcpy(E.hexData + E.hexLen, chunk, (size_t)n);    // 保留原始字节
        E.hexLen += (size_t)n;    // 更新实际长度
    }
    struct stat readEnd;    // 读取结束时的文件快照
    if (!error && fstat(fd, &readEnd) < 0) error = errno;    // 检查文件属性
    if (!error && !editorSameFile(&E.fileSnapshot, &readEnd)) error = EAGAIN;    // 拒绝读取期间变化的文件
    if (close(fd) < 0 && !error) error = errno;    // 关闭文件并检查错误
    if (error) { errno = error; return -1; }    // 由调用方清理临时缓冲区
    if (editorBinaryExtension() || !editorBytesAreText() || !editorHexTextFits()) {    // 检测二进制内容
        E.hexView = E.hexChanged = 1;    // 启用十六进制视图
    } else editorBuildTextFromHex();    // 建立文本行缓冲区
    return 0;    // 文件读取完成
}

static void editorSave(void) {    // 通过临时文件安全保存当前编辑缓冲区
    // 没有修改时不重复写入文件
    if (!E.filename) { editorSetStatusMessage(" No file to save: :edit <file>"); return; }    // 空工作区没有保存目标
    if (!E.dirty && !E.newfile) {    // 现有文件未修改才跳过保存，新文件即使为空也允许创建
        editorSetStatusMessage(" No changes to save");    // 在消息栏提示无需保存
        return;    // 结束本次保存操作
    }    // 结束当前代码块

    // 解析真实路径，避免保存时用普通文件替换原来的符号链接
    char *path = E.newfile ? strdup(E.filename) : realpath(E.filename, NULL);    // 新文件使用已解析的路径，现有文件解析真实路径
    if (!path) {    // 检查真实路径是否解析成功
        editorSetStatusMessage(" Save failed: %s", strerror(errno));    // 显示路径解析失败的系统原因
        return;    // 保留原缓冲区并结束保存
    }    // 结束当前代码块

    struct stat st = {0};    // 初始化原文件属性结构体，实际数据由 stat 填充
    int srcfd = -1;    // 保留原文件描述符用于元数据复制与冲突检查
    int fd = -1;    // 初始化文件描述符为无效值
    int saved_errno;    // 保存失败时的系统错误码
    size_t len = 0;                   // 记录实际写入的字节数
    char *tmp = NULL;                  // 临时文件路径
    int created = 0;                  // 是否已成功创建临时文件

    if (!E.newfile) {    // 只有现有文件才需要检查原文件属性和写入权限
        if (stat(path, &st) == -1) goto failed;    // 查询磁盘文件当前状态
        if (!E.snapshotValid || !editorSameFile(&E.fileSnapshot, &st)) { errno = EAGAIN; goto failed; }    // 拒绝覆盖外部修改    // 读取原文件属性，失败时进入统一清理分支
        // 仅保存普通文件，避免破坏设备文件或硬链接之间的关系
        if (!S_ISREG(st.st_mode) || st.st_nlink > 1) {    // 检查目标是否为普通文件并且没有多个硬链接
            errno = ENOTSUP;    // 标记当前文件类型不支持安全替换
            goto failed;    // 转入统一保存失败处理
        }    // 结束当前代码块

        // 检查原文件是否允许写入，但不清空原文件
        fd = open(path, O_WRONLY | O_NONBLOCK);    // 以只写方式检查原文件是否可写，不截断数据
        if (fd == -1) goto failed;    // 无法打开则放弃保存
        if (close(fd) == -1) {    // 关闭用于权限检查的文件描述符
            fd = -1;    // 将描述符置为无效，避免重复关闭
            goto failed;    // 进入错误清理分支
        }    // 结束当前代码块
        fd = -1;    // 标记目前没有打开的文件描述符
    }    // 结束现有文件检查

    // 在目标文件所在目录创建临时文件，以便安全地发布或替换文件
    if (!E.newfile) {    // 已有文件需要复制元数据
        srcfd = open(path, O_RDONLY | O_NONBLOCK | O_NOFOLLOW);    // 保留真实普通文件描述符
        if (srcfd < 0) goto failed;    // 无法读取原文件时不替换
        struct stat opened;    // 检查打开的文件是否还是快照中的对象
        if (fstat(srcfd, &opened) < 0 || !editorSameFile(&st, &opened)) { errno = EAGAIN; goto failed; }    // 防止检查和打开之间发生替换
    }    // 结束原文件打开
    const char *suffix = ".skyvim-XXXXXX";    // 定义 mkstemp 所需的临时文件名模板
    size_t dirlen = (size_t)(strrchr(path, '/') - path) + 1;    // 计算原文件所在目录路径长度（包括斜杠）
    tmp = malloc(dirlen + strlen(suffix) + 1);    // 分配目录与临时文件名所需内存
    if (!tmp) goto failed;    // 分配失败则进入清理分支
    memcpy(tmp, path, dirlen);    // 复制原文件目录部分
    strcpy(tmp + dirlen, suffix);    // 拼接临时文件名模板

    fd = mkstemp(tmp);    // 在同一目录中创建唯一临时文件
    if (fd == -1) goto failed;    // 创建失败则进入清理分支
    created = 1;    // 记录临时文件已经创建

    // 逐行写入原始字符 chars，保持原始 Tab 和换行
    if (E.hexView) {    // HEX 模式直接保存原始字节，不经过文本编码或换行处理
        if (writeFull(fd, (const char *)E.hexData, E.hexLen) < 0) goto failed;    // 安全写入包括 NUL 在内的完整缓冲区
        len = E.hexLen;    // 记录真实写入字节数
    } else for (int j = 0; j < E.numrows; j++) {    // 遍历所有需要写入的真实行
        erow *row = &E.row[j];    // 获取当前行的结构体指针
        if (writeFull(fd, row->chars, (size_t)row->size) == -1) goto failed;    // 将原始字节完整写入临时文件
        len += (size_t)row->size;    // 累加已经写入的原始字节数

        // 按原始换行符类型写入，末尾没有换行符时不额外添加
        if (row->eol == EOL_LF) {    // 检查该行是否使用 LF
            if (writeFull(fd, "\n", 1) == -1) goto failed;    // 写入一个 LF 字节并检查错误
            len++;    // 累计一个换行字节
        } else if (row->eol == EOL_CRLF) {    // 检查该行是否使用 CRLF
            if (writeFull(fd, "\r\n", 2) == -1) goto failed;    // 写入两个 CRLF 字节并检查错误
            len += 2;    // 累计两个换行字节
        }    // 结束当前代码块
    }    // 结束当前代码块

    if (E.newfile) {    // 新文件没有原始属性，因此使用普通文件的默认权限
        mode_t mask = umask(0);    // 获取当前进程的文件创建权限掩码
        umask(mask);    // 立即恢复原来的权限掩码（编辑器为单线程程序）
        if (fchmod(fd, (mode_t)0666 & ~mask) == -1) goto failed;    // 根据权限掩码设置新文件的读写权限
    } else {    // 现有文件继续保留原有的属性处理逻辑
        // 保留原文件的所有者、所属组和权限位
        struct stat tmpst;    // 声明用于获取临时文件属性的结构体
        if (fstat(fd, &tmpst) == -1) goto failed;    // 读取临时文件属性并检查结果
        if ((tmpst.st_uid != st.st_uid || tmpst.st_gid != st.st_gid) &&    // 检查临时文件所有者或所属组是否不同
            fchown(fd, st.st_uid, st.st_gid) == -1) goto failed;    // 必要时恢复原文件所有者和组，失败则放弃保存
        if (fchmod(fd, st.st_mode & 07777) == -1) goto failed;    // 保留原权限位
        if (editorCopyMetadata(srcfd, fd) < 0) goto failed;    // 保留扩展属性和 ACL，失败则保留原文件    // 恢复原文件的权限位及特殊权限位
    }    // 结束文件权限处理

    // 确保数据写入成功后再替换原文件，防止写入失败时丢失原文件
    if (fsync(fd) == -1) goto failed;    // 将临时文件内容同步到磁盘，失败时不替换原文件
    if (close(fd) == -1) {    // 检查关闭临时文件是否成功
        fd = -1;    // 标记文件描述符已经关闭
        goto failed;    // 转入失败清理流程
    }    // 结束当前代码块
    fd = -1;    // 重置已关闭的文件描述符
    int cleanup_error = 0;    // 记录新建成功后删除临时名称时可能出现的错误
    if (E.newfile) {    // 首次保存时必须避免覆盖其他程序刚创建的同名文件
        if (link(tmp, path) == -1) goto failed;    // 原子创建目标目录项，目标存在时返回 EEXIST
        if (unlink(tmp) == -1) cleanup_error = errno;    // 删除临时名称，保留新建的目标文件
    } else {    // 已有文件继续使用原来的安全替换方式
        struct stat latest;    // 替换前再检查一次原始文件
        struct stat byname;    // 同时检查用户打开的文件名是否改变指向
        if (fstat(srcfd, &latest) < 0 || !editorSameFile(&st, &latest) || stat(path, &latest) < 0 || !editorSameFile(&st, &latest) || stat(E.filename, &byname) < 0 || !editorSameFile(&st, &byname)) { errno = EAGAIN; goto failed; }    // 缩小并发修改覆盖的时间窗口
        if (rename(tmp, path) == -1) goto failed;    // 原子替换磁盘文件    // 用同目录临时文件原子替换原文件
    }    // 结束新建或替换文件操作

    if (srcfd >= 0) close(srcfd);    // 保存成功后关闭旧文件描述符
    E.snapshotValid = stat(path, &E.fileSnapshot) == 0;    // 更新为刚保存文件的快照
    tmp[dirlen] = '\0';    // 临时路径前缀就是父目录路径
    int dirfd = open(tmp, O_RDONLY | O_DIRECTORY);    // 打开父目录
    if (dirfd < 0) { if (!cleanup_error) cleanup_error = errno; }    // 目录打开失败作为保存后的警告
    else {    // 文件数据已经保存，尽量同步目录元数据
        if (fsync(dirfd) < 0 && !cleanup_error) cleanup_error = errno;    // 同步失败时保留警告
        close(dirfd);    // 关闭父目录描述符
    }    // 结束目录同步
    free(tmp);    // 释放临时路径字符串
    free(path);    // 释放解析后的真实路径
    int was_new = E.newfile;    // 记录此次保存是否创建了新文件
    E.newfile = 0;    // 文件已成功写入磁盘，后续按现有文件处理
    E.dirty = 0;    // 只有保存成功才清除文件修改标记
    if (cleanup_error) editorSetStatusMessage(" Saved; directory sync/cleanup warning: %s", strerror(cleanup_error));    // 文件已保存，但报告临时名称清理失败
    else if (was_new) editorSetStatusMessage(" New file created: %zu bytes", len);    // 提示新文件创建成功及字节数
    else editorSetStatusMessage(" %zu bytes written to disk", len);    // 提示现有文件保存成功
    return;    // 结束成功保存流程

failed:    // 保存失败时统一跳转到此标签
    // 保存失败时清理临时文件，保留原文件及编辑器中的修改内容
    saved_errno = errno;    // 先保存失败原因，防止清理过程覆盖 errno
    if (srcfd >= 0) close(srcfd);    // 失败时关闭原文件描述符
    if (fd != -1) close(fd);    // 如果文件描述符仍有效则关闭
    if (created) unlink(tmp);    // 如果已创建临时文件则删除它
    free(tmp);    // 释放临时文件路径
    free(path);    // 释放原文件真实路径
    if (saved_errno == EAGAIN) editorSetStatusMessage(" File changed externally; save refused");    // 明确提示文件冲突
    else editorSetStatusMessage(" Save failed: %s", strerror(saved_errno));    // 显示其他保存错误    // 将保存失败的系统原因显示给用户
}    // 结束当前函数

// 缓冲区拼接
static void abAppend(abuf *ab, const char *str, size_t len) {    // 向屏幕输出缓冲区追加指定长度的数据
    if (len == 0) return;    // 空数据无需扩容或复制
    if (len > SIZE_MAX - ab->len) {    // 检查追加后总长度是否发生 size_t 溢出
        errno = EOVERFLOW;    // 设置溢出错误码
        die("屏幕缓冲区过大");    // 报告缓冲区过大
    }    // 结束当前代码块
    size_t need = ab->len + len;    // 计算追加后需要的总容量
    if (need > ab->cap) {    // 只有现有容量不足时才重新分配内存
        size_t cap = ab->cap ? ab->cap : 4096;    // 首次分配四千字节，后续复用现有容量
        while (cap < need) {    // 按倍数扩容，摊薄 realloc 的开销
            if (cap > SIZE_MAX / 2) { cap = need; break; }    // 即将溢出时直接使用所需容量
            cap *= 2;    // 将容量扩大一倍
        }    // 结束容量计算
        ab->b = xrealloc(ab->b, cap);    // 扩容并检查内存分配结果
        ab->cap = cap;    // 保存新的可用容量
    }    // 结束扩容处理
    memcpy(ab->b + ab->len, str, len);    // 将新数据复制到已经分配的缓冲区末尾
    ab->len += len;    // 累计输出缓冲区长度
}    // 结束当前函数

// Tree-sitter 语法高亮 -------------------------------------------------------

// 内置 C 语言 Query：使用实际语法节点，而不是正则表达式匹配文本
// 规则不使用谓词（如 #match?），因此直接调用 Tree-sitter 的 C Query API 即可
static const char cHighlightQuery[] =    // 将多行 Query 编译为一段 C 字符串
    "[\"(\" \")\" \"[\" \"]\" \"{\" \"}\"] @bracket\n"    // 捕获真正的括号语法符号
    "(comment) @comment\n"    // 单行及跨行注释
    "[(string_literal) (system_lib_string) (char_literal)] @string\n"    // 字符串、头文件路径及字符字面量
    "(number_literal) @number\n"    // 整数及浮点数字面量
    "[(primitive_type) (type_identifier) (sized_type_specifier)] @type\n"    // 基本类型、自定义类型及复合类型
    "(null) @constant\n"    // 空指针等 grammar 中的 null 节点
    "(preproc_def name: (identifier) @constant)\n"    // 对象式宏的名字
    "(field_identifier) @property\n"    // 结构体及联合体成员
    "(function_declarator declarator: (identifier) @function)\n"    // 函数定义或声明的名字
    "(call_expression function: (identifier) @function)\n"    // 普通函数调用的名字
    "(call_expression function: (field_expression field: (field_identifier) @function))\n"    // 通过结构体成员进行的函数调用
    "(preproc_function_def name: (identifier) @function)\n"    // 函数式宏的名字
    "[\"if\" \"else\" \"switch\" \"case\" \"default\" \"for\" \"while\" \"do\" \"break\" \"continue\" \"return\"] @keyword\n"    // 分支、循环及返回关键字
    "[\"const\" \"volatile\" \"static\" \"extern\" \"inline\" \"sizeof\" \"typedef\" \"struct\" \"union\" \"enum\"] @keyword\n"    // 类型、存储类别及限定关键字
    "[\"#include\" \"#define\" \"#if\" \"#ifdef\" \"#ifndef\" \"#elif\" \"#else\" \"#endif\" (preproc_directive)] @preprocessor\n"    // C 预处理指令
    "[\"+\" \"-\" \"*\" \"&\" \"=\" \"==\" \"!=\" \"<\" \">\" \"&&\" \"||\" \"++\" \"--\" \"+=\" \"-=\" \"->\"] @operator\n";    // 常见 C 运算符

// 根据捕获名称得到内部高亮类型
static unsigned char editorSyntaxType(const char *name, uint32_t len) {    // 捕获名称使用 API 提供的长度，不假设以 NUL 结尾
    static const struct {    // 建立查询捕获名称到内部高亮编号的映射表
        const char *name;    // Query 中 @ 后面的名称
        unsigned char type;    // 对应的编辑器高亮类型
    } types[] = {    // 初始化映射表
        {"bracket", HL_BRACKET},    // 括号候选，稍后根据配对深度着色
        {"comment", HL_COMMENT},    // 注释
        {"string", HL_STRING},    // 字符串与字符
        {"number", HL_NUMBER},    // 数字
        {"type", HL_TYPE},    // 类型
        {"constant", HL_CONSTANT},    // 常量与对象式宏
        {"property", HL_PROPERTY},    // 成员
        {"function", HL_FUNCTION},    // 函数与函数式宏
        {"keyword", HL_KEYWORD},    // 关键字
        {"preprocessor", HL_PREPROCESSOR},    // 预处理指令
        {"operator", HL_OPERATOR}    // 运算符
    };    // 结束映射表
    for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++) {    // 遍历所有已定义的捕获名称
        if (strlen(types[i].name) == len && memcmp(name, types[i].name, len) == 0)    // 同时检查长度和字节内容
            return types[i].type;    // 返回匹配的高亮编号
    }    // 结束名称查找循环
    return HL_NORMAL;    // 未知捕获不改变默认颜色
}    // 结束当前函数

// 将高亮类型转换为 ANSI 前景色（不改变字符本身及显示宽度）
static const char *editorSyntaxToColor(unsigned char hl) {    // 将语法分类转换为终端支持的颜色序列
    switch (hl) {    // 按高亮类型选择颜色
        case HL_COMMENT: return MOCHA_OVERLAY;    // Overlay1：注释
        case HL_STRING: return MOCHA_GREEN;    // Green：字符串
        case HL_NUMBER: return MOCHA_PEACH;    // Peach：数字
        case HL_TYPE: return MOCHA_YELLOW;    // Yellow：数据类型
        case HL_FUNCTION: return MOCHA_BLUE;    // Blue：函数
        case HL_KEYWORD: return MOCHA_MAUVE;    // Mauve：关键字
        case HL_PREPROCESSOR: return MOCHA_PINK;    // Pink：预处理指令
        case HL_CONSTANT: return MOCHA_PEACH;    // Peach：常量和宏名
        case HL_PROPERTY: return MOCHA_TEAL;    // Teal：结构体成员
        case HL_BRACKET: return MOCHA_TEXT;    // 未配对括号保留普通颜色
        case HL_RAINBOW_0: return MOCHA_YELLOW;    // 第一层括号
        case HL_RAINBOW_1: return MOCHA_MAUVE;    // 第二层括号
        case HL_RAINBOW_2: return MOCHA_BLUE;    // 第三层括号
        case HL_RAINBOW_3: return MOCHA_GREEN;    // 第四层括号
        case HL_RAINBOW_4: return MOCHA_PEACH;    // 第五层括号
        case HL_RAINBOW_5: return MOCHA_PINK;    // 第六层括号
        case HL_OPERATOR: return MOCHA_SKY;    // Sky：运算符
        default: return MOCHA_TEXT;    // Text：普通前景色
    }    // 结束颜色选择
}    // 结束当前函数

// 清空高亮缓存，不修改原始文本或文件保存状态
static void editorSyntaxClear(void) {    // 遍历行数组，释放上次解析产生的高亮信息
    for (int i = 0; i < E.numrows; i++) {    // 依次访问每条真实文本行
        free(E.row[i].hl);    // 释放旧的逐字节高亮数组，NULL 也可以安全释放
        E.row[i].hlCapacity = 0;    // 清除高亮容量
        E.row[i].hl = NULL;    // 清空指针，防止访问已经释放的数组
    }    // 结束行遍历
}    // 结束当前函数

// 程序退出或初始化失败时释放 Tree-sitter 资源
// 释放增量解析所使用的旧语法树与字节快照
static void editorSyntaxResetTree(void) {    // 文件超限或解析器退出时调用
    if (E.syntaxTree) ts_tree_delete(E.syntaxTree);    // 释放旧树
    E.syntaxTree = NULL;    // 清空树指针
    free(E.syntaxSource);    // 释放旧文本快照
    E.syntaxSource = NULL;    // 清空快照指针
    free(E.syntaxScratch);    // 释放备用源码缓冲区
    E.syntaxScratch = NULL;    // 清空备用缓冲区指针
    E.syntaxCapacity = E.syntaxScratchCapacity = 0;    // 重置双缓冲容量
    E.syntaxLength = 0;    // 重置字节数
}    // 结束解析缓存释放

// 将原始字节位置转换为 Tree-sitter 的零起始行、字节列
static TSPoint editorSyntaxPoint(const char *source, size_t offset) {    // 注意不是终端显示列
    TSPoint point = {0, 0};    // 从第一行第一字节开始
    for (size_t i = 0; i < offset; i++) {    // 遍历到目标字节位置
        if (source[i] == '\n') { point.row++; point.column = 0; }    // LF 后进入下一行
        else point.column++;    // 其他字节（包括 CR）计入当前列
    }    // 结束位置计算
    return point;    // 返回字节坐标
}    // 结束位置转换

static void editorSyntaxEdit(const char *source, size_t len) {    // 将同一帧内的修改合并为一个替换区间
    if (!E.syntaxTree || !E.syntaxSource) return;    // 首次解析没有旧树可复用
    size_t prefix = 0, suffix = 0;    // 记录新旧文本共同前缀和后缀
    while (prefix < len && prefix < E.syntaxLength && source[prefix] == E.syntaxSource[prefix]) prefix++;    // 找到首个不同字节
    if (prefix == len && prefix == E.syntaxLength) return;    // 文本没有实际变化
    while (suffix < len - prefix && suffix < E.syntaxLength - prefix && source[len - suffix - 1] == E.syntaxSource[E.syntaxLength - suffix - 1]) suffix++;    // 找到共同后缀
    while (prefix > 0 && ((prefix < len && ((unsigned char)source[prefix] & 0xc0u) == 0x80u) || (prefix < E.syntaxLength && ((unsigned char)E.syntaxSource[prefix] & 0xc0u) == 0x80u))) prefix--;    // 避免起点落入 UTF-8 续字节
    while (suffix > 0 && ((((unsigned char)source[len - suffix] & 0xc0u) == 0x80u) || (((unsigned char)E.syntaxSource[E.syntaxLength - suffix] & 0xc0u) == 0x80u))) suffix--;    // 避免结束点落入 UTF-8 续字节
    size_t oldEnd = E.syntaxLength - suffix;    // 原文本替换区间结束位置
    size_t newEnd = len - suffix;    // 新文本替换区间结束位置
    TSInputEdit edit = {    // 描述旧树对应的文本变化
        .start_byte = (uint32_t)prefix,    // 修改起始字节
        .old_end_byte = (uint32_t)oldEnd,    // 旧文本结束字节
        .new_end_byte = (uint32_t)newEnd,    // 新文本结束字节
        .start_point = editorSyntaxPoint(E.syntaxSource, prefix),    // 起始行和字节列
        .old_end_point = editorSyntaxPoint(E.syntaxSource, oldEnd),    // 旧文本结束坐标
        .new_end_point = editorSyntaxPoint(source, newEnd)    // 新文本结束坐标
    };    // 结束编辑描述
    ts_tree_edit(E.syntaxTree, &edit);    // 更新旧树的位置以供增量解析
}    // 结束增量编辑准备

static void editorFreeSyntax(void) {    // 统一清理语法高亮模块
    editorSyntaxClear();    // 清除每行高亮缓存
    editorSyntaxResetTree();    // 清除增量解析状态    // 首先释放所有行的高亮数组
    if (E.query) ts_query_delete(E.query);    // 释放已编译的 Query
    if (E.parser) ts_parser_delete(E.parser);    // 释放语言解析器
    E.query = NULL;    // 清空查询指针
    E.parser = NULL;    // 清空解析器指针，表示高亮未启用
}    // 结束当前函数

// 根据文件扩展名初始化 C 语言高亮，返回 1 成功、0 普通文本、-1 失败
static int editorInitTreeSitter(void) {    // 只为 .c 和 .h 文件启动 Tree-sitter
    if (E.hexView) return 0;    // 二进制视图不初始化文本语法解析器
    const char *base = strrchr(E.filename, '/');    // 查找路径的最后一个目录分隔符
    base = base ? base + 1 : E.filename;    // 跳过目录，只检查文件名本身
    const char *ext = strrchr(base, '.');    // 查找文件名最后一个点
    if (!ext || (strcmp(ext, ".c") != 0 && strcmp(ext, ".h") != 0)) return 0;    // 非 C 文件保留普通文本模式
    E.parser = ts_parser_new();    // 创建独立的 Tree-sitter 解析器
    if (!E.parser || !ts_parser_set_language(E.parser, tree_sitter_c())) {    // 检查解析器与 grammar 的 ABI 是否兼容
        editorFreeSyntax();    // 清理部分初始化的资源
        editorSetStatusMessage(" Tree-sitter: incompatible C grammar");    // 报告初始化失败原因
        return -1;    // 继续以普通文本模式运行编辑器
    }    // 结束语言初始化检查
    uint32_t errorOffset = 0;    // 保存 Query 编译错误所在的字节位置
    TSQueryError errorType = TSQueryErrorNone;    // 保存 Query 编译错误类型
    E.query = ts_query_new(tree_sitter_c(), cHighlightQuery, (uint32_t)(sizeof(cHighlightQuery) - 1), &errorOffset, &errorType);    // 将内置规则编译为 Query 对象
    if (!E.query) {    // 检查 grammar 是否接受全部查询规则
        editorFreeSyntax();    // 清理资源并关闭高亮
        editorSetStatusMessage(" Tree-sitter query error %d at %u", (int)errorType, (unsigned int)errorOffset);    // 报告错误类型和位置
        return -1;    // 保留原来的普通文本编辑功能
    }    // 结束 Query 检查
    E.syntaxDirty = 1;    // 首次绘制之前必须解析当前文本
    return 1;    // C 语言高亮初始化成功
}    // 结束当前函数

// 把语法节点的原始字节范围映射到每一行的高亮数组
static void editorSyntaxPaint(TSNode node, unsigned char hl) {    // 支持跨行注释、字符串等语法节点
    if (hl == HL_NORMAL) return;    // 普通文本不需要覆盖已有的语法颜色
    TSPoint start = ts_node_start_point(node);    // 取得节点起始行号及行内字节偏移
    TSPoint end = ts_node_end_point(node);    // 取得节点结束位置（不包含该位置）
    if (start.row >= (uint32_t)E.numrows || end.row < start.row) return;    // 忽略位于虚拟末尾行或无效的节点
    for (uint32_t y = start.row; y < (uint32_t)E.numrows && y <= end.row; y++) {    // 逐行处理节点覆盖的字节范围
        erow *row = &E.row[y];    // 取得当前真实文本行
        uint32_t size = (uint32_t)row->size;    // 原始行字节数，不包含 LF 或 CRLF
        uint32_t from = y == start.row ? start.column : 0;    // 起始行从节点开头开始，其他行从行首开始
        uint32_t to = y == end.row ? end.column : size;    // 结束行只处理至节点结尾，其余行处理至行尾
        if (from > size) from = size;    // 将换行符或异常起点限制在真实文本内
        if (to > size) to = size;    // 防止对换行符位置写入高亮数组
        for (uint32_t x = from; x < to; x++) {    // 按原始字节写入高亮信息
            if (hl > row->hl[x]) row->hl[x] = hl;    // 重叠时选择优先级较高的类型，避免函数名被成员颜色覆盖
        }    // 结束当前行高亮填充
    }    // 结束跨行范围处理
}    // 结束当前函数

// 彩虹括号：使用动态栈保存尚未闭合的左括号，跨行延续嵌套深度
static void editorRainbowBrackets(void) {    // 在所有 Query 捕获着色完成后处理括号
    typedef struct bracketEntry {    // 记录尚未配对的左括号
        unsigned char *color;    // 指向左括号在行高亮数组中的颜色编号
        char expected;    // 记录预期的右括号字符
    } bracketEntry;    // 结束括号栈元素定义
    bracketEntry *stack = NULL;    // 动态栈，仅在遇到左括号时分配
    size_t depth = 0, capacity = 0;    // 当前嵌套深度及栈容量
    const size_t colors = HL_RAINBOW_COUNT - HL_RAINBOW_0;    // 六种颜色循环使用
    for (int y = 0; y < E.numrows; y++) {    // 按文件顺序遍历全部行，支持跨行配对
        erow *row = &E.row[y];    // 取得当前行的原始文本及高亮缓存
        if (!row->hl) continue;    // 没有高亮信息的行无需处理
        for (int x = 0; x < row->size; x++) {    // 使用原始字节偏移，而非屏幕显示列
            if (row->hl[x] != HL_BRACKET) continue;    // 只处理语法括号，忽略字符串及注释
            char ch = row->chars[x];    // 六种括号均为 ASCII 字符
            char expected = ch == '(' ? ')' : ch == '[' ? ']' : ch == '{' ? '}' : 0;    // 确定对应的右括号
            if (expected) {    // 左括号压栈
                if (depth == capacity) {    // 栈空间不足时扩容
                    capacity = capacity ? capacity * 2 : 32;    // 按倍数扩容，受语法解析大小上限约束
                    stack = xrealloc(stack, capacity * sizeof(*stack));    // 保留已有的括号记录
                }    // 结束扩容判断
                stack[depth++] = (bracketEntry){&row->hl[x], expected};    // 保存左括号颜色地址和匹配字符
            } else if (depth > 0 && ch == stack[depth - 1].expected) {    // 仅匹配栈顶同类型括号
                depth--;    // 弹出匹配的左括号，得到从零开始的深度
                unsigned char color = (unsigned char)(HL_RAINBOW_0 + depth % colors);    // 根据深度循环选择颜色
                *stack[depth].color = color;    // 设置左括号颜色
                row->hl[x] = color;    // 对应右括号使用相同颜色
            }    // 未匹配的括号保持普通颜色
        }    // 结束当前行扫描
    }    // 结束跨行扫描
    free(stack);    // 释放临时栈，颜色已保存在现有缓存中
}    // 结束彩虹括号处理

// 文本发生变化后增量解析语法树，并重新生成逐字节的高亮缓存
static void editorUpdateSyntax(void) {    // 只在文本变化时运行，不因光标移动或空闲刷新而解析
    if (!E.syntaxDirty) return;    // 缓存有效时直接返回
    E.syntaxDirty = 0;    // 普通文本模式也消费修改标记，避免每帧重复绘制
    if (!E.parser) return;    // 普通文本不执行 Tree-sitter 解析
    size_t len = 0;    // 统计原始文件的总字节数
    for (int i = 0; i < E.numrows; i++) {    // 逐行计算文本长度及实际换行符长度
        erow *row = &E.row[i];    // 获取当前行
        size_t eol = row->eol == EOL_CRLF ? 2u : row->eol == EOL_LF ? 1u : 0u;    // CRLF 占两字节，LF 占一字节，无换行占零字节
        size_t n = (size_t)row->size + eol;    // 计算当前行在原始文件中的字节长度
        if (n > SYNTAX_MAX_BYTES - len) {    // 限制解析尺寸，同时避免整数溢出
            if (!E.syntaxLimited) editorSetStatusMessage(" Tree-sitter paused: file exceeds 4 MiB");    // 只在首次超过限制时提示
            editorSyntaxClear();    // 停用语法解析时清除旧颜色
            editorSyntaxResetTree();    // 文件超限时丢弃旧树，避免恢复后复用过期数据
            E.syntaxLimited = 1;    // 记录大文件暂停状态
            return;    // 保留普通文本显示及全部编辑功能
        }    // 结束大小限制检查
        len += n;    // 累加实际文件字节长度
    }    // 结束长度统计
    if (E.syntaxLimited) editorSetStatusMessage(" Tree-sitter C resumed");    // 文本重新缩小到限制以内时提示恢复
    E.syntaxLimited = 0;    // 清除大文件暂停状态
    if (len == 0) { editorSyntaxClear(); editorSyntaxResetTree(); return; }    // 空文件无需保留旧树    // 空文件没有需要高亮的字节
    if (len + 1 > E.syntaxScratchCapacity) {    // 仅在容量不足时扩展源码拼接缓存
        E.syntaxScratchCapacity = editorGrowCapacity(E.syntaxScratchCapacity, len + 1);    // 几何扩容
        E.syntaxScratch = xrealloc(E.syntaxScratch, E.syntaxScratchCapacity);    // 复用解析输入空间
    }    // 结束容量检查
    char *source = E.syntaxScratch;    // 本轮使用备用缓冲区    // 申请连续的原始源代码缓冲区
    size_t pos = 0;    // 记录源代码缓冲区的写入位置
    for (int i = 0; i < E.numrows; i++) {    // 将行数组重新组合成实际文件内容
        erow *row = &E.row[i];    // 获取待复制的行
        memcpy(source + pos, row->chars, (size_t)row->size);    // 复制原始 UTF-8 字节，保留 Tab
        pos += (size_t)row->size;    // 更新源代码缓冲区偏移
        if (row->eol == EOL_CRLF) source[pos++] = '\r';    // 保留 CRLF 中的 CR 字节
        if (row->eol != EOL_NONE) source[pos++] = '\n';    // 保留 LF 或 CRLF 中的 LF 字节
    }    // 结束源代码拼接
    source[pos] = '\0';    // 补充结束符，解析仍然使用明确字节长度
    editorSyntaxEdit(source, len);    // 使用新旧文本差异更新旧树
    TSTree *tree = ts_parser_parse_string(E.parser, E.syntaxTree, source, (uint32_t)len);    // 复用经过编辑位置修正的旧树执行增量解析
    if (E.syntaxTree) ts_tree_delete(E.syntaxTree);    // 本轮解析完成后释放旧语法树
    E.syntaxTree = tree;    // 保存最新解析树或失败状态
    if (tree) {    // 成功时交换两块源码缓冲区
        E.syntaxScratch = E.syntaxSource;    // 上一轮的快照作为下一轮备用空间
        E.syntaxSource = source;    // 本轮输入成为新的文本快照
        size_t oldCapacity = E.syntaxCapacity;    // 保存旧快照容量
        E.syntaxCapacity = E.syntaxScratchCapacity;    // 更新新快照容量
        E.syntaxScratchCapacity = oldCapacity;    // 更新备用空间容量
        E.syntaxLength = len;    // 记录快照长度
    }    // 结束成功交换
    if (!tree) {
        editorSyntaxClear();    // 解析失败时不保留过期高亮
        editorSyntaxResetTree();    // 清理不再有效的解析快照    // 无法生成语法树时保持普通文本模式
        editorSetStatusMessage(" Tree-sitter: parse failed");    // 提示解析失败，不影响用户编辑及保存
        return;    // 本次不绘制高亮
    }    // 结束解析结果检查
    for (int i = 0; i < E.numrows; i++) {    // 为每条真实文本行建立高亮缓存
        erow *row = &E.row[i];    // 获取当前行结构体
        if (row->size == 0) continue;    // 空行没有任何需要着色的原始字节
        if ((size_t)row->size > row->hlCapacity) {    // 仅在容量不足时分配高亮数组
            row->hlCapacity = editorGrowCapacity(row->hlCapacity, (size_t)row->size);    // 几何扩容
            row->hl = xrealloc(row->hl, row->hlCapacity);    // 复用旧缓存
        }    // 完成容量检查
        memset(row->hl, HL_NORMAL, (size_t)row->size);    // 默认全部使用普通文本颜色
    }    // 结束缓存初始化
    TSQueryCursor *cursor = ts_query_cursor_new();    // 创建本次解析使用的查询游标
    if (!cursor) {    // 游标创建失败时不能执行查询
        editorSetStatusMessage(" Tree-sitter: query cursor failed");    // 提示本次高亮无法执行
        return;    // 保留普通文本显示
    }    // 结束游标检查
    ts_query_cursor_exec(cursor, E.query, ts_tree_root_node(tree));    // 从整棵语法树的根节点开始执行高亮 Query
    TSQueryMatch match;    // 保存每次 Query 匹配的结果
    while (ts_query_cursor_next_match(cursor, &match)) {    // 遍历所有匹配，不要求源代码语法完全正确
        for (uint16_t i = 0; i < match.capture_count; i++) {    // 遍历当前匹配包含的全部捕获节点
            TSQueryCapture cap = match.captures[i];    // 取得具体的语法节点和捕获编号
            uint32_t nameLen = 0;    // 保存捕获名称的字节长度
            const char *name = ts_query_capture_name_for_id(E.query, cap.index, &nameLen);    // 根据捕获编号得到名称
            unsigned char hl = editorSyntaxType(name, nameLen);    // 转换为编辑器内部颜色类型
            editorSyntaxPaint(cap.node, hl);    // 按原始字节范围着色，支持跨行语法节点
        }    // 结束当前匹配的捕获遍历
    }    // 结束所有 Query 匹配遍历
    ts_query_cursor_delete(cursor);    // 先释放引用语法树的查询游标
    editorRainbowBrackets();    // 所有语法颜色确定后再配对括号
}    // 结束当前函数

// 输出 ----------------------------------------------------------------------

// 自动调整滚动位置
static int editorLastRow(void) {    // 统一计算真实末尾行或有换行符时的虚拟末尾行
    int last = E.numrows;    // 默认允许到达虚拟末尾行
    if (last > 0 && E.row[last - 1].eol == EOL_NONE) last--;    // 没有末尾换行符时禁止进入不存在的下一行
    return last;    // 返回从零开始计数的最大行号
}    // 结束当前函数

// 根据实际显示列和行号更新滚动偏移
static void editorEnterHex(void) {    // 从当前未保存的文本缓冲区切换到 HEX
    if (E.hexView) return;    // 已经在 HEX 模式时无需转换
    size_t total = 0, cursor = 0;    // 计算原始文件长度和光标偏移
    for (int i = 0; i < E.numrows; i++) {    // 遍历全部真实文本行
        erow *row = &E.row[i];    // 获取原始行数据
        size_t n = (size_t)row->size + (row->eol == EOL_CRLF ? 2u : row->eol == EOL_LF ? 1u : 0u);    // 计入真实换行字节
        if (n >= SIZE_MAX - total) { editorSetStatusMessage(" File too large for HEX"); return; }    // 防止长度计算溢出
        if (i == E.cy) cursor = total + (size_t)E.cx;    // 记录光标对应的原始字节
        total += n;    // 累加原始字节数
    }    // 结束文件长度计算
    if (E.cy == E.numrows) cursor = total;    // 虚拟末尾行对应文件结束位置
    editorHexReserve(total);    // 一次性预留原始字节缓冲区
    for (int i = 0; i < E.numrows; i++) {    // 重新拼接全部文本和换行
        erow *row = &E.row[i];    // 访问当前文本行
        if (row->size) memcpy(E.hexData + E.hexLen, row->chars, (size_t)row->size);    // 复制原始 UTF-8 字节
        E.hexLen += (size_t)row->size;    // 更新缓冲区长度
        if (row->eol == EOL_CRLF) E.hexData[E.hexLen++] = '\r';    // 恢复 CRLF 的 CR 字节
        if (row->eol != EOL_NONE) E.hexData[E.hexLen++] = '\n';    // 恢复真实 LF 字节
        editorFreeRow(row);    // 释放已经复制的行资源
    }    // 结束原始字节拼接
    free(E.row); E.row = NULL; E.numrows = 0; E.rowCapacity = 0;    // 释放文本行数组
    memset(E.encodingCounts, 0, sizeof(E.encodingCounts));    // 重置文本编码统计
    editorSyntaxResetTree();    // 丢弃旧语法树，保留解析器以便返回文本
    E.hexPos = cursor; E.hexTop = 0; E.hexNibble = -1;    // 初始化十六进制导航位置
    E.hexView = E.hexChanged = screenChanged = 1;    // 请求重新绘制整个窗口
    E.hexEditing = 0; E.leaderPending = 0;    // 默认进入只导航的 HEX 状态
    E.matchY = E.matchX = -1;    // 清除失效的搜索位置
}    // 结束视图切换

static void editorLeaveHex(void) {    // 仅在字节内容适合文本编辑时返回文本视图
    if (!E.hexView) return;    // 已经在文本视图时不需要转换
    if (!editorBytesAreText() || !editorHexTextFits()) {    // 验证文本转换条件
        editorSetStatusMessage(" Not valid UTF-8 text; staying in HEX");    // 不静默转换二进制文件
        return;    // 原始字节和未保存状态保持不变
    }    // 结束文本安全检查
    editorBuildTextFromHex();    // 以原始字节重建文本行并恢复光标
    if (!E.parser) editorInitTreeSitter();    // 自动打开二进制时可能尚未初始化 C 解析器
    E.syntaxLimited = 0; screenChanged = 1;    // 重置高亮限制并完整绘制文本界面
    editorSetStatusMessage(" Text mode");    // 提示成功返回文本模式
}    // 结束返回文本视图

static int editorHexAddressWidth(void) {    // 根据文件大小决定偏移地址的显示列数
    return E.hexLen > UINT32_MAX ? 16 : 8;    // 大文件使用十六位十六进制地址
}    // 结束地址宽度计算

static int editorHexPrefix(void) {    // 计算偏移地址及分隔符占用的列数
    int width = editorHexAddressWidth() + 2;    // 地址后保留两个空格
    return G.screencols >= width + 2 ? width : 0;    // 极窄窗口优先保留字节显示
}    // 结束前缀宽度计算

static int editorHexColumns(void) {    // 根据终端宽度自适应每行字节数
    int room = G.screencols - editorHexPrefix();    // 扣除可见偏移地址
    if (room >= 48) return 16;    // 宽窗口显示十六个字节
    if (room >= 24) return 8;    // 中等窗口显示八个字节
    if (room >= 12) return 4;    // 窄窗口显示四个字节
    return 1;    // 极窄窗口至少显示一个字节
}    // 结束布局计算

static int editorHexHeight(void) {    // 第一行固定为列标题，其余行才显示数据
    return G.screenrows > 1 ? G.screenrows - 1 : 0;    // 不改变普通文本区及底部状态栏的行数
}    // 结束 HEX 可见数据高度计算

static void editorHexScroll(void) {    // 将十六进制光标保持在窗口可见范围内
    size_t cols = (size_t)editorHexColumns();    // 获取每行字节数
    size_t row = E.hexPos / cols, last = E.hexLen / cols;    // 计算当前行及包含 EOF 的最后一行
    size_t height = editorHexHeight() > 0 ? (size_t)editorHexHeight() : 1u;    // 防止窗口过小造成除零或下溢
    size_t maxTop = last >= height - 1 ? last - (height - 1) : 0;    // 限制顶部偏移
    if (E.hexTop > maxTop) E.hexTop = maxTop;    // 窗口扩大或删除字节时修正视图
    if (row < E.hexTop) E.hexTop = row;    // 光标超出顶部时向上跟随
    if (row - E.hexTop >= height) E.hexTop = row - height + 1;    // 光标超出底部时向下跟随
}    // 结束 HEX 滚动校正

static void editorScroll(void) {    // 根据实际显示列和行号更新滚动偏移
    if (E.hexView) { editorHexScroll(); return; }    // HEX 视图使用独立的字节滚动位置
    E.rx = 0;    // 默认虚拟行的光标显示列为零
    if (E.cy < E.numrows) E.rx = editorRowCxToRx(&E.row[E.cy], E.cx);    // 真实行中将字节位置转换为显示列

    int last = editorLastRow();    // 取得最大可达文件行号
    int maxoff = last >= G.screenrows - 1 ? last - (G.screenrows - 1) : 0;    // 计算新窗口高度下的最大合理行偏移
    if (E.rowoff > maxoff) E.rowoff = maxoff;    // 窗口放大时自动补齐上方可见文本，避免多余空白
    if (E.cy < E.rowoff) E.rowoff = E.cy;    // 光标移到窗口上方时向上滚动
    if (E.cy - E.rowoff >= G.screenrows) E.rowoff = E.cy - G.screenrows + 1;    // 光标移到窗口下方时向下滚动
    if (E.rx < E.coloff) E.coloff = E.rx;    // 光标位于可视区域左侧时向左滚动
    if (E.rx - E.coloff >= G.screencols) E.coloff = E.rx - G.screencols + 1;    // 光标位于可视区域右侧时向右滚动
    if (E.cy < E.numrows && E.cx < E.row[E.cy].size) { // 检查光标右侧是否还有字符
        erow *row = &E.row[E.cy];                    // 获取当前真实行
        int width, cp;                              // 保存当前单元的显示宽度和码点
        utf8Unit(row->chars + E.cx, row->size - E.cx, E.rx, &width, &cp); // 计算光标处字符宽度
        if (width <= G.screencols && width > G.screencols - (E.rx - E.coloff)) // 宽字符能放入窗口但当前空间不足
            E.coloff = E.rx - (G.screencols - width); // 向右滚动到能显示完整字符的位置
    }    // 结束当前代码块
}    // 结束当前函数

// 追加空格，用于宽字符被水平窗口边界截断时填充其可见部分
static void editorDrawSpaces(abuf *ab, int count) {    // 追加空格，用于宽字符被水平窗口边界截断时填充其可见部分
    static const char spaces[] = "                                                                ";    // 固定空格块
    while (count > 0) {    // 分块追加而非逐字符调用
        int n = count > (int)sizeof(spaces) - 1 ? (int)sizeof(spaces) - 1 : count;    // 本次追加长度
        abAppend(ab, spaces, (size_t)n);    // 批量填充空白
        count -= n;    // 更新剩余列数
    }    // 完成空格输出
}    // 结束当前函数

// 从指定字节位置查找下一个不重叠的字面匹配（不修改原始文本）
static int editorFindInRow(const erow *row, int start) {    // 返回匹配的原始 UTF-8 字节偏移
    if (E.searchLen == 0 || E.searchLen > row->size) return -1;    // 空查询和过长查询不匹配
    int last = row->size - E.searchLen;    // 最后一个合法匹配起点
    while (start <= last) {    // 在剩余候选范围中搜索
        const char *p = memchr(row->chars + start, (unsigned char)E.search[0], (size_t)(last - start + 1));    // 使用系统优化的字节扫描
        if (!p) break;    // 不存在首字节时直接结束
        int i = (int)(p - row->chars);    // 转换为原始字节偏移
        if (memcmp(p, E.search, (size_t)E.searchLen) == 0) return i;    // 确认完整匹配
        start = i + 1;    // 继续搜索下一候选
    }    // 结束字节搜索
    return -1;    // 本行没有更多匹配
}    // 结束行内搜索函数

// 按原始编辑单元裁剪渲染文本，保证不会在 UTF-8 序列或宽字符内部切断
static void editorDrawRow(abuf *ab, erow *row) {    // 按原始编辑单元裁剪渲染文本，保证不会在 UTF-8 序列或宽字符内部切断
    if (row->simpleAscii && !row->hl && !E.searchLen) {    // 无语法及搜索高亮时批量输出可见 ASCII
        if (E.coloff < row->size) {    // 仅访问实际可见部分
            int n = row->size - E.coloff;    // 剩余字节数与列数一致
            if (n > G.screencols) n = G.screencols;    // 限制在窗口宽度内
            abAppend(ab, row->chars + E.coloff, (size_t)n);    // 单次复制替代逐字符追加
        }    // 结束可见范围检查
        return;    // 普通 ASCII 行无需执行 Unicode 渲染流程
    }    // 结束批量绘制快速路径
    int rx = 0;    // 当前原始字符的显示列
    unsigned char current = HL_NORMAL;         // 每行开始时使用默认前景色
    int match = editorFindInRow(row, 0);    // 获取本行第一个搜索匹配
    int searchStyle = 0;    // 0 普通背景，1 其他匹配，2 当前匹配
    const char *lineBG = E.cy < E.numrows && row == &E.row[E.cy] ? MOCHA_SURFACE_BG : MOCHA_BASE_BG;    // 保存原始行背景，搜索颜色结束时恢复
    int start = row->simpleAscii && !E.searchLen ? (E.coloff < row->size ? E.coloff : row->size) : 0;    // 无搜索时直接跳过不可见 ASCII 前缀
    rx = start;    // ASCII 字节位置与显示列一致
    for (int j = start; j < row->size;) {           // 按原始文本的单元遍历渲染结果
        int width, cp;                         // 保存当前单元的实际显示宽度
        int n;    // 当前编辑单元的原始字节数
        if (row->simpleAscii) { n = width = 1; cp = (unsigned char)row->chars[j]; }    // 普通 ASCII 无须解码
        else n = utf8Unit(row->chars + j, row->size - j, rx, &width, &cp);    // 保留完整 Unicode 单元
        int left = rx - E.coloff;              // 单元起点相对于可视区域的位置
        int right = left + width;              // 单元终点（不包含）相对于可视区域的位置
        if (left >= G.screencols) break;        // 完全位于屏幕右侧时结束绘制
        while (match >= 0 && match + E.searchLen <= j) match = editorFindInRow(row, match + E.searchLen);    // 跳过当前编辑单元之前的匹配
        if (right > 0) {                       // 忽略完全位于屏幕左侧的单元
            int style = 0;    // 默认保留语法前景色和当前行背景
            if (match >= 0 && match < j + n) {    // 匹配与当前完整 UTF-8 编辑单元相交
                style = E.matchY >= 0 && E.matchY < E.numrows && row == &E.row[E.matchY] && match == E.matchX ? 2 : 1;    // 当前匹配使用更醒目的桃色
            }    // 结束搜索范围判断
            unsigned char hl = row->hl ? row->hl[j] : HL_NORMAL;    // 获取原有语法颜色
            if (style != searchStyle) {    // 搜索状态变化时切换背景
                const char *bg = style == 2 ? MOCHA_CURRENT_MATCH_BG : style == 1 ? MOCHA_SEARCH_BG : lineBG;    // 选择匹配或原始行背景
                abAppend(ab, bg, strlen(bg));    // 写入背景控制序列
            }    // 结束背景切换
            if (style != searchStyle || (!style && hl != current)) {    // 搜索范围使用深色前景，其他位置恢复语法颜色
                const char *color = style ? MOCHA_DARK : editorSyntaxToColor(hl);    // 取得实际前景色
                abAppend(ab, color, strlen(color));    // 只写终端输出，不写入文件
            }    // 结束前景切换
            searchStyle = style;    // 保存当前搜索样式
            current = hl;    // 保存当前语法颜色
            if (left >= 0 && right <= G.screencols) { // 单元完整落在可视区域
                if (cp == '	') editorDrawSpaces(ab, width);    // 仅展开可见 Tab
                else {    // 原始字符直接输出，控制字符安全替换
                    int w = utf8Width(cp);    // 获取实际码点宽度
                    if (w < 0) abAppend(ab, "?", 1);    // 非法或控制字符使用占位符
                    else {    // 输出完整 UTF-8 编辑单元
                        if (w == 0) abAppend(ab, "?", 1);    // 孤立零宽字符使用可见基底
                        abAppend(ab, row->chars + j, (size_t)n);    // 无须复制整行渲染缓冲区
                    }    // 结束字符输出
                }    // 结束 Tab 或文本输出
            } else {                           // 单元被窗口左侧或右侧边界截断
                int begin = left < 0 ? 0 : left; // 计算可见起点
                int end = right > G.screencols ? G.screencols : right; // 计算可见终点
                editorDrawSpaces(ab, end - begin); // 用空格占据可见列而不输出半个字符
            }    // 结束当前代码块
        }    // 结束当前代码块
        rx += width;                          // 前进实际显示列数
        j += n;                               // 前进原始文本字节数
    }    // 结束当前代码块
    if (searchStyle) abAppend(ab, lineBG, strlen(lineBG));    // 行尾恢复原始行背景，防止影响其他行
    if (searchStyle || current != HL_NORMAL) abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);    // 行末恢复 Mocha 普通前景色
}    // 结束当前函数

// 追加绝对屏幕坐标，避免行尾自动折行或窗口改变后产生累计错位
static void editorPosition(abuf *ab, int row, int col) {    // 将终端绘制光标移动到指定屏幕行列
    char buf[32];    // 保存格式化后的 CUP 光标定位控制序列
    int len = snprintf(buf, sizeof(buf), "\x1b[%d;%dH", row, col);    // 生成从 1 开始计数的绝对坐标
    if (len > 0 && (size_t)len < sizeof(buf)) abAppend(ab, buf, (size_t)len);    // 只追加完整有效的控制序列
}    // 结束当前函数

// 绘制指定范围的屏幕文本行（起点包含，终点不包含）
static void editorDrawRows(abuf *ab, int begin, int end) {    // 滚动时只绘制新露出的行，全文修改时仍可完整绘制
    for (int y = begin; y < end; y++) {    // 逐行绘制指定可见区域
        editorPosition(ab, y + 2, 1);    // 独立定位到本行第一列，避免自动折行错位
        int active = y + E.rowoff == E.cy;    // 判断是否为当前编辑光标所在行
        if (active) abAppend(ab, MOCHA_SURFACE_BG, sizeof(MOCHA_SURFACE_BG) - 1);    // 设置当前行背景，保留语法前景色
        abAppend(ab, "\x1b[2K", 4);    // 使用当前背景清除整行，包含文本后的空白区域
        if (y >= E.numrows - E.rowoff) {    // 文件结束后使用低调的灰紫色波浪号
            abAppend(ab, MOCHA_OVERLAY "~" MOCHA_TEXT, sizeof(MOCHA_OVERLAY "~" MOCHA_TEXT) - 1);    // 输出标记并恢复普通文字颜色
        }    // 结束空行标记绘制
        else editorDrawRow(ab, &E.row[y + E.rowoff]);    // 按完整 UTF-8 单元输出当前行及颜色
        if (active) abAppend(ab, MOCHA_BASE_BG, sizeof(MOCHA_BASE_BG) - 1);    // 恢复普通背景，避免影响下一行
    }    // 结束指定范围绘制
}    // 结束当前函数

// 使用终端滚动区域移动已显示的文本，不影响底部状态栏和消息栏
static void editorDrawScroll(abuf *ab, int delta) {    // delta 为新旧行偏移之差，调用前保证绝对值小于屏幕高度
    char buf[64];    // 保存滚动区域和行数控制序列
    int n = snprintf(buf, sizeof(buf), "\x1b[2;%dr\x1b[2;1H\x1b[%d%c\x1b[r",    // 设置文本区边界、滚动并恢复整个屏幕的区域
                     G.screenrows + 1, delta > 0 ? delta : -delta, delta > 0 ? 'S' : 'T');    // S 向上移动屏幕内容，T 向下移动
    if (n > 0 && (size_t)n < sizeof(buf)) abAppend(ab, buf, (size_t)n);    // 输出有效的 DECSTBM、SU 或 SD 序列
    if (delta > 0) editorDrawRows(ab, G.screenrows - delta, G.screenrows);    // 向下浏览时补画底部新行
    else editorDrawRows(ab, 0, -delta);    // 向上浏览时补画顶部新行
}    // 结束局部滚动绘制

// 输出一段 UTF-8 标签，并限制实际终端显示列数（ANSI 字节不占列宽）
static int editorDrawLabel(abuf *ab, const char *label, int limit) {    // 返回实际写出的显示列数
    int len = (int)strlen(label);    // 获取标签的 UTF-8 字节数
    int rx = 0;    // 记录已经使用的显示列
    for (int j = 0; j < len && rx < limit;) {    // 逐个处理完整的 UTF-8 编辑单元
        int width, cp;    // 保存字符宽度与 Unicode 码点
        int n = utf8Unit(label + j, len - j, rx, &width, &cp);    // 解码当前单元
        if (width > limit - rx) break;    // 剩余列不足时停止，避免切断宽字符
        if (cp == '\t') editorDrawSpaces(ab, width);    // 将制表符显示为空格
        else if (utf8Width(cp) < 0) abAppend(ab, "?", 1);    // 安全显示控制字符或非法编码
        else {    // 正常可显示的 UTF-8 单元
            if (utf8Width(cp) == 0) abAppend(ab, "?", 1);    // 为孤立零宽标记提供显示基底
            abAppend(ab, label + j, (size_t)n);    // 输出完整 UTF-8 字节
        }    // 结束字符输出
        rx += width;    // 累加实际显示宽度
        j += n;    // 移动到下一个完整单元
    }    // 结束标签绘制循环
    return rx;    // 返回已经占用的终端列数
}    // 结束标签绘制函数

// 状态栏系统信息 ------------------------------------------------------------

// 获取当前缓冲区的字节编码标签
static const char *editorEncodingName(void) {    // 根据已缓存的行分类判断整个缓冲区
    if (E.encodingCounts[ENCODING_INVALID] > 0) return "Invalid UTF-8";    // 不猜测 GBK 等未知编码
    if (E.numrows > 0 && E.row[0].size >= 3 && memcmp(E.row[0].chars, "\xef\xbb\xbf", 3) == 0) return "UTF-8 BOM";    // 识别文件开头的 UTF-8 BOM 字节标记
    if (E.encodingCounts[ENCODING_UTF8] > 0 || E.numrows == 0) return "UTF-8";    // 合法多字节文本及空缓冲区使用 UTF-8 标签
    return "ASCII";    // 所有原始字节均为 ASCII，仍可按 UTF-8 编辑和保存
}    // 结束编码标签函数

// 电池采样结果：百分比与功率独立有效，功率方向以电池为参考
typedef struct batterySample {    // 定义一次采样的返回值
    int percent;    // 剩余电量百分比，-1 表示不可用
    int powerValid;    // 功率是否可用，0 表示没有可靠的系统数据
    int directionKnown;    // 是否知道充放电方向，0 表示只有功率大小
    double watts;    // 电池端功率，正值充电，负值放电，单位 W
} batterySample;    // 结束电池采样结构体

#if defined(__APPLE__)    // macOS 的电池注册表数值读取辅助函数
static int editorBatteryNumber(CFDictionaryRef properties, CFStringRef key, int64_t *value) {    // 读取指定键的有符号整数值
    CFTypeRef number = CFDictionaryGetValue(properties, key);    // 获取字典中的数值对象（借用引用）
    if (!number || CFGetTypeID(number) != CFNumberGetTypeID()) return 0;    // 缺失或类型不正确时拒绝使用
    return CFNumberGetValue((CFNumberRef)number, kCFNumberSInt64Type, value) != 0;    // 转换成有符号 64 位整数
}    // 结束注册表数字读取函数

static int64_t editorBatterySignedCurrent(int64_t current) {    // 兼容部分电池将负电流保存为无符号 32 位数值的情况
    if (current >= INT64_C(2147483648) && current <= INT64_C(4294967295)) current -= INT64_C(4294967296);    // 将 32 位补码恢复为负数
    return current;    // 返回以 mA 为单位的有符号电流
}    // 结束电流符号修正函数
#elif defined(__linux__)    // Linux 使用 sysfs 电源属性文件
static int editorBatteryReadText(const char *typePath, const char *name, char *out, size_t size) {    // 读取同一电池目录中的指定属性
    char path[PATH_MAX];    // 保存属性文件完整路径
    size_t len = strlen(typePath);    // 获取原始 type 路径长度
    if (len < 4 || len - 4 > INT_MAX || size < 2 || size > INT_MAX) return 0;    // 检查路径及读取长度
    int n = snprintf(path, sizeof(path), "%.*s%s", (int)(len - 4), typePath, name);    // 用属性名称替换末尾的 type
    if (n < 0 || (size_t)n >= sizeof(path)) return 0;    // 路径过长时不尝试读取
    FILE *fp = fopen(path, "r");    // 打开系统属性文件
    if (!fp) return 0;    // 属性缺失时让调用方选择其他数据来源
    int valid = fgets(out, (int)size, fp) != NULL;    // 读取一行系统属性值
    fclose(fp);    // 及时释放文件描述符
    if (valid) out[strcspn(out, "\r\n")] = '\0';    // 删除末尾换行符以便比较
    return valid;    // 返回属性读取状态
}    // 结束 sysfs 文本读取函数

static int editorBatteryReadNumber(const char *path, const char *name, int64_t *value) {    // 读取 sysfs 的整数属性
    char text[64];    // 保存系统提供的十进制数值
    if (!editorBatteryReadText(path, name, text, sizeof(text))) return 0;    // 读取失败时不使用未初始化数据
    char *end;    // 保存数值转换结束的位置
    errno = 0;    // 清除之前的错误码
    long long n = strtoll(text, &end, 10);    // 转换十进制字符串
    if (errno || end == text || *end != '\0') return 0;    // 拒绝溢出及不完整数值
    *value = (int64_t)n;    // 保存有效的整数属性
    return 1;    // 返回成功
}    // 结束 sysfs 数字读取函数
#endif    // 结束平台专用辅助函数

// 同一次定时采样读取电量及电池端功率，失败时不伪造数值
static batterySample editorBatterySample(void) {    // 根据操作系统选择电池信息接口
    batterySample sample = {-1, 0, 0, 0.0};    // 默认电量与功率均不可用
#if defined(__APPLE__)    // macOS 保留 IOPS 电量接口并通过 IOKit 查询电池端功率
    int percent = -1;    // 默认电池信息不可用
    CFTypeRef info = IOPSCopyPowerSourcesInfo();    // 获取系统电源信息快照
    CFArrayRef sources = info ? IOPSCopyPowerSourcesList(info) : NULL;    // 电量查询失败时仍继续独立读取功率
    if (sources) {    // 仅在列表有效时遍历设备
        for (CFIndex i = 0; i < CFArrayGetCount(sources); i++) {    // 逐个检查电源设备
            CFDictionaryRef source = IOPSGetPowerSourceDescription(info, CFArrayGetValueAtIndex(sources, i));    // 取得设备属性字典（借用引用）
            if (!source) continue;    // 忽略没有属性信息的设备
            CFTypeRef type = CFDictionaryGetValue(source, CFSTR(kIOPSTypeKey));    // 读取电源设备的类型
            if (!type || !CFEqual(type, CFSTR(kIOPSInternalBatteryType))) continue;    // 仅选择 Mac 内置电池，不使用外部 UPS 电量
            CFTypeRef current = CFDictionaryGetValue(source, CFSTR(kIOPSCurrentCapacityKey));    // 获取当前剩余容量
            CFTypeRef maximum = CFDictionaryGetValue(source, CFSTR(kIOPSMaxCapacityKey));    // 获取最大可用容量
            int cur = 0, max = 0;    // 保存转换后的整数容量
            if (current && maximum && CFGetTypeID(current) == CFNumberGetTypeID() && CFGetTypeID(maximum) == CFNumberGetTypeID() &&    // 确认两项都是有效数字对象
                CFNumberGetValue((CFNumberRef)current, kCFNumberIntType, &cur) && CFNumberGetValue((CFNumberRef)maximum, kCFNumberIntType, &max) && max > 0 && cur >= 0) {    // 转换容量并排除无效数据及除零
                percent = cur >= max ? 100 : (int)(((int64_t)cur * 100 + max / 2) / max);    // 四舍五入得到 0 到 100 的电量百分比
                break;    // 找到有效内置电池后结束搜索
            }    // 结束电池容量检查
        }    // 结束电源设备遍历
        CFRelease(sources);    // 释放由 Copy 接口返回的电源列表
    }    // 结束电源列表处理
    if (info) CFRelease(info);    // 仅释放成功获取的系统电源信息快照
    sample.percent = percent;    // 保存 IOPS 报告的电量百分比
    io_service_t service = IOServiceGetMatchingService(MACH_PORT_NULL, IOServiceMatching("AppleSmartBattery"));    // 查找内置智能电池（匹配字典由接口消费）
    if (!service) return sample;    // 台式机或没有电池设备时保留功率不可用状态
    CFMutableDictionaryRef properties = NULL;    // 保存电池注册表属性的快照
    kern_return_t result = IORegistryEntryCreateCFProperties(service, &properties, kCFAllocatorDefault, 0);    // 一次读取电池属性快照
    IOObjectRelease(service);    // 释放 IOKit 服务句柄
    if (result == KERN_SUCCESS && properties) {    // 只使用成功获取的属性字典
        int64_t voltage = 0, current = 0;    // 保存电池电压（mV）及电流（mA）
        int voltageValid = editorBatteryNumber(properties, CFSTR("Voltage"), &voltage);    // 读取电池端电压
        int currentValid = editorBatteryNumber(properties, CFSTR("InstantAmperage"), &current);    // 优先读取瞬时电池电流
        if (currentValid) current = editorBatterySignedCurrent(current);    // 将瞬时电流的无符号补码恢复为有符号数
        if (!currentValid || current < -100000 || current > 100000) {    // 瞬时值缺失或明显无效时才使用备用电流
            currentValid = editorBatteryNumber(properties, CFSTR("Amperage"), &current);    // 读取系统提供的备用电流，可能是平均值
            if (currentValid) current = editorBatterySignedCurrent(current);    // 同样修正备用电流的符号
        }    // 结束瞬时电流校验及备用值读取
        if (voltageValid && currentValid && voltage > 0 && voltage <= 100000 && current >= -100000 && current <= 100000) {    // 排除无效值及异常电流
            sample.watts = (double)voltage * (double)current / 1000000.0;    // 将 mV × mA 转换为 W，保留充放电符号
            sample.powerValid = 1;    // 标记功率计算成功
            sample.directionKnown = 1;    // macOS 电流正负号表示充放电方向
        }    // 结束功率计算
    }    // 结束属性快照处理
    if (properties) CFRelease(properties);    // 释放属性字典
#elif defined(__linux__)    // Linux 使用电源设备的 sysfs 属性
    glob_t devices = {0};    // 初始化电源设备路径列表
    if (glob("/sys/class/power_supply/*/type", 0, NULL, &devices) == 0) {    // 查找系统电源设备
        for (size_t i = 0; i < devices.gl_pathc; i++) {    // 遍历设备类型路径
            const char *path = devices.gl_pathv[i];    // 获取当前设备路径
            char type[32], status[32];    // 保存设备类型和充放电状态
            if (!editorBatteryReadText(path, "type", type, sizeof(type)) || strcmp(type, "Battery") != 0) continue;    // 仅采样电池设备
            int64_t capacity, power, voltage, current;    // 保存电量、微瓦、微伏及微安数据
            if (!editorBatteryReadNumber(path, "capacity", &capacity) || capacity < 0 || capacity > 100) continue;    // 忽略不可用电池并寻找有效电量
            sample.percent = (int)capacity;    // 保存第一个有效电池的百分比
            if (editorBatteryReadNumber(path, "power_now", &power)) {    // 优先读取驱动直接提供的瞬时功率（微瓦）
                sample.watts = (double)power / 1000000.0;    // 将微瓦转换成瓦
                sample.powerValid = 1;    // 标记功率可用
            } else if (editorBatteryReadNumber(path, "voltage_now", &voltage) && voltage > 0 && editorBatteryReadNumber(path, "current_now", &current)) {    // 否则使用当前电压和电流计算
                sample.watts = (double)voltage * (double)current / 1000000000000.0;    // 将微伏乘微安转换成瓦
                sample.powerValid = 1;    // 标记计算结果可用
            }    // 结束功率来源选择
            if (sample.powerValid) {    // 只有功率有效时才需要处理方向
                if (sample.watts < 0) sample.watts = -sample.watts;    // 统一为功率大小，不假定各驱动的符号一致
                if (editorBatteryReadText(path, "status", status, sizeof(status))) {    // 根据明确的系统充放电状态确定符号
                    if (strcmp(status, "Discharging") == 0) {    // 电池正在放电
                        sample.watts = -sample.watts;    // 放电功率显示负值
                        sample.directionKnown = 1;    // 标记方向已知
                    } else if (strcmp(status, "Charging") == 0) sample.directionKnown = 1;    // 充电功率保留正值
                }    // 结束充放电状态查询
            }    // 结束功率方向处理
            break;    // 与原版一致，只显示第一个有效电池
        }    // 结束电源设备遍历
    }    // 结束设备搜索
    globfree(&devices);    // 释放 glob 分配的路径列表
#endif    // 其他操作系统保留默认不可用状态
    return sample;    // 返回本次电量和功率采样结果
}    // 结束电池采样函数

// 根据电量及充电状态选择 Nerd Fonts 3.x Material Design 电池图标
static const char *editorBatteryIcon(int percent, int charging) {    // 返回静态 UTF-8 字符串，无须释放
#if NERD_BATTERY_ICONS    // 启用图标时使用十一档电量形状
    static const char *const normal[] = {    // 普通电池图标，按电量从低到高排列
        "\U000f008e",    // 0%：空电池
        "\U000f007a",    // 10%：第一档
        "\U000f007b",    // 20%：第二档
        "\U000f007c",    // 30%：第三档
        "\U000f007d",    // 40%：第四档
        "\U000f007e",    // 50%：半电量
        "\U000f007f",    // 60%：第六档
        "\U000f0080",    // 70%：第七档
        "\U000f0081",    // 80%：第八档
        "\U000f0082",    // 90%：第九档
        "\U000f0079"     // 100%：满电池
    };    // 结束普通电池图标表
    static const char *const charge[] = {    // 充电时使用带闪电标记的对应图标
        "\U000f089f",    // 0%：空电池充电
        "\U000f089c",    // 10%：第一档充电
        "\U000f0086",    // 20%：第二档充电
        "\U000f0087",    // 30%：第三档充电
        "\U000f0088",    // 40%：第四档充电
        "\U000f089d",    // 50%：半电量充电
        "\U000f0089",    // 60%：第六档充电
        "\U000f089e",    // 70%：第七档充电
        "\U000f008a",    // 80%：第八档充电
        "\U000f008b",    // 90%：第九档充电
        "\U000f0085"     // 100%：满电量充电
    };    // 结束充电图标表
    if (percent < 0) return "\U000f0091";    // 无有效电量时显示未知电池图标
    if (percent > 100) percent = 100;    // 防止异常电量造成图标数组越界
    int level = percent / 10;    // 以十个百分点为一档，只有满电才显示满格
    return charging ? charge[level] : normal[level];    // 根据充电方向选择对应图标
#else    // 未安装 Nerd Fonts 时可关闭图标以保持普通终端兼容性
    (void)percent;    // 文本模式无需根据电量选择形状
    (void)charging;    // 文本模式无需选择充电图标
    return "BAT";    // 使用原有的纯 ASCII 电池标签
#endif    // 结束图标选择
}    // 结束电池图标函数

// 格式化采样结果，方便刷新缓存及单元测试
static void editorFormatBattery(batterySample sample) {    // 将电量和功率转成状态栏标签
    G.powerDirection = !sample.powerValid || !sample.directionKnown ? 0 : (sample.watts > 0.0) - (sample.watts < 0.0);    // 单独保存真实充放电方向，避免绝对值丢失符号信息
    G.batteryIcon = editorBatteryIcon(sample.percent, G.powerDirection > 0);    // 充电时显示闪电图标，其余状态显示普通图标
    if (sample.percent >= 0) snprintf(G.batteryText, sizeof(G.batteryText), "%d%%", sample.percent);    // 输出电量百分比，图标由绘制函数单独输出
    else snprintf(G.batteryText, sizeof(G.batteryText), "--");    // 电量不可用时使用占位符
    if (!sample.powerValid) snprintf(G.powerText, sizeof(G.powerText), "--");    // 没有可靠数据时不假设功率为零
    else {    // 有效功率统一显示绝对值，不再用正负号区分充放电
        double watts = sample.watts < 0.0 ? -sample.watts : sample.watts;    // 将放电负功率转换为正的显示数值
        if (watts < 0.005) watts = 0.0;    // 避免负零并保持两位小数的舍入一致
        snprintf(G.powerText, sizeof(G.powerText), sample.directionKnown ? "%.2f" : "%.2f?", watts);    // 保留方向未知的问号提示，不添加正负号
    }    // 结束功率显示格式化
}    // 结束电池标签格式化函数

// 系统级资源采样 ------------------------------------------------------------
static int editorUsagePercent(long double used, long double total) {    // 把有效的资源计数转换为整数百分比
    if (total <= 0 || used < 0 || used > total) return -1;    // 不把无效数据伪装成零使用率
    return (int)(used * 100.0L / total + 0.5L);    // 四舍五入至整数百分比
}    // 结束百分比计算

static int editorCpuUsage(void) {    // 以相邻两次采样的累计 CPU 时间差计算系统使用率
    static uint64_t previous[8];    // 缓存上次各类 CPU 时间计数
    static int ready;    // 首次查询仅建立计算基准
    uint64_t current[8] = {0};    // 当前累计计数（不重复统计 Linux guest 时间）
#if defined(__APPLE__)    // macOS 使用 Mach host 统计
    host_cpu_load_info_data_t info;    // 保存系统累计 CPU tick
    mach_msg_type_number_t count = HOST_CPU_LOAD_INFO_COUNT;    // 指定结构长度
    mach_port_t host = mach_host_self();    // 获取本机 host 端口
    kern_return_t result = host_statistics(host, HOST_CPU_LOAD_INFO, (host_info_t)&info, &count);    // 查询所有逻辑核心累计时间
    mach_port_deallocate(mach_task_self(), host);    // 释放本次获取的端口引用
    if (result != KERN_SUCCESS || count < HOST_CPU_LOAD_INFO_COUNT) { ready = 0; return -1; }    // 查询失败时重建基准
    current[0] = info.cpu_ticks[CPU_STATE_USER];    // 用户态时间
    current[1] = info.cpu_ticks[CPU_STATE_NICE];    // 调整优先级后的用户态时间
    current[2] = info.cpu_ticks[CPU_STATE_SYSTEM];    // 内核态时间
    current[3] = info.cpu_ticks[CPU_STATE_IDLE];    // 空闲时间
#elif defined(__linux__)    // Linux 读取 procfs 中第一行的系统累计时间
    FILE *fp = fopen("/proc/stat", "r");    // 打开系统统计文件
    if (!fp) { ready = 0; return -1; }    // 无可用数据时重建基准
    unsigned long long ticks[8] = {0};    // 保存 user、nice、system、idle、iowait、irq、softirq、steal
    int fields = fscanf(fp, "cpu %llu %llu %llu %llu %llu %llu %llu %llu", &ticks[0], &ticks[1], &ticks[2], &ticks[3], &ticks[4], &ticks[5], &ticks[6], &ticks[7]);    // 读取非 guest 计数
    fclose(fp);    // 释放文件描述符
    if (fields < 4) { ready = 0; return -1; }    // 至少需要四个基本计数
    for (int i = 0; i < 8; i++) current[i] = ticks[i];    // 转换为统一的累计时间数组
#else    // 不支持的平台保留未知状态
    return -1;    // 不猜测系统使用率
#endif    // 结束 CPU 平台选择
    long double total = 0, busy = 0;    // 使用宽浮点累计差值，避免整数加法溢出
    int valid = ready;    // 首次采样没有时间差
    for (int i = 0; i < 8; i++) {    // 逐项计算累计时间差
        if (current[i] < previous[i]) valid = 0;    // 计数回绕或重置时重新建立基准
        else {    // 当前累计值有效
            uint64_t delta = current[i] - previous[i];    // 获取采样期间经过的 tick
            total += delta;    // 累计全部 CPU 时间
            if (i != 3 && i != 4) busy += delta;    // 排除 idle 与 Linux iowait
        }    // 结束差值计算
        previous[i] = current[i];    // 保存当前计数用于下一次采样
    }    // 结束遍历
    ready = 1;    // 已经有了新的采样基准
    return valid ? editorUsagePercent(busy, total) : -1;    // 返回所有逻辑核心的整体忙碌比例
}    // 结束 CPU 采样

static int editorRamUsage(void) {    // 查询系统物理内存使用率
#if defined(__APPLE__)    // macOS 使用 Mach VM 统计及物理内存总量
    static uint64_t total;    // macOS 物理内存总量在进程生命周期内缓存
    size_t length = sizeof(total);    // 指定 sysctl 输出长度
    if (!total && (sysctlbyname("hw.memsize", &total, &length, NULL, 0) != 0 || !total)) { total = 0; return -1; }    // 读取物理内存容量
    vm_statistics64_data_t vm;    // 保存虚拟内存页面统计
    mach_msg_type_number_t count = HOST_VM_INFO64_COUNT;    // 指定统计结构长度
    static vm_size_t page;    // 页面大小为系统常量，只需成功查询一次
    mach_port_t host = mach_host_self();    // 获取本机 host 端口
    kern_return_t result = host_statistics64(host, HOST_VM_INFO64, (host_info64_t)&vm, &count);    // 获取 VM 页面计数
    kern_return_t pageResult = page ? KERN_SUCCESS : host_page_size(host, &page);    // 获取实际页大小，兼容 Intel 和 Apple Silicon
    mach_port_deallocate(mach_task_self(), host);    // 释放端口引用
    if (pageResult != KERN_SUCCESS) page = 0;    // 查询失败则允许下一秒重试
    if (result != KERN_SUCCESS || pageResult != KERN_SUCCESS || count < HOST_VM_INFO64_COUNT || !page) return -1;    // 不使用不完整的页面统计
    long double used = ((long double)vm.active_count + vm.wire_count + vm.compressor_page_count) * page;    // 近似统计活跃、锁定及压缩内存（不等同活动监视器）
    return editorUsagePercent(used, total);    // 转换为物理内存百分比
#elif defined(__linux__)    // Linux 使用 MemAvailable 排除可回收缓存
    FILE *fp = fopen("/proc/meminfo", "r");    // 打开系统内存统计
    if (!fp) return -1;    // 无法访问时返回未知
    unsigned long long total = 0, available = 0;    // 保存同为 KiB 的总量与可用量
    int found = 0;    // 分别记录两个字段是否读取成功
    char line[256];    // 保存一行内存统计
    while (fgets(line, sizeof(line), fp)) {    // 逐行读取直到获取所需字段
        if (sscanf(line, "MemTotal: %llu kB", &total) == 1) found |= 1;    // 获取物理内存总量
        if (sscanf(line, "MemAvailable: %llu kB", &available) == 1) found |= 2;    // 获取可用内存估计量
        if (found == 3) break;    // 不必继续读取其他无关统计
    }    // 结束读取
    fclose(fp);    // 释放文件描述符
    if (found != 3 || available > total) return -1;    // 拒绝缺失或异常的内存统计
    return editorUsagePercent(total - available, total);    // 以总量减可用量计算使用率
#else    // 其他系统暂无内存后端
    return -1;    // 显示未知
#endif    // 结束内存平台选择
}    // 结束内存采样

static void editorUpdateResources(void) {    // 与电池共用一秒采样周期
    int values[] = {editorCpuUsage(), editorRamUsage()};    // 获取两项系统级资源数据
    for (int i = 0; i < 2; i++) {    // 更新使用率缓存
        if (G.resourceUsage[i] != values[i]) {    // 只有数值变化时才需要刷新状态栏
            G.resourceUsage[i] = values[i];    // 保存新的百分比或未知标记
            G.resourceRevision++;    // 通知普通及 HEX 渲染器资源信息已经变化
        }    // 结束变化检查
    }    // 结束缓存更新
}    // 结束资源采样

// 更新系统状态缓存；时钟、CPU、RAM、电量及电池功率均按秒更新
static void editorUpdateSystemStatus(void) {    // 不依赖键盘输入也能更新状态栏
    static time_t lastSecond;    // 保存上一次格式化的本地时间秒数
    static int clockReady = 0;    // 标记时钟是否已完成首次查询
    time_t now = time(NULL);    // 获取系统当前时间
    if (!clockReady || now != lastSecond) {    // 秒数变化或首次运行时才格式化时间
        struct tm local;    // 保存转换后的本地时间
        if (localtime_r(&now, &local) && strftime(G.clockText, sizeof(G.clockText), "%H:%M:%S", &local) != 0) {    // 按系统时区格式化时分秒
            clockReady = 1;    // 标记时钟已初始化
        } else {    // 系统时间不可用时显示占位符
            snprintf(G.clockText, sizeof(G.clockText), "--:--:--");    // 不显示错误的时间数据
        }    // 结束时间格式化
        lastSecond = now;    // 记录最近一次处理的秒数
    }    // 结束时钟缓存更新
    int64_t tick = editorNowMs();    // 使用单调时钟，不受手动修改系统时间影响
    if (nextStatusSample == 0 || tick >= nextStatusSample) {    // 首次刷新或到达固定的一秒采样期限
        if (nextStatusSample == 0) nextStatusSample = tick;    // 首次采样时建立单调时钟基准
        batterySample sample = editorBatterySample();    // 重新查询电量及功率，不复用上一次的 IOKit 属性快照
        editorUpdateResources();    // 同一秒节拍查询 CPU 与 RAM 使用率
        editorFormatBattery(sample);    // 同时更新两个状态栏标签的缓存
        int64_t done = editorNowMs();    // 获取采样结束时刻，防止系统查询较慢时连续补采
        nextStatusSample += ((done - nextStatusSample) / STATUS_INTERVAL_MS + 1) * STATUS_INTERVAL_MS;    // 保持固定的一秒节拍，跳过已错过的周期，不累积查询延迟
    }    // 结束系统资源及电池缓存更新
}    // 结束系统状态更新函数

#if NERD_FILE_ICONS    // 仅在启用文件图标时编译映射表和查找函数
struct fileIcon {    // 保存一组文件类型对应的图标及主题颜色
    const char *keys;    // 用空格分隔的文件名或扩展名
    const char *glyph;    // Nerd Fonts 图标的 UTF-8 字符串
    const char *color;    // Catppuccin Mocha 前景色转义序列
};    // 结束文件图标结构体

static int editorIconKeyMatches(const char *keys, const char *name) {    // 比较完整的名称，避免部分扩展名误匹配
    size_t len = strlen(name);    // 获取待匹配名称的字节长度
    while (*keys) {    // 逐个检查映射表中的候选名称
        size_t n = strcspn(keys, " ");    // 当前候选名称的长度
        if (n == len && strncasecmp(keys, name, n) == 0) return 1;    // 完整匹配且不区分 ASCII 大小写
        keys += n;    // 移动到当前候选名称末尾
        if (*keys) keys++;    // 跳过分隔空格
    }    // 结束名称遍历
    return 0;    // 没有匹配的候选名称
}    // 结束名称匹配函数

static const struct fileIcon *editorFileIcon(const char *name) {    // 根据基本文件名返回图标，不依赖语法解析器
    static const struct fileIcon filenames[] = {    // 优先识别无扩展名或特殊文件名
        {"makefile gnumakefile bsdmakefile", "\uE673", MOCHA_TEAL},    // Makefile
        {"cmakelists.txt", "\uE794", MOCHA_TEAL},    // CMakeLists.txt
        {"dockerfile containerfile .dockerignore", "\uE650", MOCHA_SKY},    // Docker
        {".gitignore .gitattributes .gitmodules .gitconfig", "\uE702", MOCHA_PEACH},    // Git
        {".bashrc .bash_profile .bash_logout .zshrc .zprofile .zshenv .profile", "\uE795", MOCHA_GREEN},    // Shell 配置
        {".emacs", "\uE632", MOCHA_MAUVE},    // Emacs 配置
        {".vimrc", "\uE62B", MOCHA_GREEN},    // Vim 配置
        {".editorconfig", "\uE652", MOCHA_TEAL},    // EditorConfig
        {"license copying", "\uF15C", MOCHA_YELLOW},    // 许可证
        {"readme", "\uE73E", MOCHA_BLUE},    // README
    };    // 结束特殊文件名映射表
    static const struct fileIcon extensions[] = {    // 常见编程语言和文本文件扩展名
        {"c h", "\uE61E", MOCHA_BLUE},    // C
        {"cc cpp cxx c++ cp hh hpp hxx h++ ipp tpp inl cppm ixx ccm", "\uE61D", MOCHA_SKY},    // C++
        {"rs", "\uE7A8", MOCHA_PEACH},    // Rust
        {"go", "\uE627", MOCHA_SKY},    // Go
        {"py pyw pyi pyx pxd", "\uE606", MOCHA_YELLOW},    // Python
        {"js mjs cjs", "\uE60C", MOCHA_YELLOW},    // JavaScript
        {"jsx tsx", "\uE625", MOCHA_SKY},    // React JSX/TSX
        {"ts mts cts", "\uE628", MOCHA_BLUE},    // TypeScript
        {"java class", "\uE738", MOCHA_RED},    // Java
        {"kt kts", "\uE634", MOCHA_MAUVE},    // Kotlin
        {"swift", "\uE699", MOCHA_PEACH},    // Swift
        {"m mm", "\uE84D", MOCHA_BLUE},    // Objective-C（m 也可能是 MATLAB）
        {"cs", "\uE648", MOCHA_GREEN},    // C#
        {"fs fsi fsx", "\uE65A", MOCHA_SKY},    // F#
        {"php phtml", "\uE73D", MOCHA_MAUVE},    // PHP
        {"rb erb gemspec", "\uE739", MOCHA_RED},    // Ruby
        {"lua", "\uE620", MOCHA_BLUE},    // Lua
        {"el", "\uE632", MOCHA_MAUVE},    // Emacs Lisp
        {"lisp lsp cl", "\uE6B0", MOCHA_PEACH},    // Common Lisp
        {"scm ss rkt", "\uE6B1", MOCHA_RED},    // Scheme/Racket
        {"clj cljs cljc edn", "\uE642", MOCHA_GREEN},    // Clojure
        {"fnl", "\uE6AF", MOCHA_GREEN},    // Fennel
        {"sh bash zsh fish ksh dash awk", "\uE795", MOCHA_GREEN},    // Shell
        {"ps1 psm1 psd1", "\uE683", MOCHA_BLUE},    // PowerShell
        {"bat cmd", "\uE629", MOCHA_SKY},    // DOS/Windows 脚本
        {"asm s nasm inc", "\uE637", MOCHA_PEACH},    // 汇编
        {"zig zon", "\uE6A9", MOCHA_PEACH},    // Zig
        {"d di", "\uE651", MOCHA_RED},    // D
        {"dart", "\uE64C", MOCHA_SKY},    // Dart
        {"hs lhs", "\uE61F", MOCHA_MAUVE},    // Haskell
        {"ex exs", "\uE62D", MOCHA_MAUVE},    // Elixir
        {"erl hrl", "\uE7B1", MOCHA_RED},    // Erlang
        {"ml mli", "\uE67A", MOCHA_PEACH},    // OCaml
        {"scala sc", "\uE737", MOCHA_RED},    // Scala
        {"jl", "\uE624", MOCHA_MAUVE},    // Julia
        {"r rmd", "\U000F07D4", MOCHA_BLUE},    // R
        {"pl pm t", "\uE769", MOCHA_SKY},    // Perl
        {"ada adb ads", "\uE6B5", MOCHA_BLUE},    // Ada
        {"cr", "\uE62F", MOCHA_TEXT},    // Crystal
        {"elm", "\uE62C", MOCHA_TEAL},    // Elm
        {"coffee", "\uE61B", MOCHA_YELLOW},    // CoffeeScript
        {"groovy", "\uE775", MOCHA_TEAL},    // Groovy
        {"gradle", "\uE660", MOCHA_TEAL},    // Gradle
        {"f f90 f95 f03 f08 for", "\uE7DE", MOCHA_MAUVE},    // Fortran
        {"cob cbl", "\uF121", MOCHA_BLUE},    // COBOL（通用代码图标）
        {"v", "\uE6AC", MOCHA_SKY},    // V（v 也可能是 Verilog）
        {"vh sv svh vhd vhdl", "\uF121", MOCHA_TEAL},    // HDL（通用代码图标）
        {"nim nims nimble", "\uE677", MOCHA_YELLOW},    // Nim
        {"pro prolog", "\uE685", MOCHA_RED},    // Prolog
        {"purs", "\uE630", MOCHA_TEXT},    // PureScript
        {"cu cuh", "\uE64B", MOCHA_GREEN},    // CUDA
        {"html htm xhtml", "\uE736", MOCHA_PEACH},    // HTML
        {"css scss sass less", "\uE749", MOCHA_BLUE},    // CSS 样式
        {"vue", "\uE6A0", MOCHA_GREEN},    // Vue
        {"svelte", "\uE697", MOCHA_PEACH},    // Svelte
        {"astro", "\uE6B3", MOCHA_PEACH},    // Astro
        {"json jsonc json5", "\uE80B", MOCHA_YELLOW},    // JSON
        {"yaml yml", "\uE6A8", MOCHA_MAUVE},    // YAML
        {"toml", "\uE6B2", MOCHA_PEACH},    // TOML
        {"xml xsd xsl svg", "\uE619", MOCHA_PEACH},    // XML/SVG
        {"sql sqlite db", "\uE64D", MOCHA_TEAL},    // SQL/数据库
        {"md markdown mdx", "\uE73E", MOCHA_BLUE},    // Markdown
        {"org", "\uE633", MOCHA_GREEN},    // Org mode
        {"tex sty cls", "\uE69B", MOCHA_TEAL},    // LaTeX
        {"vim", "\uE62B", MOCHA_GREEN},    // Vim script
        {"cmake", "\uE794", MOCHA_TEAL},    // CMake
        {"mk mak", "\uE673", MOCHA_TEAL},    // Make
        {"ini conf cfg properties desktop", "\uE615", MOCHA_OVERLAY},    // 配置文件
        {"txt log", "\uE64E", MOCHA_SUBTEXT},    // 纯文本
        {"csv tsv", "\uE64A", MOCHA_GREEN},    // 表格文本
        {"diff patch", "\uE702", MOCHA_PEACH},    // Git 补丁
        {"tf tfvars", "\uE69A", MOCHA_MAUVE},    // Terraform
        {"proto", "\uF121", MOCHA_PINK},    // Protocol Buffers（通用代码图标）
        {"graphql gql", "\uE662", MOCHA_PINK},    // GraphQL
        {"sol", "\uE8A6", MOCHA_SUBTEXT},    // Solidity
        {"pas pp lpr", "\uF121", MOCHA_BLUE},    // Pascal（通用代码图标）
        {"vala vapi", "\uE69E", MOCHA_MAUVE},    // Vala
        {"matlab mlx", "\uE82A", MOCHA_PEACH},    // MATLAB
        {"pdf", "\uE67D", MOCHA_RED},    // PDF 文件
        {"png jpg jpeg gif webp ico bmp", "\uE60D", MOCHA_MAUVE},    // 图片文件
    };    // 结束扩展名映射表
    static const struct fileIcon fallback = {"", "\uf15b", MOCHA_SUBTEXT};    // 未知类型使用通用文件图标
    for (size_t i = 0; i < sizeof(filenames) / sizeof(filenames[0]); i++) {    // 先检查特殊文件名
        if (editorIconKeyMatches(filenames[i].keys, name)) return &filenames[i];    // 返回特殊文件名对应的图标
    }    // 结束特殊文件名查找
    const char *ext = strrchr(name, '.');    // 查找最后一个点以获取扩展名
    if (!ext || ext == name || !ext[1]) return &fallback;    // 无有效扩展名时使用通用图标
    ext++;    // 跳过扩展名前的点
    if (strcmp(ext, "C") == 0 || strcmp(ext, "H") == 0) return &extensions[1];    // Unix 传统大写 C/H 后缀识别为 C++
    for (size_t i = 0; i < sizeof(extensions) / sizeof(extensions[0]); i++) {    // 逐组查找常见扩展名
        if (editorIconKeyMatches(extensions[i].keys, ext)) return &extensions[i];    // 返回对应文件类型图标
    }    // 结束扩展名查找
    return &fallback;    // 无匹配时使用通用文件图标
}    // 结束文件图标识别函数
#endif    // 结束 Nerd Fonts 文件图标功能

// 仅在文本变化时统计真实字节长度，避免时钟刷新或滚动时遍历文件
static void editorUpdateTextBytes(void) {    // 缓存包含原始行尾的文本长度
    E.textBytes = 0;    // 从零开始重新统计
    for (int i = 0; i < E.numrows; i++) {    // 遍历真实文本行而非虚拟 EOF 行
        const erow *row = &E.row[i];    // 读取保存时使用的原始行
        E.textBytes += (size_t)row->size + (row->eol == EOL_CRLF ? 2u : row->eol == EOL_LF ? 1u : 0u);    // 累加原始 UTF-8 字节及真实换行长度
    }    // 结束文本长度统计
}    // 结束文件大小缓存更新

static void editorFormatFileSize(char *buf, size_t capacity, size_t bytes) {    // 格式化文件大小为易读的 IEC 单位
    static const char *const units[] = {"B", "KiB", "MiB", "GiB", "TiB", "PiB", "EiB"};    // 每一级相差 1024 倍
    size_t unit = 0;    // 从字节单位开始
    double value = (double)bytes;    // 转换为浮点数以显示小数
    while (value >= 1024.0 && unit + 1 < sizeof(units) / sizeof(units[0])) {    // 逐级选择合适的单位
        value /= 1024.0;    // 转换为上一级 IEC 单位
        unit++;    // 更新单位索引
    }    // 结束单位选择
    if (unit == 0) snprintf(buf, capacity, " %zu B ", bytes);    // 小文件精确显示字节数
    else snprintf(buf, capacity, " %.2f %s ", value, units[unit]);    // 大文件保留两位小数
}    // 结束文件大小格式化

// 根据已经缓存的本地时间选择对应小时的 Nerd Fonts 表盘图标
static const char *editorClockIcon(const char *clock) {    // 与 HH:MM:SS 使用同一时间快照，避免跨整点不一致
    static const char *const icons[] = {    // 按小时对十二取模，零表示十二点
        "\U000F1456", "\U000F144B", "\U000F144C", "\U000F144D",    // 十二点、一点、两点、三点
        "\U000F144E", "\U000F144F", "\U000F1450", "\U000F1451",    // 四点、五点、六点、七点
        "\U000F1452", "\U000F1453", "\U000F1454", "\U000F1455"     // 八点、九点、十点、十一点
    };    // 结束十二档表盘图标映射
    if (clock[0] < '0' || clock[0] > '9' || clock[1] < '0' || clock[1] > '9') return "\uF017";    // 无有效时间时使用通用时钟图标
    int hour = (clock[0] - '0') * 10 + clock[1] - '0';    // 从缓存时间读取二十四小时制小时数
    return hour < 24 ? icons[hour % 12] : "\uF017";    // 转为十二小时表盘，异常小时使用通用图标
}    // 结束动态时钟图标选择

static int editorStatusIconExtra(void) {    // 计算状态图标及额外间隔的列宽
    return NERD_STATUS_ICONS ? NERD_STATUS_ICON_WIDTH + 1 : 0;    // 关闭图标时不预留任何额外列
}    // 结束状态图标宽度计算

static void editorDrawStatusIconLabel(abuf *ab, const char *glyph, const char *label) {    // 绘制带可选 Nerd Fonts 图标的 ASCII 标签
    if (NERD_STATUS_ICONS) {    // 启用图标时在标签前添加图标
        abAppend(ab, " ", 1);    // 保留标签前导空格
        abAppend(ab, glyph, strlen(glyph));    // 直接输出私用区字符，避免 wcwidth 替换图标
    }    // 结束可选图标绘制
    editorDrawLabel(ab, label, (int)strlen(label));    // 输出原有带空格的 ASCII 标签
}    // 结束图标标签绘制

// 绘制 Mocha 状态栏：左侧仅显示模式，右侧依次显示文件、资源、电源和时间分区
static void editorDrawStatusBar(struct abuf *ab) {    // 使用颜色分区代替原来的反白状态栏
    char position[80];    // 保存右侧行列信息
    if (E.hexView) snprintf(position, sizeof(position), " 0x%zX/%zX ", E.hexPos, E.hexLen);    // 显示零起始字节偏移和十六进制文件长度
    else snprintf(position, sizeof(position), " %d:%d ", E.cy + 1, E.rx + 1);    // 使用从 1 开始的行号和显示列
    char encoding[32], fileSize[40], battery[24], power[32], clock[24];    // 保存带有两侧空格的系统信息标签
    snprintf(encoding, sizeof(encoding), " %s ", E.hexView ? "HEX" : editorEncodingName());    // 生成编码标签
    editorFormatFileSize(fileSize, sizeof(fileSize), E.hexView ? E.hexLen : E.textBytes);    // 使用当前缓冲区长度而非磁盘旧大小
    snprintf(battery, sizeof(battery), " %s ", G.batteryText);    // 生成图标后面的纯 ASCII 电量标签
    const char *batteryIcon = G.batteryIcon ? G.batteryIcon : "BAT";    // 初次采样前使用安全的文本占位
    int iconWidth = strcmp(batteryIcon, "BAT") == 0 ? 3 : NERD_BATTERY_ICON_WIDTH;    // Nerd Fonts Mono 图标占一列，不能按四个 UTF-8 字节计算
    int batteryWidth = 1 + iconWidth + (int)strlen(battery);    // 计入前导空格、图标列和电量标签列
    snprintf(power, sizeof(power), " %s ", G.powerText);    // 生成功率大小标签，不带正负号
    snprintf(clock, sizeof(clock), " %s ", G.clockText);    // 生成本地时间标签
    int clockWidth = (int)strlen(clock) + editorStatusIconExtra();    // 时钟标签列宽包含图标和额外空格
    int powerWidth = (int)strlen(power) + editorStatusIconExtra();    // 功率标签列宽包含图标和额外空格
    const char *resourceNames[] = {"CPU", "RAM"};    // 无 Nerd Fonts 时显示清晰的文字名称
    const char *resourceIcons[] = {"\uF2DB", "\U000F035B"};    // 芯片与内存条图标
    const char *resourceColors[] = {MOCHA_BLUE, MOCHA_TEAL};    // 各项使用独立的主题颜色
    char resources[2][24];    // 缓存两项使用率的 ASCII 标签
    int resourceWidths[2], showResources[2] = {0};    // 保存每个标签的显示宽度与可见状态
    for (int i = 0; i < 2; i++) {    // 按当前状态格式化使用率
        char value[8];    // 保存百分比或 N/A
        if (G.resourceUsage[i] < 0 || G.resourceUsage[i] > 100) snprintf(value, sizeof(value), "N/A");    // 无有效数据时明确标记不可用
        else snprintf(value, sizeof(value), "%d%%", G.resourceUsage[i]);    // 输出整数百分比
        if (NERD_STATUS_ICONS) snprintf(resources[i], sizeof(resources[i]), " %s ", value);    // 图标模式只显示数值
        else snprintf(resources[i], sizeof(resources[i]), " %s %s ", resourceNames[i], value);    // 纯文本模式保留资源名称
        resourceWidths[i] = (int)strlen(resources[i]) + editorStatusIconExtra();    // 精确计算图标及标签所占的终端列
    }    // 结束资源标签准备
    const char *modeLabel = " NORMAL ";    // 默认普通模式标签
    const char *modeStyle = MOCHA_BLUE_BG MOCHA_DARK;    // 默认普通模式配色
    if (E.hexView && E.mode != MODE_COMMAND && E.mode != MODE_SEARCH) {    // HEX 导航与编辑状态
        modeLabel = E.hexEditing ? " HEX EDIT " : " HEX ";    // 选择当前 HEX 状态名称
        modeStyle = E.hexEditing ? MOCHA_GREEN_BG MOCHA_DARK : MOCHA_MAUVE_BG MOCHA_DARK;    // 选择对应模式配色
    } else if (E.mode == MODE_INSERT) {    // 插入模式
        modeLabel = " INSERT "; modeStyle = MOCHA_GREEN_BG MOCHA_DARK;    // 使用绿色模式块
    } else if (E.mode == MODE_SEARCH) {    // 搜索模式
        modeLabel = E.hexView ? " HEX SEARCH " : " SEARCH ";    // 区分文本与 HEX 搜索
        modeStyle = MOCHA_SEARCH_BG MOCHA_DARK;    // 使用黄色模式块
    } else if (E.mode == MODE_COMMAND) {    // 命令模式
        modeLabel = " COMMAND "; modeStyle = MOCHA_MAUVE_BG MOCHA_DARK;    // 使用紫色模式块
    }    // 结束模式选择
    int modeWidth = (int)strlen(modeLabel);    // 仅为实际模式名称保留空间，不再预留文件名列
    int room = G.screencols > modeWidth ? G.screencols - modeWidth : 0;    // 计算模式块之外的可用列
    int used = 0;    // 累计所有可见信息标签的列宽
    int showPosition = (int)strlen(position) <= room - used;    // 优先保留光标位置
    if (showPosition) used += (int)strlen(position);    // 计入位置标签宽度
    int showClock = clockWidth <= room - used;    // 优先保留实时时钟
    if (showClock) used += clockWidth;    // 计入时钟宽度
    int showEncoding = (int)strlen(encoding) <= room - used;    // 完整显示文件编码
    if (showEncoding) used += (int)strlen(encoding);    // 计入编码宽度
    int showSize = (int)strlen(fileSize) <= room - used;    // 文件大小只在能够完整显示时输出
    if (showSize) used += (int)strlen(fileSize);    // 计入文件大小宽度
    int showBattery = batteryWidth <= room - used;    // 为电池标签保留空间
    if (showBattery) used += batteryWidth;    // 计入电池宽度
    int showPower = powerWidth <= room - used;    // 空间不足时隐藏功耗标签
    if (showPower) used += powerWidth;    // 计入功耗宽度
    for (int i = 0; i < 2; i++) {    // 依次为 CPU 和 RAM 分配空间
        if (resourceWidths[i] <= room - used) { showResources[i] = 1; used += resourceWidths[i]; }    // 只绘制完整标签
    }    // 结束系统标签布局
    int showNew = E.newfile && 7 <= room - used;    // 新文件状态在有空间时保留，修改状态由 Tabline 圆点表示
    if (showNew) used += 7;    // 计入新文件标签的列宽
    abAppend(ab, modeStyle, strlen(modeStyle));    // 绘制左侧模式块
    editorDrawLabel(ab, modeLabel, G.screencols);    // 极窄终端优先保留模式名称
    abAppend(ab, MOCHA_SURFACE_BG MOCHA_TEXT, sizeof(MOCHA_SURFACE_BG MOCHA_TEXT) - 1);    // 恢复中间弹性空白区域的背景
    editorDrawSpaces(ab, room - used);    // 将所有文件与系统信息统一推向状态栏右端
    if (showPosition || showEncoding || showSize || showNew) {    // 仅在存在可见文件标签时设置文件区颜色
        abAppend(ab, MOCHA_FILE_INFO_BG MOCHA_TEXT, sizeof(MOCHA_FILE_INFO_BG MOCHA_TEXT) - 1);    // 文件信息共享深紫灰色背景与浅色文字
    }    // 结束文件信息分区颜色设置
    if (showPosition) {    // 窗口足够宽时绘制右侧光标位置
        editorDrawLabel(ab, position, (int)strlen(position));    // 输出行号和实际显示列
    }    // 结束光标位置标签绘制
    if (showEncoding) {    // 有足够空间时显示当前文本编码
        if (!E.hexView && E.encodingCounts[ENCODING_INVALID] > 0) abAppend(ab, MOCHA_RED, sizeof(MOCHA_RED) - 1);    // 非法 UTF-8 使用浅红色警示以适应深色背景
        editorDrawLabel(ab, encoding, (int)strlen(encoding));    // 完整输出编码名称
        abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);    // 恢复文件信息区统一前景色
    }    // 结束编码标签绘制
    if (showSize) {    // 显示当前缓冲区的真实文件大小
        editorDrawLabel(ab, fileSize, (int)strlen(fileSize));    // 输出完整大小标签
    }    // 结束文件大小绘制
    if (showNew) {    // 新建但尚未写入磁盘的文件
        editorDrawLabel(ab, " [new] ", 7);    // 输出简洁的新文件标记
    }    // 结束新文件状态绘制
    if (showResources[0] || showResources[1]) abAppend(ab, MOCHA_RESOURCE_BG, sizeof(MOCHA_RESOURCE_BG) - 1);    // CPU 和 RAM 共享蓝青色资源区背景
    for (int i = 0; i < 2; i++) {    // 在右侧集中绘制 CPU 与 RAM
        if (!showResources[i]) continue;    // 窗口宽度不足时跳过该标签
        const char *color = (G.resourceUsage[i] < 0 || G.resourceUsage[i] > 100) ? MOCHA_OVERLAY : G.resourceUsage[i] >= 90 ? MOCHA_RED : G.resourceUsage[i] >= 75 ? MOCHA_PEACH : resourceColors[i];    // 高负载使用暖色，未知使用灰色
        abAppend(ab, color, strlen(color));    // 设置资源图标与百分比的前景颜色
        editorDrawStatusIconLabel(ab, resourceIcons[i], resources[i]);    // 使用既有的 Nerd Fonts 标签绘制与列宽逻辑
    }    // 结束资源标签绘制
    if (showBattery || showPower) abAppend(ab, MOCHA_ENERGY_BG, sizeof(MOCHA_ENERGY_BG) - 1);    // 电池与功耗共享深绿色电源区背景
    if (showBattery) {    // 有足够空间时显示电池状态
        abAppend(ab, MOCHA_GREEN, sizeof(MOCHA_GREEN) - 1);    // 使用绿色文字显示剩余电量
        abAppend(ab, " ", 1);    // 在电池图标左边保留一列空格
        abAppend(ab, batteryIcon, strlen(batteryIcon));    // 完整输出私用区图标字节，避免旧版 wcwidth 将图标替换为问号
        editorDrawLabel(ab, battery, (int)strlen(battery));    // 输出图标右侧空格、电量百分比及末尾空格
    }    // 结束电量标签绘制
    if (showPower) {    // 在电量和时间之间显示电池端功率
        if (strcmp(G.powerText, "--") == 0) abAppend(ab, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);    // 功率不可用时显示灰色占位符
        else if (G.powerDirection > 0) abAppend(ab, MOCHA_GREEN, sizeof(MOCHA_GREEN) - 1);    // 充电功率使用 Mocha 绿色
        else if (G.powerDirection < 0) abAppend(ab, MOCHA_RED, sizeof(MOCHA_RED) - 1);    // 放电功率使用 Mocha 红色
        else abAppend(ab, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);    // 零功率或方向未知时使用中性灰色
        editorDrawStatusIconLabel(ab, "\uF0E7", power);    // 使用 Nerd Fonts 闪电图标及原有充放电颜色
    }    // 结束功率标签绘制
    if (showClock) {    // 有足够空间时在最右边显示时钟
        abAppend(ab, MOCHA_MAUVE_BG MOCHA_DARK, sizeof(MOCHA_MAUVE_BG MOCHA_DARK) - 1);    // 使用紫色背景突出本地时间
        editorDrawStatusIconLabel(ab, editorClockIcon(G.clockText), clock);    // 根据本地小时显示动态表盘及实时的时分秒
    }    // 结束时钟标签绘制
    abAppend(ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);    // 恢复编辑区颜色，避免污染下一次滚动
}    // 结束状态栏绘制

// 计算命令栏中需要隐藏的开头字符数，保证末尾的输入光标始终可见
static int editorTabNeedsDraw(void) {    // 修改标记变化时才重绘标签栏
    return tabDirty || E.dirty != tabLastDirty;    // 其余系统采样不触发标签重绘
}

// 标签统一使用终端显示列宽度，避免 UTF-8 字节长度导致中文标签错位
#define TAB_WIDTH 15    // 常规窗口每个标签固定十五列（含图标、名称、标记与关闭按钮）

static const char *editorTabName(const editorConfig *b) {    // 返回不含目录的文件名
    const char *name = strrchr(b->filename, '/');    // 查找最后一个路径分隔符
    return name ? name + 1 : b->filename;    // 返回基本名称
}

static int editorTabIconWidth(int width) {    // 返回图标与分隔空格的显示宽度
#if NERD_FILE_ICONS
    if (width >= NERD_FILE_ICON_WIDTH + 7) return NERD_FILE_ICON_WIDTH + 1;    // 为名称和关闭按钮保留空间
#endif
    (void)width;    // 禁用图标时避免未使用参数警告
    return 0;    // 不显示图标时不占用列宽
}

static int editorTabNameWidth(const char *name, int limit) {    // 计算文件名显示宽度，超过上限即可停止
    int len = (int)strlen(name), rx = 0;    // 记录字节长度和显示列数
    for (int i = 0; i < len && rx <= limit;) {    // 逐个读取完整的 UTF-8 显示单元
        int width, cp;    // 保存字符宽度和码点
        i += utf8Unit(name + i, len - i, rx, &width, &cp);    // 使用与标签绘制相同的宽度规则
        rx += width;    // 累计显示列数
    }
    return rx;    // 返回显示宽度或超过上限的值
}

static int editorTabWidth(size_t index) {    // 计算固定标签宽度，极窄窗口允许整体缩短
    (void)index;    // 所有文件共享相同宽度，与文件名无关
    int available = G.screencols - 2;    // 为左右滚动箭头预留两列
    if (available < 5) return 0;    // 极窄窗口不绘制标签
    return available < TAB_WIDTH ? available : TAB_WIDTH;    // 正常窗口固定十五列
}    // 结束标签宽度计算

static size_t editorTabFitEnd(size_t first) {    // 返回从指定起点可完整显示的末尾索引（不含）
    int remaining = G.screencols - 2;    // 可用标签区域宽度
    size_t end = first;    // 从指定起点开始布局
    while (end < bufferCount) {    // 只遍历能够显示的标签
        int width = editorTabWidth(end);    // 获取当前标签实际宽度
        if (!width || width > remaining) break;    // 下一标签放不下时停止
        remaining -= width;    // 扣除已占用列数
        end++;    // 继续下一标签
    }
    return end;    // 返回可见标签范围
}

static void editorEnsureTabVisible(void) {    // 切换缓冲区时保证活动标签可见
    if (!bufferCount) { tabFirst = 0; return; }    // 空工作区没有活动标签
    if (tabFirst >= bufferCount) tabFirst = bufferCount - 1;    // 修正关闭标签后的视口
    if (activeIndex < tabFirst) tabFirst = activeIndex;    // 活动标签在左侧时直接调整视口
    if (G.screencols < 7) { tabFirst = activeIndex; return; }    // 极窄窗口暂时只记录活动标签
    if (activeIndex >= editorTabFitEnd(tabFirst)) {    // 活动标签不在当前可见区域
        tabFirst = activeIndex;    // 从活动标签向左填充可用空间
        int remaining = G.screencols - 2 - editorTabWidth(tabFirst);    // 扣除活动标签宽度
        while (tabFirst && editorTabWidth(tabFirst - 1) <= remaining) {    // 尽可能显示前面的完整标签
            remaining -= editorTabWidth(--tabFirst);    // 向左扩展视口
        }
    }
    if (editorTabFitEnd(tabFirst) == bufferCount) {    // 右侧已到达末尾时减少多余空白
        int remaining = G.screencols - 2;    // 重新计算剩余显示空间
        for (size_t i = tabFirst; i < bufferCount; i++) remaining -= editorTabWidth(i);    // 扣除可见标签宽度
        while (tabFirst && editorTabWidth(tabFirst - 1) <= remaining) {    // 向左补充完整标签
            remaining -= editorTabWidth(--tabFirst);    // 更新视口起点
        }
    }
}

static void editorDrawTabline(abuf *ab) {    // 绘制固定单行标签栏与独立关闭按钮
    editorPosition(ab, 1, 1);    // 标签始终位于物理第一行
    abAppend(ab, MOCHA_EDITOR_STYLE MOCHA_MANTLE_BG "\x1b[K", sizeof(MOCHA_EDITOR_STYLE MOCHA_MANTLE_BG "\x1b[K") - 1);    // 清除旧标签
    if (tabFirst >= bufferCount) tabFirst = bufferCount ? bufferCount - 1 : 0;    // 防止关闭标签后越界
    tabDrawFirst = tabFirst; tabDrawCount = 0;    // 更新鼠标命中范围
    tabRightColumn = 2;    // 第一个标签起始列，同时用于累计右箭头坐标
    size_t end = editorTabFitEnd(tabFirst);    // 计算实际可见标签范围
    if (!bufferCount) {    // 空工作区将无文件提示放在顶部而不是底部状态栏
        abAppend(ab, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);    // 使用弱化颜色
        editorDrawLabel(ab, " [No file] ", G.screencols);    // 按可用列宽显示空工作区
    } else if (end > tabFirst) {    // 窄到无法容纳关闭按钮时只保留背景
        abAppend(ab, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);    // 滚动箭头采用弱化颜色
        abAppend(ab, tabFirst ? "<" : " ", 1);    // 左侧滚动箭头
        for (size_t i = tabFirst; i < end; i++) {    // 只绘制能够完整显示的标签
            int tabWidth = editorTabWidth(i);    // 使用统一的标签显示宽度
            editorConfig *b = buffers[i];    // 读取缓冲区元数据，不切换活动指针
            int active = i == activeIndex;    // 判断活动标签
            const char *bg = active ? MOCHA_SURFACE_BG : MOCHA_MANTLE_BG;    // 活动标签采用更亮背景
            abAppend(ab, bg, strlen(bg));    // 设置标签背景
            abAppend(ab, " ", 1);    // 仅保留同背景的自然左边距，不绘制彩色标记
            int used = 1;    // 已使用的标签列宽
            const char *name = editorTabName(b);    // 不显示过长目录路径
#if NERD_FILE_ICONS
            if (editorTabIconWidth(tabWidth)) {    // 空间足够才绘制文件图标
                if (!b->fileIcon) b->fileIcon = editorFileIcon(name);    // 缓存文件类型图标
                abAppend(ab, b->fileIcon->color, strlen(b->fileIcon->color));    // 应用语言图标颜色
                abAppend(ab, b->fileIcon->glyph, strlen(b->fileIcon->glyph));    // 绘制Nerd图标
                abAppend(ab, " ", 1);    // 文件名分隔空格
                used += NERD_FILE_ICON_WIDTH + 1;    // 统计图标显示列数
            }
#endif
            abAppend(ab, active ? MOCHA_TEXT : MOCHA_SUBTEXT, strlen(active ? MOCHA_TEXT : MOCHA_SUBTEXT));    // 文件名颜色
            int nameLimit = tabWidth - used - 4;    // 为修改标记及关闭符号预留空间
            if (editorTabNameWidth(name, nameLimit) > nameLimit && nameLimit >= 2) {    // 长名称显示单列省略符号
                used += editorDrawLabel(ab, name, nameLimit - 1);    // 保留完整的 UTF-8 字符
                const char *ellipsis = utf8Width(0x2026) == 1 ? "\u2026" : "~";    // 在宽度不兼容的终端回退为单列字符
                abAppend(ab, ellipsis, strlen(ellipsis)); used++;    // 输出省略符号并累计宽度
            } else used += editorDrawLabel(ab, name, nameLimit);    // 正常显示短文件名
            editorDrawSpaces(ab, tabWidth - used - 4);    // 补足固定宽度，使关闭按钮整齐对齐
            abAppend(ab, MOCHA_PEACH, sizeof(MOCHA_PEACH) - 1);    // 未保存标记使用桃色
            const char *modified = b->dirty ? (utf8Width(0x25cf) == 1 ? "\u25CF" : "*") : " ";    // 使用单列圆点标记未保存状态
            abAppend(ab, modified, strlen(modified));    // 修改标记独立于关闭按钮
            abAppend(ab, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);    // 关闭按钮采用弱化颜色
            const char *closeLabel = utf8Width(0xd7) == 1 ? " \u00D7 " : " x ";    // 单列关闭符号及两侧空格
            abAppend(ab, closeLabel, strlen(closeLabel));    // 鼠标可点击的关闭按钮
            tabDrawCount++; tabRightColumn += tabWidth;    // 记录标签数量和右箭头实际坐标
        }
        abAppend(ab, MOCHA_MANTLE_BG MOCHA_OVERLAY, sizeof(MOCHA_MANTLE_BG MOCHA_OVERLAY) - 1);    // 恢复标签栏颜色
        abAppend(ab, tabFirst + tabDrawCount < bufferCount ? ">" : " ", 1);    // 右侧滚动箭头
    }
    abAppend(ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);    // 恢复正文绘制样式
    tabDirty = 0; tabLastDirty = E.dirty;    // 保存本次绘制状态
}

static int editorCommandOffset(int *columns) {    // 计算命令栏末尾可见UTF-8文本
    int limit = G.screencols > 2 ? G.screencols - 2 : 0;    // 预留冒号和光标位置
    int width = 0, offset = 0;    // 总列宽及起始字节
    for (int i = 0; i < E.commandLen;) {    // 遍历完整字符
        int w, cp;    // 当前字符宽度和码点
        i += utf8Unit(E.command + i, E.commandLen - i, width, &w, &cp);    // 解析一个显示单元
        width += w;    // 累计显示列数
    }
    while (width > limit && offset < E.commandLen) {    // 从左侧裁剪不可见部分
        int w, cp;    // 被裁剪字符的宽度和码点
        offset += utf8Unit(E.command + offset, E.commandLen - offset, 0, &w, &cp);    // 保持UTF-8边界
        width -= w;    // 更新剩余宽度
    }
    *columns = width;    // 返回真实终端列数
    return offset;    // 返回字符串起始字节
}

static int editorSearchOffset(int *columns) {    // 返回 UTF-8 编辑单元边界上的字节偏移
    const char *query = E.hexView ? E.hexSearch : E.search;    // 按当前视图选择独立查询
    int len = E.hexView ? E.hexSearchLen : E.searchLen;    // 获取对应查询的字节长度
    int prefix = E.hexView && query[0] == '/' ? 2 : 1;    // HEX 文本搜索保留双斜杠提示
    int limit = G.screencols > prefix + 1 ? G.screencols - prefix - 1 : 0;    // 为搜索前缀及光标预留空间
    int width = 0, offset = prefix - 1;    // 从实际查询内容起点开始计算可见后缀
    for (int i = offset; i < len;) {    // 先统计搜索词完整显示宽度
        int w, cp;    // 保存当前字符宽度与码点
        i += utf8Unit(query + i, len - i, width, &w, &cp);    // 前进一个完整编辑单元
        width += w;    // 累加实际终端列宽
    }    // 结束宽度统计
    while (width > limit && offset < len) {    // 过长时从左侧移除完整字符
        int w, cp;    // 保存待隐藏字符的显示信息
        offset += utf8Unit(query + offset, len - offset, 0, &w, &cp);    // 不截断中文或组合字符
        width -= w;    // 扣除隐藏字符列宽
    }    // 结束后缀裁剪
    *columns = width;    // 返回可见查询的实际列数
    return offset;    // 返回可安全输出的字节起点
}    // 结束搜索栏偏移计算

// 显示消息或正在输入的命令
static void editorDrawMessageBar(struct abuf *ab) {    // 绘制使用 Mantle 背景的底部消息栏
    abAppend(ab, MOCHA_MANTLE_BG MOCHA_SUBTEXT, sizeof(MOCHA_MANTLE_BG MOCHA_SUBTEXT) - 1);    // 设置消息栏背景和辅助文字色
    abAppend(ab, "\x1b[K", 3);    // 用消息栏背景色清除整行旧消息
    if (E.mode == MODE_SEARCH) {    // 搜索模式在底部显示斜杠及查询词
        abAppend(ab, MOCHA_YELLOW "/", sizeof(MOCHA_YELLOW "/") - 1);    // 黄色搜索起始斜杠
        if (E.hexView && E.hexSearch[0] == '/' && G.screencols >= 2) abAppend(ab, "/", 1);    // 文本搜索显示第二个斜杠
        abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);    // 恢复普通查询文字颜色
        int columns;    // 保存可见查询的显示列数
        int offset = editorSearchOffset(&columns);    // 按完整 UTF-8 单元计算可见后缀
        editorDrawLabel(ab, (E.hexView ? E.hexSearch : E.search) + offset, columns);    // 安全绘制查询内容
    } else if (E.mode == MODE_COMMAND) {    // 命令模式优先显示输入内容，不受消息过期时间影响
        abAppend(ab, MOCHA_MAUVE ":" MOCHA_TEXT, sizeof(MOCHA_MAUVE ":" MOCHA_TEXT) - 1);    // 用紫色显示冒号，再恢复普通文字色
        int columns;    // 命令可见列数
        int offset = editorCommandOffset(&columns);    // 计算窄窗口下应当从哪个字符开始显示
        editorDrawLabel(ab, E.command + offset, columns);    // 输出可见的命令内容，不写入正文
    } else if (time(NULL) - E.statusmsg_time < 5) {    // 非命令模式只显示尚未过期的消息
        editorDrawLabel(ab, E.statusmsg, G.screencols);    // 按实际显示列安全输出中英文消息
    }    // 结束消息内容绘制
    abAppend(ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);    // 无论消息是否过期都恢复编辑区颜色
}    // 结束消息栏绘制函数

// 按需刷新界面：缓存上一帧的布局、状态和消息，空闲时不输出任何控制序列
static int editorHexMatches(size_t pos) {    // 检查指定偏移是否匹配完整的原始字节序列
    return E.hexPatternLen && pos <= E.hexLen && E.hexPatternLen <= E.hexLen - pos &&    // 先验证边界，防止越界读取
           memcmp(E.hexData + pos, E.hexPattern, E.hexPatternLen) == 0;    // 支持任意字节值，包括 00
}    // 结束字节匹配

static void editorHexMatchStyles(size_t base, int cols, unsigned char styles[16]) {    // 只计算可见行的匹配颜色
    if (!E.hexPatternLen || base >= E.hexLen) return;    // 空查询或 EOF 没有真实匹配
    size_t count = E.hexLen - base < (size_t)cols ? E.hexLen - base : (size_t)cols;    // 计算本行有效字节数
    size_t back = E.hexPatternLen - 1;    // 从上一行可能跨入本行的匹配起点开始
    size_t first = base > back ? base - back : 0;    // 防止偏移下溢
    for (size_t pos = first; pos < base + count; pos++) {    // 仅扫描可能覆盖本行的候选起点
        if (!editorHexMatches(pos)) continue;    // 排除非匹配字节序列
        size_t lo = pos > base ? pos : base;    // 求匹配与本行的交集起点
        size_t end = pos + E.hexPatternLen;    // 完整匹配的末尾已通过边界检查
        size_t hi = end < base + count ? end : base + count;    // 求交集终点
        unsigned char style = pos == E.hexPos ? 2 : 1;    // 当前匹配桃色，其他匹配黄色
        for (size_t i = lo; i < hi; i++) if (styles[i - base] < style) styles[i - base] = style;    // 重叠匹配优先保留当前匹配色
    }    // 结束可见范围扫描
}    // 结束匹配颜色计算

static void editorDrawHexHeader(abuf *ab, int cols, int prefix, int ascii) {    // 绘制固定列标题并高亮当前字节所在列
    editorPosition(ab, 2, 1);    // HEX标题固定在标签栏下方
    abAppend(ab, MOCHA_EDITOR_STYLE MOCHA_SURFACE_BG "\x1b[K", sizeof(MOCHA_EDITOR_STYLE MOCHA_SURFACE_BG "\x1b[K") - 1);    // 清除旧标题并设置整行背景
    if (prefix) {    // 地址列可见时标题与地址严格对齐
        char label[32];    // 容纳地址标题及填充空格
        snprintf(label, sizeof(label), "%-*s", prefix, "ADDRESS");    // 使用与数据行相同的前缀宽度
        abAppend(ab, MOCHA_BLUE, sizeof(MOCHA_BLUE) - 1);    // 地址标题使用蓝色
        abAppend(ab, label, (size_t)prefix);    // 输出固定宽度的地址标题
    }    // 结束地址标题绘制
    for (int j = 0; j < cols; j++) {    // 按实际显示的字节列数绘制标题
        int remain = G.screencols - prefix - 3 * j;    // 复用数据区的可用列宽计算
        if (remain <= 0) break;    // 防止窄窗口越界
        char label[4];    // 保存两位十六进制列号
        snprintf(label, sizeof(label), "%02X", (unsigned)j);    // 生成 00 至 0F 的列编号
        const char *style = E.hexPos % (size_t)cols == (size_t)j ? MOCHA_CURRENT_MATCH_BG MOCHA_DARK : MOCHA_SURFACE_BG MOCHA_MAUVE;    // 当前列使用桃色背景，其余为紫色文字
        abAppend(ab, style, strlen(style));    // 应用当前列或普通列颜色
        abAppend(ab, label, remain >= 2 ? 2 : 1);    // 与下方字节的显示宽度一致
        abAppend(ab, MOCHA_SURFACE_BG, sizeof(MOCHA_SURFACE_BG) - 1);    // 恢复标题背景
        if (remain >= 3) abAppend(ab, " ", 1);    // 与下方字节保持相同间距
    }    // 结束列编号绘制
    if (ascii) {    // 仅在 ASCII 预览可见时绘制对应标题
        abAppend(ab, " ", 1);    // 标题栏隐藏分隔符，保留一列空格与 ASCII 数据区对齐
        abAppend(ab, MOCHA_GREEN, sizeof(MOCHA_GREEN) - 1);    // ASCII 标题使用绿色
        const char *label = cols >= 5 ? "ASCII" : cols >= 3 ? "ASC" : "A";    // 窄 ASCII 区自动缩短标题
        abAppend(ab, label, strlen(label));    // 输出不会超过 ASCII 数据宽度的标题
    }    // 结束 ASCII 标题绘制
}    // 结束固定列标题绘制

static void editorDrawHexRows(abuf *ab) {    // 绘制偏移地址、十六进制字节及 ASCII 预览
    int cols = editorHexColumns(), prefix = editorHexPrefix();    // 获取当前窗口布局
    int ascii = G.screencols >= prefix + 4 * cols + 2;    // 空间充足时才绘制 ASCII 区域
    size_t last = E.hexLen / (size_t)cols;    // EOF 插入位置也占用一格
    editorDrawHexHeader(ab, cols, prefix, ascii);    // 第一行固定显示列标题
    for (int y = 0; y < editorHexHeight(); y++) {    // 绘制标题下方的可见数据行
        editorPosition(ab, y + 3, 1);    // 跳过标签栏和HEX标题栏
        abAppend(ab, MOCHA_EDITOR_STYLE "\x1b[K", sizeof(MOCHA_EDITOR_STYLE "\x1b[K") - 1);    // 清除旧行并恢复主题
        if ((size_t)y > last - E.hexTop) continue;    // 文件末尾以后的行保持空白
        size_t base = (E.hexTop + (size_t)y) * (size_t)cols;    // 计算当前行的起始字节地址
        unsigned char styles[16] = {0};    // 每行最多十六个字节，缓存 HEX 与 ASCII 共用的匹配颜色
        editorHexMatchStyles(base, cols, styles);    // 包括跨行和重叠匹配
        const char *bg = E.hexPos / (size_t)cols == base / (size_t)cols ? MOCHA_SURFACE_BG : MOCHA_BASE_BG;    // 保留当前行高亮
        abAppend(ab, bg, strlen(bg));    // 设置当前行背景
        abAppend(ab, "\x1b[K", 3);    // 高亮整行空白区域
        if (prefix) {    // 有足够空间时显示偏移地址
            char addr[32];    // 容纳十六位地址和分隔符
            snprintf(addr, sizeof(addr), "%0*zX  ", editorHexAddressWidth(), base);    // 格式化字节偏移
            abAppend(ab, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);    // 地址使用辅助颜色
            abAppend(ab, addr, strlen(addr));    // 输出完整地址
        }    // 结束地址绘制
        for (int j = 0; j < cols; j++) {    // 按字节绘制 HEX 数据区
            int remain = G.screencols - prefix - 3 * j;    // 计算可用屏幕列
            if (remain <= 0) break;    // 不越过窗口右边界
            int real = (size_t)j < E.hexLen - base;    // 判断当前位置是否有真实字节
            int selected = E.hexPos >= base && (size_t)j == E.hexPos - base;    // 判断当前字节或 EOF 是否被选中
            char value[4] = "  ";    // 缺失字节默认留空
            if (real) {    // 使用固定查表代替每字节格式化调用
                unsigned char c = E.hexData[base + (size_t)j];    // 读取字节
                value[0] = "0123456789ABCDEF"[c >> 4];    // 高四位
                value[1] = "0123456789ABCDEF"[c & 15];    // 低四位
            }    // 完成字节格式化
            else if ((size_t)j == E.hexLen - base) memcpy(value, "--", 2);    // 明确显示 EOF 追加位置
            if (selected && E.hexNibble >= 0) { value[0] = "0123456789ABCDEF"[E.hexNibble]; value[1] = real ? value[1] : '_'; }    // 预览未提交的高四位
            const char *style = selected || styles[j] == 2 ? MOCHA_CURRENT_MATCH_BG MOCHA_DARK : styles[j] == 1 ? MOCHA_SEARCH_BG MOCHA_DARK : MOCHA_TEXT;    // 当前字节使用桃色选中背景
            abAppend(ab, bg, strlen(bg));    // 恢复行背景
            abAppend(ab, style, strlen(style));    // 应用字节选择颜色
            abAppend(ab, value, remain >= 2 ? 2 : 1);    // 极窄窗口仅显示可容纳的字符
            abAppend(ab, bg, strlen(bg));    // 恢复行背景
            if (remain >= 3) abAppend(ab, " ", 1);    // 字节之间留一个空格
        }    // 结束 HEX 字节绘制
        if (ascii) {    // 宽窗口显示同步的 ASCII 字符预览
            abAppend(ab, MOCHA_OVERLAY "|", sizeof(MOCHA_OVERLAY "|") - 1);    // ASCII 区域左侧分隔符
            for (int j = 0; j < cols; j++) {    // 遍历本行的字节
                int real = (size_t)j < E.hexLen - base;    // 仅在有效范围内访问字节
                unsigned char c = real ? E.hexData[base + (size_t)j] : 0;    // 读取真实字节
                char display = real ? (c >= 32 && c <= 126 ? (char)c : '.') : ' ';    // 不可打印字节以点显示，绝不发送终端控制码
                const char *style = (real && E.hexPos >= base && E.hexPos - base == (size_t)j) || styles[j] == 2 ? MOCHA_CURRENT_MATCH_BG MOCHA_DARK : styles[j] == 1 ? MOCHA_SEARCH_BG MOCHA_DARK : MOCHA_SUBTEXT;    // ASCII 区同步选中
                abAppend(ab, style, strlen(style));    // 设置字符前景及选择背景
                abAppend(ab, &display, 1);    // 输出安全 ASCII 字符
                abAppend(ab, bg, strlen(bg));    // 恢复行背景
            }    // 结束 ASCII 预览
            abAppend(ab, MOCHA_OVERLAY "|", sizeof(MOCHA_OVERLAY "|") - 1);    // ASCII 区域右侧分隔符
        }    // 结束 ASCII 区域绘制
    }    // 结束可视行绘制
}    // 结束 HEX 文本区域绘制

static void editorRefreshHex(abuf *ab) {    // HEX 视图独立刷新，避免触发文本语法解析
    static char clock[16], battery[16], power[24];    // 缓存上一次系统状态
    static unsigned resourceRevision;    // 缓存上一帧显示的资源版本
    static int direction, messageVisible;    // 缓存功率方向和消息是否过期
    int visible = time(NULL) - E.statusmsg_time < 5;    // 判断提示消息是否仍有效
    if (!screenChanged && !E.hexChanged && !editorTabNeedsDraw() && resourceRevision == G.resourceRevision && visible == messageVisible && direction == G.powerDirection && !strcmp(clock, G.clockText) && !strcmp(battery, G.batteryText) && !strcmp(power, G.powerText)) return;    // 空闲时跳过重复绘制
    editorHexScroll();    // 根据最新窗口尺寸修正可视范围
    abAppend(ab, "\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE, sizeof("\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE) - 1);    // 开始同步绘制
    if (screenChanged) abAppend(ab, "\x1b[2J", 4);    // 切换视图或调整窗口时清屏
    if (screenChanged || editorTabNeedsDraw()) editorDrawTabline(ab);    // 标签栏单独按需更新
    if (screenChanged || E.hexChanged) editorDrawHexRows(ab);    // 仅数据或视图变化时重绘 HEX 区域
    editorPosition(ab, G.screenrows + 2, 1);    // 定位状态栏
    editorDrawStatusBar(ab);    // 绘制统一的编辑信息和系统状态
    editorPosition(ab, G.screenrows + 3, 1);    // 定位消息栏
    editorDrawMessageBar(ab);    // 复用命令输入与提示消息
    if (E.mode == MODE_SEARCH) {    // HEX 搜索输入光标同样位于底部
        int columns;    // 保存查询可见列数
        editorSearchOffset(&columns);    // 按 UTF-8 边界计算可见查询宽度
        int col = 2 + columns + (E.hexSearch[0] == '/');    // 加上单斜杠或双斜杠及起始列
        editorPosition(ab, G.screenrows + 3, col > G.screencols ? G.screencols : col);    // 限制底部光标位置
    } else if (E.mode == MODE_COMMAND) {    // 命令模式光标位于底部
        int columns;    // 命令显示列数
        editorCommandOffset(&columns);    // 获取UTF-8列宽
        int col = 2 + columns;    // 计算命令光标列    // 计算命令输入位置
        editorPosition(ab, G.screenrows + 3, col > G.screencols ? G.screencols : col);    // 限制光标位置
    } else {    // HEX 导航或编辑模式
        size_t cols = (size_t)editorHexColumns();    // 获取当前每行字节数
        int col = editorHexPrefix() + (int)(E.hexPos % cols) * 3 + 1 + (E.hexNibble >= 0);    // 定位到当前十六进制数字
        editorPosition(ab, (int)(E.hexPos / cols - E.hexTop) + 3, col > G.screencols ? G.screencols : col);    // 保证光标始终可见
    }    // 结束光标定位
    if (E.hexEditing || E.mode == MODE_COMMAND || E.mode == MODE_SEARCH) {    // 编辑及底部输入需要真实光标
        abAppend(ab, "\x1b[6 q\x1b[?25h", sizeof("\x1b[6 q\x1b[?25h") - 1);    // 使用竖线光标，避免覆盖十六进制数字背景
    }    // HEX 导航保留隐藏状态，以整字节桃色背景作为软件光标
    abAppend(ab, "\x1b[?2026l", sizeof("\x1b[?2026l") - 1);    // 提交同步绘制画面
    writeAll(ab->b, ab->len);    // 将完整画面发送到终端
    screenChanged = E.hexChanged = 0;    // 清除本帧更新标记
    snprintf(clock, sizeof(clock), "%s", G.clockText);    // 缓存时钟
    snprintf(battery, sizeof(battery), "%s", G.batteryText);    // 缓存电量
    snprintf(power, sizeof(power), "%s", G.powerText);    // 缓存功率
    resourceRevision = G.resourceRevision;    // 缓存 HEX 状态栏已显示的资源版本
    direction = G.powerDirection; messageVisible = visible;    // 缓存功率方向和消息状态
}    // 结束 HEX 刷新

static void editorRefreshScreen(void) {    // 由主循环以约 60 FPS 的上限调用
    static abuf ab = {NULL, 0, 0};    // 复用屏幕输出缓冲区，仅重置已使用长度
    static int oldRowoff = -1, oldColoff = -1;    // 保存上一帧的垂直和水平滚动偏移
    static int oldCy = -1, oldRx = -1, oldRows = -1;    // 保存上一帧的光标位置及文件总行数
    static int oldDirty = -1, oldNew = -1, oldSyntax = -1;    // 保存上一帧状态栏所依赖的状态
    static int oldMode = -1;    // 缓存上一帧编辑模式，即使光标位置未变也能触发模式刷新
    static char oldClock[sizeof(G.clockText)] = "";    // 保存上一帧已经显示的时间
    static char oldBattery[sizeof(G.batteryText)] = "";    // 保存上一帧已经显示的电量
    static char oldPower[sizeof(G.powerText)] = "";    // 保存上一帧已经显示的功率
    static unsigned oldResourceRevision;    // 缓存文本状态栏已显示的资源版本
    static int oldPowerDirection = 0;    // 缓存上一帧功率方向，即使绝对值相同也能刷新颜色和图标
    static const char *oldEncoding = "";    // 保存上一帧的编码标签（静态字符串）
    static char oldMessage[sizeof(E.command)] = "";    // 保存上一帧实际可见的消息
    editorUpdateSystemStatus();    // 即使窗口过小或暂时不可见，也按固定期限更新系统资源、电池与时钟
    editorUpdateWindowSize();    // 即使空闲也检查终端是否发生缩放
    if (G.terminalrows == 0 || G.screencols == 0) return;    // 窗口暂时不可见时不输出
    ab.len = 0;    // 清空本帧使用长度但保留已经分配的内存
    if (G.screenrows == 0 || (E.hexView && editorHexHeight() == 0)) {    // 窗口太小，无法同时显示数据、标题及底栏
        if (!screenChanged) return;    // 同样大小的小窗口不重复绘制提示
        abAppend(&ab, "\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE "\x1b[2J", sizeof("\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE "\x1b[2J") - 1);    // 开始同步输出，隐藏光标并清除旧布局
        tabDrawCount = 0; tabDirty = 1;    // 禁止点击旧标签
        const char msg[] = "Window too small";    // 准备窗口过小的 ASCII 提示
        size_t len = sizeof(msg) - 1;    // 计算提示字节数
        if (len > (size_t)G.screencols) len = (size_t)G.screencols;    // 防止文本超过窗口宽度
        editorPosition(&ab, 1, 1);    // 定位到窗口第一行第一列
        abAppend(&ab, msg, len);    // 绘制窗口过小提示
        abAppend(&ab, "\x1b[?2026l", 8);    // 提交同步输出并暂时保持光标隐藏
        writeAll(ab.b, ab.len);    // 完整写入终端
        screenChanged = 0;    // 本次尺寸变化已经处理完毕
        return;    // 等待窗口恢复正常大小
    }    // 结束小窗口处理
    if (E.hexView) { editorRefreshHex(&ab); return; }    // 十六进制模式不执行文本渲染和语法解析
    const char *encoding = editorEncodingName();    // 获取当前缓冲区编码标签，不扫描全文
    int textChanged = E.syntaxDirty;    // 记录文本是否发生变化，解析函数会清除该标记
    size_t previousBytes = E.textBytes;    // 保存此前显示的文本大小
    if (textChanged) editorUpdateTextBytes();    // 仅在编辑或视图转换后更新文件大小缓存
    editorUpdateSyntax();    // 只在实际编辑后重新解析，滚轮和光标移动均复用缓存
    editorScroll();    // 根据最新窗口大小修正光标与视图偏移
    if (textChanged && E.mode != MODE_SEARCH) E.matchY = E.matchX = -1;    // 编辑后旧匹配坐标不再可靠，普通匹配仍按新文本绘制
    int full = screenChanged || textChanged || E.searchChanged || oldColoff != E.coloff || oldRowoff < 0;    // 尺寸、文本或横向偏移变化时完整绘制文本区
    int delta = full ? 0 : E.rowoff - oldRowoff;    // 计算能够通过终端滚动指令复用的行数
    if (delta >= G.screenrows || delta <= -G.screenrows) full = 1;    // 新旧视图没有重叠时直接完整重绘
    int syntax = E.parser != NULL && !E.syntaxLimited;    // 计算当前状态栏的 Tree-sitter 显示状态
    int modeChanged = oldMode != (int)E.mode;    // 判断普通、插入或命令模式是否发生切换
    int statusChanged = screenChanged || oldResourceRevision != G.resourceRevision || previousBytes != E.textBytes || modeChanged || oldCy != E.cy || oldRx != E.rx || oldRows != E.numrows || oldDirty != E.dirty || oldNew != E.newfile || oldSyntax != syntax ||
        strcmp(oldClock, G.clockText) != 0 || strcmp(oldBattery, G.batteryText) != 0 || strcmp(oldPower, G.powerText) != 0 || oldPowerDirection != G.powerDirection || strcmp(oldEncoding, encoding) != 0;    // 时间、电量、功率或编码变化时更新状态栏
    const char *message = E.mode == MODE_SEARCH ? E.search : E.mode == MODE_COMMAND ? E.command : (time(NULL) - E.statusmsg_time < 5 ? E.statusmsg : "");    // 缓存当前命令内容或可见的普通消息
    int messageChanged = screenChanged || modeChanged || strcmp(oldMessage, message) != 0;    // 模式切换、命令输入或消息变化时刷新底栏
    int cursorVisible = E.mode == MODE_SEARCH || E.mode == MODE_COMMAND || (E.cy >= E.rowoff && E.cy - E.rowoff < G.screenrows && E.rx >= E.coloff && E.rx - E.coloff < G.screencols);    // 判断编辑光标是否在可视区
    int cursorChanged = oldCy != E.cy || oldRx != E.rx || oldRowoff != E.rowoff || oldColoff != E.coloff;    // 判断终端光标的位置是否变化
    if (!full && !delta && !statusChanged && !messageChanged && !cursorChanged && !editorTabNeedsDraw()) return;    // 画面未变化时完全跳过终端写入
    abAppend(&ab, "\x1b[?2026h", 8);    // 开始同步屏幕更新，支持该协议的终端会合并显示
    abAppend(&ab, "\x1b[?25l", 6);    // 绘制前暂时隐藏光标
    abAppend(&ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);    // 每帧先恢复编辑区主题，使清屏及滚动产生正确背景
    if (screenChanged) abAppend(&ab, "\x1b[2J", 4);    // 尺寸改变时清除整个旧布局
    if (screenChanged || editorTabNeedsDraw()) editorDrawTabline(&ab);    // 独立更新标签栏
    if (full) editorDrawRows(&ab, 0, G.screenrows);    // 完整绘制文本区
    else {    // 文本未改变时复用上一帧的画面
        if (delta) editorDrawScroll(&ab, delta);    // 先滚动已有行并补画新露出的行
        if (oldCy != E.cy) {    // 光标换行时更新原高亮行和新高亮行
            int first = delta < 0 ? -delta : 0;    // 滚动后保留的旧画面起始行
            int end = delta > 0 ? G.screenrows - delta : G.screenrows;    // 保留的旧画面结束行（不包含）
            int oldY = oldCy - E.rowoff;    // 原光标行在当前视图中的位置
            int newY = E.cy - E.rowoff;    // 新光标行在当前视图中的位置
            if (oldY >= first && oldY < end) editorDrawRows(&ab, oldY, oldY + 1);    // 清除旧行的高亮背景
            if (newY >= first && newY < end) editorDrawRows(&ab, newY, newY + 1);    // 设置新行背景，避免重复绘制新露出的行
        }    // 结束光标行变化处理
    }    // 结束局部重绘
    if (statusChanged) {    // 只有状态栏内容改变时才更新
        editorPosition(&ab, G.screenrows + 2, 1);    // 定位到倒数第二行
        editorDrawStatusBar(&ab);    // 输出最新状态信息
    }    // 结束状态栏绘制
    if (messageChanged) {    // 只有消息改变或消失时才更新
        editorPosition(&ab, G.screenrows + 3, 1);    // 定位到最后一行
        editorDrawMessageBar(&ab);    // 绘制或清除消息
    }    // 结束消息栏绘制
    if (E.mode == MODE_SEARCH) {    // 搜索模式的竖线光标放在查询词末尾
        int columns;    // 保存查询可见列数
        editorSearchOffset(&columns);    // 计算当前窗口内的查询宽度
        int col = columns + 2;    // 加上斜杠和从一开始的光标列号
        editorPosition(&ab, G.screenrows + 3, col > G.screencols ? G.screencols : col);    // 将光标限制在底部可见范围
    } else if (E.mode == MODE_COMMAND) {    // 命令模式下将光标放在底部命令输入区域
        int columns;    // 命令显示列数
        editorCommandOffset(&columns);    // 获取UTF-8列宽
        int col = 2 + columns;    // 计算命令光标列    // 冒号占一列，光标位于可见命令末尾
        if (col > G.screencols) col = G.screencols;    // 极窄窗口中也不能让光标超出右边界
        editorPosition(&ab, G.screenrows + 3, col);    // 将光标定位到最后一行
    } else if (cursorVisible) editorPosition(&ab, E.cy - E.rowoff + 2, E.rx - E.coloff + 1);    // 不向屏幕外发送非法光标坐标    // 其他模式恢复正文光标位置
    if (modeChanged || screenChanged) {    // 只在模式或窗口尺寸变化时重新设置光标形状
        const char *style = E.mode == MODE_NORMAL ? "\x1b[2 q" : "\x1b[6 q";    // 普通模式使用方块，插入及命令模式使用竖线
        abAppend(&ab, style, strlen(style));    // 将 DECSCUSR 光标形状指令加入同步刷新缓冲区
    }    // 结束光标样式切换
    if (cursorVisible) abAppend(&ab, "\x1b[?25h", 6);    // 编辑光标不在可视区时保持隐藏    // 恢复当前模式光标的可见性
    abAppend(&ab, "\x1b[?2026l", 8);    // 结束同步输出并提交完整画面
    writeAll(ab.b, ab.len);    // 一次性完整发送本帧的全部变化
    screenChanged = 0;    // 清除已经处理的窗口变化标记
    E.searchChanged = 0;    // 本帧已经绘制最新搜索颜色
    oldRowoff = E.rowoff;    // 保存本帧垂直滚动偏移
    oldColoff = E.coloff;    // 保存本帧水平滚动偏移
    oldCy = E.cy;    // 保存本帧光标行号
    oldRx = E.rx;    // 保存本帧光标显示列
    oldRows = E.numrows;    // 保存本帧文件总行数
    oldDirty = E.dirty;    // 保存本帧修改标记
    oldNew = E.newfile;    // 保存本帧新文件标记
    oldSyntax = syntax;    // 保存本帧语法高亮状态
    oldMode = (int)E.mode;    // 保存本帧模式，避免空闲时重复发送光标样式
    snprintf(oldClock, sizeof(oldClock), "%s", G.clockText);    // 缓存本帧已经绘制的时间
    snprintf(oldBattery, sizeof(oldBattery), "%s", G.batteryText);    // 缓存本帧已经绘制的电量
    snprintf(oldPower, sizeof(oldPower), "%s", G.powerText);    // 缓存本帧已经绘制的功率
    oldResourceRevision = G.resourceRevision;    // 记录本帧已经显示的资源版本
    oldPowerDirection = G.powerDirection;    // 缓存已经绘制的功率方向
    oldEncoding = encoding;    // 保存本帧编码标签，避免无变化时刷新状态栏
    snprintf(oldMessage, sizeof(oldMessage), "%s", message);    // 保存本帧可见消息，用于下次比较
}    // 结束按需刷新函数

// 编辑需要显示的消息
static void editorSetStatusMessage(const char *fmt, ...) {    // 定义可变参数消息设置函数
    va_list ap;                       // 定义一个可变参数列表
    va_start(ap, fmt);                // 让 ap 指向 fmt 后面的第一个可变参数
    vsnprintf(E.statusmsg, sizeof(E.statusmsg), fmt, ap);    // 生成最终显示的字符串
    va_end(ap);                       // 清理va_list
    E.statusmsg_time = time(NULL);    // 更新消息时间
    if (E.hexView) E.hexChanged = 1;    // HEX模式确保新消息可见    // 记录当前时间戳
}    // 结束当前函数

// 输入 ----------------------------------------------------------------------

// 移动光标：左右按编辑单元，上下按实际显示列定位
static void editorMoveCursor(int key) {    // 移动光标：左右按编辑单元，上下按实际显示列定位
    erow *row = E.cy < E.numrows ? &E.row[E.cy] : NULL; // 虚拟末尾行没有真实文本
    int target = row ? editorRowCxToRx(row, E.cx) : 0; // 保存移动前的显示列
    switch (key) {                            // 根据不同方向选择移动方式
        case ARROW_LEFT:                      // 向左移动一个完整单元
            if (row && E.cx > 0) E.cx = editorRowPrevCx(row, E.cx); // 退到前一单元起点
            else if (E.cy > 0) {              // 行首向左则跨到上一行
                E.cy--;                       // 切换到上一行
                E.cx = E.row[E.cy].size;      // 停在上一行的字节末尾
            }    // 结束当前代码块
            break;                            // 结束左移处理
        case ARROW_RIGHT:                     // 向右移动一个完整单元
            if (row && E.cx < row->size) {    // 当前行仍有可移动内容
                int width, cp;                // 保存当前单元的显示信息
                E.cx += utf8Unit(row->chars + E.cx, row->size - E.cx, target, &width, &cp); // 跳过完整 UTF-8 单元
            } else if (row && row->eol != EOL_NONE) { // 只有实际存在换行符才跨行
                E.cy++;                       // 切换到下一行或虚拟末尾行
                E.cx = 0;                     // 定位到新行起点
            }    // 结束当前代码块
            break;                            // 结束右移处理
        case ARROW_UP:                        // 向上一行移动
            if (E.cy > 0) E.cy--;             // 防止越过文件开头
            E.cx = E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], target) : 0; // 按显示列映射字节位置
            break;                            // 结束上移处理
        case ARROW_DOWN:                      // 向下一行移动
            if (E.cy < E.numrows && (E.cy < E.numrows - 1 || E.row[E.cy].eol != EOL_NONE)) E.cy++; // 不越过无换行符的文件末尾
            E.cx = E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], target) : 0; // 按显示列映射字节位置
            break;                            // 结束下移处理
    }    // 结束当前代码块
}    // 结束当前函数

// 获取编辑器可到达的最后一行
// 根据屏幕坐标定位编辑光标
static void editorMouseClick(void) {    // 鼠标左键点击文本区时定位到合法 UTF-8 编辑边界
    if (G.mousey < 2 || G.mousey > G.screenrows + 1 || G.mousex < 1 || G.mousex > G.screencols) return;    // 忽略状态栏、消息栏和窗口外点击
    int last = editorLastRow();    // 取得可到达的最大文件行号
    int y = G.mousey - 2;    // 将鼠标行坐标转换为从零开始的屏幕行号
    E.cy = y > last - E.rowoff ? last : E.rowoff + y;    // 将屏幕行号映射到文件行号，禁止越过文件末尾
    int x = G.mousex - 1;    // 将鼠标列坐标转换为从零开始的屏幕列号
    int target = x > INT_MAX - E.coloff ? INT_MAX : E.coloff + x;    // 加上水平滚动偏移并防止整数溢出
    E.cx = E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], target) : 0;    // 中文和 Tab 内部的点击映射到完整编辑单元起点
}    // 结束当前函数

// 鼠标滚轮控制文件视图，而不是终端历史记录
static void editorMouseScroll(int key) {    // 每次滚轮报告向上或向下滚动一行
    if (G.screenrows <= 0 || G.screencols <= 0) return;    // 过小或不可见窗口不处理滚轮
    int last = editorLastRow();    // 获取最大可达文件行号
    int maxoff = last >= G.screenrows - 1 ? last - (G.screenrows - 1) : 0;    // 限制视图末端，避免继续滚动到大量空行
    if (key == MOUSE_UP) E.rowoff = E.rowoff > MOUSE_SCROLL_LINES ? E.rowoff - MOUSE_SCROLL_LINES : 0;    // 向上移动视图
    else if (E.rowoff < maxoff) E.rowoff += maxoff - E.rowoff < MOUSE_SCROLL_LINES ? maxoff - E.rowoff : MOUSE_SCROLL_LINES;    // 向下移动视图
    int bottom = E.rowoff + (last - E.rowoff < G.screenrows - 1 ? last - E.rowoff : G.screenrows - 1);    // 计算最后一条可见且可到达的文件行
    int target = E.cy < E.rowoff ? E.rowoff : E.cy > bottom ? bottom : E.cy;    // 只有光标越出窗口时才将其限制到对应边缘
    if (target != E.cy) {    // 滚轮推动光标越界时才改变实际编辑位置
        int column = E.cy < E.numrows ? editorRowCxToRx(&E.row[E.cy], E.cx) : 0;    // 记录原光标的终端显示列，而非 UTF-8 字节偏移
        E.cy = target;    // 向下滚动时停在窗口首行，向上滚动时停在窗口末行
        E.cx = E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], column) : 0;    // 尽量保持原列，并对短行、中文及虚拟行进行边界修正
    }    // 结束滚轮光标限制
}    // 结束当前函数

// 执行底部输入的命令
// 普通退出必须保护尚未写入磁盘的修改
static void editorQuit(int force) {    // 安全退出整个编辑器
    if (!force) {    // 检查全部缓冲区而非仅当前文件
        for (size_t i = 0; i < bufferCount; i++) {    // 遍历已打开文件
            if (buffers[i]->dirty) {    // 存在尚未保存的修改
                const char *name = strrchr(buffers[i]->filename, '/');    // 获取文件基本名称
                editorSetStatusMessage(" Unsaved changes: %s (:write or :quit!)", name ? name + 1 : buffers[i]->filename);    // 告知未保存文件
                return;    // 阻止丢失数据
            }
        }
    }
    exit(EXIT_SUCCESS);    // 退出时统一清理全部缓冲区
}

static void editorResetCommand(void) {    // 清空命令及补全状态
    E.commandCompleteIndex = -1;    // 停止候选循环
    E.commandLen = 0;    // 清空长度
    E.command[0] = '\0';    // 恢复空字符串
}

static void editorExecuteCommand(void) {    // 执行命令，切换前清理旧缓冲区的命令输入
    char command[sizeof(E.command)];    // 命令副本，避免切换后引用错误缓冲区
    memcpy(command, E.command, (size_t)E.commandLen + 1);    // 保存本次命令
    E.mode = MODE_NORMAL;    // 返回导航状态
    editorResetCommand();    // 重置旧缓冲区命令状态
    if (strcmp(command, "write") == 0) editorSave();    // 保存当前文件
    else if (strcmp(command, "quit") == 0) editorQuit(0);    // 安全退出程序
    else if (strcmp(command, "hex") == 0) { if (E.filename) editorEnterHex(); else editorSetStatusMessage(" No file: :edit <file>"); }    // 进入十六进制视图
    else if (strcmp(command, "text") == 0) { if (E.filename) editorLeaveHex(); else editorSetStatusMessage(" No file: :edit <file>"); }    // 返回文本视图
    else if (strcmp(command, "quit!") == 0) editorQuit(1);    // 强制退出程序
    else if (strcmp(command, "close") == 0) editorCloseBuffer(activeIndex, 0);    // 安全关闭当前缓冲区
    else if (strcmp(command, "close!") == 0) editorCloseBuffer(activeIndex, 1);    // 放弃修改并关闭当前缓冲区
    else if (strncmp(command, "edit ", 5) == 0) {    // 打开文件，路径允许包含空格
        char *name = command + 5;    // 跳过命令前缀
        while (*name == ' ') name++;    // 跳过命令分隔空格
        size_t len = strlen(name);    // 路径长度
        if (len >= 2 && ((name[0] == '"' && name[len - 1] == '"') || (name[0] == '\'' && name[len - 1] == '\''))) { name[len - 1] = '\0'; name++; }    // 可选成对引号，不执行shell
        if (*name) editorEditBuffer(name);    // 创建或切换缓冲区
        else editorSetStatusMessage(" Usage: :edit <file>");    // 缺少文件路径
    } else if (strcmp(command, "edit") == 0) editorSetStatusMessage(" Usage: :edit <file>");    // 提示必需参数
    else if (*command) editorSetStatusMessage(" Unknown command: %s", command);    // 未知命令
}

static void editorCompleteCommand(void) {    // 只操作命令缓冲区，不修改正文
    static const char *const commands[] = {"write", "quit", "hex", "text", "edit ", "close"};    // 当前支持的全部命令名称
    const int count = (int)(sizeof(commands) / sizeof(commands[0]));    // 计算可补全命令数量
    int match = -1;    // 保存匹配的命令索引，-1 表示没有匹配项

    if (E.commandLen == 0 || E.commandCompleteIndex >= 0) {    // 空前缀或已经开始循环补全
        E.commandCompleteIndex = (E.commandCompleteIndex + 1) % count;    // 依次循环选择候选命令
        match = E.commandCompleteIndex;    // 使用本次循环选中的命令
    } else {    // 已经输入命令前缀时执行前缀匹配
        for (int i = 0; i < count; i++) {    // 逐个检查支持的命令
            if (strncmp(commands[i], E.command, (size_t)E.commandLen) != 0) continue;    // 跳过前缀不同的命令
            if (match >= 0) return;    // 多个候选时暂不擅自替换用户输入
            match = i;    // 记录唯一匹配的命令
        }    // 结束候选遍历
    }    // 结束补全方式判断

    if (match < 0) return;    // 没有匹配项时保留原输入
    size_t len = strlen(commands[match]);    // 获取完整命令的字节长度
    if (len >= sizeof(E.command)) return;    // 防止未来增加长命令时超出缓冲区
    memcpy(E.command, commands[match], len + 1);    // 复制完整命令及末尾字符串终止符
    E.commandLen = (int)len;    // 更新命令长度，使底部光标移动到补全结果末尾
}    // 结束命令补全函数

// 处理命令模式下的键盘输入，不允许修改正文
static void editorCommandAppend(int ch) {    // 输入UTF-8命令及文件路径
    if (ch < 32 || ch == 127 || ch > 0x10ffff || (ch >= 0xd800 && ch <= 0xdfff)) return;    // 拒绝控制键及非法码点
    char bytes[4];    // UTF-8编码缓存
    int n = utf8Encode(ch, bytes);    // 编码完整字符
    if (n <= 0 || (size_t)E.commandLen + (size_t)n >= sizeof(E.command)) return;    // 防止命令缓冲区溢出
    E.commandCompleteIndex = -1;    // 结束补全循环
    memcpy(E.command + E.commandLen, bytes, (size_t)n);    // 追加完整UTF-8字符
    E.commandLen += n; E.command[E.commandLen] = '\0';    // 更新长度并终止字符串
}

static void editorProcessCommandKey(int ch) {    // 当前只支持 ASCII 命令 write 和 quit
    switch (ch) {    // 根据按键类型处理命令输入
        case '\x1b':    // ESC 取消当前命令
            E.mode = MODE_NORMAL;    // 返回普通模式，正文光标位置保持不变
            editorResetCommand();    // 取消命令时统一清空输入和补全状态
            break;    // 结束取消命令处理
        case '\r':    // 回车键执行命令
        case '\n':    // 同时接受 LF 形式的回车事件
            editorExecuteCommand();    // 调用统一的命令执行函数
            break;    // 结束回车处理
        case BACKSPACE:    // 处理终端 DEL 形式的退格键
            E.commandCompleteIndex = -1;    // 手动退格后重新按当前前缀补全
            if (E.commandLen > 0) {    // 按完整UTF-8字符退格
                do { E.commandLen--; } while (E.commandLen > 0 && ((unsigned char)E.command[E.commandLen] & 0xc0u) == 0x80u);    // 跳过续字节
                E.command[E.commandLen] = '\0';    // 截断完整字符
            }    // 删除末尾一个命令字符，保留字符串终止符
            break;    // 结束退格处理
        case '\t':    // Tab 键用于命令自动补全
            editorCompleteCommand();    // 补全命令但不执行，等待用户按回车确认
            break;    // 保持命令模式
        default:    // 其他按键仅接受可打印 ASCII 字符
            editorCommandAppend(ch);    // 接收普通字符及Unicode路径
            break;    // 忽略鼠标事件、方向键和其他不支持的输入
    }    // 结束命令按键分派
}    // 结束命令输入函数

// 处理键盘输入及鼠标事件
static int editorIsTextKey(int ch) {    // 判断按键是否允许作为正文字符输入
    return ch == '\t' || (ch >= 32 && ch <= 0x10ffff && !(ch >= 0x7f && ch <= 0x9f));    // 保留 Tab 和非控制 Unicode 码点，过滤特殊键与控制字符
}    // 结束正文输入判断

// 按当前查询跳转到最近匹配，全文循环并区分向前、向后方向
static int editorSearchJump(int y, int x, int direction, int inclusive) {    // 返回是否找到匹配
    int bestY = -1, bestX = -1;    // 保存当前方向的最近匹配
    if (E.searchLen > 0 && E.numrows > 0) {    // 空查询不扫描文件
        int first = direction > 0 ? (y < E.numrows ? y : 0) : (y < E.numrows ? y : E.numrows - 1);    // 从当前行开始按方向搜索
        for (int step = 0; step <= E.numrows; step++) {    // 最后一轮检查起始行的循环部分
            int64_t index = (int64_t)first + (direction > 0 ? step : -step);    // 使用宽整数避免行号加减溢出
            int i = (int)((index % E.numrows + E.numrows) % E.numrows);    // 到达文件边界时循环
            erow *row = &E.row[i];    // 当前候选行
            int hit = -1;    // 记录本行最近的匹配
            for (int j = editorFindInRow(row, 0); j >= 0; j = editorFindInRow(row, j + E.searchLen)) {    // 保持原有非重叠匹配定义
                if (step == 0 && i == y && (direction > 0 ? (j < x || (!inclusive && j == x)) : (j > x || (!inclusive && j == x)))) {    // 首轮排除光标另一侧的匹配
                    if (direction < 0) break;    // 后续匹配只会更靠右
                    continue;    // 向前搜索继续检查本行
                }    // 结束起点限制
                hit = j;    // 记录合法匹配
                if (direction > 0) break;    // 向前只需首个匹配
            }    // 结束本行查找
            if (hit >= 0) { bestY = i; bestX = hit; break; }    // 找到结果立即停止，无须扫描剩余文件
        }    // 结束循环搜索
    }    // 结束非空查询
    E.matchY = bestY; E.matchX = bestX;    // 更新当前匹配高亮坐标
    E.searchChanged = 1;    // 搜索变化需要刷新文本区域
    if (bestY < 0) return 0;    // 无匹配时由调用方决定是否恢复光标或显示提示
    E.cy = bestY;    // 将正文光标移到匹配行
    E.cx = editorRowRxToCx(&E.row[bestY], editorRowCxToRx(&E.row[bestY], bestX));    // 映射到合法编辑单元起点，避免切断组合字符
    return 1;    // 返回成功找到匹配
}    // 结束循环搜索函数

// 恢复搜索开始前的正文光标与视图位置
static void editorRestoreSearchPosition(void) {    // 搜索无结果或取消时恢复原位置
    E.cy = E.searchStartY; E.cx = E.searchStartX;    // 恢复原来的行及字节光标
    E.rowoff = E.searchStartRowoff; E.coloff = E.searchStartColoff;    // 恢复原有垂直与水平视图
}    // 结束位置恢复函数

// 每次修改搜索词后，从进入搜索时的位置重新匹配
static void editorSearchUpdate(void) {    // 实时搜索不改变正文及保存状态
    if (!editorSearchJump(E.searchStartY, E.searchStartX, 1, 1)) editorRestoreSearchPosition();    // 找不到结果时保持原始位置
}    // 结束实时搜索更新

// 从普通模式进入搜索模式
static void editorBeginSearch(void) {    // 保存原搜索和视图以支持 Esc 取消
    memcpy(E.previousSearch, E.search, (size_t)E.searchLen + 1);    // 备份之前确认的查询词
    E.previousSearchLen = E.searchLen;    // 保存查询字节长度
    E.previousMatchY = E.matchY; E.previousMatchX = E.matchX;    // 保存之前的当前匹配位置
    E.searchStartY = E.cy; E.searchStartX = E.cx;    // 保存进入搜索时的正文光标
    E.searchStartRowoff = E.rowoff; E.searchStartColoff = E.coloff;    // 保存进入搜索时的视图偏移
    E.searchLen = 0; E.search[0] = '\0';    // 新搜索从空查询开始
    E.matchY = E.matchX = -1;    // 清除原搜索的当前匹配
    E.searchChanged = 1;    // 清除屏幕上旧搜索颜色
    E.mode = MODE_SEARCH;    // 切换到搜索输入模式
}    // 结束搜索模式初始化

// 搜索输入仅接受可打印 Unicode 字符，保持查询单行且不包含控制字符
static void editorSearchAppend(int ch) {    // 将一个完整 Unicode 码点加入搜索词
    if (ch == '\t' || !editorIsTextKey(ch)) return;    // 不将控制键和制表符写入单行查询
    char bytes[4];    // 保存当前码点的 UTF-8 编码
    int n = utf8Encode(ch, bytes);    // 转换为原始 UTF-8 字节
    if (!n || (size_t)(E.searchLen + n) >= sizeof(E.search)) return;    // 保留 NUL 空间并防止查询缓冲区溢出
    memcpy(E.search + E.searchLen, bytes, (size_t)n);    // 追加完整编码，不截断中文字符
    E.searchLen += n; E.search[E.searchLen] = '\0';    // 更新查询长度及终止符
    editorSearchUpdate();    // 按最新查询词立即匹配
}    // 结束查询字符追加

// 处理搜索模式下的按键，不修改正文内容
static void editorProcessSearchKey(int ch) {    // 搜索模式独立处理确认、取消、退格和输入
    switch (ch) {    // 根据搜索按键执行相应操作
        case '\x1b':    // Esc 取消本次搜索
            memcpy(E.search, E.previousSearch, (size_t)E.previousSearchLen + 1);    // 恢复之前已确认的查询词
            E.searchLen = E.previousSearchLen;    // 恢复原查询长度
            E.matchY = E.previousMatchY; E.matchX = E.previousMatchX;    // 恢复原匹配颜色位置
            editorRestoreSearchPosition();    // 回到进入搜索前的编辑位置
            E.searchChanged = 1;    // 清除本次搜索的高亮
            E.mode = MODE_NORMAL;    // 返回普通模式
            break;    // 结束取消操作
        case '\r': case '\n':    // Enter 确认查询并保留匹配高亮
            E.mode = MODE_NORMAL;    // 恢复普通模式和正文方块光标
            if (E.searchLen && E.matchY < 0) editorSetStatusMessage(" Pattern not found");    // 未找到匹配时显示提示
            break;    // 结束确认操作
        case BACKSPACE:    // 删除搜索词末尾的完整 UTF-8 编辑单元
            if (E.searchLen > 0) {    // 非空查询才执行删除
                int last = 0, col = 0;    // 从开头计算末尾编辑单元位置
                for (int i = 0; i < E.searchLen;) {    // 遍历完整查询词
                    int w, cp;    // 保存字符宽度与码点
                    last = i;    // 记录当前编辑单元起点
                    i += utf8Unit(E.search + i, E.searchLen - i, col, &w, &cp);    // 前进一个完整编辑单元
                    col += w;    // 更新显示列
                }    // 结束查询字符遍历
                E.searchLen = last; E.search[last] = '\0';    // 删除整个末尾字符并终止字符串
                editorSearchUpdate();    // 退格后重新匹配全文
            }    // 结束非空判断
            break;    // 结束退格处理
        default: editorSearchAppend(ch); break;    // 其他有效字符追加到搜索词
    }    // 结束搜索按键分派
}    // 结束搜索模式按键处理

static void editorHexMove(size_t distance, int forward) {    // 按字节移动光标并限制在 EOF 之内
    E.hexNibble = -1;    // 移动时取消尚未完成的半字节输入
    if (forward) E.hexPos += distance > E.hexLen - E.hexPos ? E.hexLen - E.hexPos : distance;    // 向后移动并限制文件末尾
    else E.hexPos -= distance > E.hexPos ? E.hexPos : distance;    // 向前移动并限制文件开头
}    // 结束字节导航

static void editorHexWheel(int forward) {    // 滚轮滚动并将光标限制在可见窗口边缘
    size_t cols = (size_t)editorHexColumns(), last = E.hexLen / cols;    // 获取当前布局和最后一行
    size_t height = editorHexHeight() > 0 ? (size_t)editorHexHeight() : 1u;    // 取得有效窗口高度
    size_t maxTop = last >= height - 1 ? last - (height - 1) : 0;    // 计算最大顶部行号
    if (forward && E.hexTop < maxTop) E.hexTop++;    // 向下滚动一行
    if (!forward && E.hexTop) E.hexTop--;    // 向上滚动一行
    size_t row = E.hexPos / cols, column = E.hexPos % cols;    // 保留当前字节列
    if (row < E.hexTop) row = E.hexTop;    // 超出顶部时停在第一行
    if (row - E.hexTop >= height) row = E.hexTop + height - 1;    // 超出底部时停在最后一行
    size_t offset = row * cols;    // 计算目标行起始偏移
    E.hexPos = offset + (column > E.hexLen - offset ? E.hexLen - offset : column);    // 限制在有效字节或 EOF
    E.hexNibble = -1;    // 滚动取消未完成的半字节输入
}    // 结束滚轮导航

static int editorHexDigit(int ch) {    // 将十六进制按键转换为四位数值
    if (ch >= '0' && ch <= '9') return ch - '0';    // 处理数字
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;    // 处理小写字母
    if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;    // 处理大写字母
    return -1;    // 忽略其他按键
}    // 结束十六进制数字转换

static void editorHexParseSearch(void) {    // 将输入查询解码为真实字节序列
    E.hexPatternLen = 0; E.hexPatternInvalid = 0;    // 清除旧模式，避免半输入仍显示旧匹配
    if (E.hexSearch[0] == '/') {    // 第二个斜杠选择字面 UTF-8 字节搜索（界面显示 //）
        E.hexPatternLen = (size_t)(E.hexSearchLen - 1);    // 跳过文本搜索标记，计算实际字节数
        memcpy(E.hexPattern, E.hexSearch + 1, E.hexPatternLen);    // 原样复制 ASCII 或 UTF-8 查询
        return;    // 完成文本模式解析
    }    // 结束文本前缀处理
    int high = -1;    // 保存等待配对的高四位
    for (int i = 0; i < E.hexSearchLen; i++) {    // 逐字符解析十六进制数字
        int ch = (unsigned char)E.hexSearch[i];    // 使用无符号字节避免符号扩展
        if (ch == ' ' && high < 0) continue;    // 允许完整字节之间的空格
        int digit = editorHexDigit(ch);    // 复用 HEX 编辑数字转换逻辑
        if (digit < 0) { E.hexPatternInvalid = 1; break; }    // 非法字符或字节中间的空格无效
        if (high < 0) high = digit;    // 记录第一位十六进制数字
        else { E.hexPattern[E.hexPatternLen++] = (unsigned char)((high << 4) | digit); high = -1; }    // 合成完整字节
    }    // 结束查询解析
    if (high >= 0) E.hexPatternInvalid = 1;    // 单独半字节尚不能匹配
    if (E.hexPatternInvalid) E.hexPatternLen = 0;    // 不完整模式不产生误匹配
}    // 结束十六进制查询解析

static int editorHexSearchRange(size_t lo, size_t hi, int forward) {    // 在闭区间内查找匹配起点
    if (lo > hi) return 0;    // 空区间不执行查找
    if (forward) {    // 向后搜索时利用 memchr 跳过首字节不同的位置
        while (lo <= hi) {    // 遍历剩余候选范围
            const unsigned char *p = memchr(E.hexData + lo, E.hexPattern[0], hi - lo + 1);    // 查找首字节
            if (!p) return 0;    // 区间内已无候选
            size_t pos = (size_t)(p - E.hexData);    // 换算为文件字节偏移
            if (editorHexMatches(pos)) { E.hexPos = pos; return 1; }    // 命中完整字节序列
            if (pos == hi) break;    // 已到区间末尾
            lo = pos + 1;    // 允许重叠匹配
        }    // 结束向后扫描
    } else {    // 向前扫描，避免无符号偏移下溢
        for (size_t pos = hi;; pos--) {    // 从区间末尾逐字节查找
            if (editorHexMatches(pos)) { E.hexPos = pos; return 1; }    // 命中后立即定位
            if (pos == lo) break;    // 检查起点后结束循环
        }    // 结束向前扫描
    }    // 结束搜索方向分支
    return 0;    // 未找到匹配
}    // 结束区间搜索

static int editorHexSearchJump(size_t start, int forward, int inclusive) {    // 全文件循环搜索，包括跨行匹配
    if (!E.hexPatternLen || E.hexPatternLen > E.hexLen) return 0;    // 查询为空或比文件更长时无匹配
    size_t last = E.hexLen - E.hexPatternLen;    // 最后一个合法匹配起点
    if (forward) {    // 优先查找当前位置之后的结果
        if (start <= last && (inclusive || start < last) && editorHexSearchRange(start + (inclusive ? 0 : 1), last, 1)) return 1;    // 第一段向后搜索
        if (start > last) return editorHexSearchRange(0, last, 1);    // 光标位于末尾时从文件头循环
        if (!inclusive || start > 0) return editorHexSearchRange(0, inclusive ? start - 1 : start, 1);    // 搜索剩余前段，允许唯一结果循环回自身
    } else {    // 优先查找当前位置之前的结果
        if (start > 0 && editorHexSearchRange(0, start - 1 < last ? start - 1 : last, 0)) return 1;    // 第一段向前搜索
        if (start <= last) return editorHexSearchRange(start, last, 0);    // 循环至文件尾寻找剩余匹配
    }    // 结束循环搜索方向判断
    return 0;    // 全文件没有匹配
}    // 结束循环跳转

static void editorHexSearchUpdate(void) {    // 每次输入变化后重新解析并实时定位
    editorHexParseSearch();    // 更新原始字节搜索模式
    E.hexPos = E.hexSearchStart; E.hexTop = E.hexSearchTop;    // 从进入搜索的位置重新查找
    editorHexSearchJump(E.hexSearchStart, 1, 1);    // 优先查找当前位置及其后的匹配
    E.hexChanged = 1;    // 请求刷新两个数据区和搜索栏
}    // 结束实时更新

static void editorHexBeginSearch(void) {    // HEX 导航状态启动独立搜索
    memcpy(E.hexPreviousSearch, E.hexSearch, (size_t)E.hexSearchLen + 1);    // 保存已确认的旧查询
    E.hexPreviousSearchLen = E.hexSearchLen;    // 记录旧查询长度
    E.hexSearchStart = E.hexPos; E.hexSearchTop = E.hexTop;    // 保存取消时应恢复的视图
    E.hexSearchLen = 0; E.hexSearch[0] = '\0';    // 清空输入框
    E.hexEditing = 0; E.hexNibble = -1; E.leaderPending = 0;    // 确保搜索不会修改字节
    E.mode = MODE_SEARCH;    // 复用现有搜索模式及底部输入栏
    editorHexSearchUpdate();    // 移除旧高亮并请求重绘
}    // 结束进入搜索

static void editorHexSearchAppend(int ch) {    // 追加可打印的 UTF-8 查询字符
    if (ch == '\t' || !editorIsTextKey(ch)) return;    // 过滤控制键和换行
    char bytes[4];    // 保存完整码点的编码
    int n = utf8Encode(ch, bytes);    // 将码点编码为 UTF-8
    if (!n || (size_t)(E.hexSearchLen + n) >= sizeof(E.hexSearch)) return;    // 保证查询缓冲区及终止符安全
    memcpy(E.hexSearch + E.hexSearchLen, bytes, (size_t)n);    // 追加完整字符
    E.hexSearchLen += n; E.hexSearch[E.hexSearchLen] = '\0';    // 更新查询长度
    editorHexSearchUpdate();    // 输入时立即更新匹配
}    // 结束追加查询

static void editorProcessHexSearchKey(int ch) {    // 独立处理 HEX 搜索按键
    if (ch == '\x1b') {    // 取消本次搜索
        memcpy(E.hexSearch, E.hexPreviousSearch, (size_t)E.hexPreviousSearchLen + 1);    // 恢复旧查询
        E.hexSearchLen = E.hexPreviousSearchLen;    // 恢复旧查询长度
        E.hexPos = E.hexSearchStart; E.hexTop = E.hexSearchTop;    // 恢复原始光标及视图
        editorHexParseSearch();    // 恢复旧匹配高亮
        E.mode = MODE_NORMAL; E.hexChanged = 1;    // 返回 HEX 导航状态
    } else if (ch == '\r' || ch == '\n') {    // 确认搜索
        E.mode = MODE_NORMAL; E.hexChanged = 1;    // 保留查询高亮并返回导航
        if (E.hexPatternInvalid) editorSetStatusMessage(" Invalid hex pattern");    // 仅报告实际查询格式错误
        else if (E.hexPatternLen && !editorHexMatches(E.hexPos)) editorSetStatusMessage(" Pattern not found");    // 仅报告实际无结果
    } else if (ch == BACKSPACE) {    // 删除末尾完整 UTF-8 编辑单元
        int last = 0, col = 0;    // 记录最后一个编辑单元及列宽
        for (int i = 0; i < E.hexSearchLen;) {    // 遍历完整查询词
            int w, cp;    // 接收字符显示信息
            last = i;    // 保存最后一个单元起点
            i += utf8Unit(E.hexSearch + i, E.hexSearchLen - i, col, &w, &cp);    // 以完整字符前进
            col += w;    // 更新显示列
        }    // 结束字符遍历
        E.hexSearchLen = last; E.hexSearch[last] = '\0';    // 删除末尾字符
        editorHexSearchUpdate();    // 重新匹配
    } else editorHexSearchAppend(ch);    // 其他有效字符进入查询而非文件
}    // 结束 HEX 搜索按键处理

static void editorProcessHexKey(int ch) {    // HEX 模式使用独立的输入状态机
    E.hexChanged = 1;    // 本次事件可能改变字节、光标或消息
    if (E.mode == MODE_SEARCH) { editorProcessHexSearchKey(ch); return; }    // 搜索优先于导航与编辑按键
    if (E.mode == MODE_COMMAND) { editorProcessCommandKey(ch); return; }    // 复用原有命令输入和安全保存
    if (ch == '\x1b') { E.hexEditing = 0; E.hexNibble = -1; E.leaderPending = 0; return; }    // Esc 返回 HEX 导航并取消未完成字节
    if (ch == ':') { E.hexEditing = 0; E.hexNibble = -1; E.leaderPending = 0; editorResetCommand(); E.mode = MODE_COMMAND; return; }    // 进入命令模式
    size_t cols = (size_t)editorHexColumns();    // 每行的原始字节数
    if (ch == ARROW_LEFT) { editorHexMove(1, 0); return; }    // 向左移动一个字节
    if (ch == ARROW_RIGHT) { editorHexMove(1, 1); return; }    // 向右移动一个字节
    if (ch == ARROW_UP) { editorHexMove(cols, 0); return; }    // 向上移动一行
    if (ch == ARROW_DOWN) { editorHexMove(cols, 1); return; }    // 向下移动一行
    if (ch == PAGE_UP || ch == PAGE_DOWN) { editorHexMove(cols * (size_t)(editorHexHeight() > 0 ? editorHexHeight() : 1), ch == PAGE_DOWN); return; }    // 按窗口高度翻页
    if (ch == MOUSE_UP || ch == MOUSE_DOWN) { if (editorHexHeight() > 0) editorHexWheel(ch == MOUSE_DOWN); return; }    // 滚轮保持光标可见
    if (ch == MOUSE_CLICK) {    // 鼠标点击定位到 HEX 或 ASCII 字节
        if (!screenChanged && G.mousey >= 3 && G.mousey <= G.screenrows + 1) {    // 忽略旧布局、固定标题及状态栏点击
            size_t row = E.hexTop + (size_t)(G.mousey - 3);    // 计算点击的字节行
            int x = G.mousex - 1 - editorHexPrefix();    // 扣除偏移地址列
            int byte = x >= 0 && x < (int)(3 * cols) ? x / 3 : -1;    // 计算 HEX 字节列
            if (G.screencols >= editorHexPrefix() + (int)(4 * cols) + 2 && x > (int)(3 * cols) && x <= (int)(4 * cols)) byte = x - (int)(3 * cols) - 1;    // ASCII 区点击对应同一个字节
            if (byte >= 0 && row <= E.hexLen / cols) {    // 确保点击落在实际行
                size_t base = row * cols;    // 计算行起始字节
                E.hexPos = base + ((size_t)byte > E.hexLen - base ? E.hexLen - base : (size_t)byte);    // 限制点击位置到 EOF
                E.hexNibble = -1;    // 取消未完成的字节输入
            }    // 结束有效点击处理
        }    // 结束鼠标区域判断
        return;    // 鼠标事件不作为编辑字符
    }    // 结束鼠标处理
    if (E.hexEditing) {    // 编辑状态只接受十六进制数字
        if (ch == BACKSPACE) { E.hexNibble = -1; return; }    // 退格取消未提交的高四位
        int digit = editorHexDigit(ch);    // 检查输入是否为合法 HEX 数字
        if (digit < 0) return;    // 拒绝其他字符
        if (E.hexNibble < 0) { E.hexNibble = digit; return; }    // 第一位只预览，不修改文件内容
        unsigned char value = (unsigned char)((E.hexNibble << 4) | digit);    // 两位输入组成完整字节
        if (E.hexPos == E.hexLen) {    // 光标位于 EOF 时追加新字节
            if (E.hexLen >= SIZE_MAX - 1) { E.hexNibble = -1; editorSetStatusMessage(" File too large"); return; }    // 防止长度溢出
            editorHexReserve(E.hexLen + 1);    // 确保追加空间充足
            E.hexData[E.hexPos] = value; E.hexLen++; E.dirty = 1;    // 追加真实字节并标记修改
        } else if (E.hexData[E.hexPos] != value) { E.hexData[E.hexPos] = value; E.dirty = 1; }    // 覆盖现有字节，仅内容变化才标记修改
        E.hexPos++; E.hexNibble = -1;    // 自动前进到下一字节
        return;    // 完成当前字节编辑
    }    // 结束 HEX 编辑状态
    if (E.leaderPending) {    // 支持已有的空格前缀快捷键
        E.leaderPending = 0;    // 消费前缀状态
        if (ch == 'w') { editorSave(); return; }    // 安全保存原始字节
        if (ch == 'q') { editorQuit(0); return; }    // 保留未保存退出保护
    }    // 结束空格组合键处理
    if (ch == ' ') { E.leaderPending = 1; return; }    // 等待保存或退出按键
    if (ch == '/') { editorHexBeginSearch(); return; }    // HEX 导航状态进入实时搜索
    if (ch == 'n' || ch == 'N') {    // 在确认的字节匹配之间循环跳转
        if (E.hexPatternLen && !editorHexSearchJump(E.hexPos, ch == 'n', 0)) editorSetStatusMessage(" Pattern not found");    // 无匹配时保持原位
        return;    // 搜索跳转不修改文件
    }    // 结束匹配导航
    if (ch == 'i') { E.hexEditing = 1; return; }    // 开启字节覆盖模式
    if ((ch == 'x' || ch == DEL_KEY) && E.hexPos < E.hexLen) {    // 导航状态删除当前字节
        memmove(E.hexData + E.hexPos, E.hexData + E.hexPos + 1, E.hexLen - E.hexPos - 1);    // 将后续字节向前移动
        E.hexLen--; E.dirty = 1;    // 更新原始文件长度和修改标记
        return;    // 删除后保持当前位置
    }    // 结束字节删除
}    // 结束十六进制按键处理

static void editorActivateBuffer(size_t index) {    // 常量时间切换活动缓冲区
    if (index >= bufferCount) return;    // 忽略过期索引
    if (activeIndex != index) {    // 仅在目标不同时切换
        E.leaderPending = 0;    // 不让组合键跨文件生效
        activeIndex = index; activeBuffer = buffers[index];    // 仅切换指针，不复制内容
        screenChanged = 1;    // 失效上一个缓冲区的终端绘制缓存
    }
    editorEnsureTabVisible();    // 显示活动标签
    tabDirty = 1;    // 重绘标签栏
}

static void editorTabMouse(int ch) {    // 处理标签栏鼠标操作
    if (screenChanged || !tabDrawCount) return;    // 避免使用尚未更新的标签命中范围
    if (ch == MOUSE_UP || ch == MOUSE_DOWN) {    // 鼠标滚轮浏览隐藏标签
        if (ch == MOUSE_UP && tabFirst) { tabFirst--; tabDirty = 1; }    // 向左滚动
        if (ch == MOUSE_DOWN && editorTabFitEnd(tabFirst) < bufferCount) { tabFirst++; tabDirty = 1; }    // 向右滚动
        return;    // 滚轮不会修改文件光标
    }
    if (ch != MOUSE_CLICK || G.mousex < 1 || G.mousex > G.screencols || tabDirty) return;    // 仅响应左键点击
    if (G.mousex == 1) { if (tabFirst) { tabFirst--; tabDirty = 1; } return; }    // 左箭头
    if (G.mousex == tabRightColumn) {    // 右箭头所在列由实际标签宽度决定
        if (tabFirst + tabDrawCount < bufferCount) { tabFirst++; tabDirty = 1; }    // 显示后续标签
        return;    // 不改变活动文件
    }
    int column = 2;    // 第一个标签的实际起始列
    for (size_t i = tabDrawFirst; i < tabDrawFirst + tabDrawCount; i++) {    // 遍历已绘制的可见标签
        int width = editorTabWidth(i);    // 计算该标签的实际显示宽度
        if (G.mousex >= column && G.mousex < column + width) {    // 检查鼠标是否落在当前标签范围内
            if (G.mousex == column + width - 2) editorCloseBuffer(i, 0);    // 点击关闭符号执行安全关闭
            else editorActivateBuffer(i);    // 点击标签其他区域切换缓冲区
            return;    // 已完成本次鼠标操作
        }
        column += width;    // 移动到下一个标签起始列
    }
}

static void editorProcessKeypress(int ch) {    // 处理已读取的完整 Unicode 按键或鼠标事件
    if (ch == PASTE_BEGIN) { pasteActive = 1; pasteCR = 0; return; }    // 开始粘贴，禁止将文本误认为命令
    if (ch == PASTE_END) { pasteActive = 0; pasteCR = 0; return; }
    if (!pasteActive && G.mousey == 1 && (ch == MOUSE_CLICK || ch == MOUSE_UP || ch == MOUSE_DOWN)) { editorTabMouse(ch); return; }    // 标签栏事件优先于文件编辑模式
    if (pasteActive && E.mode == MODE_COMMAND) { editorCommandAppend(ch); return; }    // 粘贴路径不执行命令    // 粘贴结束，恢复正常按键处理
    if (E.hexView) {    // HEX 中仅搜索输入允许粘贴，禁止粘贴触发编辑或命令
        if (!pasteActive) editorProcessHexKey(ch);    // 正常处理键盘和鼠标事件
        else if (E.mode == MODE_SEARCH) editorHexSearchAppend(ch);    // 粘贴内容只作为查询字符处理
        return;    // 不进入普通文本处理逻辑
    }    // 结束 HEX 事件分派
    if (pasteActive) {    // 粘贴时按当前模式分派，不执行快捷键
        if (E.mode == MODE_SEARCH) { editorSearchAppend(ch); return; }    // 搜索模式允许粘贴单行 Unicode 查询词
        if (E.mode != MODE_INSERT) return;    // 普通模式和命令模式不执行粘贴内容
        if (ch == '\r' || ch == '\n') {    // 处理不同平台的换行形式
            if (ch != '\n' || !pasteCR) editorInsertNewline();    // CRLF 只产生一个换行
            pasteCR = ch == '\r';    // 记录前一字符是否为 CR
        } else {    // 处理非换行数据
            pasteCR = 0;    // 清除上一字符的 CR 标记
            if (editorIsTextKey(ch)) editorInsertChar(ch, 0);    // 粘贴保留原始括号，不重复补全
        }    // 结束粘贴字符处理
        return;    // 不执行普通按键绑定
    }    // 结束粘贴事件处理
    if (E.mode == MODE_SEARCH) {    // 搜索模式拥有独立的输入处理逻辑
        editorProcessSearchKey(ch);    // 处理搜索输入、确认及取消
        return;    // 不执行正文编辑或普通模式快捷键
    }    // 结束搜索模式分派
    if (E.mode == MODE_COMMAND) {    // 命令模式拥有独立的输入处理逻辑
        editorProcessCommandKey(ch);    // 所有按键优先交给命令输入函数
        return;    // 不再进入正文编辑及导航分支
    }    // 结束命令模式分派
    if (E.mode == MODE_NORMAL) {    // 空格前缀仅在普通模式下生效
        if (E.leaderPending) {    // 已经收到空格，等待下一个按键
            E.leaderPending = 0;    // 无论后续按键是什么，都结束本次前缀状态
            if (ch == 'w') {    // 空格后按小写 w 保存文件
                editorSave();    // 复用原有的安全保存函数
                return;    // 保存后保持普通模式
            }    // 结束保存快捷键判断
            if (ch == 'q') { editorQuit(0); return; }    // 空格 q 同样保护未保存文本    // 空格后按小写 q 正常退出并恢复终端
        }    // 结束前缀组合键处理，其他按键继续原有逻辑
        if (ch == ' ') {    // 普通模式按空格开启新的前缀组合
            E.leaderPending = 1;    // 等待用户输入 w 或 q，不写入正文
            return;    // 本次按键只改变前缀状态
        }    // 结束空格前缀判断
    }    // 结束普通模式前缀处理
    if (!E.filename && ch != ':' && ch != '\x1b') {    // 空工作区仅允许命令及退出组合键
        if (ch == 'i' || ch == 'a' || ch == '/') editorSetStatusMessage(" No file: :edit <file>");    // 防止未命名内容无法安全保存
        return;    // 不编辑空工作区
    }
    if (E.mode == MODE_NORMAL && ch == '/') { editorBeginSearch(); return; }    // 普通模式按斜杠启动实时搜索
    if (E.mode == MODE_NORMAL && (ch == 'n' || ch == 'N')) {    // 普通模式在确认的搜索结果之间循环跳转
        if (E.searchLen) {    // 非空查询才允许跳转
            int y = E.cy, x = E.cx;    // 默认从当前正文光标位置出发
            if (!E.syntaxDirty && E.matchY == y && y < E.numrows && E.matchX >= 0 && E.cx == editorRowRxToCx(&E.row[y], editorRowCxToRx(&E.row[y], E.matchX))) x = E.matchX;    // 若仍位于当前匹配，则从准确的匹配字节偏移跳转
            if (!editorSearchJump(y, x, ch == 'n' ? 1 : -1, 0)) editorSetStatusMessage(" Pattern not found");    // 选择下一或上一匹配，无结果时提示
        }    // 结束非空搜索判断
        return;    // 不将导航命令写入正文
    }    // 结束搜索导航处理
    if (E.mode == MODE_NORMAL && ch == ':') {    // 只有普通模式下按冒号才进入命令模式
        editorResetCommand();    // 每次进入命令模式时从空命令开始
        E.mode = MODE_COMMAND;    // 切换模式，下一帧显示冒号及底部竖线光标
        return;    // 不将冒号写入正文
    }    // 结束冒号模式切换
    if (ch == '\x1b') {    // 普通或插入模式按 ESC 返回普通模式
        E.mode = MODE_NORMAL;    // 切换模式，不改变文本及当前 UTF-8 光标位置
        return;    // 不将 ESC 控制字符写入文本
    }    // 结束 ESC 模式切换
    if (E.mode == MODE_NORMAL && ch == 'x') { editorDeleteCurrentChar(); return; }    // 普通模式删除光标所在的单个字符
    if (E.mode == MODE_NORMAL && (ch == 'i' || ch == 'a')) {    // 普通模式在光标前或光标后进入插入模式
        if (ch == 'a' && E.cy < E.numrows && E.cx < E.row[E.cy].size) editorMoveCursor(ARROW_RIGHT);    // a 越过当前完整字符，但不跨越行尾
        E.mode = MODE_INSERT;    // 切换为允许编辑的模式，下一帧更新状态栏和光标
        return;    // 模式切换命令本身不写入文件
    }    // 结束 i/a 模式切换

    switch (ch) {    // 按照按键类型分派处理逻辑
        case -1:    // 读取超时时不修改文本
            break;    // 结束本次超时处理
        case '\n':    // 粘贴文本中的 LF 同样表示换行
        case '\r':    // 回车键表示插入换行
            if (E.mode == MODE_INSERT) editorInsertNewline();    // 仅插入模式允许拆分文本
            break;    // 结束回车处理
        case BACKSPACE:    // 处理向后删除键
            if (E.mode == MODE_INSERT) editorDelChar();    // 仅插入模式允许向后删除完整单元
            break;    // 结束退格处理
        case DEL_KEY:    // 处理向前删除键
            // 只有光标右侧存在字符或换行符时才执行向前删除
            if (E.mode == MODE_INSERT && E.cy < E.numrows &&    // 仅插入模式且位于真实文本行内时允许删除
                (E.cx < E.row[E.cy].size || E.row[E.cy].eol != EOL_NONE)) {    // 确认右侧存在字符或真实换行符
                editorMoveCursor(ARROW_RIGHT);    // 先移动到右侧单元之后
                editorDelChar();    // 再向后删除该完整单元
            }    // 结束当前代码块
            break;    // 结束向前删除处理
        case MOUSE_CLICK:    // 鼠标左键按下
            if (!screenChanged) editorMouseClick();    // 窗口尺寸刚变化时忽略旧布局的鼠标点击
            break;    // 结束鼠标点击处理
        case MOUSE_UP:    // 滚轮向上
        case MOUSE_DOWN:    // 滚轮向下
            editorMouseScroll(ch);    // 每个滚轮事件更新逻辑视图，由主循环合并显示
            break;    // 结束鼠标滚轮处理
        case PAGE_UP:    // 向上翻页键
        case PAGE_DOWN:    // 向下翻页键
            {    // 建立翻页局部变量作用域
                if (G.screenrows <= 0 || G.screencols <= 0) break;    // 窗口过小时不执行翻页
                int target = E.cy < E.numrows ? editorRowCxToRx(&E.row[E.cy], E.cx) : 0; // 记录翻页前的显示列
                int last = editorLastRow();    // 复用文件末尾行的统一计算规则
                if (ch == PAGE_UP) E.cy = E.rowoff > G.screenrows ? E.rowoff - G.screenrows : 0; // 向上翻一屏
                else {                        // 向下翻页时限制在文件末尾
                    int distance = G.screenrows - 1; // 从当前屏幕底部继续翻页
                    E.cy = distance > last - E.rowoff ? last : E.rowoff + distance; // 先定位到当前屏幕底部
                    E.cy += G.screenrows > last - E.cy ? last - E.cy : G.screenrows; // 再向下移动一屏
                }    // 结束当前代码块
                E.cx = E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], target) : 0; // 保持合法 UTF-8 边界
            }    // 结束当前代码块
            break;    // 结束翻页处理
        case ARROW_UP:    // 上方向键
        case ARROW_DOWN:    // 下方向键
        case ARROW_LEFT:    // 左方向键
        case ARROW_RIGHT:    // 右方向键
            editorMoveCursor(ch);    // 调用统一的 UTF-8 光标移动函数
            break;    // 结束方向键处理
        default:    // 其他键仅在插入模式下进入字符输入分支
            // 不将未处理的控制键写入文本
            if (E.mode == MODE_INSERT && editorIsTextKey(ch)) editorInsertChar(ch, 1);    // 插入模式接受合法文本输入，并自动补齐左括号
            break;    // 结束普通字符处理
    }    // 结束当前代码块
}    // 结束当前函数

// 初始化 --------------------------------------------------------------------

// 初始化编辑器属性
static void editorFreeBuffer(void) {    // 释放当前缓冲区拥有的全部资源
    editorFreeSyntax();    // 先释放语法树和每行高亮
    for (int i = 0; i < E.numrows; i++) editorFreeRow(&E.row[i]);    // 释放文本行内容
    free(E.row); free(E.hexData); free(E.filename); free(E.canonicalPath);    // 释放行数组、字节数据及路径
    memset(&E, 0, sizeof(E));    // 防止重复清理悬空指针
}

static void editorFreeAllBuffers(void) {    // 进程退出时逐个释放缓冲区
    for (size_t i = 0; i < bufferCount; i++) {    // 遍历全部缓冲区
        activeBuffer = buffers[i];    // 复用当前缓冲区释放函数
        editorFreeBuffer();    // 释放内部资源
        free(activeBuffer);    // 释放独立状态对象
    }
    free(buffers); buffers = NULL; bufferCount = bufferCapacity = 0;    // 释放缓冲区指针数组
    activeBuffer = &initialBuffer;    // 避免退出期间引用已释放对象
}

static void initEditor(void) {    // 初始化文件独立状态
    E.mode = MODE_NORMAL;    // 默认普通模式
    E.hexNibble = -1;    // 尚未输入高四位
    E.matchY = E.matchX = -1;    // 没有当前搜索匹配
    editorResetCommand();    // 初始化命令状态
    E.eol = EOL_LF;    // 新文本默认使用LF
    E.syntaxDirty = 1;    // 首次绘制更新文本缓存
}

static int editorEditPath(const char *name) {    // 打开、新建或激活已有文件
    char *canonical = realpath(name, NULL);    // 解析现有路径的规范名称
    if (!canonical && errno == ENOENT) canonical = editorNewFilePath(name);    // 验证新文件的路径
    if (!canonical) { editorSetStatusMessage(" Open failed: %s", strerror(errno)); return -1; }    // 路径无效时保留当前文件
    for (size_t i = 0; i < bufferCount; i++) {    // 避免重复打开同一路径
        if (!strcmp(buffers[i]->canonicalPath, canonical)) {    // 识别相对路径、绝对路径及符号链接别名
            free(canonical); editorActivateBuffer(i); return 0;    // 直接复用已有内存缓冲区
        }
    }
    if (bufferCount == bufferCapacity) {    // 按需扩展指针数组
        if (bufferCount >= SIZE_MAX / sizeof(*buffers) - 1) { free(canonical); editorSetStatusMessage(" Too many buffers"); return -1; }    // 防止乘法溢出
        size_t capacity = editorGrowCapacity(bufferCapacity, bufferCount + 1);    // 几何扩容
        if (capacity > SIZE_MAX / sizeof(*buffers)) capacity = bufferCount + 1;    // 保证分配大小合法
        buffers = xrealloc(buffers, capacity * sizeof(*buffers)); bufferCapacity = capacity;    // 更新缓冲区列表
    }
    editorConfig *previous = activeBuffer;    // 失败时恢复旧活动文件
    editorConfig *candidate = xmalloc(sizeof(*candidate));    // 为新文件分配独立状态
    memset(candidate, 0, sizeof(*candidate));    // 初始化全部成员
    activeBuffer = candidate; initEditor();    // 使原有文件读取函数操作新缓冲区
    E.canonicalPath = canonical;    // 转移规范路径所有权
    if (editorOpen(name) < 0) {    // 读取错误不能关闭现有文件
        int error = errno;    // 保存错误原因
        editorFreeBuffer(); free(candidate); activeBuffer = previous;    // 释放失败的候选文件并恢复活动指针
        editorSetStatusMessage(" Open failed: %s", strerror(error));    // 在原缓冲区显示错误
        return -1;    // 不向标签栏添加失败的文件
    }
    if (previous != &initialBuffer) previous->leaderPending = 0;    // 切换时取消旧文件未完成的组合键
    buffers[bufferCount] = candidate;    // 将新文件加入标签列表
    activeIndex = bufferCount++;    // 激活新缓冲区
    editorInitTreeSitter();    // 初始化当前文件的语法解析器
    screenChanged = tabDirty = 1;    // 重新绘制新文件及标签栏
    editorEnsureTabVisible();    // 将新标签滚动到可见范围
    return 0;    // 成功打开或创建缓冲区
}

static int editorEditBuffer(const char *name) {    // 支持常用的主目录路径简写
    if (name[0] != '~' || name[1] != '/') return editorEditPath(name);    // 普通路径无需转换
    const char *home = getenv("HOME");    // 获取当前用户的主目录
    if (!home || !*home) { editorSetStatusMessage(" Open failed: HOME is not set"); return -1; }    // 无主目录时不猜测路径
    size_t n = strlen(home), m = strlen(name + 1);    // 计算拼接所需的字节数
    if (m >= SIZE_MAX - n) { editorSetStatusMessage(" Open failed: path too long"); return -1; }    // 防止长度溢出
    char *path = xmalloc(n + m + 1);    // 分配展开后的完整路径
    memcpy(path, home, n); memcpy(path + n, name + 1, m + 1);    // 拼接主目录及相对后缀
    int result = editorEditPath(path);    // 使用正常文件打开逻辑
    free(path);    // 释放临时路径
    return result;    // 传递打开结果
}

static void editorCloseBuffer(size_t index, int force) {    // 关闭指定文件并保护未保存内容
    if (index >= bufferCount) { editorSetStatusMessage(" No buffer to close"); return; }    // 空工作区没有可关闭缓冲区
    editorConfig *target = buffers[index];    // 找到需要关闭的缓冲区
    if (target->dirty && !force) {    // 安全关闭不允许丢失修改
        if (index != activeIndex) editorActivateBuffer(index);    // 激活未保存的目标，便于保存或强制关闭
        E.mode = MODE_NORMAL; E.hexEditing = 0; E.hexNibble = -1; E.leaderPending = 0;    // 返回导航状态以显示安全提示
        editorResetCommand();    // 不保留已被关闭操作打断的命令
        editorSetStatusMessage(" Unsaved changes: :write or :close!");    // 提示安全关闭方法
        return;    // 保留文件内容和标签
    }
    if (bufferCount == 1) {    // 关闭最后一个文件后保留空工作区
        activeBuffer = target; editorFreeBuffer(); free(target);    // 释放最后一个文件的全部资源
        bufferCount = activeIndex = tabFirst = 0;    // 重置缓冲区与标签索引
        activeBuffer = &initialBuffer; memset(&E, 0, sizeof(E)); initEditor();    // 回到可执行edit命令的空工作区
        screenChanged = tabDirty = 1;    // 清除原有内容和标签
        return;    // 只有quit命令才退出程序
    }
    editorConfig *previous = activeBuffer;    // 保存未关闭的活动文件指针
    activeBuffer = target; editorFreeBuffer(); free(target);    // 释放目标缓冲区及语法资源
    memmove(buffers + index, buffers + index + 1, (bufferCount - index - 1) * sizeof(*buffers));    // 压缩指针列表
    bufferCount--;    // 更新缓冲区数量
    if (index == activeIndex) {    // 当前文件被关闭
        if (activeIndex >= bufferCount) activeIndex = bufferCount - 1;    // 优先选右侧，其次左侧文件
        activeBuffer = buffers[activeIndex];    // 激活邻近缓冲区
        screenChanged = 1;    // 刷新整个文件视图
    } else {    // 关闭非活动文件时保持原文件
        if (index < activeIndex) activeIndex--;    // 修正移动后的活动索引
        activeBuffer = previous;    // 恢复原活动指针
    }
    if (tabFirst >= bufferCount) tabFirst = bufferCount - 1;    // 修正标签滚动范围
    editorEnsureTabVisible(); tabDirty = 1;    // 更新标签栏
}

int main(int argc, char *argv[]) {    // 程序入口，接收命令行参数
    // 支持启动时一次打开多个文件，或不带文件进入空工作区

    // 使用系统 UTF-8 locale；如果环境为 C/POSIX，尝试常见 UTF-8 locale
    setlocale(LC_CTYPE, "");                   // 优先采用用户终端的字符环境
    if (wcwidth((wchar_t)0x4e2d) != 2) {       // 验证常用汉字是否具有正确列宽
        if (!setlocale(LC_CTYPE, "C.UTF-8")) setlocale(LC_CTYPE, "en_US.UTF-8"); // 尝试 Linux/macOS 常见 UTF-8 环境
    }    // 结束当前代码块
    if (wcwidth((wchar_t)0x4e2d) != 2) {       // 无合适字符环境时不继续错误渲染
        fprintf(stderr, "需要可用的 UTF-8 locale\n"); // 提示用户配置终端字符环境
        return EXIT_FAILURE;                  // 在进入 Raw Mode 前安全退出
    }    // 结束当前代码块
    editorInstallSignals();    // 在进入 Raw Mode 前安装退出处理
    enableRawMode();    // 进入 Raw Mode，直接接收终端字节输入
    initEditor();    // 初始化启动占位缓冲区
    for (int i = 0; i < 2; i++) G.resourceUsage[i] = -1;    // 系统资源数据首次采样前不可用
    G.batteryIcon = "BAT";    // 初始化共享电池图标
    if (atexit(editorFreeAllBuffers) != 0) { errno = ENOMEM; die("atexit buffers"); }    // 注册统一缓冲区清理
    editorUpdateWindowSize();    // 获取标签栏所需的窗口尺寸
    char startupError[sizeof(E.statusmsg)] = "";    // 保留启动期间最后一个打开错误
    for (int i = 1; i < argc; i++) {    // 依次打开命令行参数中的文件
        if (editorEditBuffer(argv[i]) < 0) snprintf(startupError, sizeof(startupError), "%s", E.statusmsg);    // 其余文件仍可继续打开
    }
    if (bufferCount) editorActivateBuffer(0);    // 默认显示第一个成功打开的文件
    if (*startupError) editorSetStatusMessage("%s", startupError);    // 在当前工作区报告失败原因

    editorRefreshScreen();    // 启动时立即绘制第一帧
    int64_t nextFrame = editorNowMs() + FRAME_INTERVAL_MS;    // 记录下一次允许绘制的最早时间
    int pendingFrame = 0;    // 标记是否存在尚未提交显示的输入变化
    while (!stopSignal) {    // 进入以输入事件和帧时间驱动的主循环
        int64_t now = editorNowMs();    // 取得当前单调时钟时间
        int timeout = INPUT_IDLE_MS;    // 空闲时最多等待一百毫秒，以检查尺寸和消息过期
        if (pendingFrame) timeout = now < nextFrame ? (int)(nextFrame - now) : 0;    // 有待绘制变化时等待到下一帧
        int64_t statusWake = nextStatusSample > nextFrame ? nextStatusSample : nextFrame;    // 系统采样到期时唤醒事件循环，但不突破屏幕帧率上限
        if (statusWake <= now) timeout = 0;    // 系统采样已到期，立即处理本轮刷新
        else if (statusWake - now < timeout) timeout = (int)(statusWake - now);    // 避免空闲等待越过下一次系统采样期限
        if (inputPos < inputLen) timeout = 0;    // 已有缓存输入时无需再次等待终端
        struct pollfd fd = {STDIN_FILENO, POLLIN, 0};    // 监听终端是否有可读取的输入
        int ready = poll(&fd, 1, timeout);    // 等待输入或刷新期限，空闲时不占用 CPU 忙等
        if (stopSignal) break;    // 被终止信号唤醒后停止处理输入
        if (ready < 0 && errno != EINTR) die("等待终端输入失败");    // 除信号中断外的错误均安全退出
        if (ready > 0 && (fd.revents & (POLLERR | POLLNVAL | POLLHUP))) break;    // 终端断开时退出并恢复终端属性
        if (editorUpdateWindowSize()) pendingFrame = 1;    // 缩放时安排一帧完整重绘
        if (G.screenrows > 0 && G.screencols > 0 && screenChanged) editorScroll();    // 先按新尺寸校正偏移再处理输入
        int64_t batchEnd = editorNowMs() + FRAME_INTERVAL_MS / 2;    // 限制每批输入处理时间，避免高频滚轮长时间阻塞绘制
        for (int i = 0; i < INPUT_BATCH_MAX && !stopSignal; i++) {    // 合并多个已经到达的键盘和鼠标事件
            int key = editorReadKey();    // 非阻塞读取完整的 Unicode 或终端事件
            if (key != -1) {    // 只有完整事件才更新编辑器状态
                editorProcessKeypress(key);    // 逐个处理事件，保持键盘和鼠标的输入顺序
                if (G.screenrows > 0 && G.screencols > 0) editorScroll();    // 每次处理后校正视图，使下一事件使用正确位置
                pendingFrame = 1;    // 将所有连续事件的画面变化合并到下一帧
            } else if (inputPos == inputLen) break;    // 没有更多缓存输入时结束本批，残缺序列留待下次
            if (editorNowMs() >= batchEnd) break;    // 到达处理预算时将剩余输入留给下一轮
        }    // 结束本批输入事件处理
        now = editorNowMs();    // 重新获取时间，判断是否达到刷新期限
        if (now >= nextFrame) {    // 每隔约十六毫秒最多提交一帧
            editorRefreshScreen();    // 按需刷新；无变化时立即返回且不写终端
            nextFrame = editorNowMs() + FRAME_INTERVAL_MS;    // 从当前帧完成后安排下一次允许刷新时间
            pendingFrame = 0;    // 本批事件的显示更新已经处理
        }    // 结束帧调度
    }    // 结束主事件循环

    return stopSignal ? 128 + (int)stopSignal : 0;    // 主循环正常不会结束，保留成功返回值
}    // 结束当前函数
