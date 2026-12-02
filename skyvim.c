#if defined(__APPLE__)
#define _DARWIN_C_SOURCE
#elif defined(__linux__)
#define _GNU_SOURCE
#else
#define _POSIX_C_SOURCE 200809L
#endif

#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <ctype.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <locale.h>
#include <wchar.h>
#include <signal.h>
#include <poll.h>
#include <spawn.h>
#include <sys/wait.h>
#include <tree_sitter/api.h>
#if defined(__APPLE__)
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/ps/IOPowerSources.h>
#include <IOKit/ps/IOPSKeys.h>
#include <mach/mach.h>
#include <sys/sysctl.h>
#include <sys/event.h>
#include <copyfile.h>
#include <IOKit/IOKitLib.h>
#elif defined(__linux__)
#include <sys/xattr.h>
#include <sys/inotify.h>
#include <glob.h>
#endif

extern const TSLanguage *tree_sitter_c(void);
extern const TSLanguage *tree_sitter_nasm(void);
extern const TSLanguage *tree_sitter_markdown(void);
extern const TSLanguage *tree_sitter_markdown_inline(void);

#ifndef INDENT_GUIDES
#define INDENT_GUIDES 1
#endif
#ifndef INDENT_ANIMATION_MS
#define INDENT_ANIMATION_MS 220
#endif
#if INDENT_ANIMATION_MS < 0
#error "INDENT_ANIMATION_MS must be nonnegative"
#endif
#define SYNTAX_MARGIN 12
#define TAB_STOP 4
#define MOUSE_SCROLL_LINES 1
#define FRAME_INTERVAL_MS 16
#define GUIDE_FRAME_INTERVAL_MS 8
#define GUIDE_GRADIENT_PERIOD 24
#define GUIDE_PHASES 4
#define INPUT_BATCH_MAX 256
#define CLIPBOARD_TIMEOUT_MS 300
#define BATTERY_RESCAN_MS 10000
#define STATUS_INTERVAL_MS 1000
#define FILE_CHECK_INTERVAL_MS 1000
#define FILE_WATCH_FALLBACK_MS 5000
#ifndef NERD_BATTERY_ICONS
#define NERD_BATTERY_ICONS 1
#endif
#ifndef NERD_BATTERY_ICON_WIDTH
#define NERD_BATTERY_ICON_WIDTH 1
#endif
#if NERD_BATTERY_ICON_WIDTH != 1 && NERD_BATTERY_ICON_WIDTH != 2
#error "NERD_BATTERY_ICON_WIDTH must be 1 or 2"
#endif
#ifndef NERD_FILE_ICONS
#define NERD_FILE_ICONS 1
#endif
#ifndef NERD_FILE_ICON_WIDTH
#define NERD_FILE_ICON_WIDTH NERD_BATTERY_ICON_WIDTH
#endif
#if NERD_FILE_ICON_WIDTH != 1 && NERD_FILE_ICON_WIDTH != 2
#error "NERD_FILE_ICON_WIDTH must be 1 or 2"
#endif
#ifndef NERD_MARKDOWN_ICONS
#define NERD_MARKDOWN_ICONS NERD_FILE_ICONS
#endif
#ifndef NERD_STATUS_ICONS
#define NERD_STATUS_ICONS 1
#endif
#ifndef NERD_STATUS_ICON_WIDTH
#define NERD_STATUS_ICON_WIDTH NERD_FILE_ICON_WIDTH
#endif
#if NERD_STATUS_ICON_WIDTH != 1 && NERD_STATUS_ICON_WIDTH != 2
#error "NERD_STATUS_ICON_WIDTH must be 1 or 2"
#endif
#define ESC_TIMEOUT_MS 100
#define SYNTAX_MAX_BYTES (4u * 1024u * 1024u)

#define MOCHA_TEXT "\x1b[38;2;205;214;244m"
#define MOCHA_SUBTEXT "\x1b[38;2;166;173;200m"
#define MOCHA_OVERLAY "\x1b[38;2;127;132;156m"
#define MOCHA_MAUVE "\x1b[38;2;203;166;247m"
#define MOCHA_LAVENDER "\x1b[38;2;180;190;254m"
#define MOCHA_GREEN "\x1b[38;2;166;227;161m"
#define MOCHA_PEACH "\x1b[38;2;250;179;135m"
#define MOCHA_YELLOW "\x1b[38;2;249;226;175m"
#define MOCHA_BLUE "\x1b[38;2;137;180;250m"
#define MOCHA_PINK "\x1b[38;2;245;194;231m"
#define MOCHA_TEAL "\x1b[38;2;148;226;213m"
#define MOCHA_SKY "\x1b[38;2;137;220;235m"
#define MOCHA_RED "\x1b[38;2;243;139;168m"
#define MOCHA_DARK "\x1b[38;2;17;17;27m"
#define MOCHA_BASE_BG "\x1b[48;2;30;30;46m"
#define MOCHA_MANTLE_BG "\x1b[48;2;24;24;37m"
#define MOCHA_SURFACE_BG "\x1b[48;2;49;50;68m"
#define MOCHA_SEARCH_BG "\x1b[48;2;249;226;175m"
#define MOCHA_CURRENT_MATCH_BG "\x1b[48;2;250;179;135m"
#define MOCHA_MAUVE_BG "\x1b[48;2;203;166;247m"
#define MOCHA_GREEN_BG "\x1b[48;2;166;227;161m"
#define MOCHA_BLUE_BG "\x1b[48;2;137;180;250m"
#define MOCHA_RESOURCE_BG "\x1b[48;2;43;63;76m"
#define MOCHA_ENERGY_BG "\x1b[48;2;48;66;57m"
#define MOCHA_VISUAL_BG "\x1b[48;2;88;91;112m"
#define MOCHA_FILE_INFO_BG "\x1b[48;2;59;53;78m"
#define MOCHA_EDITOR_STYLE "\x1b[0m" MOCHA_BASE_BG MOCHA_TEXT

enum editorKey {
    BACKSPACE = 127,
    ARROW_LEFT = 0x110000,
    ARROW_RIGHT,
    ARROW_UP,
    ARROW_DOWN,
    DEL_KEY,
    PAGE_UP,
    PAGE_DOWN,
    MOUSE_CLICK,
    MOUSE_DRAG,
    MOUSE_RELEASE,
    MOUSE_UP,
    MOUSE_DOWN,
    PASTE_BEGIN,
    PASTE_END
};

enum editorMode {
    MODE_NORMAL = 0,
    MODE_INSERT,
    MODE_COMMAND,
    MODE_SEARCH,
    MODE_VISUAL
};

enum editorEol {
    EOL_NONE,
    EOL_LF,
    EOL_CRLF
};

enum syntaxLanguage {
    SYNTAX_NONE,
    SYNTAX_C,
    SYNTAX_NASM,
    SYNTAX_MARKDOWN
};

enum editorHighlight {
    HL_NORMAL = 0,
    HL_OPERATOR,
    HL_PROPERTY,
    HL_KEYWORD,
    HL_TYPE,
    HL_CONSTANT,
    HL_FUNCTION,
    HL_PREPROCESSOR,
    HL_NUMBER,
    HL_BRACKET,
    HL_STRING,
    HL_COMMENT,
    HL_RAINBOW_0,
    HL_RAINBOW_1,
    HL_RAINBOW_2,
    HL_RAINBOW_3,
    HL_RAINBOW_4,
    HL_RAINBOW_5,
    HL_RAINBOW_COUNT,
    HL_MD_QUOTE = HL_RAINBOW_COUNT,
    HL_MD_HEADING,
    HL_MD_MARKER,
    HL_MD_EMPHASIS,
    HL_MD_STRONG,
    HL_MD_STRIKE,
    HL_MD_LINK,
    HL_MD_CODE,
    HL_MD_FENCE
};

enum editorEncoding {
    ENCODING_ASCII = 0,
    ENCODING_UTF8,
    ENCODING_INVALID,
    ENCODING_COUNT
};

typedef struct columnCheckpoint { int cx, rx; } columnCheckpoint;

enum markdownAttribute {
    MD_BOLD = 1, MD_ITALIC = 2, MD_UNDERLINE = 4, MD_STRIKE = 8
};

enum markdownDisplayKind {
    MD_HIDE = 64, MD_BULLET, MD_CHECK, MD_UNCHECK, MD_QUOTE_BAR, MD_RULE,
    MD_FENCE_BAR, MD_TABLE_EDGE, MD_TABLE_LINE, MD_TABLE_CROSS, MD_PADDING, MD_HEADING_ICON,
    MD_HEADING_1 = 80, MD_HEADING_6 = 85, MD_CODE_BG = 86,
    MD_INJECT_BASE = 96
};

typedef struct markdownRun {
    uint32_t from, to, hl;
} markdownRun;

typedef struct markdownRowPaint {
    markdownRun *old, *next;
    size_t oldCount, nextCount, oldCapacity, nextCapacity;
    int size;
    unsigned char *attrs;
    markdownRun *layout;
    size_t layoutCount, layoutCapacity;
    int heading, codeBlock, layoutTemporary;
} markdownRowPaint;

typedef struct markdownSpan {
    TSPoint start, end;
    unsigned char hl;
} markdownSpan;

typedef struct markdownInlineCache {
    struct markdownInlineCache *next;
    TSRange *ranges;
    uint32_t rangeCount, sourceLength;
    int kind;
    char *source;
    markdownSpan *spans;
    size_t spanCount, spanCapacity, cost;
} markdownInlineCache;

#define MD_CACHE_MAX_ENTRIES 64u
#define MD_CACHE_MAX_BYTES (512u * 1024u)
#define MD_CACHE_MAX_SOURCE (32u * 1024u)
#define MD_CACHE_MAX_SPANS 4096u

typedef struct erow {
    size_t capacity;
    size_t hlCapacity;
    size_t countedBytes;
    int countedSize;
    struct columnCheckpoint *columns;
    size_t columnCount, columnCapacity;
    int columnBuilt, columnRx;
    int size;
    char *chars;
    int simpleAscii;
    unsigned char *hl;
    markdownRowPaint *mdPaint;
    int eol;
    enum editorEncoding encoding;
} erow;

typedef struct syntaxBracket {
    TSPoint point;
    unsigned char color;
    char expected;
    size_t previous, mate;
} syntaxBracket;

typedef struct indentScope {
    int first, end, column;
    int reveal, animFirst, animEnd;
    int phase;
    int64_t started;
    int running;
} indentScope;

typedef struct editorConfig {
    erow *row;
    int cx;
    int cy;
    int rx;
    int numrows;
    int rowoff;
    int coloff;
    enum editorMode mode;
    int visualY, visualX;
    char command[PATH_MAX + 16];
    int commandLen;
    int commandCompleteIndex;
    char search[256];
    int searchLen;
    char previousSearch[256];
    int previousSearchLen;
    int matchY, matchX;
    int previousMatchY, previousMatchX;
    int searchStartY, searchStartX;
    int searchStartRowoff, searchStartColoff;
    int searchChanged;
    int hexView;
    unsigned char *hexData;
    size_t hexLen, hexCapacity;
    size_t hexPos, hexTop;
    int hexEditing, hexNibble;
    int hexChanged;
    int hexUtf8Preview;
    char hexSearch[256], hexPreviousSearch[256];
    int hexSearchLen, hexPreviousSearchLen;
    unsigned char hexPattern[256];
    size_t hexPatternLen;
    int hexPatternInvalid;
    size_t hexSearchStart, hexSearchTop;
    int pendingPrefix;
    size_t whichKeyPage;
    int dirty;
    int eol;
    char *filename;
    struct stat fileSnapshot;
    int snapshotValid;
    int externalNotice;
    TSTree *syntaxTree;
    size_t syntaxInputLength;
    int syntaxLengthValid;
    size_t syntaxPrefixOffset;
    size_t *syntaxOffsets;
    size_t syntaxOffsetCount, syntaxOffsetCapacity;
    size_t syntaxBytes;
    int syntaxPrefixRow;
    int syntaxParseDirty;
    int syntaxPaintDirty;
    int syntaxPaintFirst, syntaxPaintEnd;
    int syntaxCacheFirst, syntaxCacheEnd;
    syntaxBracket *syntaxBrackets;
    size_t syntaxBracketCount, syntaxBracketCapacity;
    int syntaxBracketsDirty;
    int bracketReuse, bracketShiftY, bracketShiftX, bracketShiftDelta;
    indentScope guide;
    int guideCursorY, guideCursorX, guideValid;
    int newfile;
    enum syntaxLanguage syntaxLanguage;
    TSParser *parser;
    TSQuery *query;
    int syntaxDirty;
    int syntaxLimited;
    int mdSourceView;
    markdownInlineCache *mdInlineCache;
    size_t mdCacheCount, mdCacheBytes;
    char statusmsg[80];
    time_t statusmsg_time;
    int encodingCounts[ENCODING_COUNT];
    size_t textBytes;
    size_t rowCapacity;
    char *canonicalPath;
#if NERD_FILE_ICONS
    const struct fileIcon *fileIcon;
#endif
} editorConfig;

typedef struct abuf {
    char *b;
    size_t len;
    size_t cap;
} abuf;

typedef struct editorGlobal {
    struct termios orig_termios;
    int screenrows;
    int terminalrows;
    int mousex;
    int mousey;
    int screencols;
    char clockText[16];
    char batteryText[16];
    const char *batteryIcon;
    int powerDirection;
    int resourceUsage[2];
    unsigned resourceRevision;
    char powerText[24];
} editorGlobal;
static TSQuery *sharedCQuery, *sharedBracketQuery;
static TSQuery *sharedNasmQuery, *sharedNasmBracketQuery;
static TSQuery *sharedMarkdownQuery, *sharedMarkdownInlineQuery;
static TSParser *sharedMarkdownInlineParser;
static TSParser *sharedMarkdownCodeParsers[2];
static TSQueryCursor *sharedMarkdownCodeCursor;
static TSQueryCursor *sharedMarkdownInlineCursor;
static TSQueryCursor *sharedQueryCursor;
static editorGlobal G;
static editorConfig initialBuffer;
static editorConfig *activeBuffer = &initialBuffer;
#define E (*activeBuffer)
static editorConfig **buffers;
static size_t bufferCount, bufferCapacity, activeIndex, tabFirst;
static int tabDirty = 1, tabLastDirty = -1;
static int tabRightColumn;
static size_t tabDrawFirst, tabDrawCount;
static editorConfig *markdownDrawnBuffer;
static int markdownDrawnMode, markdownDrawnFocus, markdownDrawnRowoff, markdownDrawnColoff;
static void editorSyntaxBeforeEdit(int y, int x, uint32_t removed, uint32_t added, TSPoint oldEnd, TSPoint newEnd);
static void editorSyntaxBeforeInlineEdit(int y, int x, const char *removed, int removedLen, const char *added, int addedLen);
static int editorSyntaxContext(void);
static int editorMarkdownPairContext(int *context, int *nasm);
static int editorFindBracketMate(int y, int x, TSPoint *mate);
static void editorFreeBuffer(void);
static void initEditor(void);
static int editorEditBuffer(const char *name);
static void editorEnsureTabVisible(void);
static void editorCloseBuffer(size_t index, int force);
static void editorCheckExternalFiles(void);
static void editorExternalNotice(int notice);
static int rawActive = 0;
static int kittyColorsActive = 0;
static int screenActive = 0;
static int screenChanged = 1;
static unsigned char inputBuffer[4096];
static size_t inputPos = 0;
static size_t inputLen = 0;
static int pasteActive = 0;
static int mouseHeld;
static int pasteCR = 0;
static volatile sig_atomic_t stopSignal = 0;
static int64_t nextStatusSample = 0, nextFileCheck = 0, escapeDeadline = 0;
static int fileWatchFd = -1, fileWatchDirty = 1, fileWatchComplete;
static int64_t fileWatchRetry;
static void editorWatchFree(void);
static volatile sig_atomic_t resizePending = 1;
static int signalPipe[2] = {-1, -1};
static pid_t clipboardReap[32];
static size_t clipboardReapCount;
static void editorReapClipboard(void);

static void editorSetStatusMessage(const char *fmt, ...);
static void editorCopyDeleted(const char *bytes, size_t len, int newline);

static int writeFull(int fd, const char *buf, size_t len) {
    while (len > 0) {
        size_t count = len > (size_t)SSIZE_MAX ? (size_t)SSIZE_MAX : len;
        ssize_t n = write(fd, buf, count);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) {
            if (n == 0) errno = EIO;
            return -1;
        }
        buf += n;
        len -= (size_t)n;
    }
    return 0;
}

static void disableRawMode(void) {
    if (screenActive) {
        screenActive = 0;
        const char seq[] = "\x1b[?2026l\x1b[r\x1b[?1002l\x1b[?1000l\x1b[?1006l\x1b[?2004l\x1b[m\x1b[?1049l\x1b[0 q\x1b[?25h";
        (void)writeFull(STDOUT_FILENO, seq, sizeof(seq) - 1);
    }
    if (kittyColorsActive) {
        kittyColorsActive = 0;
        const char seq[] = "\x1b]30101\x1b\\";
        (void)writeFull(STDOUT_FILENO, seq, sizeof(seq) - 1);
    }
    if (rawActive) {
        rawActive = 0;
        if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &G.orig_termios) == -1)
            perror("终端恢复失败");
    }
}

static _Noreturn void die(const char *str) {
    int saved_errno = errno;
    disableRawMode();
    errno = saved_errno;
    perror(str);
    exit(EXIT_FAILURE);
}

static void *xmalloc(size_t size) {
    void *p = malloc(size);
    if (!p) die("malloc");
    return p;
}

static void *xrealloc(void *ptr, size_t size) {
    void *p = realloc(ptr, size);
    if (!p) die("realloc");
    return p;
}

static void writeAll(const char *buf, size_t len) {
    if (writeFull(STDOUT_FILENO, buf, len) < 0) die("终端写入失败");
}

static void editorSignalWake(void) {
    int saved = errno;
    if (signalPipe[1] >= 0) { char byte = 0; (void)write(signalPipe[1], &byte, 1); }
    errno = saved;
}

static void editorStopSignal(int signo) {
    stopSignal = signo;
    editorSignalWake();
}

static void editorResizeSignal(int signo) {
    (void)signo;
    resizePending = 1;
    editorSignalWake();
}

static void editorCloseSignalPipe(void) {
    for (int i = 0; i < 2; i++) {
        if (signalPipe[i] >= 0) close(signalPipe[i]);
        signalPipe[i] = -1;
    }
}

static void editorDrainSignalPipe(void) {
    char bytes[128];
    while (read(signalPipe[0], bytes, sizeof(bytes)) > 0) {}
}

static void editorInstallSignals(void) {
    if (pipe(signalPipe) < 0) die("signal pipe");
    for (int i = 0; i < 2; i++) {
        if (fcntl(signalPipe[i], F_SETFL, O_NONBLOCK) < 0 || fcntl(signalPipe[i], F_SETFD, FD_CLOEXEC) < 0) die("signal pipe flags");
    }
    if (atexit(editorCloseSignalPipe) != 0) die("signal pipe cleanup");
    struct sigaction sa = {0};
    sa.sa_handler = editorStopSignal;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGTERM, &sa, NULL) < 0 || sigaction(SIGINT, &sa, NULL) < 0 || sigaction(SIGHUP, &sa, NULL) < 0) die("sigaction");
    sa.sa_handler = editorResizeSignal;
    if (sigaction(SIGWINCH, &sa, NULL) < 0) die("sigaction SIGWINCH");
    sa.sa_handler = SIG_IGN;
    if (sigaction(SIGPIPE, &sa, NULL) < 0) die("sigaction SIGPIPE");
}

static void enableRawMode(void) {
    if (tcgetattr(STDIN_FILENO, &G.orig_termios) == -1) die("无法读取终端设置");

    if (atexit(disableRawMode) != 0) {
        errno = ENOMEM;
        die("注册终端恢复函数失败");
    }

    struct termios raw = G.orig_termios;
    raw.c_lflag &= (tcflag_t)~(tcflag_t)(ECHO | ICANON | IEXTEN | ISIG);
    raw.c_iflag &= (tcflag_t)~(tcflag_t)(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= (tcflag_t)~(tcflag_t)(OPOST);
    raw.c_cflag = (raw.c_cflag & (tcflag_t)~(tcflag_t)CSIZE) | CS8;
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) die("无法启用 raw 模式");
    rawActive = 1;
    screenActive = 1;
    const char *term = getenv("TERM");
    if (term && strcmp(term, "xterm-kitty") == 0) {
        const char push[] = "\x1b]30001\x1b\\";
        writeAll(push, sizeof(push) - 1);
        kittyColorsActive = 1;
        const char colors[] = "\x1b]10;#cdd6f4\x1b\\\x1b]11;#1e1e2e\x1b\\\x1b]12;#f5e0dc\x1b\\";
        writeAll(colors, sizeof(colors) - 1);
    }
    const char seq[] = "\x1b[?1049h\x1b[?1002h\x1b[?1006h\x1b[?2004h\x1b[2 q" MOCHA_EDITOR_STYLE "\x1b[2J\x1b[H";
    writeAll(seq, sizeof(seq) - 1);
}

static int64_t editorNowMs(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1) die("读取单调时钟失败");
    return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static int editorReadByte(void) {
    if (stopSignal) return -1;
    if (inputPos == inputLen) {
        ssize_t n;
        do {
            n = read(STDIN_FILENO, inputBuffer, sizeof(inputBuffer));
        } while (n < 0 && errno == EINTR);
        if (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK) die("读取按键失败");
        if (n <= 0) return -1;
        inputPos = 0;
        inputLen = (size_t)n;
    }
    return (int)inputBuffer[inputPos++];
}

static int editorParseMouse(const char *seq, size_t len, int final) {
    int value[3] = {0, 0, 0};
    size_t field = 0;
    int digits = 0;
    if (len == 0 || seq[0] != '<') return -1;
    for (size_t j = 1; j < len; j++) {
        int c = (unsigned char)seq[j];
        if (c >= '0' && c <= '9') {
            if (value[field] > (INT_MAX - (c - '0')) / 10) return -1;
            value[field] = value[field] * 10 + c - '0';
            digits = 1;
        } else if (c == ';' && digits && field < 2) {
            field++;
            digits = 0;
        } else return -1;
    }
    if (field != 2 || !digits || value[1] < 1 || value[2] < 1 || (final != 'M' && final != 'm')) return -1;
    int button = value[0] & ~(4 | 8 | 16);
    G.mousex = value[1];
    G.mousey = value[2];
    if (final == 'm') return button == 0 ? MOUSE_RELEASE : -1;
    if (button == 32) return MOUSE_DRAG;
    if (button == 0) return MOUSE_CLICK;
    if (button == 64) return MOUSE_UP;
    if (button == 65) return MOUSE_DOWN;
    return -1;
}

static int editorReadTerminalKey(void) {
    static int pending = -1;
    static int state = 0;
    static char seq[64];
    static size_t len = 0;
    static int overflow = 0;
    static int pasteRead = 0;
    static size_t pasteMatch = 0;
    static const char endPaste[] = "\x1b[201~";
    if (pasteRead) {
        for (;;) {
            int byte = editorReadByte();
            if (byte < 0) return -1;
            if (byte == (unsigned char)endPaste[pasteMatch]) {
                if (++pasteMatch == sizeof(endPaste) - 1) {
                    pasteMatch = 0; pasteRead = 0;
                    return PASTE_END;
                }
                continue;
            }
            pasteMatch = 0;
            if (byte == 27) { pasteMatch = 1; continue; }
            return byte;
        }
    }
    if (state == 0) {
        int c = pending >= 0 ? pending : editorReadByte();
        pending = -1;
        if (c != '\x1b') return c;
        state = 3;
        escapeDeadline = editorNowMs() + ESC_TIMEOUT_MS;
    }
    if (state == 3) {
        int first = editorReadByte();
        if (first == -1) {
            if (editorNowMs() < escapeDeadline) return -1;
            escapeDeadline = 0;
            state = 0;
            return '\x1b';
        }
        if (first != '[' && first != 'O') {
            escapeDeadline = 0;
            state = 0;
            pending = first;
            return '\x1b';
        }
        state = first == '[' ? 1 : 2;
        len = 0;
        overflow = 0;
    }
    for (;;) {
        int c = editorReadByte();
        if (c == -1) {
            if (escapeDeadline && editorNowMs() >= escapeDeadline) { state = 0; escapeDeadline = 0; }
            return -1;
        }
        escapeDeadline = editorNowMs() + ESC_TIMEOUT_MS;
        if (c == '\x1b') {
            state = 0; pending = c;
            escapeDeadline = editorNowMs();
            return -1;
        }
        if (c >= 0x20 && c <= 0x3f) {
            if (len < sizeof(seq)) seq[len++] = (char)c;
            else overflow = 1;
            continue;
        }
        int kind = state;
        state = 0; escapeDeadline = 0;
        if (overflow || c < 0x40 || c > 0x7e) return -1;
        if (kind == 1 && len > 0 && seq[0] == '<') return editorParseMouse(seq, len, c);
        if (len == 0) {
            switch (c) {
                case 'A': return ARROW_UP;
                case 'B': return ARROW_DOWN;
                case 'C': return ARROW_RIGHT;
                case 'D': return ARROW_LEFT;
            }
        }
        if (kind == 1 && len == 3 && c == '~' && memcmp(seq, "200", 3) == 0) {
            pasteRead = 1; pasteMatch = 0;
            return PASTE_BEGIN;
        }
        if (kind == 1 && len == 1 && c == '~') {
            switch (seq[0]) {
                case '3': return DEL_KEY;
                case '5': return PAGE_UP;
                case '6': return PAGE_DOWN;
            }
        }
        return -1;
    }
}

static int editorUpdateWindowSize(void) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1) {
        if (errno == EINTR) return 0;
        die("获取窗口大小失败");
    }
    int changed = G.terminalrows != ws.ws_row || G.screencols != ws.ws_col;
    G.terminalrows = ws.ws_row;
    G.screencols = ws.ws_col;
    G.screenrows = G.terminalrows > 3 ? G.terminalrows - 3 : 0;
    if (changed) { screenChanged = tabDirty = 1; editorEnsureTabVisible(); }
    return changed;
}

static int utf8LeadLength(unsigned char c) {
    if (c < 0x80) return 1;
    if (c >= 0xc2 && c <= 0xdf) return 2;
    if (c >= 0xe0 && c <= 0xef) return 3;
    if (c >= 0xf0 && c <= 0xf4) return 4;
    return 0;
}

static int utf8Decode(const char *s, int len, int *cp) {
    *cp = -1;
    if (len <= 0) return 0;
    unsigned char first = (unsigned char)s[0];
    int n = utf8LeadLength(first);
    if (n == 0 || n > len) return 1;
    int value = n == 1 ? first : first & (0x7f >> n);
    for (int j = 1; j < n; j++) {
        unsigned char c = (unsigned char)s[j];
        if ((c & 0xc0) != 0x80) return 1;
        value = (value << 6) | (c & 0x3f);
    }
    if ((n == 2 && value < 0x80) ||
        (n == 3 && value < 0x800) ||
        (n == 4 && value < 0x10000) ||
        (value >= 0xd800 && value <= 0xdfff) ||
        value > 0x10ffff) return 1;
    *cp = value;
    return n;
}

static int utf8Encode(int cp, char out[4]) {
    if (cp < 0 || cp > 0x10ffff || (cp >= 0xd800 && cp <= 0xdfff)) return 0;
    if (cp < 0x80) {
        out[0] = (char)cp;
        return 1;
    }
    int n = cp < 0x800 ? 2 : cp < 0x10000 ? 3 : 4;
    for (int j = n - 1; j > 0; j--) {
        out[j] = (char)(0x80 | (cp & 0x3f));
        cp >>= 6;
    }
    out[0] = (char)(((0xff << (8 - n)) & 0xff) | cp);
    return n;
}

static int editorReadKey(void) {
    static char bytes[4];
    static int count = 0;
    static int expected = 0;
    for (;;) {
        int key = editorReadTerminalKey();
        if (key == -1) return -1;
        if (count > 0 && key >= 0x80 && key <= 0xbf) {
            bytes[count++] = (char)key;
            if (count < expected) continue;
            int cp;
            utf8Decode(bytes, count, &cp);
            count = 0;
            if (cp >= 0) return cp;
            continue;
        }
        count = 0;
        if (key < 0x80 || key > 0xff) return key;
        expected = utf8LeadLength((unsigned char)key);
        if (expected < 2) continue;
        bytes[count++] = (char)key;
    }
}

static int utf8Width(int cp) {
    if (cp < 32 || (cp >= 0x7f && cp <= 0x9f)) return -1;
    if (cp >= 32 && cp < 127) return 1;
    int width = wcwidth((wchar_t)cp);
    if (width < 0 && ((cp >= 0x20000 && cp <= 0x2ffff) ||
                      (cp >= 0x30000 && cp <= 0x323af))) return 2;
    return width;
}

static int utf8Unit(const char *s, int len, int col, int *width, int *cp) {
    int n = utf8Decode(s, len, cp);
    if (n == 0) { *width = 0; return 0; }
    if (*cp == '\t') {
        *width = TAB_STOP - col % TAB_STOP;
        return n;
    }
    int w = utf8Width(*cp);
    *width = w > 0 ? w : 1;
    if (w < 0) return n;
    while (n < len) {
        int next;
        int k = utf8Decode(s + n, len - n, &next);
        if (utf8Width(next) != 0) break;
        n += k;
    }
    return n;
}

static void editorColumnsInvalidate(erow *row, int at) {
    if (at > row->columnBuilt) return;
    size_t lo = 0, hi = row->columnCount;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (row->columns[mid].cx < at) lo = mid + 1; else hi = mid;
    }
    if (lo > 0) lo--;
    row->columnCount = lo;
    row->columnBuilt = lo ? row->columns[lo - 1].cx : 0;
    row->columnRx = lo ? row->columns[lo - 1].rx : 0;
}

static void editorColumnsExtend(erow *row, int target, int byRx) {
    if (row->simpleAscii) return;
    while (row->columnBuilt < row->size && (byRx ? row->columnRx <= target : row->columnBuilt < target)) {
        int width, cp;
        row->columnBuilt += utf8Unit(row->chars + row->columnBuilt, row->size - row->columnBuilt, row->columnRx, &width, &cp);
        row->columnRx += width;
        int prev = row->columnCount ? row->columns[row->columnCount - 1].cx : 0;
        if (row->columnBuilt - prev >= 64) {
            if (row->columnCount == row->columnCapacity) {
                size_t cap = row->columnCapacity ? row->columnCapacity * 2 : 16;
                row->columns = xrealloc(row->columns, cap * sizeof(*row->columns));
                row->columnCapacity = cap;
            }
            row->columns[row->columnCount++] = (columnCheckpoint){row->columnBuilt, row->columnRx};
        }
    }
}

static columnCheckpoint editorColumnStart(erow *row, int target, int byRx, int strict) {
    editorColumnsExtend(row, target, byRx);
    size_t lo = 0, hi = row->columnCount;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        int value = byRx ? row->columns[mid].rx : row->columns[mid].cx;
        if (value < target || (!strict && value == target)) lo = mid + 1; else hi = mid;
    }
    return lo ? row->columns[lo - 1] : (columnCheckpoint){0, 0};
}

static int editorRowCxToRx(erow *row, int cx) {
    if (row->simpleAscii) return cx;
    columnCheckpoint p = editorColumnStart(row, cx, 0, 0);
    while (p.cx < cx && p.cx < row->size) {
        int width, cp;
        int n = utf8Unit(row->chars + p.cx, row->size - p.cx, p.rx, &width, &cp);
        if (p.cx + n > cx) break;
        p.cx += n; p.rx += width;
    }
    return p.rx;
}

static int editorRowRxToCx(erow *row, int target) {
    if (row->simpleAscii) return target < 0 ? 0 : target > row->size ? row->size : target;
    columnCheckpoint p = editorColumnStart(row, target, 1, 0);
    while (p.cx < row->size) {
        int width, cp;
        int n = utf8Unit(row->chars + p.cx, row->size - p.cx, p.rx, &width, &cp);
        if (width > target - p.rx) break;
        p.rx += width; p.cx += n;
    }
    return p.cx;
}

static int editorRowPrevCx(erow *row, int cx) {
    if (row->simpleAscii) return cx > 0 ? cx - 1 : 0;
    columnCheckpoint p = editorColumnStart(row, cx, 0, 1);
    while (p.cx < cx) {
        int width, cp;
        int n = utf8Unit(row->chars + p.cx, row->size - p.cx, p.rx, &width, &cp);
        if (p.cx + n >= cx) return p.cx;
        p.cx += n; p.rx += width;
    }
    return 0;
}

static int editorRowBoundary(erow *row, int cx) {
    if (row->simpleAscii) return cx > row->size ? row->size : cx;
    columnCheckpoint p = editorColumnStart(row, cx, 0, 0);
    while (p.cx < cx && p.cx < row->size) {
        int width, cp;
        p.cx += utf8Unit(row->chars + p.cx, row->size - p.cx, p.rx, &width, &cp);
        p.rx += width;
    }
    return p.cx;
}

static size_t editorGrowCapacity(size_t current, size_t needed) {
    size_t cap = current ? current : 32;
    while (cap < needed) {
        if (cap > SIZE_MAX / 2) return needed;
        cap *= 2;
    }
    return cap;
}

static void editorReserveChars(erow *row, size_t needed) {
    if (needed <= row->capacity) return;
    row->capacity = editorGrowCapacity(row->capacity, needed);
    row->chars = xrealloc(row->chars, row->capacity);
}

static void editorAccountRow(erow *row) {
    size_t bytes = (size_t)row->size + (row->eol == EOL_CRLF ? 2u : row->eol == EOL_LF ? 1u : 0u);
    E.textBytes -= row->countedBytes;
    E.textBytes += bytes;
    row->countedBytes = bytes;
    E.syntaxBytes -= (size_t)row->countedSize;
    E.syntaxBytes += (size_t)row->size;
    row->countedSize = row->size;
}

static void editorSetRowEol(erow *row, int eol) {
    row->eol = eol;
    editorAccountRow(row);
}

static void editorUpdateRow(erow *row) {
    editorAccountRow(row);
    editorColumnsInvalidate(row, 0);
    if (row->size > (INT_MAX - 1) / TAB_STOP) {
        errno = EOVERFLOW;
        die("渲染行过长");
    }
    E.syntaxDirty = 1;
    E.encodingCounts[row->encoding]--;
    row->encoding = ENCODING_ASCII;
    row->simpleAscii = 1;
    for (int j = 0; j < row->size;) {
        unsigned char ch = (unsigned char)row->chars[j];
        if (ch >= 32 && ch < 127) { j++; continue; }
        row->simpleAscii = 0;
        int cp;
        int n = utf8Decode(row->chars + j, row->size - j, &cp);
        if (cp < 0) row->encoding = ENCODING_INVALID;
        else if (n > 1 && row->encoding == ENCODING_ASCII) row->encoding = ENCODING_UTF8;
        j += n;
    }
    E.encodingCounts[row->encoding]++;
}

static void editorInsertRow(int at, const char *s, size_t len) {
    if (at < 0 || at > E.numrows) return;
    if (len >= INT_MAX || E.numrows >= INT_MAX - 1 ||
        (size_t)E.numrows + 1 > SIZE_MAX / sizeof(erow)) {
        errno = EOVERFLOW;
        die("文件过大");
    }
    if (E.parser) editorSyntaxBeforeEdit(at, 0, 0, (uint32_t)len + 1, (TSPoint){(uint32_t)at, 0}, (TSPoint){(uint32_t)at + 1, 0});
    size_t required = (size_t)E.numrows + 1;
    if (required > E.rowCapacity) {
        E.rowCapacity = editorGrowCapacity(E.rowCapacity, required);
        if (E.rowCapacity > SIZE_MAX / sizeof(erow)) E.rowCapacity = required;
        E.row = xrealloc(E.row, sizeof(erow) * E.rowCapacity);
    }
    if (at < E.numrows)
        memmove(&E.row[at + 1], &E.row[at], sizeof(erow) * (size_t)(E.numrows - at));

    E.row[at] = (erow){0};
    E.row[at].size = (int)len;
    E.row[at].capacity = len + 1;
    E.row[at].hlCapacity = 0;
    E.row[at].chars = xmalloc(len + 1);
    memcpy(E.row[at].chars, s, len);
    E.row[at].chars[len] = '\0';

    E.row[at].eol = EOL_NONE;
    E.row[at].simpleAscii = 1;
    E.row[at].hl = NULL;
    E.row[at].encoding = ENCODING_ASCII;
    E.encodingCounts[ENCODING_ASCII]++;
    editorUpdateRow(&E.row[at]);

    E.numrows++;
    E.syntaxBytes++;
}

static void editorFreeRowHighlights(erow *row) {
    free(row->hl);
    row->hl = NULL;
    row->hlCapacity = 0;
    if (row->mdPaint) {
        free(row->mdPaint->old);
        free(row->mdPaint->next);
        free(row->mdPaint->attrs);
        free(row->mdPaint->layout);
        free(row->mdPaint);
        row->mdPaint = NULL;
    }
}

static void editorFreeRow(erow *row) {
    free(row->chars);
    editorFreeRowHighlights(row);
    free(row->columns);
}

static void editorDelRow(int at) {
    if (at < 0 || at >= E.numrows) return;
    if (E.parser) editorSyntaxBeforeEdit(at, 0, (uint32_t)E.row[at].size + 1, 0, (TSPoint){(uint32_t)at + 1, 0}, (TSPoint){(uint32_t)at, 0});
    E.textBytes -= E.row[at].countedBytes;
    E.syntaxBytes -= (size_t)E.row[at].countedSize + 1;
    E.encodingCounts[E.row[at].encoding]--;
    editorFreeRow(&E.row[at]);
    E.syntaxDirty = 1;
    if (at < E.numrows - 1)
        memmove(&E.row[at], &E.row[at + 1], sizeof(erow) * (size_t)(E.numrows - at - 1));
    E.numrows--;
    E.dirty = 1;
}

static void editorRowInsertChar(erow *row, int at, const char *bytes, int n) {
    if (at < 0 || at > row->size) at = row->size;
    if (n > (INT_MAX - 1) / TAB_STOP - row->size) {
        errno = EOVERFLOW;
        die("行过长");
    }
    if (E.parser) {
        int y = (int)(row - E.row);
        editorSyntaxBeforeInlineEdit(y, at, NULL, 0, bytes, n);
    }
    int printable = 1;
    for (int i = 0; i < n; i++) if ((unsigned char)bytes[i] < 32 || (unsigned char)bytes[i] >= 127) printable = 0;
    int appendPrintable = printable && at == row->size;
    if (!appendPrintable) editorColumnsInvalidate(row, at);
    editorReserveChars(row, (size_t)row->size + (size_t)n + 1);
    memmove(row->chars + at + n, row->chars + at, (size_t)(row->size - at + 1));
    memcpy(row->chars + at, bytes, (size_t)n);
    row->size += n;
    editorAccountRow(row);
    if (appendPrintable || (row->simpleAscii && printable)) E.syntaxDirty = 1;
    else editorUpdateRow(row);
}

static void editorRowAppendString(erow *row, const char *s, size_t len) {
    if (len > (size_t)(INT_MAX - 1 - row->size)) {
        errno = EOVERFLOW;
        die("行过长");
    }
    if (E.parser) {
        int y = (int)(row - E.row);
        editorSyntaxBeforeEdit(y, row->size, 0, (uint32_t)len, (TSPoint){(uint32_t)y, (uint32_t)row->size}, (TSPoint){(uint32_t)y, (uint32_t)row->size + (uint32_t)len});
    }
    editorReserveChars(row, (size_t)row->size + len + 1);
    memcpy(&row->chars[row->size], s, len);
    row->size += (int)len;
    row->chars[row->size] = '\0';
    editorUpdateRow(row);
    E.dirty = 1;
}

static void editorRowDelChar(erow *row, int at) {
    if (at < 0 || at >= row->size) return;
    int width, cp;
    int n = utf8Unit(row->chars + at, row->size - at, editorRowCxToRx(row, at), &width, &cp);
    if (E.parser) {
        int y = (int)(row - E.row);
        editorSyntaxBeforeInlineEdit(y, at, row->chars + at, n, NULL, 0);
    }
    memmove(row->chars + at, row->chars + at + n, (size_t)(row->size - at - n + 1));
    row->size -= n;
    editorAccountRow(row);
    if (row->simpleAscii) E.syntaxDirty = 1;
    else editorUpdateRow(row);

    E.dirty = 1;
}

static int editorMarkdownEscaped(const erow *row, int x) {
    int escaped = 0;
    while (x > 0 && row->chars[x - 1] == '\\') { x--; escaped = !escaped; }
    return escaped;
}

static void editorInsertChar(int c, int autoPair) {
    char bytes[4];
    int n = utf8Encode(c, bytes);
    if (n == 0) return;
    int advance = n;
    int context = 0;
    int syntaxAware = autoPair && E.parser && E.syntaxLanguage != SYNTAX_MARKDOWN && c < 128 && strchr("()[]{}\"'", c) != NULL;
    int markdownNasm = 0;
    if (syntaxAware) context = editorSyntaxContext();
    if (autoPair && E.syntaxLanguage == SYNTAX_MARKDOWN && c < 128 && strchr("()[]{}\"'", c)) {
        int kind = editorMarkdownPairContext(&context, &markdownNasm);
        if (kind == 2) autoPair = 0;
        else if (kind == 1) syntaxAware = 1;
        else {
            if (c == '\'' || c == '"') autoPair = 0;
            if (E.cy < E.numrows) {
                erow *row = &E.row[E.cy];
                if (editorMarkdownEscaped(row, E.cx)) autoPair = 0;
                if (autoPair && strchr(")]}", c) && E.cx < row->size && row->chars[E.cx] == c) {
                    E.cx = editorRowBoundary(row, E.cx + 1);
                    return;
                }
            }
        }
    }
    if (syntaxAware && context == 0 && (c == ')' || c == ']' || c == '}') && E.cy < E.numrows && E.cx < E.row[E.cy].size && E.row[E.cy].chars[E.cx] == c) {
        E.cx = editorRowBoundary(&E.row[E.cy], E.cx + 1);
        return;
    }
    if (syntaxAware && (context == 1 || context == 5 || (context == 2 && c != '"') || (context == 3 && c != '\''))) autoPair = 0;
    if (autoPair) {
        if (c == '\'' || c == '"') {
            int escaped = 0;
            if (E.cy < E.numrows) {
                erow *row = &E.row[E.cy];
                if (E.syntaxLanguage != SYNTAX_NASM && !markdownNasm)
                    for (int i = E.cx; i > 0 && row->chars[i - 1] == '\\'; i--) escaped = !escaped;
                if (!escaped && (!syntaxAware || context == (c == '"' ? 2 : 3)) && E.cx < row->size && row->chars[E.cx] == c) {
                    E.cx = editorRowBoundary(row, E.cx + 1);
                    return;
                }
            }
            if (escaped || (syntaxAware && context != 0)) autoPair = 0;
        }
        char closing = 0;
        switch (c) {
            case '(': closing = ')'; break;
            case '[': closing = ']'; break;
            case '{': closing = '}'; break;
            case '\'': closing = '\''; break;
            case '"': closing = '"'; break;
            default: break;
        }
        if (autoPair && closing) {
            bytes[1] = closing;
            n = 2;
            advance = 1;
        }
    }
    if (E.cy == E.numrows) {

        if (E.numrows > 0 && E.row[E.numrows - 1].eol == EOL_NONE)
            editorSetRowEol(&E.row[E.numrows - 1], E.eol);
        editorInsertRow(E.numrows, "", 0);
    }

    editorRowInsertChar(&E.row[E.cy], E.cx, bytes, n);
    E.cx = editorRowBoundary(&E.row[E.cy], E.cx + advance);

    E.dirty = 1;
}

static void editorInsertNewline(void) {
    if (E.cx == 0) {

        if (E.cy == E.numrows && E.numrows > 0 && E.row[E.numrows - 1].eol == EOL_NONE)
            editorSetRowEol(&E.row[E.numrows - 1], E.eol);
        editorInsertRow(E.cy, "", 0);
        editorSetRowEol(&E.row[E.cy], E.eol);
    } else {
        erow *row = &E.row[E.cy];
        int eol = row->eol;
        editorInsertRow(E.cy + 1, &row->chars[E.cx], (size_t)(row->size - E.cx));
        editorSetRowEol(&E.row[E.cy + 1], eol);
        row = &E.row[E.cy];
        editorSetRowEol(row, E.eol);
        if (E.parser) editorSyntaxBeforeEdit(E.cy, E.cx, (uint32_t)(row->size - E.cx), 0, (TSPoint){(uint32_t)E.cy, (uint32_t)row->size}, (TSPoint){(uint32_t)E.cy, (uint32_t)E.cx});
        row->size = E.cx;
        row->chars[row->size] = '\0';
        editorUpdateRow(row);
    }
    E.cy++;
    E.cx = 0;
    E.dirty = 1;
}

static void editorInsertIndent(int count) {
    if (count <= 0) return;
    if (E.cy == E.numrows) {
        if (E.numrows && E.row[E.numrows - 1].eol == EOL_NONE) editorSetRowEol(&E.row[E.numrows - 1], E.eol);
        editorInsertRow(E.numrows, "", 0);
    }
    char *spaces = xmalloc((size_t)count);
    memset(spaces, ' ', (size_t)count);
    editorRowInsertChar(&E.row[E.cy], 0, spaces, count);
    free(spaces);
    E.cx = count;
}

static void editorSmartNewline(void) {
    if (E.cy >= E.numrows || E.cx == 0) { editorInsertNewline(); return; }
    erow *row = &E.row[E.cy];
    int base = 0, lead = 0;
    while (lead < E.cx && (row->chars[lead] == ' ' || row->chars[lead] == '\t')) {
        base += row->chars[lead] == '\t' ? TAB_STOP - base % TAB_STOP : 1;
        lead++;
    }
    int left = E.cx, right = E.cx;
    while (left > lead && (row->chars[left - 1] == ' ' || row->chars[left - 1] == '\t')) left--;
    while (right < row->size && (row->chars[right] == ' ' || row->chars[right] == '\t')) right++;
    char before = left > lead ? row->chars[left - 1] : 0;
    char after = right < row->size ? row->chars[right] : 0;
    int code = E.syntaxLanguage == SYNTAX_C && E.parser && editorSyntaxContext() == 0;
    int extra = code && before && strchr("{([", before) ? TAB_STOP : 0;
    int paired = extra && ((before == '{' && after == '}') || (before == '(' && after == ')') || (before == '[' && after == ']'));
    if (base > (INT_MAX - 1) / TAB_STOP - extra) extra = 0, paired = 0;
    if (paired) {
        while (E.cx < right) { editorRowDelChar(row, E.cx); right--; }
        editorInsertNewline();
        editorInsertIndent(base);
        E.cx = 0;
        editorInsertNewline();
        E.cy--;
        editorInsertIndent(base + extra);
        return;
    }
    if (code && !extra && after && strchr("})]", after) && base >= TAB_STOP) base -= TAB_STOP;
    int existing = 0;
    for (int i = E.cx; i < right; i++) existing += row->chars[i] == '\t' ? TAB_STOP - existing % TAB_STOP : 1;
    editorInsertNewline();
    if (base + extra > existing) editorInsertIndent(base + extra - existing);
    if ((base || extra) && E.cy < E.numrows) {
        erow *nextRow = &E.row[E.cy];
        while (E.cx < nextRow->size && (nextRow->chars[E.cx] == ' ' || nextRow->chars[E.cx] == '\t')) E.cx++;
    }
}

static void editorRowDelBracket(erow *row, int at) {
    if (E.parser) {
        uint32_t y = (uint32_t)(row - E.row), x = (uint32_t)at;
        editorSyntaxBeforeEdit((int)y, at, 1, 0, (TSPoint){y, x + 1}, (TSPoint){y, x});
    }
    memmove(row->chars + at, row->chars + at + 1, (size_t)(row->size - at));
    row->size--;
    editorAccountRow(row);
    if (row->simpleAscii) E.syntaxDirty = 1;
    else editorUpdateRow(row);
    E.dirty = 1;
}

static void editorDelChar(void) {
    if (E.cy == E.numrows) {
        if (E.numrows == 0) return;
        E.cy--;
        E.cx = E.row[E.cy].size;
        if (E.row[E.cy].eol != EOL_NONE) {
            editorSetRowEol(&E.row[E.cy], EOL_NONE);
            E.syntaxDirty = 1;
            E.dirty = 1;
        }
        return;
    }
    if (E.cx == 0 && E.cy == 0) return;

    erow *row = &E.row[E.cy];
    if (E.cx > 0) {
        E.cx = editorRowPrevCx(row, E.cx);
        TSPoint mate;
        if (E.mode == MODE_INSERT && editorFindBracketMate(E.cy, E.cx, &mate)) {
            int y = (int)mate.row, x = (int)mate.column;
            if (y > E.cy || (y == E.cy && x > E.cx)) {
                editorRowDelBracket(&E.row[y], x);
                editorRowDelBracket(row, E.cx);
            } else {
                editorRowDelBracket(row, E.cx);
                editorRowDelBracket(&E.row[y], x);
                if (y == E.cy) E.cx--;
            }
        } else editorRowDelChar(row, E.cx);
        E.cx = editorRowBoundary(row, E.cx);
    } else {
        E.cx = E.row[E.cy - 1].size;
        editorRowAppendString(&E.row[E.cy - 1], row->chars, (size_t)row->size);
        editorSetRowEol(&E.row[E.cy - 1], row->eol);
        editorDelRow(E.cy);
        E.cy--;
        E.cx = editorRowBoundary(&E.row[E.cy], E.cx);
    }
}

static void editorDeleteCurrentChar(void) {
    if (E.cy >= E.numrows) return;
    erow *row = &E.row[E.cy];
    if (E.cx >= row->size) return;
    int width, cp;
    int n = utf8Unit(row->chars + E.cx, row->size - E.cx, editorRowCxToRx(row, E.cx), &width, &cp);
    editorCopyDeleted(row->chars + E.cx, (size_t)n, 0);
    editorRowDelChar(row, E.cx);
    E.cx = editorRowBoundary(row, E.cx);
}

static void editorDeleteCurrentLine(void) {
    if (E.cy >= E.numrows) return;
    erow *row = &E.row[E.cy];
    int finalWithoutNewline = E.cy == E.numrows - 1 && row->eol == EOL_NONE;
    editorCopyDeleted(row->chars, (size_t)row->size, 1);
    if (finalWithoutNewline && E.cy > 0) editorSetRowEol(&E.row[E.cy - 1], EOL_NONE);
    editorDelRow(E.cy);
    if (E.cy >= E.numrows && E.cy > 0) E.cy--;
    E.cx = 0;
}

static char *editorNewFilePath(const char *filename) {
    const char *slash = strrchr(filename, '/');
    const char *name = slash ? slash + 1 : filename;
    if (!*name || strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
        errno = EINVAL;
        return NULL;
    }
    char *dir;
    if (!slash) dir = strdup(".");
    else if (slash == filename) dir = strdup("/");
    else dir = strndup(filename, (size_t)(slash - filename));
    if (!dir) return NULL;
    char *parent = realpath(dir, NULL);
    int saved_errno = errno;
    free(dir);
    if (!parent) {
        errno = saved_errno;
        return NULL;
    }
    struct stat st;
    if (stat(parent, &st) == -1) {
        saved_errno = errno;
        free(parent);
        errno = saved_errno;
        return NULL;
    }
    if (!S_ISDIR(st.st_mode)) {
        free(parent);
        errno = ENOTDIR;
        return NULL;
    }
    size_t dirlen = strlen(parent);
    size_t namelen = strlen(name);
    if (dirlen > SIZE_MAX - 2 || namelen > SIZE_MAX - dirlen - 2) {
        free(parent);
        errno = EOVERFLOW;
        return NULL;
    }
    char *path = malloc(dirlen + namelen + 2);
    if (!path) {
        saved_errno = errno;
        free(parent);
        errno = saved_errno;
        return NULL;
    }
    memcpy(path, parent, dirlen);
    if (path[dirlen - 1] != '/') path[dirlen++] = '/';
    memcpy(path + dirlen, name, namelen + 1);
    free(parent);
    if (lstat(path, &st) == 0) {
        free(path);
        errno = EEXIST;
        return NULL;
    }
    if (errno != ENOENT) {
        saved_errno = errno;
        free(path);
        errno = saved_errno;
        return NULL;
    }
    return path;
}

static int editorSameFile(const struct stat *a, const struct stat *b) {
    if (a->st_dev != b->st_dev || a->st_ino != b->st_ino || a->st_size != b->st_size) return 0;
#if defined(__APPLE__)
    return a->st_mtimespec.tv_sec == b->st_mtimespec.tv_sec && a->st_mtimespec.tv_nsec == b->st_mtimespec.tv_nsec &&
           a->st_ctimespec.tv_sec == b->st_ctimespec.tv_sec && a->st_ctimespec.tv_nsec == b->st_ctimespec.tv_nsec;
#else
    return a->st_mtim.tv_sec == b->st_mtim.tv_sec && a->st_mtim.tv_nsec == b->st_mtim.tv_nsec &&
           a->st_ctim.tv_sec == b->st_ctim.tv_sec && a->st_ctim.tv_nsec == b->st_ctim.tv_nsec;
#endif
}

static int editorCopyMetadata(int src, int dst) {
#if defined(__APPLE__)
    return fcopyfile(src, dst, NULL, COPYFILE_XATTR | COPYFILE_ACL);
#elif defined(__linux__)
    ssize_t size = flistxattr(src, NULL, 0);
    if (size < 0) return errno == ENOTSUP ? 0 : -1;
    if (size == 0) return 0;
    char *names = malloc((size_t)size);
    if (!names) return -1;
    ssize_t used = flistxattr(src, names, (size_t)size);
    if (used < 0) { free(names); return -1; }
    int result = 0;
    for (ssize_t pos = 0; pos < used;) {
        const char *name = names + pos;
        pos += (ssize_t)strlen(name) + 1;
        ssize_t n = fgetxattr(src, name, NULL, 0);
        if (n < 0) { result = -1; break; }
        void *value = malloc(n ? (size_t)n : 1);
        if (!value) { result = -1; break; }
        ssize_t actual = fgetxattr(src, name, value, (size_t)n);
        if (actual != n) { if (actual >= 0) errno = EAGAIN; result = -1; }
        else if (fsetxattr(dst, name, value, (size_t)n, 0) < 0) result = -1;
        int err = errno;
        free(value);
        errno = err;
        if (result < 0) break;
    }
    int err = errno;
    free(names);
    errno = err;
    return result;
#else
    (void)src; (void)dst;
    errno = ENOTSUP;
    return -1;
#endif
}

static void editorHexReserve(size_t needed) {
    if (needed <= E.hexCapacity) return;
    E.hexCapacity = editorGrowCapacity(E.hexCapacity, needed);
    E.hexData = xrealloc(E.hexData, E.hexCapacity);
}

static int editorBytesAreText(void) {
    for (size_t i = 0; i < E.hexLen;) {
        int cp;
        size_t remain = E.hexLen - i;
        int n = utf8Decode((const char *)E.hexData + i, remain > 4 ? 4 : (int)remain, &cp);
        if (cp < 0 || (cp < 32 && cp != '\t' && cp != '\n' && cp != '\r') || (cp >= 127 && cp <= 159)) return 0;
        i += (size_t)n;
    }
    return 1;
}

static int editorBinaryExtension(void) {
    const char *name = strrchr(E.filename, '/');
    const char *ext = strrchr(name ? name + 1 : E.filename, '.');
    static const char *const types[] = {".bin", ".img", ".iso", ".rom", ".elf", ".exe", ".dll", ".so", ".dylib", ".o", ".a", ".obj", ".wasm", ".com", ".class", ".zip", ".gz", ".png", ".jpg", ".jpeg", ".pdf"};
    if (!ext) return 0;
    for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++) {
        if (strcasecmp(ext, types[i]) == 0) return 1;
    }
    return 0;
}

static int editorHexTextFits(void) {
    size_t start = 0, rows = 0;
    for (size_t i = 0; i < E.hexLen; i++) {
        if (i - start > (size_t)(INT_MAX - 1) / TAB_STOP) return 0;
        if (E.hexData[i] == '\n') { start = i + 1; rows++; }
        if (rows >= INT_MAX - 1) return 0;
    }
    return E.hexLen - start <= (size_t)(INT_MAX - 1) / TAB_STOP;
}

static void editorBuildTextFromHex(void) {
    size_t start = 0;
    size_t cursor = E.hexPos;
    int foundEol = 0, foundCursor = 0;
    E.cx = E.cy = E.rowoff = E.coloff = 0;
    E.eol = EOL_LF;
    while (start < E.hexLen) {
        const unsigned char *lf = memchr(E.hexData + start, '\n', E.hexLen - start);
        size_t end = lf ? (size_t)(lf - E.hexData) : E.hexLen;
        int eol = lf ? EOL_LF : EOL_NONE;
        if (lf && end > start && E.hexData[end - 1] == '\r') { end--; eol = EOL_CRLF; }
        editorInsertRow(E.numrows, (const char *)E.hexData + start, end - start);
        erow *row = &E.row[E.numrows - 1];
        editorSetRowEol(row, eol);
        if (!foundEol && eol != EOL_NONE) { E.eol = eol; foundEol = 1; }
        size_t next = lf ? (size_t)(lf - E.hexData) + 1 : E.hexLen;
        if (!foundCursor && (cursor < next || (!lf && cursor == next))) {
            E.cy = E.numrows - 1;
            E.cx = editorRowBoundary(row, (int)(cursor > end ? end - start : cursor - start));
            foundCursor = 1;
        }
        start = next;
    }
    if (!foundCursor) { E.cy = E.numrows; E.cx = 0; }
    free(E.hexData);
    E.hexData = NULL; E.hexLen = E.hexCapacity = 0;
    E.hexView = E.hexEditing = 0; E.hexNibble = -1;
    E.syntaxDirty = E.searchChanged = 1;
}

static int editorOpenFile(const char *filename, int reload, int preferHex) {
    E.filename = strdup(filename);
    if (!E.filename) return -1;
    int fd = open(filename, O_RDONLY | O_NONBLOCK);
    if (fd < 0) {
        if (reload || errno != ENOENT) return -1;
        char *path = editorNewFilePath(filename);
        if (!path) return -1;
        free(E.filename);
        E.filename = path;
        E.newfile = 1;
        E.hexView = editorBinaryExtension();
        return 0;
    }
    int error = 0;
    if (fstat(fd, &E.fileSnapshot) < 0) error = errno;
    else if (!S_ISREG(E.fileSnapshot.st_mode)) error = ENOTSUP;
    if (error) { close(fd); errno = error; return -1; }
    E.snapshotValid = 1;
    unsigned char chunk[65536];
    for (;;) {
        ssize_t n = read(fd, chunk, sizeof(chunk));
        if (n < 0 && errno == EINTR) continue;
        if (n < 0) { error = errno; break; }
        if (!n) break;
        if ((size_t)n >= SIZE_MAX - E.hexLen) { error = EOVERFLOW; break; }
        editorHexReserve(E.hexLen + (size_t)n);
        memcpy(E.hexData + E.hexLen, chunk, (size_t)n);
        E.hexLen += (size_t)n;
    }
    struct stat readEnd;
    if (!error && fstat(fd, &readEnd) < 0) error = errno;
    if (!error && !editorSameFile(&E.fileSnapshot, &readEnd)) error = EAGAIN;
    if (close(fd) < 0 && !error) error = errno;
    if (!error && stat(filename, &readEnd) < 0) error = errno;
    if (!error && !editorSameFile(&E.fileSnapshot, &readEnd)) error = EAGAIN;
    if (error) { errno = error; return -1; }
    if (preferHex == 1 || (preferHex < 0 && editorBinaryExtension()) || !editorBytesAreText() || !editorHexTextFits()) {
        E.hexView = E.hexChanged = 1;
    } else editorBuildTextFromHex();
    return 0;
}

static void editorSave(void) {

    if (!E.filename) { editorSetStatusMessage(" No file to save: :edit <file>"); return; }
    if (!E.dirty && !E.newfile) {
        editorSetStatusMessage(" No changes to save");
        return;
    }

    char *path = E.newfile ? strdup(E.filename) : realpath(E.filename, NULL);
    if (!path) {
        editorSetStatusMessage(" Save failed: %s", strerror(errno));
        return;
    }

    struct stat st = {0};
    int srcfd = -1;
    int fd = -1;
    int saved_errno;
    size_t len = 0;
    char *tmp = NULL;
    int created = 0;

    if (!E.newfile) {
        if (stat(path, &st) == -1) goto failed;
        if (!E.snapshotValid || !editorSameFile(&E.fileSnapshot, &st)) { errno = EAGAIN; goto failed; }

        if (!S_ISREG(st.st_mode) || st.st_nlink > 1) {
            errno = ENOTSUP;
            goto failed;
        }

        fd = open(path, O_WRONLY | O_NONBLOCK);
        if (fd == -1) goto failed;
        if (close(fd) == -1) {
            fd = -1;
            goto failed;
        }
        fd = -1;
    }

    if (!E.newfile) {
        srcfd = open(path, O_RDONLY | O_NONBLOCK | O_NOFOLLOW);
        if (srcfd < 0) goto failed;
        struct stat opened;
        if (fstat(srcfd, &opened) < 0 || !editorSameFile(&st, &opened)) { errno = EAGAIN; goto failed; }
    }
    const char *suffix = ".skyvim-XXXXXX";
    size_t dirlen = (size_t)(strrchr(path, '/') - path) + 1;
    tmp = malloc(dirlen + strlen(suffix) + 1);
    if (!tmp) goto failed;
    memcpy(tmp, path, dirlen);
    strcpy(tmp + dirlen, suffix);

    fd = mkstemp(tmp);
    if (fd == -1) goto failed;
    created = 1;

    if (E.hexView) {
        if (writeFull(fd, (const char *)E.hexData, E.hexLen) < 0) goto failed;
        len = E.hexLen;
    } else for (int j = 0; j < E.numrows; j++) {
        erow *row = &E.row[j];
        if (writeFull(fd, row->chars, (size_t)row->size) == -1) goto failed;
        len += (size_t)row->size;

        if (row->eol == EOL_LF) {
            if (writeFull(fd, "\n", 1) == -1) goto failed;
            len++;
        } else if (row->eol == EOL_CRLF) {
            if (writeFull(fd, "\r\n", 2) == -1) goto failed;
            len += 2;
        }
    }

    if (E.newfile) {
        mode_t mask = umask(0);
        umask(mask);
        if (fchmod(fd, (mode_t)0666 & ~mask) == -1) goto failed;
    } else {

        struct stat tmpst;
        if (fstat(fd, &tmpst) == -1) goto failed;
        if ((tmpst.st_uid != st.st_uid || tmpst.st_gid != st.st_gid) &&
            fchown(fd, st.st_uid, st.st_gid) == -1) goto failed;
        if (fchmod(fd, st.st_mode & 07777) == -1) goto failed;
        if (editorCopyMetadata(srcfd, fd) < 0) goto failed;
    }

    if (fsync(fd) == -1) goto failed;
    if (close(fd) == -1) {
        fd = -1;
        goto failed;
    }
    fd = -1;
    int cleanup_error = 0;
    if (E.newfile) {
        if (link(tmp, path) == -1) goto failed;
        if (unlink(tmp) == -1) cleanup_error = errno;
    } else {
        struct stat latest;
        struct stat byname;
        if (fstat(srcfd, &latest) < 0 || !editorSameFile(&st, &latest) || stat(path, &latest) < 0 || !editorSameFile(&st, &latest) || stat(E.filename, &byname) < 0 || !editorSameFile(&st, &byname)) { errno = EAGAIN; goto failed; }
        if (rename(tmp, path) == -1) goto failed;
    }

    if (srcfd >= 0) close(srcfd);
    E.snapshotValid = stat(path, &E.fileSnapshot) == 0;
    fileWatchDirty = 1;
    tmp[dirlen] = '\0';
    int dirfd = open(tmp, O_RDONLY | O_DIRECTORY);
    if (dirfd < 0) { if (!cleanup_error) cleanup_error = errno; }
    else {
        if (fsync(dirfd) < 0 && !cleanup_error) cleanup_error = errno;
        close(dirfd);
    }
    free(tmp);
    free(path);
    int was_new = E.newfile;
    E.newfile = 0;
    E.dirty = 0;
    E.externalNotice = 0;
    if (cleanup_error) editorSetStatusMessage(" Saved; directory sync/cleanup warning: %s", strerror(cleanup_error));
    else if (was_new) editorSetStatusMessage(" New file created: %zu bytes", len);
    else editorSetStatusMessage(" %zu bytes written to disk", len);
    return;

failed:

    saved_errno = errno;
    if (srcfd >= 0) close(srcfd);
    if (fd != -1) close(fd);
    if (created) unlink(tmp);
    free(tmp);
    free(path);
    if (saved_errno == EAGAIN) editorSetStatusMessage(" File changed externally; save refused");
    else editorSetStatusMessage(" Save failed: %s", strerror(saved_errno));
}

static void abAppend(abuf *ab, const char *str, size_t len) {
    if (len == 0) return;
    if (len > SIZE_MAX - ab->len) {
        errno = EOVERFLOW;
        die("屏幕缓冲区过大");
    }
    size_t need = ab->len + len;
    if (need > ab->cap) {
        size_t cap = ab->cap ? ab->cap : 4096;
        while (cap < need) {
            if (cap > SIZE_MAX / 2) { cap = need; break; }
            cap *= 2;
        }
        ab->b = xrealloc(ab->b, cap);
        ab->cap = cap;
    }
    memcpy(ab->b + ab->len, str, len);
    ab->len += len;
}

static const char cHighlightQuery[] =
    "[\"(\" \")\" \"[\" \"]\" \"{\" \"}\"] @bracket\n"
    "(comment) @comment\n"
    "[(string_literal) (system_lib_string) (char_literal)] @string\n"
    "(number_literal) @number\n"
    "[(primitive_type) (type_identifier) (sized_type_specifier)] @type\n"
    "(null) @constant\n"
    "(preproc_def name: (identifier) @constant)\n"
    "(field_identifier) @property\n"
    "(function_declarator declarator: (identifier) @function)\n"
    "(call_expression function: (identifier) @function)\n"
    "(call_expression function: (field_expression field: (field_identifier) @function))\n"
    "(preproc_function_def name: (identifier) @function)\n"
    "[\"if\" \"else\" \"switch\" \"case\" \"default\" \"for\" \"while\" \"do\" \"break\" \"continue\" \"return\"] @keyword\n"
    "[\"const\" \"volatile\" \"static\" \"extern\" \"inline\" \"sizeof\" \"typedef\" \"struct\" \"union\" \"enum\"] @keyword\n"
    "[\"#include\" \"#define\" \"#if\" \"#ifdef\" \"#ifndef\" \"#elif\" \"#else\" \"#endif\" (preproc_directive)] @preprocessor\n"
    "[\"+\" \"-\" \"*\" \"&\" \"=\" \"==\" \"!=\" \"<\" \">\" \"&&\" \"||\" \"++\" \"--\" \"+=\" \"-=\" \"->\"] @operator\n";

static const char nasmHighlightQuery[] =
    "[\"(\" \")\" \"[\" \"]\" \"{\" \"}\"] @bracket\n"
    "(comment) @comment\n"
    "(string_literal) @string\n"
    "[(number_literal) (float_literal) (packed_bcd_literal)] @number\n"
    "(register) @property\n"
    "(assembl_directive_target target: _ @number)\n"
    "(preproc_multiline_macro spec: (preproc_multiline_macro_arg_spec) @number)\n"
    "(label) @constant\n"
    "[(line_here_token) (section_here_token)] @constant\n"
    "(actual_instruction instruction: (word) @function)\n"
    "(call_syntax_expression base: (word) @function)\n"
    "[(instruction_prefix) (operand_prefix) (size_hint)] @type\n"
    "(effective_address hint: _ @type)\n"
    "(effective_address segment: _ @property)\n"
    "(binary_expression operator: _ @operator)\n"
    "(unary_expression operator: _ @operator)\n"
    "(preproc_expression) @preprocessor\n"
    "[(pseudo_instruction_dx) (pseudo_instruction_resx) (pseudo_instruction_incbin_command)\n"
    " (pseudo_instruction_equ_command) (pseudo_instruction_times_prefix) (pseudo_instruction_alignx_macro)\n"
    " (assembl_directive_target) (assembl_directive_defaults) (assembl_directive_sections)\n"
    " (assembl_directive_absolute) (assembl_directive_symbols) (assembl_directive_common)\n"
    " (assembl_directive_symbolfixes) (assembl_directive_cpu) (assembl_directive_floathandling)\n"
    " (assembl_directive_org) (assembl_directive_sectalign)\n"
    " (assembl_directive_primitive_target) (assembl_directive_primitive_defaults)\n"
    " (assembl_directive_primitive_sections) (assembl_directive_primitive_absolute)\n"
    " (assembl_directive_primitive_symbols) (assembl_directive_primitive_common)\n"
    " (assembl_directive_primitive_symbolfixes) (assembl_directive_primitive_cpu)\n"
    " (assembl_directive_primitive_floathandling) (assembl_directive_primitive_org)\n"
    " (assembl_directive_primitive_sectalign) (assembl_directive_primitive_warning)\n"
    " (assembl_directive_primitive_map) (struc_declaration) (struc_instance)] @directive\n"
    "[(preproc_def) (preproc_function_def) (preproc_undef) (preproc_alias)\n"
    " (preproc_multiline_macro) (preproc_multiline_unmacro) (preproc_if) (preproc_rotate)\n"
    " (preproc_rep_loop) (preproc_include) (preproc_pathsearch) (preproc_depend) (preproc_use)\n"
    " (preproc_push) (preproc_pop) (preproc_repl) (preproc_stacksize)\n"
    " (preproc_local) (preproc_reporting) (preproc_pragma) (preproc_line) (preproc_clear)] @directive\n";

static const char markdownHighlightQuery[] =
    "[(atx_heading) (setext_heading) (pipe_table_header)] @md_heading\n"
    "[(block_quote_marker) (block_continuation)] @md_quote\n"
    "[(list_marker_plus) (list_marker_minus) (list_marker_star) (list_marker_dot) (list_marker_parenthesis) (thematic_break) (pipe_table_delimiter_row) (task_list_marker_checked) (task_list_marker_unchecked)] @md_marker\n"
    "[(code_fence_content) (indented_code_block) (link_title)] @md_code\n"
    "[(fenced_code_block_delimiter) (info_string)] @md_fence\n"
    "[(link_label) (link_destination)] @md_link\n"
    "[(inline) (pipe_table_cell)] @md_inline\n"
    "(pipe_table) @md_table\n";

static const char markdownInlineHighlightQuery[] =
    "(emphasis) @md_emphasis\n"
    "(strong_emphasis) @md_strong\n"
    "(strikethrough) @md_strike\n"
    "[(link_text) (link_label) (link_destination) (image_description) (uri_autolink) (email_autolink)] @md_link\n"
    "(inline_link [\"[\" \"]\" \"(\" \")\"] @md_link)\n"
    "(image [\"!\" \"[\" \"]\" \"(\" \")\"] @md_link)\n"
    "[(code_span) (link_title)] @md_code\n"
    "[(backslash_escape) (hard_line_break)] @md_marker\n"
    "[(emphasis_delimiter) (code_span_delimiter)] @md_conceal\n";

static unsigned char editorSyntaxType(const char *name, uint32_t len) {
    static const struct {
        const char *name;
        unsigned char type;
    } types[] = {
        {"bracket", HL_BRACKET},
        {"comment", HL_COMMENT},
        {"string", HL_STRING},
        {"number", HL_NUMBER},
        {"type", HL_TYPE},
        {"constant", HL_CONSTANT},
        {"property", HL_PROPERTY},
        {"function", HL_FUNCTION},
        {"keyword", HL_KEYWORD},
        {"preprocessor", HL_PREPROCESSOR},
        {"operator", HL_OPERATOR},
        {"md_quote", HL_MD_QUOTE},
        {"md_heading", HL_MD_HEADING},
        {"md_marker", HL_MD_MARKER},
        {"md_emphasis", HL_MD_EMPHASIS},
        {"md_strong", HL_MD_STRONG},
        {"md_strike", HL_MD_STRIKE},
        {"md_link", HL_MD_LINK},
        {"md_code", HL_MD_CODE},
        {"md_fence", HL_MD_FENCE}
    };
    for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++) {
        if (strlen(types[i].name) == len && memcmp(name, types[i].name, len) == 0)
            return types[i].type;
    }
    return HL_NORMAL;
}

static const char *editorSyntaxToColor(unsigned char hl) {
    switch (hl) {
        case HL_COMMENT: return MOCHA_OVERLAY;
        case HL_STRING: return MOCHA_GREEN;
        case HL_NUMBER: return MOCHA_PEACH;
        case HL_TYPE: return MOCHA_YELLOW;
        case HL_FUNCTION: return MOCHA_BLUE;
        case HL_KEYWORD: return MOCHA_MAUVE;
        case HL_PREPROCESSOR: return MOCHA_PINK;
        case HL_CONSTANT: return MOCHA_PEACH;
        case HL_PROPERTY: return MOCHA_TEAL;
        case HL_BRACKET: return MOCHA_TEXT;
        case HL_RAINBOW_0: return MOCHA_YELLOW;
        case HL_RAINBOW_1: return MOCHA_MAUVE;
        case HL_RAINBOW_2: return MOCHA_BLUE;
        case HL_RAINBOW_3: return MOCHA_GREEN;
        case HL_RAINBOW_4: return MOCHA_PEACH;
        case HL_RAINBOW_5: return MOCHA_PINK;
        case HL_OPERATOR: return MOCHA_SKY;
        case HL_MD_QUOTE: return MOCHA_TEAL;
        case HL_MD_HEADING: return MOCHA_MAUVE;
        case HL_MD_MARKER: return MOCHA_YELLOW;
        case HL_MD_EMPHASIS: return MOCHA_PINK;
        case HL_MD_STRONG: return MOCHA_PEACH;
        case HL_MD_STRIKE: return MOCHA_OVERLAY;
        case HL_MD_LINK: return MOCHA_BLUE;
        case HL_MD_CODE: return MOCHA_GREEN;
        case HL_MD_FENCE: return MOCHA_TEAL;
        default: return MOCHA_TEXT;
    }
}

static void editorMarkdownFreeCacheEntry(markdownInlineCache *entry) {
    free(entry->ranges);
    free(entry->source);
    free(entry->spans);
    free(entry);
}

static void editorMarkdownClearCache(void) {
    while (E.mdInlineCache) {
        markdownInlineCache *entry = E.mdInlineCache;
        E.mdInlineCache = entry->next;
        editorMarkdownFreeCacheEntry(entry);
    }
    E.mdCacheCount = E.mdCacheBytes = 0;
}

static void editorSyntaxClear(void) {
    for (int i = 0; i < E.numrows; i++) editorFreeRowHighlights(&E.row[i]);
}

static void editorSyntaxResetTree(void) {
    editorMarkdownClearCache();
    if (E.syntaxTree) ts_tree_delete(E.syntaxTree);
    E.syntaxTree = NULL;
    free(E.syntaxBrackets);
    E.syntaxBrackets = NULL;
    E.syntaxBracketCount = E.syntaxBracketCapacity = 0;
    E.syntaxPrefixRow = 0; E.syntaxPrefixOffset = 0; E.syntaxLengthValid = 0;
    free(E.syntaxOffsets); E.syntaxOffsets = NULL;
    E.syntaxOffsetCount = E.syntaxOffsetCapacity = 0;
    E.bracketReuse = 0;
    E.syntaxPaintFirst = E.syntaxPaintEnd = 0;
    int cacheEnd = E.syntaxCacheEnd < E.numrows ? E.syntaxCacheEnd : E.numrows;
    for (int y = E.syntaxCacheFirst; y < cacheEnd; y++) {
        editorFreeRowHighlights(&E.row[y]);
    }
    E.syntaxCacheFirst = E.syntaxCacheEnd = 0;
    E.guideValid = 0; E.guide = (indentScope){0};
    E.syntaxParseDirty = E.syntaxPaintDirty = E.syntaxBracketsDirty = 1;
}

static size_t editorSyntaxOffset(int y) {
    enum { STRIDE = 256 };
    if (!E.syntaxOffsetCount) {
        if (!E.syntaxOffsetCapacity) {
            E.syntaxOffsetCapacity = 16;
            E.syntaxOffsets = xmalloc(E.syntaxOffsetCapacity * sizeof(*E.syntaxOffsets));
        }
        E.syntaxOffsets[0] = 0; E.syntaxOffsetCount = 1;
    }
    size_t block = (size_t)y / STRIDE;
    if (block >= E.syntaxOffsetCount) block = E.syntaxOffsetCount - 1;
    if (y < E.syntaxPrefixRow || (size_t)E.syntaxPrefixRow < block * STRIDE) {
        E.syntaxPrefixRow = (int)(block * STRIDE);
        E.syntaxPrefixOffset = E.syntaxOffsets[block];
    }
    while (E.syntaxPrefixRow < y) {
        size_t step = (size_t)E.row[E.syntaxPrefixRow].size + 1;
        if (step > SIZE_MAX - E.syntaxPrefixOffset) E.syntaxPrefixOffset = SIZE_MAX; else E.syntaxPrefixOffset += step;
        E.syntaxPrefixRow++;
        if (E.syntaxPrefixRow % STRIDE == 0 && (size_t)E.syntaxPrefixRow / STRIDE == E.syntaxOffsetCount) {
            if (E.syntaxOffsetCount == E.syntaxOffsetCapacity) {
                E.syntaxOffsetCapacity *= 2;
                E.syntaxOffsets = xrealloc(E.syntaxOffsets, E.syntaxOffsetCapacity * sizeof(*E.syntaxOffsets));
            }
            E.syntaxOffsets[E.syntaxOffsetCount++] = E.syntaxPrefixOffset;
        }
    }
    return E.syntaxPrefixOffset;
}

static void editorSyntaxBeforeEdit(int y, int x, uint32_t removed, uint32_t added, TSPoint oldEnd, TSPoint newEnd) {
    E.bracketReuse = 0;
    E.syntaxParseDirty = E.syntaxPaintDirty = E.syntaxBracketsDirty = 1;
    int delta = (int)newEnd.row - (int)oldEnd.row;
    if (delta && y < E.syntaxCacheEnd) {
        if (y < E.syntaxCacheFirst) E.syntaxCacheFirst = y;
        if (delta > 0 && E.syntaxCacheEnd <= INT_MAX - delta) E.syntaxCacheEnd += delta;
    }
    if (E.syntaxLengthValid) {
        if (removed <= E.syntaxInputLength && added <= SIZE_MAX - (E.syntaxInputLength - removed)) E.syntaxInputLength = E.syntaxInputLength - removed + added;
        else E.syntaxLengthValid = 0;
    }
    if (!E.syntaxTree) { E.syntaxPrefixRow = 0; E.syntaxPrefixOffset = 0; E.syntaxOffsetCount = 0; return; }
    size_t lineOffset = editorSyntaxOffset(y);
    if (E.syntaxOffsetCount > (size_t)y / 256 + 1) E.syntaxOffsetCount = (size_t)y / 256 + 1;
    if (lineOffset > UINT32_MAX || (size_t)x > UINT32_MAX - lineOffset) { editorSyntaxResetTree(); return; }
    size_t offset = lineOffset + (size_t)x;
    if (offset > UINT32_MAX || added > UINT32_MAX - offset || removed > UINT32_MAX - offset) { editorSyntaxResetTree(); return; }
    TSInputEdit edit = {
        .start_byte = (uint32_t)offset, .old_end_byte = (uint32_t)offset + removed, .new_end_byte = (uint32_t)offset + added,
        .start_point = {(uint32_t)y, (uint32_t)x}, .old_end_point = oldEnd, .new_end_point = newEnd
    };
    ts_tree_edit(E.syntaxTree, &edit);
}

static int editorIdentifierBytes(const char *bytes, int len) {
    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)bytes[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')) return 0;
    }
    return 1;
}

static void editorSyntaxBeforeInlineEdit(int y, int x, const char *removed, int removedLen, const char *added, int addedLen) {
    int reuse = 0;
    TSPoint start = {(uint32_t)y, (uint32_t)x};
    TSPoint oldEnd = {(uint32_t)y, (uint32_t)x + (uint32_t)removedLen};
    TSPoint newEnd = {(uint32_t)y, (uint32_t)x + (uint32_t)addedLen};
    if (E.syntaxLanguage == SYNTAX_C && E.syntaxTree && !E.syntaxParseDirty && !E.syntaxBracketsDirty &&
        x > 0 && x + removedLen < E.row[y].size && editorIdentifierBytes(removed, removedLen) && editorIdentifierBytes(added, addedLen)) {
        TSNode root = ts_tree_root_node(E.syntaxTree);
        TSNode node = ts_node_descendant_for_point_range(root, (TSPoint){(uint32_t)y, (uint32_t)x - 1},
            (TSPoint){(uint32_t)y, (uint32_t)x + (uint32_t)removedLen + 1});
        if (!ts_node_is_null(node) && !ts_node_has_error(root)) {
            const char *type = ts_node_type(node);
            TSPoint first = ts_node_start_point(node), last = ts_node_end_point(node);
            reuse = (!strcmp(type, "identifier") || !strcmp(type, "field_identifier") || !strcmp(type, "type_identifier")) &&
                first.row == (uint32_t)y && last.row == (uint32_t)y && first.column < start.column && last.column > oldEnd.column;
        }
    }
    editorSyntaxBeforeEdit(y, x, (uint32_t)removedLen, (uint32_t)addedLen, oldEnd, newEnd);
    if (reuse && E.syntaxTree) {
        E.bracketReuse = 1;
        E.bracketShiftY = y;
        E.bracketShiftX = x + removedLen;
        E.bracketShiftDelta = addedLen - removedLen;
    }
}

static void editorShiftBracketColumns(void) {
    size_t lo = 0, hi = E.syntaxBracketCount;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        TSPoint p = E.syntaxBrackets[mid].point;
        if (p.row < (uint32_t)E.bracketShiftY || (p.row == (uint32_t)E.bracketShiftY && p.column < (uint32_t)E.bracketShiftX)) lo = mid + 1;
        else hi = mid;
    }
    for (size_t i = lo; i < E.syntaxBracketCount && E.syntaxBrackets[i].point.row == (uint32_t)E.bracketShiftY; i++) {
        E.syntaxBrackets[i].point.column = (uint32_t)((int64_t)E.syntaxBrackets[i].point.column + E.bracketShiftDelta);
    }
}

static const char *editorSyntaxRead(void *payload, uint32_t byteIndex, TSPoint point, uint32_t *bytesRead) {
    editorConfig *buffer = payload;
    (void)byteIndex;
    *bytesRead = 0;
    if (point.row >= (uint32_t)buffer->numrows) return "";
    erow *row = &buffer->row[point.row];
    if (point.column < (uint32_t)row->size) {
        *bytesRead = (uint32_t)row->size - point.column;
        return row->chars + point.column;
    }
    if (point.column == (uint32_t)row->size) { *bytesRead = 1; return "\n"; }
    return "";
}

static void editorFreeSyntax(void) {
    editorSyntaxClear();
    editorSyntaxResetTree();

    if (E.parser) ts_parser_delete(E.parser);
    E.query = NULL;
    E.parser = NULL;
    E.syntaxLanguage = SYNTAX_NONE;
}

static int editorInitTreeSitter(void) {
    if (E.hexView || !E.filename) return 0;
    const char *base = strrchr(E.filename, '/');
    base = base ? base + 1 : E.filename;
    const char *ext = strrchr(base, '.');
    if (!ext) return 0;
    const TSLanguage *language;
    TSQuery **shared;
    const char *query;
    if (!strcasecmp(ext, ".md") || !strcasecmp(ext, ".markdown") || !strcasecmp(ext, ".mdown") || !strcasecmp(ext, ".mkd")) {
        E.syntaxLanguage = SYNTAX_MARKDOWN;
        language = tree_sitter_markdown();
        shared = &sharedMarkdownQuery;
        query = markdownHighlightQuery;
    } else if (!strcasecmp(ext, ".asm") || !strcasecmp(ext, ".nasm") || !strcasecmp(ext, ".inc")) {
        E.syntaxLanguage = SYNTAX_NASM;
        language = tree_sitter_nasm();
        shared = &sharedNasmQuery;
        query = nasmHighlightQuery;
    } else if (!strcmp(ext, ".c") || !strcmp(ext, ".h")) {
        E.syntaxLanguage = SYNTAX_C;
        language = tree_sitter_c();
        shared = &sharedCQuery;
        query = cHighlightQuery;
    } else return 0;
    E.parser = ts_parser_new();
    if (!E.parser || !ts_parser_set_language(E.parser, language)) {
        editorFreeSyntax();
        editorSetStatusMessage(" Tree-sitter: incompatible grammar");
        return -1;
    }
    uint32_t errorOffset = 0;
    TSQueryError errorType = TSQueryErrorNone;
    if (!*shared) *shared = ts_query_new(language, query, (uint32_t)strlen(query), &errorOffset, &errorType);
    E.query = *shared;
    if (!E.query) {
        editorFreeSyntax();
        editorSetStatusMessage(" Tree-sitter query error %d at %u", (int)errorType, (unsigned int)errorOffset);
        return -1;
    }
    if (E.syntaxLanguage == SYNTAX_MARKDOWN) {
        if (!sharedMarkdownInlineParser) {
            TSParser *parser = ts_parser_new();
            if (parser && ts_parser_set_language(parser, tree_sitter_markdown_inline())) sharedMarkdownInlineParser = parser;
            else if (parser) ts_parser_delete(parser);
        }
        if (!sharedMarkdownInlineQuery)
            sharedMarkdownInlineQuery = ts_query_new(tree_sitter_markdown_inline(), markdownInlineHighlightQuery,
                (uint32_t)(sizeof(markdownInlineHighlightQuery) - 1), &errorOffset, &errorType);
        if (!sharedMarkdownInlineCursor) sharedMarkdownInlineCursor = ts_query_cursor_new();
        if (!sharedMarkdownInlineParser || !sharedMarkdownInlineQuery || !sharedMarkdownInlineCursor) {
            editorFreeSyntax();
            editorSetStatusMessage(" Markdown inline initialization failed (%d at %u)", (int)errorType, (unsigned int)errorOffset);
            return -1;
        }
    }
    E.syntaxDirty = E.syntaxParseDirty = E.syntaxPaintDirty = E.syntaxBracketsDirty = 1;
    return 1;
}

static unsigned char editorMarkdownAttributes(unsigned char hl) {
    switch (hl) {
        case HL_MD_HEADING: case HL_MD_STRONG: return MD_BOLD;
        case HL_MD_EMPHASIS: return MD_ITALIC;
        case HL_MD_LINK: return MD_UNDERLINE;
        case HL_MD_STRIKE: return MD_STRIKE;
        default: return 0;
    }
}

static void editorMarkdownAddRun(erow *row, uint32_t from, uint32_t to, uint32_t hl) {
    if (from > to || (from == to && ((hl & 255u) < MD_HIDE || (hl & 255u) == MD_HIDE))) return;
    if (!row->mdPaint) { row->mdPaint = xmalloc(sizeof(*row->mdPaint)); *row->mdPaint = (markdownRowPaint){0}; }
    markdownRowPaint *paint = row->mdPaint;
    if (paint->nextCount == paint->nextCapacity) {
        paint->nextCapacity = editorGrowCapacity(paint->nextCapacity, paint->nextCount + 1);
        paint->next = xrealloc(paint->next, paint->nextCapacity * sizeof(*paint->next));
    }
    paint->next[paint->nextCount++] = (markdownRun){from, to, hl};
}

static int editorMarkdownRunCompare(const void *a, const void *b) {
    const markdownRun *x = a, *y = b;
    if (x->from != y->from) return x->from < y->from ? -1 : 1;
    if ((x->from == x->to) != (y->from == y->to)) return x->from == x->to ? -1 : 1;
    if (x->to != y->to) return x->to > y->to ? -1 : 1;
    return x->hl < y->hl ? -1 : x->hl > y->hl;
}

static void editorMarkdownBuildLayout(markdownRowPaint *paint) {
    paint->layoutCount = 0;
    paint->heading = paint->codeBlock = 0;
    for (size_t i = 0; i < paint->nextCount; i++) {
        markdownRun run = paint->next[i];
        unsigned int kind = run.hl & 255u;
        if (kind >= MD_HEADING_1 && kind <= MD_HEADING_6) paint->heading = (int)(kind - MD_HEADING_1 + 1);
        else if (kind == MD_CODE_BG) paint->codeBlock = 1;
        else if (kind >= MD_HIDE && kind <= MD_HEADING_ICON) {
            if (paint->layoutCount == paint->layoutCapacity) {
                paint->layoutCapacity = editorGrowCapacity(paint->layoutCapacity, paint->layoutCount + 1);
                paint->layout = xrealloc(paint->layout, paint->layoutCapacity * sizeof(*paint->layout));
            }
            paint->layout[paint->layoutCount++] = run;
        }
    }
    if (paint->layoutCount > 1) qsort(paint->layout, paint->layoutCount, sizeof(*paint->layout), editorMarkdownRunCompare);
    size_t used = 0;
    for (size_t i = 0; i < paint->layoutCount; i++) {
        markdownRun run = paint->layout[i];
        if (used && run.from < paint->layout[used - 1].to) {
            if ((run.hl & 255u) == MD_HIDE && (paint->layout[used - 1].hl & 255u) == MD_HIDE && run.to > paint->layout[used - 1].to)
                paint->layout[used - 1].to = run.to;
            continue;
        }
        if (used && run.from == run.to && run.from == paint->layout[used - 1].from && run.hl == paint->layout[used - 1].hl) continue;
        paint->layout[used++] = run;
    }
    paint->layoutCount = used;
}

static void editorMarkdownFinishRow(erow *row) {
    markdownRowPaint *paint = row->mdPaint;
    if (!paint) return;
    if (!paint->nextCount) { editorFreeRowHighlights(row); return; }
    int same = paint->size == row->size && paint->oldCount == paint->nextCount &&
        (!paint->nextCount || !memcmp(paint->old, paint->next, paint->nextCount * sizeof(*paint->next)));
    if (!same || paint->layoutTemporary) editorMarkdownBuildLayout(paint);
    paint->layoutTemporary = 0;
    if (!same || (row->size && !row->hl)) {
        if ((size_t)row->size > row->hlCapacity) {
            row->hlCapacity = editorGrowCapacity(row->hlCapacity, (size_t)row->size);
            row->hl = xrealloc(row->hl, row->hlCapacity);
            paint->attrs = xrealloc(paint->attrs, row->hlCapacity);
        } else if (row->size && !paint->attrs) paint->attrs = xmalloc(row->hlCapacity);
        if (row->size) {
            memset(row->hl, HL_NORMAL, (size_t)row->size);
            memset(paint->attrs, 0, (size_t)row->size);
        }
        for (size_t i = 0; i < paint->nextCount; i++) {
            markdownRun run = paint->next[i];
            if (run.hl >= MD_HIDE) continue;
            unsigned char attr = editorMarkdownAttributes((unsigned char)run.hl);
            for (uint32_t x = run.from; x < run.to; x++) {
                if (run.hl > row->hl[x]) row->hl[x] = (unsigned char)run.hl;
                paint->attrs[x] |= attr;
            }
        }
        for (size_t i = 0; i < paint->nextCount; i++) {
            markdownRun run = paint->next[i];
            if (run.hl < MD_INJECT_BASE || run.hl >= MD_INJECT_BASE + HL_RAINBOW_COUNT) continue;
            unsigned char color = (unsigned char)(run.hl - MD_INJECT_BASE);
            for (uint32_t x = run.from; x < run.to; x++) {
                if (row->hl[x] >= HL_MD_QUOTE || row->hl[x] < color) row->hl[x] = color;
                paint->attrs[x] = 0;
            }
        }
        paint->size = row->size;
        markdownRun *swap = paint->old;
        size_t capacity = paint->oldCapacity;
        paint->old = paint->next; paint->oldCount = paint->nextCount; paint->oldCapacity = paint->nextCapacity;
        paint->next = swap; paint->nextCapacity = capacity;
    }
    paint->nextCount = 0;
}

static void editorSyntaxPaintRange(TSPoint start, TSPoint end, unsigned char hl) {
    if (hl == HL_NORMAL) return;
    if (start.row >= (uint32_t)E.numrows || end.row < start.row) return;
    for (uint32_t y = start.row > (uint32_t)E.syntaxPaintFirst ? start.row : (uint32_t)E.syntaxPaintFirst; y < (uint32_t)E.syntaxPaintEnd && y <= end.row; y++) {
        erow *row = &E.row[y];
        uint32_t size = (uint32_t)row->size;
        uint32_t from = y == start.row ? start.column : 0;
        uint32_t to = y == end.row ? end.column : size;
        if (from > size) from = size;
        if (to > size) to = size;
        if (y == end.row && y != start.row && end.column == 0) continue;
        if (E.syntaxLanguage == SYNTAX_MARKDOWN) editorMarkdownAddRun(row, from, to, hl);
        else for (uint32_t x = from; x < to; x++) {
            if (hl > row->hl[x]) row->hl[x] = hl;
        }
    }
}

static void editorSyntaxPaint(TSNode node, unsigned char hl) {
    editorSyntaxPaintRange(ts_node_start_point(node), ts_node_end_point(node), hl);
}

static void editorPaintNasmDirectiveAt(TSPoint point) {
    if (point.row < (uint32_t)E.syntaxPaintFirst || point.row >= (uint32_t)E.syntaxPaintEnd) return;
    erow *row = &E.row[point.row];
    uint32_t x = point.column;
    while (x < (uint32_t)row->size && (row->chars[x] == ' ' || row->chars[x] == '\t' || row->chars[x] == '[')) x++;
    unsigned char color = x < (uint32_t)row->size && row->chars[x] == '%' ? HL_PREPROCESSOR : HL_KEYWORD;
    for (; x < (uint32_t)row->size; x++) {
        unsigned char c = (unsigned char)row->chars[x];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '%' || c == '_')) break;
        if (row->hl[x] < color) row->hl[x] = color;
    }
}

static void editorPaintNasmDirective(TSNode node) {
    TSPoint start = ts_node_start_point(node), end = ts_node_end_point(node);
    editorPaintNasmDirectiveAt(start);
    const char *type = ts_node_type(node);
    if (end.row > start.row && (!strcmp(type, "preproc_multiline_macro") || !strcmp(type, "preproc_if") ||
        !strcmp(type, "preproc_rep_loop") || !strcmp(type, "struc_declaration") || !strcmp(type, "struc_instance"))) {
        if (end.column) editorPaintNasmDirectiveAt((TSPoint){end.row, 0});
    }
}

static TSQueryCursor *editorSyntaxCursor(void) {
    if (!sharedQueryCursor) sharedQueryCursor = ts_query_cursor_new();
    return sharedQueryCursor;
}

static int editorSyntaxLiteralNode(TSNode node) {
    while (!ts_node_is_null(node)) {
        const char *type = ts_node_type(node);
        if (!strcmp(type, "comment")) return 1;
        if (!strcmp(type, "string_literal") || !strcmp(type, "system_lib_string")) return 2;
        if (!strcmp(type, "char_literal")) return 3;
        node = ts_node_parent(node);
    }
    return 0;
}

static void editorSyntaxParse(void) {
    if (!E.parser || !E.syntaxParseDirty) return;
    E.syntaxInputLength = E.syntaxBytes; E.syntaxLengthValid = 1;
    size_t len = E.syntaxInputLength;
    if (len > SYNTAX_MAX_BYTES) {
        if (!E.syntaxLimited) editorSetStatusMessage(" Tree-sitter paused: file exceeds 4 MiB");
        if (!E.syntaxLimited) { editorSyntaxClear(); editorSyntaxResetTree(); }
        E.syntaxLimited = 1; E.syntaxParseDirty = 0;
        return;
    }
    if (E.syntaxLimited) editorSetStatusMessage(" Tree-sitter resumed");
    E.syntaxLimited = 0;
    TSInput input = {.payload = activeBuffer, .read = editorSyntaxRead, .encoding = TSInputEncodingUTF8};
    TSTree *tree = ts_parser_parse(E.parser, E.syntaxTree, input);
    int keepBrackets = 0;
    if (tree && E.syntaxTree && E.bracketReuse && !ts_node_has_error(ts_tree_root_node(tree))) {
        uint32_t count = 0;
        TSRange *ranges = ts_tree_get_changed_ranges(E.syntaxTree, tree, &count);
        keepBrackets = count == 0;
        free(ranges);
        if (keepBrackets) editorShiftBracketColumns();
    }
    E.bracketReuse = 0;
    if (E.syntaxTree) ts_tree_delete(E.syntaxTree);
    E.syntaxTree = tree;
    E.syntaxParseDirty = 0; E.syntaxPaintDirty = 1; E.syntaxBracketsDirty = !keepBrackets;
    if (!tree) {
        editorSyntaxClear(); editorSyntaxResetTree(); E.syntaxParseDirty = 0;
        editorSetStatusMessage(" Tree-sitter: parse failed");
    }
}

static int editorSyntaxContext(void) {
    if (E.syntaxLanguage == SYNTAX_MARKDOWN) return 0;
    editorSyntaxParse();
    if (E.cy >= E.numrows) return 0;
    erow *row = &E.row[E.cy];
    int context = 0;
    if (E.syntaxLanguage == SYNTAX_NASM) {
        if (E.syntaxTree) {
            TSPoint at = {(uint32_t)E.cy, (uint32_t)E.cx};
            TSPoint left = {at.row, at.column ? at.column - 1 : 0};
            TSNode node = ts_node_descendant_for_point_range(ts_tree_root_node(E.syntaxTree), left, at);
            for (; !ts_node_is_null(node); node = ts_node_parent(node)) {
                TSPoint start = ts_node_start_point(node), end = ts_node_end_point(node);
                if (start.row < at.row && end.row >= at.row && !strcmp(ts_node_type(node), "comment")) return 1;
            }
        }
        for (int i = 0; i < E.cx; i++) {
            char c = row->chars[i];
            if (context) {
                if (context == 5 && c == '\\' && i + 1 < E.cx) { i++; continue; }
                if (c == (context == 2 ? '"' : context == 3 ? '\'' : '`')) context = 0;
            } else if (c == ';') return 1;
            else if (c == '"') context = 2;
            else if (c == '\'') context = 3;
            else if (c == '`') context = 5;
        }
        return context;
    }
    if (E.syntaxTree) {
        TSPoint at = {(uint32_t)E.cy, (uint32_t)E.cx};
        TSPoint left = {at.row, at.column ? at.column - 1 : 0};
        TSNode root = ts_tree_root_node(E.syntaxTree);
        TSNode near = ts_node_descendant_for_point_range(root, left, at);
        for (TSNode n = near; !ts_node_is_null(n); n = ts_node_parent(n)) {
            const char *type = ts_node_type(n);
            TSPoint start = ts_node_start_point(n), end = ts_node_end_point(n);
            int inside = (start.row < at.row || (start.row == at.row && start.column < at.column)) && (end.row > at.row || (end.row == at.row && end.column > at.column));
            if (inside && !strcmp(type, "comment")) return 1;
            if (inside && (!strcmp(type, "string_literal") || !strcmp(type, "system_lib_string"))) return 2;
            if (inside && !strcmp(type, "char_literal")) return 3;
            if (!strcmp(type, "comment") && end.row == at.row && end.column == at.column && start.row == at.row && start.column + 1 < (uint32_t)row->size && row->chars[start.column] == '/' && row->chars[start.column + 1] == '/') return 1;
        }
        if (!ts_node_has_error(root)) return 0;

        TSPoint first = {(uint32_t)E.cy, 0};
        TSPoint next = {(uint32_t)E.cy, row->size ? 1u : 0u};
        TSNode node = ts_node_descendant_for_point_range(ts_tree_root_node(E.syntaxTree), first, next);
        while (!ts_node_is_null(node)) {
            TSPoint start = ts_node_start_point(node);
            const char *type = ts_node_type(node);
            if (start.row < first.row) {
                if (!strcmp(type, "comment")) { context = 4; break; }
                if (!strcmp(type, "string_literal")) { context = 2; break; }
                if (!strcmp(type, "char_literal")) { context = 3; break; }
            }
            node = ts_node_parent(node);
        }
    }
    for (int i = 0; i < E.cx; i++) {
        char c = row->chars[i], n = i + 1 < E.cx ? row->chars[i + 1] : 0;
        if (context == 4) { if (c == '*' && n == '/') { context = 0; i++; } continue; }
        if (context == 2 || context == 3) {
            if (c == '\\' && i + 1 < E.cx) { i++; continue; }
            if (c == (context == 2 ? '"' : '\'')) context = 0;
            continue;
        }
        if (c == '/' && n == '/') return 1;
        if (c == '/' && n == '*') { context = 4; i++; }
        else if (c == '"') context = 2;
        else if (c == '\'') context = 3;
    }
    return context == 4 ? 1 : context;
}

static void editorRainbowBrackets(void) {
    if (!E.syntaxBracketsDirty) return;
    E.syntaxBracketsDirty = 0; E.syntaxBracketCount = 0;
    if (!E.syntaxTree || E.syntaxLanguage == SYNTAX_MARKDOWN) return;
    TSQuery **bracketQuery = E.syntaxLanguage == SYNTAX_NASM ? &sharedNasmBracketQuery : &sharedBracketQuery;
    if (!*bracketQuery) {
        static const char query[] = "[\"(\" \")\" \"[\" \"]\" \"{\" \"}\"] @bracket";
        uint32_t offset = 0; TSQueryError error = TSQueryErrorNone;
        const TSLanguage *language = E.syntaxLanguage == SYNTAX_NASM ? tree_sitter_nasm() : tree_sitter_c();
        *bracketQuery = ts_query_new(language, query, (uint32_t)(sizeof(query) - 1), &offset, &error);
    }
    TSQueryCursor *cursor = editorSyntaxCursor();
    if (!cursor || !*bracketQuery) return;
    ts_query_cursor_set_point_range(cursor, (TSPoint){0, 0}, (TSPoint){UINT32_MAX, UINT32_MAX});
    ts_query_cursor_exec(cursor, *bracketQuery, ts_tree_root_node(E.syntaxTree));
    TSQueryMatch match; uint32_t capture;
    size_t top = SIZE_MAX, depth = 0;
    while (ts_query_cursor_next_capture(cursor, &match, &capture)) {
        TSNode node = match.captures[capture].node;
        if (editorSyntaxLiteralNode(node)) continue;
        TSPoint point = ts_node_start_point(node), end = ts_node_end_point(node);
        if (end.row != point.row || end.column != point.column + 1) continue;
        if (point.row >= (uint32_t)E.numrows || point.column >= (uint32_t)E.row[point.row].size) continue;
        char c = E.row[point.row].chars[point.column];
        char expected = c == '(' ? ')' : c == '[' ? ']' : c == '{' ? '}' : 0;
        if (!expected && c != ')' && c != ']' && c != '}') continue;
        if (E.syntaxBracketCount == E.syntaxBracketCapacity) {
            E.syntaxBracketCapacity = editorGrowCapacity(E.syntaxBracketCapacity, E.syntaxBracketCount + 1);
            E.syntaxBrackets = xrealloc(E.syntaxBrackets, E.syntaxBracketCapacity * sizeof(*E.syntaxBrackets));
        }
        size_t i = E.syntaxBracketCount++;
        E.syntaxBrackets[i] = (syntaxBracket){point, HL_BRACKET, expected, top, SIZE_MAX};
        if (expected) { top = i; depth++; }
        else if (top != SIZE_MAX && E.syntaxBrackets[top].expected == c) {
            depth--;
            unsigned char color = (unsigned char)(HL_RAINBOW_0 + depth % (HL_RAINBOW_COUNT - HL_RAINBOW_0));
            E.syntaxBrackets[top].color = E.syntaxBrackets[i].color = color;
            E.syntaxBrackets[top].mate = i;
            E.syntaxBrackets[i].mate = top;
            top = E.syntaxBrackets[top].previous;
        } else { top = SIZE_MAX; depth = 0; }
    }
}

static char editorClosingBracket(char c) {
    return c == '(' ? ')' : c == '[' ? ']' : c == '{' ? '}' : 0;
}

static int editorBracketFallback(int targetY, int targetX, TSPoint *mate) {
    typedef struct { TSPoint point; char expected; } bracketEntry;
    bracketEntry *stack = NULL;
    size_t count = 0, capacity = 0, target = SIZE_MAX;
    int context = 0, found = 0;
    int cLang = E.syntaxLanguage == SYNTAX_C;
    int nasm = E.syntaxLanguage == SYNTAX_NASM;
    for (int y = 0; y < E.numrows; y++) {
        erow *row = &E.row[y];
        for (int x = 0; x < row->size; x++) {
            char c = row->chars[x], next = x + 1 < row->size ? row->chars[x + 1] : 0;
            int at = y == targetY && x == targetX;
            if (context == 1) { if (at) goto done; continue; }
            if (context == 4) {
                if (at) goto done;
                if (c == '*' && next == '/') { context = 0; x++; }
                continue;
            }
            if (context) {
                if (at) goto done;
                if ((cLang || context == 5) && c == '\\' && x + 1 < row->size) {
                    if (y == targetY && x + 1 == targetX) goto done;
                    x++; continue;
                }
                if (c == (context == 2 ? '"' : context == 3 ? '\'' : '`')) context = 0;
                continue;
            }
            if ((cLang && c == '/' && next == '/') || (nasm && c == ';')) {
                if (y == targetY && targetX >= x) goto done;
                if (cLang) context = 1;
                break;
            }
            if (cLang && c == '/' && next == '*') { context = 4; x++; continue; }
            if ((cLang || nasm) && (c == '"' || c == '\'' || (nasm && c == '`'))) {
                context = c == '"' ? 2 : c == '\'' ? 3 : 5;
                continue;
            }
            char expected = editorClosingBracket(c);
            if (expected) {
                if (count == capacity) {
                    capacity = editorGrowCapacity(capacity, count + 1);
                    stack = xrealloc(stack, capacity * sizeof(*stack));
                }
                if (at) target = count;
                stack[count++] = (bracketEntry){{(uint32_t)y, (uint32_t)x}, expected};
            } else if (c == ')' || c == ']' || c == '}') {
                if (!count || stack[count - 1].expected != c) {
                    if (at || target != SIZE_MAX) goto done;
                    count = 0;
                    continue;
                }
                count--;
                if (at) { *mate = stack[count].point; found = 1; goto done; }
                if (target == count) { *mate = (TSPoint){(uint32_t)y, (uint32_t)x}; found = 1; goto done; }
            }
        }
        if (y == targetY && target == SIZE_MAX) break;
        if (context != 4 && (!cLang || !row->size || row->chars[row->size - 1] != '\\')) context = 0;
    }
done:
    free(stack);
    return found;
}

static int editorFindBracketMate(int y, int x, TSPoint *mate) {
    if (y < 0 || y >= E.numrows || x < 0 || x >= E.row[y].size) return 0;
    char c = E.row[y].chars[x];
    if (!c || !strchr("()[]{}", c)) return 0;
    if (E.syntaxLanguage == SYNTAX_MARKDOWN) {
        erow *row = &E.row[y];
        char close = editorClosingBracket(c);
        if (close && x + 1 < row->size && row->chars[x + 1] == close && !editorMarkdownEscaped(row, x)) {
            *mate = (TSPoint){(uint32_t)y, (uint32_t)x + 1};
            return 1;
        }
        if (x > 0 && editorClosingBracket(row->chars[x - 1]) == c && !editorMarkdownEscaped(row, x - 1)) {
            *mate = (TSPoint){(uint32_t)y, (uint32_t)x - 1};
            return 1;
        }
        return 0;
    }
    if (E.parser) {
        editorSyntaxParse();
        editorRainbowBrackets();
        size_t lo = 0, hi = E.syntaxBracketCount;
        while (lo < hi) {
            size_t mid = lo + (hi - lo) / 2;
            TSPoint p = E.syntaxBrackets[mid].point;
            if (p.row < (uint32_t)y || (p.row == (uint32_t)y && p.column < (uint32_t)x)) lo = mid + 1;
            else hi = mid;
        }
        if (lo < E.syntaxBracketCount) {
            syntaxBracket *b = &E.syntaxBrackets[lo];
            if (b->point.row == (uint32_t)y && b->point.column == (uint32_t)x && b->mate < E.syntaxBracketCount) {
                *mate = E.syntaxBrackets[b->mate].point;
                return 1;
            }
        }
        if (E.syntaxTree && !ts_node_has_error(ts_tree_root_node(E.syntaxTree))) return 0;
    }
    return editorBracketFallback(y, x, mate);
}

static void editorSyntaxPaintRainbow(void) {
    size_t lo = 0, hi = E.syntaxBracketCount;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (E.syntaxBrackets[mid].point.row < (uint32_t)E.syntaxPaintFirst) lo = mid + 1; else hi = mid;
    }
    for (size_t i = lo; i < E.syntaxBracketCount; i++) {
        syntaxBracket *b = &E.syntaxBrackets[i];
        if (b->point.row >= (uint32_t)E.syntaxPaintEnd) break;
        erow *row = &E.row[b->point.row];
        if (row->hl && b->point.column < (uint32_t)row->size && row->hl[b->point.column] == HL_BRACKET) row->hl[b->point.column] = b->color;
    }
}

static TSRange editorMarkdownRelativeRange(TSRange r, uint32_t byte, uint32_t row) {
    r.start_byte -= byte; r.end_byte -= byte;
    r.start_point.row -= row; r.end_point.row -= row;
    return r;
}

static int editorMarkdownSource(TSRange first, uint32_t length, char *copy, const char *compare) {
    TSPoint point = first.start_point;
    uint32_t offset = 0;
    while (offset < length) {
        uint32_t n;
        const char *data = editorSyntaxRead(activeBuffer, first.start_byte + offset, point, &n);
        if (!n) return 0;
        if (n > length - offset) n = length - offset;
        if (compare && memcmp(data, compare + offset, n)) return 0;
        if (copy) memcpy(copy + offset, data, n);
        if (point.row >= (uint32_t)E.numrows) return 0;
        if (point.column == (uint32_t)E.row[point.row].size) { point.row++; point.column = 0; }
        else point.column += n;
        offset += n;
    }
    return 1;
}

static markdownInlineCache *editorMarkdownCacheFindKind(const TSRange *ranges, uint32_t count, uint32_t length, int kind) {
    markdownInlineCache **link = &E.mdInlineCache;
    while (*link) {
        markdownInlineCache *entry = *link;
        int same = entry->kind == kind && entry->sourceLength == length && entry->rangeCount == count;
        for (uint32_t i = 0; same && i < count; i++) {
            TSRange a = editorMarkdownRelativeRange(ranges[i], ranges[0].start_byte, ranges[0].start_point.row);
            TSRange b = entry->ranges[i];
            same = a.start_byte == b.start_byte && a.end_byte == b.end_byte &&
                a.start_point.row == b.start_point.row && a.start_point.column == b.start_point.column &&
                a.end_point.row == b.end_point.row && a.end_point.column == b.end_point.column;
        }
        if (same && editorMarkdownSource(ranges[0], length, NULL, entry->source)) {
            *link = entry->next;
            entry->next = E.mdInlineCache;
            E.mdInlineCache = entry;
            return entry;
        }
        link = &entry->next;
    }
    return NULL;
}

static markdownInlineCache *editorMarkdownCacheFind(const TSRange *ranges, uint32_t count, uint32_t length) {
    return editorMarkdownCacheFindKind(ranges, count, length, 0);
}

static void editorMarkdownCacheStore(markdownInlineCache *entry) {
    entry->cost = sizeof(*entry) + entry->sourceLength + (size_t)entry->rangeCount * sizeof(*entry->ranges) + entry->spanCapacity * sizeof(*entry->spans);
    if (entry->cost > MD_CACHE_MAX_BYTES) { editorMarkdownFreeCacheEntry(entry); return; }
    while (E.mdCacheCount >= MD_CACHE_MAX_ENTRIES || E.mdCacheBytes > MD_CACHE_MAX_BYTES - entry->cost) {
        markdownInlineCache **tail = &E.mdInlineCache;
        while ((*tail)->next) tail = &(*tail)->next;
        E.mdCacheBytes -= (*tail)->cost;
        E.mdCacheCount--;
        editorMarkdownFreeCacheEntry(*tail);
        *tail = NULL;
    }
    entry->next = E.mdInlineCache;
    E.mdInlineCache = entry;
    E.mdCacheBytes += entry->cost;
    E.mdCacheCount++;
}

static void editorMarkdownReplay(const markdownInlineCache *entry, uint32_t row) {
    for (size_t i = 0; i < entry->spanCount; i++) {
        markdownSpan span = entry->spans[i];
        span.start.row += row; span.end.row += row;
        editorSyntaxPaintRange(span.start, span.end, span.hl);
    }
}

static int editorMarkdownPointBefore(TSPoint a, TSPoint b) {
    return a.row < b.row || (a.row == b.row && a.column < b.column);
}

static int editorMarkdownInsideCode(TSPoint start, TSPoint end, TSPoint at) {
    return editorMarkdownPointBefore(start, at) && editorMarkdownPointBefore(at, end);
}

static int editorMarkdownRemember(markdownInlineCache **slot, TSPoint start, TSPoint end, unsigned char hl, uint32_t base) {
    markdownInlineCache *entry = *slot;
    if (!entry) return 0;
    if (entry->spanCount >= MD_CACHE_MAX_SPANS) {
        editorMarkdownFreeCacheEntry(entry); *slot = NULL; return 0;
    }
    if (entry->spanCount == entry->spanCapacity) {
        entry->spanCapacity = editorGrowCapacity(entry->spanCapacity, entry->spanCount + 1);
        entry->spans = xrealloc(entry->spans, entry->spanCapacity * sizeof(*entry->spans));
    }
    start.row -= base; end.row -= base;
    entry->spans[entry->spanCount++] = (markdownSpan){start, end, hl};
    return 1;
}

static void editorMarkdownInlineHide(TSPoint a, TSPoint b, const TSRange *ranges, uint32_t used,
                                     markdownInlineCache **entry, int paint) {
    if (!editorMarkdownPointBefore(a, b)) return;
    for (uint32_t j = 0; j < used; j++) {
        TSPoint from = editorMarkdownPointBefore(a, ranges[j].start_point) ? ranges[j].start_point : a;
        TSPoint to = editorMarkdownPointBefore(ranges[j].end_point, b) ? ranges[j].end_point : b;
        if (!editorMarkdownPointBefore(from, to)) continue;
        if (paint) editorSyntaxPaintRange(from, to, MD_HIDE);
        editorMarkdownRemember(entry, from, to, MD_HIDE, ranges[0].start_point.row);
    }
}

static void editorMarkdownInlineDecorate(TSNode node, const TSRange *ranges, uint32_t used,
                                         markdownInlineCache **entry, int paint) {
    const char *type = ts_node_type(node);
    if (!strcmp(type, "emphasis_delimiter") || !strcmp(type, "code_span_delimiter")) {
        TSNode parent = ts_node_parent(node);
        const char *kind = ts_node_is_null(parent) ? "" : ts_node_type(parent);
        if (strcmp(kind, "emphasis") && strcmp(kind, "strong_emphasis") && strcmp(kind, "strikethrough") && strcmp(kind, "code_span")) return;
        editorMarkdownInlineHide(ts_node_start_point(node), ts_node_end_point(node), ranges, used, entry, paint);
    } else if (!strcmp(type, "link_text")) {
        TSNode parent = ts_node_parent(node);
        if (ts_node_is_null(parent) || strcmp(ts_node_type(parent), "inline_link") || ts_node_has_error(parent)) return;
        TSPoint a = ts_node_start_point(node), b = ts_node_end_point(node);
        TSPoint first = ts_node_start_point(parent), last = ts_node_end_point(parent);
        if (editorMarkdownPointBefore(a, b)) {
            editorMarkdownInlineHide(first, a, ranges, used, entry, paint);
            editorMarkdownInlineHide(b, last, ranges, used, entry, paint);
        }
    }
}

static int editorProcessMarkdownInline(TSNode node, const TSPoint *probe) {
    uint32_t count = ts_node_named_child_count(node);
    uint32_t first = ts_node_start_byte(node), last = ts_node_end_byte(node);
    TSPoint start = ts_node_start_point(node), end = ts_node_end_point(node);
    if (first >= last) return 0;
    if (probe && last - first > MD_CACHE_MAX_SOURCE) return 1;
    TSRange single, *ranges = &single;
    if (count) ranges = xmalloc(((size_t)count + 1) * sizeof(*ranges));
    uint32_t used = 0;
    for (uint32_t i = 0; i < count; i++) {
        TSNode child = ts_node_named_child(node, i);
        uint32_t at = ts_node_start_byte(child), after = ts_node_end_byte(child);
        if (at > first) ranges[used++] = (TSRange){start, ts_node_start_point(child), first, at};
        if (after > first) { first = after; start = ts_node_end_point(child); }
    }
    if (first < last) ranges[used++] = (TSRange){start, end, first, last};
    if (!used) { if (ranges != &single) free(ranges); return 0; }
    uint32_t length = ranges[used - 1].end_byte - ranges[0].start_byte;
    int cacheable = length <= MD_CACHE_MAX_SOURCE && used <= 512;
    markdownInlineCache *entry = cacheable ? editorMarkdownCacheFind(ranges, used, length) : NULL;
    int literal = 0;
    if (entry) {
        if (probe) {
            for (size_t i = 0; i < entry->spanCount; i++) {
                markdownSpan span = entry->spans[i];
                if (span.hl != HL_MD_CODE) continue;
                span.start.row += ranges[0].start_point.row;
                span.end.row += ranges[0].start_point.row;
                if (editorMarkdownInsideCode(span.start, span.end, *probe)) { literal = 1; break; }
            }
        } else editorMarkdownReplay(entry, ranges[0].start_point.row);
        if (ranges != &single) free(ranges);
        return literal;
    }
    TSTree *tree = NULL;
    if (ts_parser_set_included_ranges(sharedMarkdownInlineParser, ranges, used)) {
        TSInput input = {.payload = activeBuffer, .read = editorSyntaxRead, .encoding = TSInputEncodingUTF8};
        ts_parser_reset(sharedMarkdownInlineParser);
        tree = ts_parser_parse(sharedMarkdownInlineParser, NULL, input);
    }
    if (!tree) { if (ranges != &single) free(ranges); return probe != NULL; }
    if (cacheable) {
        entry = xmalloc(sizeof(*entry)); *entry = (markdownInlineCache){0};
        entry->sourceLength = length;
        entry->rangeCount = used;
        entry->source = xmalloc(length);
        entry->ranges = xmalloc((size_t)used * sizeof(*ranges));
        for (uint32_t i = 0; i < used; i++) entry->ranges[i] = editorMarkdownRelativeRange(ranges[i], ranges[0].start_byte, ranges[0].start_point.row);
        if (!editorMarkdownSource(ranges[0], length, entry->source, NULL)) { editorMarkdownFreeCacheEntry(entry); entry = NULL; }
    }
    TSQueryCursor *cursor = sharedMarkdownInlineCursor;
    if (entry || probe) ts_query_cursor_set_point_range(cursor, (TSPoint){0, 0}, (TSPoint){UINT32_MAX, UINT32_MAX});
    else ts_query_cursor_set_point_range(cursor, (TSPoint){(uint32_t)E.syntaxPaintFirst, 0}, (TSPoint){(uint32_t)E.syntaxPaintEnd, 0});
    ts_query_cursor_exec(cursor, sharedMarkdownInlineQuery, ts_tree_root_node(tree));
    TSQueryMatch match;
    while (ts_query_cursor_next_match(cursor, &match)) {
        for (uint16_t i = 0; i < match.capture_count; i++) {
            TSQueryCapture cap = match.captures[i];
            uint32_t len = 0;
            const char *name = ts_query_capture_name_for_id(sharedMarkdownInlineQuery, cap.index, &len);
            unsigned char hl = editorSyntaxType(name, len);
            if ((len == 10 && !memcmp(name, "md_conceal", 10)) || !strcmp(ts_node_type(cap.node), "link_text")) {
                if (!probe || entry) editorMarkdownInlineDecorate(cap.node, ranges, used, &entry, !probe);
            }
            uint32_t a = ts_node_start_byte(cap.node), b = ts_node_end_byte(cap.node);
            uint32_t lo = 0, hi = used;
            while (lo < hi) {
                uint32_t mid = lo + (hi - lo) / 2;
                if (ranges[mid].end_byte <= a) lo = mid + 1; else hi = mid;
            }
            for (uint32_t j = lo; j < used && ranges[j].start_byte < b; j++) {
                TSPoint from = a < ranges[j].start_byte ? ranges[j].start_point : ts_node_start_point(cap.node);
                TSPoint to = b > ranges[j].end_byte ? ranges[j].end_point : ts_node_end_point(cap.node);
                if (probe) {
                    if (hl == HL_MD_CODE && editorMarkdownInsideCode(from, to, *probe)) literal = 1;
                } else editorSyntaxPaintRange(from, to, hl);
                if (hl != HL_NORMAL) editorMarkdownRemember(&entry, from, to, hl, ranges[0].start_point.row);
            }
        }
    }
    if (entry) editorMarkdownCacheStore(entry);
    ts_tree_delete(tree);
    if (ranges != &single) free(ranges);
    return literal;
}

static int editorMarkdownFenceLanguage(TSNode node);

static void editorMarkdownHeadingIcon(erow *row, uint32_t at, unsigned int level) {
    if (level >= 1 && level <= 6 && at <= (uint32_t)row->size)
        editorMarkdownAddRun(row, at, at, MD_HEADING_ICON | (level << 8));
}

static void editorMarkdownDecorateBlock(TSNode node) {
    const char *type = ts_node_type(node);
    TSPoint a = ts_node_start_point(node), b = ts_node_end_point(node);
    if (a.row >= (uint32_t)E.numrows || a.row < (uint32_t)E.syntaxPaintFirst || a.row >= (uint32_t)E.syntaxPaintEnd) return;
    erow *row = &E.row[a.row];
    if (a.column > (uint32_t)row->size) return;
    uint32_t end = b.row == a.row && b.column <= (uint32_t)row->size ? b.column : (uint32_t)row->size;
    if (!strcmp(type, "atx_heading")) {
        uint32_t x = a.column;
        while (x < end && row->chars[x] == '#') x++;
        unsigned int level = x - a.column;
        if (level < 1 || level > 6) return;
        while (x < end && (row->chars[x] == ' ' || row->chars[x] == '\t')) x++;
        editorMarkdownAddRun(row, a.column, x, MD_HIDE);
        editorMarkdownHeadingIcon(row, x, level);
        editorMarkdownAddRun(row, a.column, end, MD_HEADING_1 + level - 1);
        uint32_t tail = end;
        while (tail > x && (row->chars[tail - 1] == ' ' || row->chars[tail - 1] == '\t')) tail--;
        uint32_t hashes = tail;
        while (hashes > x && row->chars[hashes - 1] == '#') hashes--;
        if (hashes < tail && hashes > x && (row->chars[hashes - 1] == ' ' || row->chars[hashes - 1] == '\t')) {
            while (hashes > x && (row->chars[hashes - 1] == ' ' || row->chars[hashes - 1] == '\t')) hashes--;
            editorMarkdownAddRun(row, hashes, end, MD_HIDE);
        }
    } else if (!strcmp(type, "setext_heading")) {
        uint32_t count = ts_node_named_child_count(node);
        for (uint32_t i = 0; i < count; i++) {
            TSNode child = ts_node_named_child(node, i);
            const char *name = ts_node_type(child);
            if (strcmp(name, "setext_h1_underline") && strcmp(name, "setext_h2_underline")) continue;
            TSPoint at = ts_node_start_point(child), stop = ts_node_end_point(child);
            unsigned char level = !strcmp(name, "setext_h1_underline") ? MD_HEADING_1 : MD_HEADING_1 + 1;
            editorSyntaxPaintRange(a, at, level);
            editorMarkdownHeadingIcon(row, a.column, level - MD_HEADING_1 + 1u);
            editorSyntaxPaintRange(at, stop, MD_RULE);
        }
    } else if (!strcmp(type, "list_marker_minus") || !strcmp(type, "list_marker_star") || !strcmp(type, "list_marker_plus")) {
        if (a.column < end) editorMarkdownAddRun(row, a.column, a.column + 1, MD_BULLET);
    } else if (!strcmp(type, "task_list_marker_checked") || !strcmp(type, "task_list_marker_unchecked")) {
        if (end >= a.column + 3) editorMarkdownAddRun(row, a.column, a.column + 3, !strcmp(type, "task_list_marker_checked") ? MD_CHECK : MD_UNCHECK);
    } else if (!strcmp(type, "block_quote_marker")) {
        if (a.column < end && row->chars[a.column] == '>') editorMarkdownAddRun(row, a.column, a.column + 1, MD_QUOTE_BAR);
    } else if (!strcmp(type, "thematic_break")) {
        editorMarkdownAddRun(row, a.column, end, MD_RULE);
    } else if (!strcmp(type, "fenced_code_block_delimiter")) {
        editorMarkdownAddRun(row, a.column, end, MD_FENCE_BAR);
        editorMarkdownAddRun(row, a.column, end, MD_CODE_BG);
    }
}

static void editorMarkdownInject(TSNode node) {
    TSNode parent = ts_node_parent(node);
    int lang = 0;
    uint32_t count = ts_node_named_child_count(parent);
    for (uint32_t i = 0; i < count; i++) {
        TSNode child = ts_node_named_child(parent, i);
        if (!strcmp(ts_node_type(child), "info_string")) { lang = editorMarkdownFenceLanguage(child); break; }
    }
    TSPoint start = ts_node_start_point(node), end = ts_node_end_point(node);
    editorSyntaxPaintRange(start, end, MD_CODE_BG);
    if (!lang) return;
    uint32_t first = ts_node_start_byte(node), last = ts_node_end_byte(node);
    if (last <= first || last - first > MD_CACHE_MAX_SOURCE) return;
    count = ts_node_named_child_count(node);
    if (count > 512) return;
    TSRange ranges[513];
    uint32_t used = 0;
    for (uint32_t i = 0; i < count; i++) {
        TSNode child = ts_node_named_child(node, i);
        uint32_t at = ts_node_start_byte(child), after = ts_node_end_byte(child);
        if (at > first) ranges[used++] = (TSRange){start, ts_node_start_point(child), first, at};
        if (after > first) { first = after; start = ts_node_end_point(child); }
    }
    if (first < last) ranges[used++] = (TSRange){start, end, first, last};
    if (!used) return;
    uint32_t length = ranges[used - 1].end_byte - ranges[0].start_byte;
    markdownInlineCache *entry = editorMarkdownCacheFindKind(ranges, used, length, lang);
    if (entry) { editorMarkdownReplay(entry, ranges[0].start_point.row); return; }
    TSParser **parser = &sharedMarkdownCodeParsers[lang - 1];
    TSQuery **query = lang == 1 ? &sharedCQuery : &sharedNasmQuery;
    const TSLanguage *language = lang == 1 ? tree_sitter_c() : tree_sitter_nasm();
    if (!*parser) {
        *parser = ts_parser_new();
        if (!*parser || !ts_parser_set_language(*parser, language)) {
            if (*parser) ts_parser_delete(*parser);
            *parser = NULL; return;
        }
    }
    if (!*query) {
        uint32_t offset = 0; TSQueryError error = TSQueryErrorNone;
        const char *text = lang == 1 ? cHighlightQuery : nasmHighlightQuery;
        *query = ts_query_new(language, text, (uint32_t)strlen(text), &offset, &error);
    }
    if (!sharedMarkdownCodeCursor) sharedMarkdownCodeCursor = ts_query_cursor_new();
    if (!*query || !sharedMarkdownCodeCursor || !ts_parser_set_included_ranges(*parser, ranges, used)) return;
    TSInput input = {.payload = activeBuffer, .read = editorSyntaxRead, .encoding = TSInputEncodingUTF8};
    ts_parser_reset(*parser);
    TSTree *tree = ts_parser_parse(*parser, NULL, input);
    if (!tree) return;
    if (length <= MD_CACHE_MAX_SOURCE) {
        entry = xmalloc(sizeof(*entry)); *entry = (markdownInlineCache){0};
        entry->kind = lang; entry->sourceLength = length; entry->rangeCount = used;
        entry->source = xmalloc(length); entry->ranges = xmalloc((size_t)used * sizeof(*ranges));
        for (uint32_t i = 0; i < used; i++) entry->ranges[i] = editorMarkdownRelativeRange(ranges[i], ranges[0].start_byte, ranges[0].start_point.row);
        if (!editorMarkdownSource(ranges[0], length, entry->source, NULL)) { editorMarkdownFreeCacheEntry(entry); entry = NULL; }
    }
    for (uint32_t i = 0; i < used; i++) {
        editorSyntaxPaintRange(ranges[i].start_point, ranges[i].end_point, MD_INJECT_BASE);
        editorMarkdownRemember(&entry, ranges[i].start_point, ranges[i].end_point, MD_INJECT_BASE, ranges[0].start_point.row);
    }
    TSQueryCursor *cursor = sharedMarkdownCodeCursor;
    ts_query_cursor_set_point_range(cursor, (TSPoint){0, 0}, (TSPoint){UINT32_MAX, UINT32_MAX});
    ts_query_cursor_exec(cursor, *query, ts_tree_root_node(tree));
    TSQueryMatch match;
    while (ts_query_cursor_next_match(cursor, &match)) {
        for (uint16_t i = 0; i < match.capture_count; i++) {
            TSQueryCapture cap = match.captures[i];
            uint32_t n = 0;
            const char *name = ts_query_capture_name_for_id(*query, cap.index, &n);
            unsigned char color = editorSyntaxType(name, n);
            TSPoint a = ts_node_start_point(cap.node), b = ts_node_end_point(cap.node);
            if (lang == 2 && n == 9 && !memcmp(name, "directive", 9) && a.row < (uint32_t)E.numrows) {
                erow *row = &E.row[a.row]; uint32_t x = a.column;
                while (x < (uint32_t)row->size && (row->chars[x] == ' ' || row->chars[x] == '\t' || row->chars[x] == '[')) x++;
                a.column = x; color = x < (uint32_t)row->size && row->chars[x] == '%' ? HL_PREPROCESSOR : HL_KEYWORD;
                while (x < (uint32_t)row->size && (isalnum((unsigned char)row->chars[x]) || row->chars[x] == '%' || row->chars[x] == '_')) x++;
                b = (TSPoint){a.row, x};
            }
            if (!color) continue;
            for (uint32_t j = 0; j < used; j++) {
                TSPoint from = editorMarkdownPointBefore(a, ranges[j].start_point) ? ranges[j].start_point : a;
                TSPoint to = editorMarkdownPointBefore(ranges[j].end_point, b) ? ranges[j].end_point : b;
                if (!editorMarkdownPointBefore(from, to)) continue;
                unsigned char hl = (unsigned char)(MD_INJECT_BASE + color);
                editorSyntaxPaintRange(from, to, hl);
                editorMarkdownRemember(&entry, from, to, hl, ranges[0].start_point.row);
            }
        }
    }
    if (entry) editorMarkdownCacheStore(entry);
    ts_tree_delete(tree);
}

#define MD_TABLE_COLS 32
#define MD_TABLE_ROWS 512

typedef struct markdownTableCell { int from, to; } markdownTableCell;

static int editorMarkdownTableCells(erow *row, markdownTableCell cells[MD_TABLE_COLS], int *begin) {
    int a = 0, b = row->size, count = 0;
    if (b > 4096 || memchr(row->chars, '\t', (size_t)b)) return 0;
    while (a < b && row->chars[a] == ' ') a++;
    *begin = a;
    while (b > a && row->chars[b - 1] == ' ') b--;
    if (a < b && row->chars[a] == '|') a++;
    if (b > a && row->chars[b - 1] == '|' && !editorMarkdownEscaped(row, b - 1)) b--;
    for (int x = a; x <= b; x++) {
        if (x < b && (row->chars[x] != '|' || editorMarkdownEscaped(row, x))) continue;
        if (count == MD_TABLE_COLS) return 0;
        int l = a, r = x;
        while (l < r && row->chars[l] == ' ') l++;
        while (r > l && row->chars[r - 1] == ' ') r--;
        cells[count++] = (markdownTableCell){l, r}; a = x + 1;
    }
    return count;
}

static int editorMarkdownTableWidth(erow *row, markdownTableCell cell, int concealed) {
    int width = editorRowCxToRx(row, cell.to) - editorRowCxToRx(row, cell.from);
    if (concealed && row->mdPaint) {
        markdownRowPaint *paint = row->mdPaint;
        for (size_t i = 0; i < paint->layoutCount; i++) {
            markdownRun run = paint->layout[i];
            if (run.hl != MD_HIDE || run.from >= (uint32_t)cell.to || run.to <= (uint32_t)cell.from) continue;
            int a = run.from > (uint32_t)cell.from ? (int)run.from : cell.from;
            int b = run.to < (uint32_t)cell.to ? (int)run.to : cell.to;
            width -= editorRowCxToRx(row, b) - editorRowCxToRx(row, a);
        }
    }
    return width < 0 ? 0 : width;
}

static void editorMarkdownTable(int first, int end) {
    if (first < 0 || end > E.numrows || end - first < 2 || end - first > MD_TABLE_ROWS) return;
    markdownTableCell cells[MD_TABLE_COLS];
    int width[MD_TABLE_COLS] = {0}, alignment[MD_TABLE_COLS] = {0}, begin;
    int count = editorMarkdownTableCells(&E.row[first], cells, &begin);
    if (!count) return;
    size_t bytes = 0;
    for (int y = first; y < end; y++) {
        erow *row = &E.row[y]; bytes += (size_t)row->size;
        if (bytes > 128u * 1024u || editorMarkdownTableCells(row, cells, &begin) != count) return;
        for (int i = 0; i < count; i++) {
            markdownTableCell c = cells[i];
            if (y == first + 1) {
                int a = c.from, b = c.to;
                int left = a < b && row->chars[a] == ':', right = a < b && row->chars[b - 1] == ':';
                a += left; b -= right;
                if (a >= b) return;
                for (int x = a; x < b; x++) if (row->chars[x] != '-') return;
                alignment[i] = left && right ? 2 : right ? 1 : 0;
            } else {
                int w = editorMarkdownTableWidth(row, c, 0);
                if (w > 240) return;
                if (w > width[i]) width[i] = w;
            }
        }
    }
    for (int i = 0; i < count; i++) if (width[i] < 3) width[i] = 3;
    for (int y = first > E.syntaxPaintFirst ? first : E.syntaxPaintFirst; y < end && y < E.syntaxPaintEnd; y++) {
        erow *row = &E.row[y];
        editorMarkdownTableCells(row, cells, &begin);
        if (row->mdPaint) { editorMarkdownBuildLayout(row->mdPaint); row->mdPaint->layoutTemporary = 1; }
        int padsL[MD_TABLE_COLS], padsR[MD_TABLE_COLS];
        for (int i = 0; i < count; i++) {
            int w = editorMarkdownTableWidth(row, cells[i], 1), pad = width[i] - w;
            if (pad < 0) pad = 0;
            padsL[i] = 1 + (alignment[i] == 1 ? pad : alignment[i] == 2 ? pad / 2 : 0);
            padsR[i] = 1 + pad - (padsL[i] - 1);
        }
        if (y == first + 1) {
            int at = begin;
            for (int i = 0; i < count; i++) {
                editorMarkdownAddRun(row, (uint32_t)at, (uint32_t)cells[i].from, MD_TABLE_CROSS);
                editorMarkdownAddRun(row, (uint32_t)cells[i].from, (uint32_t)cells[i].to, MD_TABLE_LINE | ((uint32_t)(width[i] + 2) << 8));
                at = cells[i].to;
            }
            editorMarkdownAddRun(row, (uint32_t)at, (uint32_t)row->size, MD_TABLE_CROSS);
        } else {
            int at = begin;
            for (int i = 0; i < count; i++) {
                int left = i ? padsR[i - 1] : 0, right = padsL[i];
                editorMarkdownAddRun(row, (uint32_t)at, (uint32_t)cells[i].from, MD_TABLE_EDGE | ((uint32_t)left << 8) | ((uint32_t)right << 18));
                at = cells[i].to;
            }
            editorMarkdownAddRun(row, (uint32_t)at, (uint32_t)row->size, MD_TABLE_EDGE | ((uint32_t)padsR[count - 1] << 8));
        }
    }
}

static void editorUpdateSyntax(void) {
    E.syntaxDirty = 0;
    if (!E.parser) return;
    editorSyntaxParse();
    if (!E.syntaxTree) return;
    int first = E.rowoff < E.numrows ? E.rowoff : E.numrows;
    int end = G.screenrows < E.numrows - first ? first + G.screenrows : E.numrows;
    if (!E.syntaxPaintDirty && first >= E.syntaxPaintFirst && end <= E.syntaxPaintEnd) return;
    E.syntaxPaintFirst = first > SYNTAX_MARGIN ? first - SYNTAX_MARGIN : 0;
    E.syntaxPaintEnd = E.numrows - end > SYNTAX_MARGIN ? end + SYNTAX_MARGIN : E.numrows;
    E.syntaxPaintDirty = 0;
    int cacheEnd = E.syntaxCacheEnd < E.numrows ? E.syntaxCacheEnd : E.numrows;
    for (int y = E.syntaxCacheFirst; y < cacheEnd; y++) {
        if (y >= E.syntaxPaintFirst && y < E.syntaxPaintEnd) continue;
        editorFreeRowHighlights(&E.row[y]);
    }
    E.syntaxCacheFirst = E.syntaxPaintFirst;
    E.syntaxCacheEnd = E.syntaxPaintEnd;
    editorRainbowBrackets();
    for (int y = E.syntaxPaintFirst; y < E.syntaxPaintEnd; y++) {
        erow *row = &E.row[y];
        if (E.syntaxLanguage == SYNTAX_MARKDOWN) {
            if (row->mdPaint) row->mdPaint->nextCount = 0;
            continue;
        }
        if (!row->size) continue;
        if ((size_t)row->size > row->hlCapacity) {
            row->hlCapacity = editorGrowCapacity(row->hlCapacity, (size_t)row->size);
            row->hl = xrealloc(row->hl, row->hlCapacity);
        }
        memset(row->hl, HL_NORMAL, (size_t)row->size);
    }
    TSQueryCursor *cursor = editorSyntaxCursor();
    if (!cursor || E.syntaxPaintFirst == E.syntaxPaintEnd) return;
    ts_query_cursor_set_point_range(cursor, (TSPoint){(uint32_t)E.syntaxPaintFirst, 0}, (TSPoint){(uint32_t)E.syntaxPaintEnd, 0});
    ts_query_cursor_exec(cursor, E.query, ts_tree_root_node(E.syntaxTree));
    TSNode tables[64]; size_t tableCount = 0;
    TSQueryMatch match;
    while (ts_query_cursor_next_match(cursor, &match)) {
        for (uint16_t i = 0; i < match.capture_count; i++) {
            TSQueryCapture cap = match.captures[i];
            uint32_t nameLen = 0;
            const char *name = ts_query_capture_name_for_id(E.query, cap.index, &nameLen);
            if (E.syntaxLanguage == SYNTAX_MARKDOWN && nameLen == 9 && !memcmp(name, "md_inline", 9))
                editorProcessMarkdownInline(cap.node, NULL);
            else if (E.syntaxLanguage == SYNTAX_MARKDOWN) {
                if (nameLen == 8 && !memcmp(name, "md_table", 8)) {
                    if (tableCount < sizeof(tables) / sizeof(*tables)) tables[tableCount++] = cap.node;
                } else {
                    editorSyntaxPaint(cap.node, editorSyntaxType(name, nameLen));
                    editorMarkdownDecorateBlock(cap.node);
                    if (!strcmp(ts_node_type(cap.node), "code_fence_content")) editorMarkdownInject(cap.node);
                    else if (!strcmp(ts_node_type(cap.node), "indented_code_block")) editorSyntaxPaint(cap.node, MD_CODE_BG);
                }
            }
            else if (E.syntaxLanguage == SYNTAX_NASM && nameLen == 9 && !memcmp(name, "directive", 9))
                editorPaintNasmDirective(cap.node);
            else editorSyntaxPaint(cap.node, editorSyntaxType(name, nameLen));
        }
    }
    if (E.syntaxLanguage == SYNTAX_MARKDOWN) {
        for (size_t i = 0; i < tableCount; i++) {
            TSPoint a = ts_node_start_point(tables[i]), b = ts_node_end_point(tables[i]);
            if (a.column == 0 && !ts_node_has_error(tables[i])) editorMarkdownTable((int)a.row, (int)b.row + (b.column != 0));
        }
        for (int y = E.syntaxPaintFirst; y < E.syntaxPaintEnd; y++) editorMarkdownFinishRow(&E.row[y]);
    } else editorSyntaxPaintRainbow();
}

static int editorMarkdownFenceLanguage(TSNode node) {
    TSPoint p = ts_node_start_point(node), end = ts_node_end_point(node);
    if (p.row >= (uint32_t)E.numrows) return 0;
    erow *row = &E.row[p.row];
    uint32_t limit = end.row == p.row && end.column < (uint32_t)row->size ? end.column : (uint32_t)row->size;
    uint32_t first = p.column;
    if (first > limit) return 0;
    while (first < limit && (row->chars[first] == ' ' || row->chars[first] == '\t')) first++;
    uint32_t last = first;
    while (last < limit && row->chars[last] != ' ' && row->chars[last] != '\t') last++;
    size_t n = last - first;
    const char *s = row->chars + first;
    if (n == 1 && (*s == 'c' || *s == 'C' || *s == 'h' || *s == 'H')) return 1;
    if ((n == 3 && !strncasecmp(s, "asm", 3)) || (n == 4 && !strncasecmp(s, "nasm", 4))) return 2;
    return 0;
}

static int editorMarkdownCodeContext(TSPoint start, int nasm) {
    int context = 0;
    size_t budget = 65536;
    if (start.row > (uint32_t)E.cy || (uint32_t)E.cy - start.row > 256) return -1;
    for (int y = (int)start.row; y <= E.cy; y++) {
        erow *row = &E.row[y];
        int first = y == (int)start.row ? (int)start.column : 0;
        int end = y == E.cy ? E.cx : row->size;
        if (first > end || end > row->size || (size_t)(end - first) > budget) return -1;
        budget -= (size_t)(end - first);
        for (int x = first; x < end; x++) {
            char c = row->chars[x], next = x + 1 < end ? row->chars[x + 1] : 0;
            if (context == 1) break;
            if (context == 4) {
                if (c == '*' && next == '/') { context = 0; x++; }
                continue;
            }
            if (context) {
                if ((!nasm || context == 5) && c == '\\' && next) { x++; continue; }
                if (c == (context == 2 ? '"' : context == 3 ? '\'' : '`')) context = 0;
                continue;
            }
            if (nasm && c == ';') context = 1;
            else if (!nasm && c == '/' && next == '/') { context = 1; x++; }
            else if (!nasm && c == '/' && next == '*') { context = 4; x++; }
            else if (c == '"') context = 2;
            else if (c == '\'') context = 3;
            else if (nasm && c == '`') context = 5;
        }
        if (y != E.cy && context != 4 && (nasm || !end || row->chars[end - 1] != '\\')) context = 0;
    }
    return context == 4 ? 1 : context;
}

static int editorMarkdownPairContext(int *context, int *nasm) {
    if (E.cy >= E.numrows) return 0;
    erow *row = &E.row[E.cy];
    TSPoint at = {(uint32_t)E.cy, (uint32_t)E.cx};
    editorSyntaxParse();
    if (E.syntaxTree) {
        TSPoint first = at, end = at;
        if (E.cx < row->size) end.column++;
        else if (first.column) first.column--;
        TSNode node = ts_node_descendant_for_point_range(ts_tree_root_node(E.syntaxTree), first, end);
        for (; !ts_node_is_null(node); node = ts_node_parent(node)) {
            const char *type = ts_node_type(node);
            if (!strcmp(type, "indented_code_block")) return 2;
            if ((!strcmp(type, "inline") || !strcmp(type, "pipe_table_cell")) &&
                editorProcessMarkdownInline(node, &at)) return 2;
            if (strcmp(type, "fenced_code_block")) continue;
            int lang = 0;
            TSNode content = {0};
            uint32_t count = ts_node_named_child_count(node);
            for (uint32_t i = 0; i < count; i++) {
                TSNode child = ts_node_named_child(node, i);
                const char *kind = ts_node_type(child);
                if (!strcmp(kind, "info_string")) lang = editorMarkdownFenceLanguage(child);
                else if (!strcmp(kind, "code_fence_content")) content = child;
            }
            if (!lang || ts_node_is_null(content)) return 2;
            TSPoint start = ts_node_start_point(content), stop = ts_node_end_point(content);
            if (editorMarkdownPointBefore(at, start) || !editorMarkdownPointBefore(at, stop)) return 2;
            *nasm = lang == 2;
            *context = editorMarkdownCodeContext(start, *nasm);
            return *context < 0 ? 2 : 1;
        }

    }
    int ticks = 0;
    for (int x = 0; x < E.cx;) {
        if (row->chars[x] == '\\' && !ticks && x + 1 < E.cx) { x += 2; continue; }
        if (row->chars[x] != '`') { x++; continue; }
        int first = x;
        while (x < E.cx && row->chars[x] == '`') x++;
        int n = x - first;
        if (!ticks) ticks = n;
        else if (ticks == n) ticks = 0;
    }
    return ticks ? 2 : 0;
}

static int editorLastRow(void) {
    int last = E.numrows;
    if (last > 0 && E.row[last - 1].eol == EOL_NONE) last--;
    return last;
}

static void editorEnterHex(void) {
    if (E.hexView) return;
    size_t total = 0, cursor = 0;
    for (int i = 0; i < E.numrows; i++) {
        erow *row = &E.row[i];
        size_t n = (size_t)row->size + (row->eol == EOL_CRLF ? 2u : row->eol == EOL_LF ? 1u : 0u);
        if (n >= SIZE_MAX - total) { editorSetStatusMessage(" File too large for HEX"); return; }
        if (i == E.cy) cursor = total + (size_t)E.cx;
        total += n;
    }
    if (E.cy == E.numrows) cursor = total;
    editorHexReserve(total);
    for (int i = 0; i < E.numrows; i++) {
        erow *row = &E.row[i];
        if (row->size) memcpy(E.hexData + E.hexLen, row->chars, (size_t)row->size);
        E.hexLen += (size_t)row->size;
        if (row->eol == EOL_CRLF) E.hexData[E.hexLen++] = '\r';
        if (row->eol != EOL_NONE) E.hexData[E.hexLen++] = '\n';
        editorFreeRow(row);
    }
    free(E.row); E.row = NULL; E.numrows = 0; E.rowCapacity = 0; E.textBytes = E.syntaxBytes = 0;
    memset(E.encodingCounts, 0, sizeof(E.encodingCounts));
    editorSyntaxResetTree();
    E.hexPos = cursor; E.hexTop = 0; E.hexNibble = -1;
    E.hexView = E.hexChanged = screenChanged = 1;
    E.hexEditing = 0; E.pendingPrefix = 0;
    E.matchY = E.matchX = -1;
}

static void editorLeaveHex(void) {
    if (!E.hexView) return;
    if (!editorBytesAreText() || !editorHexTextFits()) {
        editorSetStatusMessage(" Not valid UTF-8 text; staying in HEX");
        return;
    }
    editorBuildTextFromHex();
    if (!E.parser) editorInitTreeSitter();
    E.syntaxLimited = 0; screenChanged = 1;
    editorSetStatusMessage(" Text mode");
}

static int editorHexAddressWidth(void) {
    return E.hexLen > UINT32_MAX ? 16 : 8;
}

static int editorHexPrefix(void) {
    int width = editorHexAddressWidth() + 2;
    return G.screencols >= width + 2 ? width : 0;
}

static int editorHexColumns(void) {
    int room = G.screencols - editorHexPrefix();
    if (room >= 48) return 16;
    if (room >= 24) return 8;
    if (room >= 12) return 4;
    return 1;
}

static int editorHexHeight(void) {
    return G.screenrows > 1 ? G.screenrows - 1 : 0;
}

static void editorHexScroll(void) {
    size_t cols = (size_t)editorHexColumns();
    size_t row = E.hexPos / cols, last = E.hexLen / cols;
    size_t height = editorHexHeight() > 0 ? (size_t)editorHexHeight() : 1u;
    size_t maxTop = last >= height - 1 ? last - (height - 1) : 0;
    if (E.hexTop > maxTop) E.hexTop = maxTop;
    if (row < E.hexTop) E.hexTop = row;
    if (row - E.hexTop >= height) E.hexTop = row - height + 1;
}

static int editorMarkdownRendered(erow *row, int y, int mode, int focus) {
    return E.syntaxLanguage == SYNTAX_MARKDOWN && !E.mdSourceView && !E.syntaxLimited &&
        !E.syntaxPaintDirty && row->mdPaint && row->mdPaint->size == row->size &&
        (row->mdPaint->layoutCount || row->mdPaint->heading || row->mdPaint->codeBlock) &&
        row->size <= 65536 && !((mode == MODE_INSERT || mode == MODE_SEARCH) && y == focus);
}

static int editorMarkdownOpWidth(markdownRun run) {
    unsigned int kind = run.hl & 255u;
    if (kind == MD_HIDE) return 0;
    if (kind == MD_RULE) return G.screencols > 0 ? G.screencols : 1;
    if (kind == MD_FENCE_BAR) return 3;
    if (kind == MD_HEADING_ICON) return 2;
    if (kind == MD_TABLE_EDGE) return 1 + (int)((run.hl >> 8) & 1023u) + (int)(run.hl >> 18);
    if (kind == MD_TABLE_LINE || kind == MD_PADDING) return (int)(run.hl >> 8);
    return 1;
}

typedef struct markdownDisplayUnit {
    int from, to, rx, width, cp;
    uint32_t op;
} markdownDisplayUnit;

typedef struct markdownIterator {
    int x, rx;
    size_t op;
} markdownIterator;

static int editorMarkdownNext(erow *row, markdownIterator *it, markdownDisplayUnit *unit) {
    markdownRowPaint *paint = row->mdPaint;
    while (it->op < paint->layoutCount && paint->layout[it->op].from < (uint32_t)it->x) it->op++;
    *unit = (markdownDisplayUnit){.from = it->x, .rx = it->rx};
    if (it->op < paint->layoutCount && paint->layout[it->op].from == (uint32_t)it->x) {
        markdownRun run = paint->layout[it->op++];
        if (run.to > (uint32_t)row->size) return 0;
        unit->to = (int)run.to; unit->op = run.hl; unit->width = editorMarkdownOpWidth(run);
    } else {
        if (it->x >= row->size) return 0;
        int n = utf8Unit(row->chars + it->x, row->size - it->x, it->rx, &unit->width, &unit->cp);
        unit->to = it->x + n;
    }
    it->x = unit->to; it->rx += unit->width;
    return 1;
}

static int editorMarkdownCxToRx(erow *row, int cx) {
    markdownRowPaint *paint = row->mdPaint;
    if (!paint->layoutCount) return editorRowCxToRx(row, cx);
    if (row->simpleAscii) {
        int x = 0, rx = 0;
        for (size_t i = 0; i < paint->layoutCount; i++) {
            markdownRun run = paint->layout[i];
            if ((int)run.from > cx) return rx + cx - x;
            rx += (int)run.from - x;
            if (cx < (int)run.to) return rx + ((run.hl & 255u) == MD_TABLE_EDGE ? (int)((run.hl >> 8) & 1023u) : 0);
            rx += editorMarkdownOpWidth(run); x = (int)run.to;
        }
        return rx + cx - x;
    }
    markdownIterator it = {0}; markdownDisplayUnit u;
    while (editorMarkdownNext(row, &it, &u)) {
        if (cx < u.to) {
            if ((u.op & 255u) == MD_TABLE_EDGE) return u.rx + (int)((u.op >> 8) & 1023u);
            return u.rx;
        }
    }
    return it.rx;
}

static int editorMarkdownRxToCx(erow *row, int rx) {
    markdownRowPaint *paint = row->mdPaint;
    if (!paint->layoutCount) return editorRowRxToCx(row, rx);
    if (row->simpleAscii) {
        int x = 0, col = 0;
        for (size_t i = 0; i < paint->layoutCount; i++) {
            markdownRun run = paint->layout[i];
            int plain = (int)run.from - x;
            if (rx < col + plain) return x + rx - col;
            col += plain;
            int width = editorMarkdownOpWidth(run);
            if (width && rx < col + width) {
                if (run.from == run.to && (int)run.from >= row->size && row->size) return row->size - 1;
                return (int)run.from;
            }
            col += width; x = (int)run.to;
        }
        int remaining = rx - col;
        return remaining > row->size - x ? row->size : x + remaining;
    }
    markdownIterator it = {0}; markdownDisplayUnit u;
    while (editorMarkdownNext(row, &it, &u)) {
        if (u.width && rx < u.rx + u.width) {
            int x = u.from;
            if (u.op && u.from == u.to && x >= row->size && row->size) x = editorRowPrevCx(row, row->size);
            return x;
        }
    }
    return row->size;
}

static int editorMarkdownVisibleCx(erow *row, int cx, int direction) {
    if (!row->mdPaint->layoutCount) return cx;
    if (row->simpleAscii) {
        markdownRowPaint *paint = row->mdPaint;
        int previous = -1, x = 0;
        for (size_t i = 0; i < paint->layoutCount; i++) {
            markdownRun run = paint->layout[i];
            if ((int)run.from > x) {
                if (cx < (int)run.from) return cx < x ? (direction < 0 && previous >= 0 ? previous : x) : cx;
                previous = (int)run.from - 1;
            }
            if (editorMarkdownOpWidth(run) && run.from < run.to) {
                if (cx < (int)run.to) return cx < (int)run.from && direction < 0 && previous >= 0 ? previous : (int)run.from;
                previous = (int)run.from;
            }
            x = (int)run.to;
        }
        if (x < row->size) return cx < x ? (direction < 0 && previous >= 0 ? previous : x) : cx >= row->size ? row->size - 1 : cx;
        return previous >= 0 ? previous : cx;
    }
    markdownIterator it = {0}; markdownDisplayUnit u;
    int previous = -1, first = -1;
    while (editorMarkdownNext(row, &it, &u)) {
        if (!u.width || u.from == u.to) continue;
        if (first < 0) first = u.from;
        if (cx < u.from) return direction < 0 && previous >= 0 ? previous : u.from;
        if (cx < u.to) return u.from;
        previous = u.from;
    }
    return previous >= 0 ? previous : first >= 0 ? first : cx;
}

static int editorViewCxToRx(int y, int cx) {
    if (y < 0 || y >= E.numrows) return 0;
    erow *row = &E.row[y];
    return editorMarkdownRendered(row, y, E.mode, E.cy) ? editorMarkdownCxToRx(row, cx) : editorRowCxToRx(row, cx);
}

static int editorViewRxToCx(int y, int rx, int mode, int focus) {
    if (y < 0 || y >= E.numrows) return 0;
    erow *row = &E.row[y];
    return editorMarkdownRendered(row, y, mode, focus) ? editorMarkdownRxToCx(row, rx) : editorRowRxToCx(row, rx);
}

static int editorMarkdownStep(int key) {
    if (E.mode != MODE_NORMAL || E.cy >= E.numrows || (key != ARROW_LEFT && key != ARROW_RIGHT)) return 0;
    erow *row = &E.row[E.cy];
    if (!editorMarkdownRendered(row, E.cy, E.mode, E.cy) || !row->mdPaint->layoutCount) return 0;
    if (row->simpleAscii) {
        int old = E.cx;
        int target = key == ARROW_RIGHT ? old + 1 : old - 1;
        if (key == ARROW_RIGHT) {
            markdownRowPaint *paint = row->mdPaint;
            for (size_t i = 0; i < paint->layoutCount; i++) {
                markdownRun run = paint->layout[i];
                if ((int)run.from <= old && old < (int)run.to) { target = (int)run.to; break; }
            }
        }
        int next = editorMarkdownVisibleCx(row, target < 0 ? 0 : target, key == ARROW_RIGHT ? 1 : -1);
        if (key == ARROW_RIGHT && next > old && next < row->size) E.cx = next;
        else if (key == ARROW_LEFT && next < old) E.cx = next;
        else if (key == ARROW_RIGHT && row->eol != EOL_NONE) { E.cy++; E.cx = 0; }
        else if (key == ARROW_LEFT && E.cy > 0) { E.cy--; E.cx = E.row[E.cy].size; }
        return 1;
    }
    markdownIterator it = {0}; markdownDisplayUnit u;
    int previous = -1;
    while (editorMarkdownNext(row, &it, &u)) {
        if (!u.width || u.from == u.to) continue;
        if (key == ARROW_RIGHT && u.from > E.cx) { E.cx = u.from; return 1; }
        if (key == ARROW_LEFT && u.to > E.cx) {
            if (previous >= 0) { E.cx = previous; return 1; }
            if (E.cy > 0) { E.cy--; E.cx = E.row[E.cy].size; }
            return 1;
        }
        previous = u.from;
    }
    if (key == ARROW_RIGHT && row->eol != EOL_NONE) { E.cy++; E.cx = 0; }
    else if (key == ARROW_LEFT && previous >= 0) E.cx = previous;
    else if (key == ARROW_LEFT && E.cy > 0) { E.cy--; E.cx = E.row[E.cy].size; }
    return 1;
}

static void editorClampNormalCursor(void) {
    if (E.hexView || E.mode != MODE_NORMAL || E.cy >= E.numrows) return;
    erow *row = &E.row[E.cy];
    if (row->size > 0 && E.cx >= row->size) E.cx = editorRowPrevCx(row, row->size);
    if (editorMarkdownRendered(row, E.cy, E.mode, E.cy)) E.cx = editorMarkdownVisibleCx(row, E.cx, 1);
}

static void editorScroll(void) {
    if (E.hexView) { editorHexScroll(); return; }
    editorClampNormalCursor();
    E.rx = 0;
    if (E.cy < E.numrows) E.rx = editorViewCxToRx(E.cy, E.cx);

    int last = editorLastRow();
    int maxoff = last >= G.screenrows - 1 ? last - (G.screenrows - 1) : 0;
    if (E.rowoff > maxoff) E.rowoff = maxoff;
    if (E.cy < E.rowoff) E.rowoff = E.cy;
    if (E.cy - E.rowoff >= G.screenrows) E.rowoff = E.cy - G.screenrows + 1;
    if (E.syntaxLanguage == SYNTAX_MARKDOWN && !E.mdSourceView && E.mode == MODE_NORMAL && E.syntaxPaintDirty) return;
    if (E.rx < E.coloff) E.coloff = E.rx;
    if (E.rx - E.coloff >= G.screencols) E.coloff = E.rx - G.screencols + 1;
    if (E.cy < E.numrows && E.cx < E.row[E.cy].size) {
        erow *row = &E.row[E.cy];
        int width, cp;
        utf8Unit(row->chars + E.cx, row->size - E.cx, E.rx, &width, &cp);
        if (width <= G.screencols && width > G.screencols - (E.rx - E.coloff))
            E.coloff = E.rx - (G.screencols - width);
    }
}

static void editorDrawSpaces(abuf *ab, int count) {
    static const char spaces[] = "                                                                ";
    while (count > 0) {
        int n = count > (int)sizeof(spaces) - 1 ? (int)sizeof(spaces) - 1 : count;
        abAppend(ab, spaces, (size_t)n);
        count -= n;
    }
}

static int editorFindInRow(const erow *row, int start) {
    if (E.searchLen == 0 || E.searchLen > row->size) return -1;
    int last = row->size - E.searchLen;
    while (start <= last) {
        const char *p = memchr(row->chars + start, (unsigned char)E.search[0], (size_t)(last - start + 1));
        if (!p) break;
        int i = (int)(p - row->chars);
        if (memcmp(p, E.search, (size_t)E.searchLen) == 0) return i;
        start = i + 1;
    }
    return -1;
}

static int editorIndentWidth(const erow *row) {
    int width = 0;
    for (int i = 0; i < row->size; i++) {
        char c = row->chars[i];
        if (c != ' ' && c != '\t') break;
        int step = c == '\t' ? TAB_STOP - width % TAB_STOP : 1;
        if (width > INT_MAX - step) return INT_MAX;
        width += step;
    }
    return width;
}

static int editorGuideBlock(TSNode node) {
    const char *type = ts_node_type(node);
    if (E.syntaxLanguage == SYNTAX_NASM)
        return !strcmp(type, "preproc_multiline_macro") || !strcmp(type, "preproc_rep_loop") ||
               !strcmp(type, "struc_declaration") || !strcmp(type, "struc_instance");
    return !strcmp(type, "compound_statement") || !strcmp(type, "field_declaration_list") ||
           !strcmp(type, "enumerator_list") || !strcmp(type, "initializer_list");
}

static indentScope editorGuideFind(void) {
    indentScope result = {0};
    if (!INDENT_GUIDES || E.syntaxLanguage == SYNTAX_MARKDOWN || !E.syntaxTree || E.cy < 0 || E.cy >= E.numrows) return result;
    TSPoint at = {(uint32_t)E.cy, (uint32_t)E.cx};
    TSNode node = ts_node_descendant_for_point_range(ts_tree_root_node(E.syntaxTree), at, at);
    for (; !ts_node_is_null(node); node = ts_node_parent(node)) {
        if (!editorGuideBlock(node)) continue;
        TSPoint a = ts_node_start_point(node), b = ts_node_end_point(node);
        if (at.row < a.row || at.row > b.row || (at.row == a.row && at.column < a.column) || (at.row == b.row && at.column >= b.column)) continue;
        if (b.row <= a.row + 1 || a.row >= (uint32_t)E.numrows) continue;
        {
            result.first = (int)a.row + 1;
            result.end = b.row < (uint32_t)E.numrows ? (int)b.row : E.numrows;
            result.column = editorIndentWidth(&E.row[a.row]);
        }
        break;
    }
    return result;
}

static void editorGuideAdvance(indentScope *guide, int64_t now) {
    if (!guide->running) return;
    int64_t elapsed = now - guide->started;
    int64_t duration = INDENT_ANIMATION_MS;
    if (elapsed >= duration || duration <= 0) {
        guide->reveal = guide->end; guide->phase = 0; guide->running = 0;
    } else if (elapsed >= 0) {
        int64_t units = (int64_t)(guide->animEnd - guide->animFirst) * GUIDE_PHASES * elapsed / duration;
        guide->reveal = guide->animFirst + (int)(units / GUIDE_PHASES);
        guide->phase = (int)(units % GUIDE_PHASES);
    }
}

static void editorGuideUpdate(int force, int64_t now) {
    if (force || !E.guideValid || E.guideCursorY != E.cy || E.guideCursorX != E.cx) {
        indentScope next = editorGuideFind();
        E.guideCursorY = E.cy; E.guideCursorX = E.cx; E.guideValid = 1;
        if (next.first != E.guide.first || next.end != E.guide.end || next.column != E.guide.column) {
            next.animFirst = next.first > E.rowoff ? next.first : E.rowoff;
            int viewEnd = E.rowoff + (G.screenrows < E.numrows - E.rowoff ? G.screenrows : E.numrows - E.rowoff);
            next.animEnd = next.end < viewEnd ? next.end : viewEnd;
            next.started = now;
            next.running = next.end > next.first && next.animEnd > next.animFirst && INDENT_ANIMATION_MS > 0;
            next.reveal = next.running ? next.animFirst : next.end;
            E.guide = next;
        }
    }
    editorGuideAdvance(&E.guide, now);
}

static int editorGuideRowPhase(const indentScope *guide, int y) {
    if (y < guide->first || y >= guide->end) return 0;
    if (y < guide->reveal) return GUIDE_PHASES;
    return y == guide->reveal ? guide->phase : 0;
}

static int editorGuideOnRow(const indentScope *guide, int y) {
    return editorGuideRowPhase(guide, y) > 0;
}

static int editorGuideRowChanged(const indentScope *old, const indentScope *next, int y) {
    int before = editorGuideRowPhase(old, y), after = editorGuideRowPhase(next, y);
    return before != after || (after && (old->column != next->column || old->first != next->first || old->end != next->end));
}

static void editorGuideRGB(const indentScope *guide, int y, unsigned char rgb[3]) {
    static const unsigned char palette[][3] = {
        {243, 139, 168}, {250, 179, 135}, {249, 226, 175},
        {166, 227, 161}, {137, 180, 250}, {203, 166, 247}
    };
    int span = guide->end - guide->first;
    int offset = y - guide->first;
    int denominator = span > GUIDE_GRADIENT_PERIOD ? GUIDE_GRADIENT_PERIOD : (span > 1 ? span - 1 : 1);
    int scaled = span > GUIDE_GRADIENT_PERIOD ? (offset % GUIDE_GRADIENT_PERIOD) * 6 : offset * 5;
    int a = scaled / denominator;
    int b = (a + 1) % 6;
    int fraction = scaled % denominator;
    for (int i = 0; i < 3; i++) rgb[i] = (unsigned char)((palette[a][i] * (denominator - fraction) + palette[b][i] * fraction + denominator / 2) / denominator);
}

static void editorDrawIndent(abuf *ab, int from, int to, int indent, int y, const char *restore) {
    if (E.guide.column < from || E.guide.column >= to || E.guide.column >= indent) {
        editorDrawSpaces(ab, to - from); return;
    }
    editorDrawSpaces(ab, E.guide.column - from);
    int phase = editorGuideRowPhase(&E.guide, y);
    unsigned char rgb[3]; editorGuideRGB(&E.guide, y, rgb);
    if (phase < GUIDE_PHASES) {
        static const unsigned char base[3] = {30, 30, 46}, surface[3] = {49, 50, 68};
        const unsigned char *bg = y == E.cy ? surface : base;
        int opacity = phase == 2 ? 4 : phase == 1 ? 2 : 3;
        for (int i = 0; i < 3; i++) rgb[i] = (unsigned char)((rgb[i] * opacity + bg[i] * (4 - opacity)) / 4);
    }
    char color[32];
    int n = snprintf(color, sizeof(color), "\x1b[38;2;%u;%u;%um", (unsigned)rgb[0], (unsigned)rgb[1], (unsigned)rgb[2]);
    if (n > 0 && (size_t)n < sizeof(color)) abAppend(ab, color, (size_t)n);
    const char *glyph = utf8Width(0x254e) == 1 ? "╎" : utf8Width(0x250a) == 1 ? "┊" : ":";
    if (phase < 3 && utf8Width(0x2577) == 1 && (utf8Width(0x254e) == 1 || utf8Width(0x250a) == 1)) glyph = "╷";
    abAppend(ab, glyph, strlen(glyph));
    abAppend(ab, restore, strlen(restore));
    editorDrawSpaces(ab, to - E.guide.column - 1);
}

typedef struct visualRange {
    int active, firstY, firstX, lastY, lastX;
} visualRange;

static visualRange editorVisualRange(void) {
    if (E.mode != MODE_VISUAL || E.hexView) return (visualRange){0};
    visualRange range = {1, E.visualY, E.visualX, E.cy, E.cx};
    if (range.firstY > range.lastY || (range.firstY == range.lastY && range.firstX > range.lastX)) {
        range.firstY = E.cy; range.firstX = E.cx;
        range.lastY = E.visualY; range.lastX = E.visualX;
    }
    return range;
}

static int editorVisualRow(visualRange range, int y, int *first, int *end, int *newline) {
    *first = *end = *newline = 0;
    if (!range.active || y < range.firstY || y > range.lastY || y < 0 || y >= E.numrows) return 0;
    erow *row = &E.row[y];
    *first = y == range.firstY ? range.firstX : 0;
    *end = y == range.lastY ? range.lastX : row->size;
    if (*end < row->size && y == range.lastY) {
        int width, cp;
        *end += utf8Unit(row->chars + *end, row->size - *end, 0, &width, &cp);
    } else if (row->eol != EOL_NONE) *newline = 1;
    return *first < *end || *newline;
}

static int editorVisualRowChanged(visualRange a, visualRange b, int y) {
    int af, ae, an, bf, be, bn;
    int av = editorVisualRow(a, y, &af, &ae, &an);
    int bv = editorVisualRow(b, y, &bf, &be, &bn);
    return av != bv || (av && (af != bf || ae != be || an != bn));
}

static int editorVisualChanged(visualRange a, visualRange b) {
    return a.active != b.active || (a.active && (a.firstY != b.firstY || a.firstX != b.firstX || a.lastY != b.lastY || a.lastX != b.lastX));
}

static const char *editorMarkdownHeadingColor(int level) {
    static const char *colors[] = {MOCHA_RED, MOCHA_PEACH, MOCHA_YELLOW, MOCHA_GREEN, MOCHA_BLUE, MOCHA_MAUVE};
    return level >= 1 && level <= 6 ? colors[level - 1] : MOCHA_TEXT;
}

static void editorMarkdownGlyph(abuf *ab, const char *glyph, const char *fallback) {
    int width, cp;
    utf8Unit(glyph, (int)strlen(glyph), 0, &width, &cp);
    const char *s = width == 1 && utf8Width(cp) == 1 ? glyph : fallback;
    abAppend(ab, s, strlen(s));
}

static void editorMarkdownDrawHeadingIcon(abuf *ab, unsigned int level) {
    static const char *icons[] = {"\U000F026B", "\U000F026C", "\U000F026D", "\U000F026E", "\U000F026F", "\U000F0270"};
    static const char *fallbacks[] = {"1", "2", "3", "4", "5", "6"};
    if (level < 1 || level > 6) { abAppend(ab, "#", 1); return; }
    if (NERD_MARKDOWN_ICONS) editorMarkdownGlyph(ab, icons[level - 1], fallbacks[level - 1]);
    else abAppend(ab, fallbacks[level - 1], 1);
}

static void editorMarkdownDrawUnit(abuf *ab, markdownDisplayUnit u, int from, int to) {
    unsigned int kind = u.op & 255u;
    int left = kind == MD_TABLE_EDGE ? (int)((u.op >> 8) & 1023u) : 0;
    for (int col = from; col < to; col++) {
        int at = col - u.rx;
        if (kind == MD_HEADING_ICON && at == 0) editorMarkdownDrawHeadingIcon(ab, u.op >> 8);
        else if (kind == MD_TABLE_EDGE && at != left) abAppend(ab, " ", 1);
        else if (kind == MD_TABLE_EDGE || kind == MD_QUOTE_BAR) editorMarkdownGlyph(ab, "│", "|");
        else if (kind == MD_TABLE_CROSS) editorMarkdownGlyph(ab, "┼", "+");
        else if (kind == MD_RULE || kind == MD_TABLE_LINE || kind == MD_FENCE_BAR) editorMarkdownGlyph(ab, "─", "-");
        else if (kind == MD_BULLET) editorMarkdownGlyph(ab, "•", "*");
        else if (kind == MD_CHECK) editorMarkdownGlyph(ab, "☑", "x");
        else if (kind == MD_UNCHECK) editorMarkdownGlyph(ab, "☐", "o");
        else abAppend(ab, " ", 1);
    }
}

static void editorDrawMarkdownRow(abuf *ab, erow *row) {
    markdownRowPaint *paint = row->mdPaint;
    int y = (int)(row - E.row);
    int selectedFirst, selectedEnd, selectedNewline;
    int selected = editorVisualRow(editorVisualRange(), y, &selectedFirst, &selectedEnd, &selectedNewline);
    const char *lineBG = y == E.cy ? MOCHA_SURFACE_BG : MOCHA_BASE_BG;
    const char *codeBG = y == E.cy ? MOCHA_FILE_INFO_BG : MOCHA_MANTLE_BG;
    const char *oldBG = lineBG, *oldFG = MOCHA_TEXT;
    int oldAttrs = 0, match = editorFindInRow(row, 0);
    if (paint->codeBlock) {
        abAppend(ab, codeBG, strlen(codeBG)); abAppend(ab, "\x1b[2K", 4); oldBG = codeBG;
    }
    markdownIterator it = {0}; markdownDisplayUnit u;
    if (!paint->layoutCount && !E.searchLen && E.coloff > 0) {
        it.x = editorRowRxToCx(row, E.coloff); it.rx = editorRowCxToRx(row, it.x);
    }
    while (editorMarkdownNext(row, &it, &u)) {
        if (u.rx >= E.coloff + G.screencols) break;
        if (!u.width || u.rx + u.width <= E.coloff) continue;
        int left = u.rx > E.coloff ? u.rx : E.coloff;
        int right = u.rx + u.width < E.coloff + G.screencols ? u.rx + u.width : E.coloff + G.screencols;
        while (match >= 0 && match + E.searchLen <= u.from) match = editorFindInRow(row, match + E.searchLen);
        int style = match >= 0 && match < u.to ? (E.matchY == y && E.matchX == match ? 2 : 1) : 0;
        if (selected && u.from < selectedEnd && u.to > selectedFirst) style = 3;
        unsigned char hl = row->hl && u.from < row->size ? row->hl[u.from] : HL_NORMAL;
        int attrs = paint->attrs && u.from < row->size ? paint->attrs[u.from] : editorMarkdownAttributes(hl);
        const char *fg = editorSyntaxToColor(hl);
        const char *bg = paint->codeBlock || hl == HL_MD_CODE ? codeBG : lineBG;
        if (paint->heading) { fg = editorMarkdownHeadingColor(paint->heading); attrs |= MD_BOLD; }
        if (u.op) {
            unsigned int kind = u.op & 255u;
            fg = kind == MD_HEADING_ICON ? editorMarkdownHeadingColor((int)(u.op >> 8)) :
                kind == MD_CHECK ? MOCHA_GREEN : kind == MD_UNCHECK ? MOCHA_YELLOW : kind == MD_BULLET ? MOCHA_BLUE : kind == MD_QUOTE_BAR ? MOCHA_TEAL : MOCHA_OVERLAY;
            attrs = 0;
        }
        if (style) { bg = style == 3 ? MOCHA_VISUAL_BG : style == 2 ? MOCHA_CURRENT_MATCH_BG : MOCHA_SEARCH_BG; fg = style == 3 ? MOCHA_TEXT : MOCHA_DARK; attrs = 0; }
        if (bg != oldBG && strcmp(bg, oldBG)) { abAppend(ab, bg, strlen(bg)); oldBG = bg; }
        if (fg != oldFG && strcmp(fg, oldFG)) { abAppend(ab, fg, strlen(fg)); oldFG = fg; }
        if (attrs != oldAttrs) {
            if (oldAttrs) abAppend(ab, "\x1b[22;23;24;29m", sizeof("\x1b[22;23;24;29m") - 1);
            if (attrs & MD_BOLD) abAppend(ab, "\x1b[1m", 4);
            if (attrs & MD_ITALIC) abAppend(ab, "\x1b[3m", 4);
            if (attrs & MD_UNDERLINE) abAppend(ab, "\x1b[4m", 4);
            if (attrs & MD_STRIKE) abAppend(ab, "\x1b[9m", 4);
            oldAttrs = attrs;
        }
        if (u.op) editorMarkdownDrawUnit(ab, u, left, right);
        else if (u.cp == '\t' || left != u.rx || right != u.rx + u.width) editorDrawSpaces(ab, right - left);
        else if (utf8Width(u.cp) < 0) abAppend(ab, "?", 1);
        else { if (!utf8Width(u.cp)) abAppend(ab, "?", 1); abAppend(ab, row->chars + u.from, (size_t)(u.to - u.from)); }
    }
    if (selectedNewline && it.rx >= E.coloff && it.rx - E.coloff < G.screencols) abAppend(ab, MOCHA_VISUAL_BG " ", sizeof(MOCHA_VISUAL_BG " ") - 1);
    if (oldAttrs) abAppend(ab, "\x1b[22;23;24;29m", sizeof("\x1b[22;23;24;29m") - 1);
    abAppend(ab, lineBG, strlen(lineBG)); abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
}

static void editorDrawRow(abuf *ab, erow *row) {
    int fileY = (int)(row - E.row);
    if (editorMarkdownRendered(row, fileY, E.mode, E.cy)) { editorDrawMarkdownRow(ab, row); return; }
    int guideVisible = INDENT_GUIDES && editorGuideOnRow(&E.guide, fileY) && E.guide.column >= E.coloff && E.guide.column - E.coloff < G.screencols;
    int indent = guideVisible ? editorIndentWidth(row) : 0;
    int selectedFirst, selectedEnd, selectedNewline;
    int selected = editorVisualRow(editorVisualRange(), fileY, &selectedFirst, &selectedEnd, &selectedNewline);
    if (row->simpleAscii && !row->hl && !E.searchLen && !guideVisible && !selected) {
        if (E.coloff < row->size) {
            int n = row->size - E.coloff;
            if (n > G.screencols) n = G.screencols;
            abAppend(ab, row->chars + E.coloff, (size_t)n);
        }
        return;
    }
    int rx = 0;
    unsigned char current = HL_NORMAL;
    int match = editorFindInRow(row, 0);
    int searchStyle = 0, markdownStyle = 0;
    const char *lineBG = E.cy < E.numrows && row == &E.row[E.cy] ? MOCHA_SURFACE_BG : MOCHA_BASE_BG;
    int start = row->simpleAscii && !E.searchLen ? (E.coloff < row->size ? E.coloff : row->size) : 0;
    rx = start;
    if (!row->simpleAscii && !E.searchLen && E.coloff > 0) {
        start = editorRowRxToCx(row, E.coloff);
        rx = editorRowCxToRx(row, start);
    }
    for (int j = start; j < row->size;) {
        int width, cp;
        int n;
        if (row->simpleAscii) { n = width = 1; cp = (unsigned char)row->chars[j]; }
        else n = utf8Unit(row->chars + j, row->size - j, rx, &width, &cp);
        int left = rx - E.coloff;
        int right = left + width;
        if (left >= G.screencols) break;
        while (match >= 0 && match + E.searchLen <= j) match = editorFindInRow(row, match + E.searchLen);
        if (right > 0) {
            int style = 0;
            if (match >= 0 && match < j + n) {
                style = E.matchY >= 0 && E.matchY < E.numrows && row == &E.row[E.matchY] && match == E.matchX ? 2 : 1;
            }
            if (selected && j < selectedEnd && j + n > selectedFirst) style = 3;
            unsigned char hl = row->hl ? row->hl[j] : HL_NORMAL;
            if (style != searchStyle) {
                const char *bg = style == 3 ? MOCHA_VISUAL_BG : style == 2 ? MOCHA_CURRENT_MATCH_BG : style == 1 ? MOCHA_SEARCH_BG : lineBG;
                abAppend(ab, bg, strlen(bg));
            }
            if (style != searchStyle || (!style && hl != current)) {
                const char *color = style == 3 ? MOCHA_TEXT : style ? MOCHA_DARK : editorSyntaxToColor(hl);
                abAppend(ab, color, strlen(color));
            }
            if (E.syntaxLanguage == SYNTAX_MARKDOWN) {
                int nextStyle = style ? 0 : row->mdPaint && row->mdPaint->attrs ? row->mdPaint->attrs[j] : editorMarkdownAttributes(hl);
                if (nextStyle != markdownStyle) {
                    if (markdownStyle) abAppend(ab, "\x1b[22;23;24;29m", sizeof("\x1b[22;23;24;29m") - 1);
                    if (nextStyle & MD_BOLD) abAppend(ab, "\x1b[1m", 4);
                    if (nextStyle & MD_ITALIC) abAppend(ab, "\x1b[3m", 4);
                    if (nextStyle & MD_UNDERLINE) abAppend(ab, "\x1b[4m", 4);
                    if (nextStyle & MD_STRIKE) abAppend(ab, "\x1b[9m", 4);
                    markdownStyle = nextStyle;
                }
            }
            searchStyle = style;
            current = hl;
            if (left >= 0 && right <= G.screencols) {
                if (!style && rx < indent && (cp == ' ' || cp == '\t')) editorDrawIndent(ab, rx, rx + width, indent, fileY, editorSyntaxToColor(hl));
                else if (cp == '\t') editorDrawSpaces(ab, width);
                else {
                    int w = utf8Width(cp);
                    if (w < 0) abAppend(ab, "?", 1);
                    else {
                        if (w == 0) abAppend(ab, "?", 1);
                        abAppend(ab, row->chars + j, (size_t)n);
                    }
                }
            } else {
                int begin = left < 0 ? 0 : left;
                int end = right > G.screencols ? G.screencols : right;
                if (!style && rx < indent && cp == '\t') editorDrawIndent(ab, begin + E.coloff, end + E.coloff, indent, fileY, editorSyntaxToColor(hl));
                else editorDrawSpaces(ab, end - begin);
            }
        }
        rx += width;
        j += n;
    }
    if (markdownStyle) abAppend(ab, "\x1b[22;23;24;29m", sizeof("\x1b[22;23;24;29m") - 1);
    if (selectedNewline && rx >= E.coloff && rx - E.coloff < G.screencols) {
        abAppend(ab, MOCHA_VISUAL_BG MOCHA_TEXT " ", sizeof(MOCHA_VISUAL_BG MOCHA_TEXT " ") - 1);
        searchStyle = 3;
    }
    if (guideVisible && rx == indent && rx <= E.guide.column && (row->size == 0 || strspn(row->chars, " \t") == (size_t)row->size) && !searchStyle && E.guide.column < INT_MAX) {
        int from = rx > E.coloff ? rx : E.coloff;
        if (from <= E.guide.column) editorDrawIndent(ab, from, E.guide.column + 1, E.guide.column + 1, fileY, MOCHA_TEXT);
    }
    if (searchStyle) abAppend(ab, lineBG, strlen(lineBG));
    if (searchStyle || current != HL_NORMAL) abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
}

static void editorPosition(abuf *ab, int row, int col) {
    char buf[32];
    int len = snprintf(buf, sizeof(buf), "\x1b[%d;%dH", row, col);
    if (len > 0 && (size_t)len < sizeof(buf)) abAppend(ab, buf, (size_t)len);
}

static abuf *renderRows;
static size_t renderRowCount;
static abuf renderScratch;
static void editorRenderInvalidate(void) {
    for (size_t i = 0; i < renderRowCount; i++) renderRows[i].len = 0;
}

static void editorRenderFree(void) {
    for (size_t i = 0; i < renderRowCount; i++) free(renderRows[i].b);
    free(renderRows); renderRows = NULL; renderRowCount = 0;
    free(renderScratch.b); renderScratch = (abuf){0};
}

static void editorRenderRow(abuf *ab, int y, abuf *row) {
    if ((size_t)y >= renderRowCount) {
        size_t count = (size_t)y + 1;
        renderRows = xrealloc(renderRows, count * sizeof(*renderRows));
        memset(renderRows + renderRowCount, 0, (count - renderRowCount) * sizeof(*renderRows));
        renderRowCount = count;
    }
    abuf *old = &renderRows[y];
    if (old->len == row->len && row->len && !memcmp(old->b, row->b, row->len)) return;
    editorPosition(ab, y + 1, 1);
    abAppend(ab, row->b, row->len);
    old->len = 0;
    abAppend(old, row->b, row->len);
}

static void editorDrawRows(abuf *ab, int begin, int end) {
    for (int y = begin; y < end; y++) {
        abuf *row = &renderScratch; row->len = 0;
        abAppend(row, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
        int active = y + E.rowoff == E.cy;
        if (active) abAppend(row, MOCHA_SURFACE_BG, sizeof(MOCHA_SURFACE_BG) - 1);
        abAppend(row, "\x1b[2K", 4);
        if (y >= E.numrows - E.rowoff) {
            abAppend(row, MOCHA_OVERLAY "~" MOCHA_TEXT, sizeof(MOCHA_OVERLAY "~" MOCHA_TEXT) - 1);
        }
        else editorDrawRow(row, &E.row[y + E.rowoff]);
        if (active) abAppend(row, MOCHA_BASE_BG, sizeof(MOCHA_BASE_BG) - 1);
        editorRenderRow(ab, y + 1, row);
    }
}

static void editorDrawScroll(abuf *ab, int delta) {
    editorRenderInvalidate();
    char buf[64];
    int n = snprintf(buf, sizeof(buf), "\x1b[2;%dr\x1b[2;1H\x1b[%d%c\x1b[r",
                     G.screenrows + 1, delta > 0 ? delta : -delta, delta > 0 ? 'S' : 'T');
    if (n > 0 && (size_t)n < sizeof(buf)) abAppend(ab, buf, (size_t)n);
    if (delta > 0) editorDrawRows(ab, G.screenrows - delta, G.screenrows);
    else editorDrawRows(ab, 0, -delta);
}

static int editorDrawLabel(abuf *ab, const char *label, int limit) {
    int len = (int)strlen(label);
    int rx = 0;
    for (int j = 0; j < len && rx < limit;) {
        int width, cp;
        int n = utf8Unit(label + j, len - j, rx, &width, &cp);
        if (width > limit - rx) break;
        if (cp == '\t') editorDrawSpaces(ab, width);
        else if (utf8Width(cp) < 0) abAppend(ab, "?", 1);
        else {
            if (utf8Width(cp) == 0) abAppend(ab, "?", 1);
            abAppend(ab, label + j, (size_t)n);
        }
        rx += width;
        j += n;
    }
    return rx;
}

static const char *editorEncodingName(void) {
    if (E.encodingCounts[ENCODING_INVALID] > 0) return "Invalid UTF-8";
    if (E.numrows > 0 && E.row[0].size >= 3 && memcmp(E.row[0].chars, "\xef\xbb\xbf", 3) == 0) return "UTF-8 BOM";
    if (E.encodingCounts[ENCODING_UTF8] > 0 || E.numrows == 0) return "UTF-8";
    return "ASCII";
}

typedef struct batterySample {
    int percent;
    int powerValid;
    int directionKnown;
    double watts;
} batterySample;

#if defined(__APPLE__)
static io_service_t batteryService;
static int64_t batteryNextScan;
static void editorBatteryRelease(void) {
    if (batteryService) IOObjectRelease(batteryService);
    batteryService = 0;
}
static int editorBatteryNumber(CFDictionaryRef properties, CFStringRef key, int64_t *value) {
    CFTypeRef number = CFDictionaryGetValue(properties, key);
    if (!number || CFGetTypeID(number) != CFNumberGetTypeID()) return 0;
    return CFNumberGetValue((CFNumberRef)number, kCFNumberSInt64Type, value) != 0;
}

static int64_t editorBatterySignedCurrent(int64_t current) {
    if (current >= INT64_C(2147483648) && current <= INT64_C(4294967295)) current -= INT64_C(4294967296);
    return current;
}
#elif defined(__linux__)
static int editorBatteryReadText(const char *typePath, const char *name, char *out, size_t size) {
    char path[PATH_MAX];
    size_t len = strlen(typePath);
    if (len < 4 || len - 4 > INT_MAX || size < 2 || size > INT_MAX) return 0;
    int n = snprintf(path, sizeof(path), "%.*s%s", (int)(len - 4), typePath, name);
    if (n < 0 || (size_t)n >= sizeof(path)) return 0;
    FILE *fp = fopen(path, "r");
    if (!fp) return 0;
    int valid = fgets(out, (int)size, fp) != NULL;
    fclose(fp);
    if (valid) out[strcspn(out, "\r\n")] = '\0';
    return valid;
}

static int editorBatteryReadNumber(const char *path, const char *name, int64_t *value) {
    char text[64];
    if (!editorBatteryReadText(path, name, text, sizeof(text))) return 0;
    char *end;
    errno = 0;
    long long n = strtoll(text, &end, 10);
    if (errno || end == text || *end != '\0') return 0;
    *value = (int64_t)n;
    return 1;
}
#endif

static batterySample editorBatterySample(void) {
    batterySample sample = {-1, 0, 0, 0.0};
#if defined(__APPLE__)
    int percent = -1;
    CFTypeRef info = IOPSCopyPowerSourcesInfo();
    CFArrayRef sources = info ? IOPSCopyPowerSourcesList(info) : NULL;
    if (sources) {
        for (CFIndex i = 0; i < CFArrayGetCount(sources); i++) {
            CFDictionaryRef source = IOPSGetPowerSourceDescription(info, CFArrayGetValueAtIndex(sources, i));
            if (!source) continue;
            CFTypeRef type = CFDictionaryGetValue(source, CFSTR(kIOPSTypeKey));
            if (!type || !CFEqual(type, CFSTR(kIOPSInternalBatteryType))) continue;
            CFTypeRef current = CFDictionaryGetValue(source, CFSTR(kIOPSCurrentCapacityKey));
            CFTypeRef maximum = CFDictionaryGetValue(source, CFSTR(kIOPSMaxCapacityKey));
            int cur = 0, max = 0;
            if (current && maximum && CFGetTypeID(current) == CFNumberGetTypeID() && CFGetTypeID(maximum) == CFNumberGetTypeID() &&
                CFNumberGetValue((CFNumberRef)current, kCFNumberIntType, &cur) && CFNumberGetValue((CFNumberRef)maximum, kCFNumberIntType, &max) && max > 0 && cur >= 0) {
                percent = cur >= max ? 100 : (int)(((int64_t)cur * 100 + max / 2) / max);
                break;
            }
        }
        CFRelease(sources);
    }
    if (info) CFRelease(info);
    sample.percent = percent;
    int64_t now = editorNowMs();
    if (!batteryService && now >= batteryNextScan) {
        batteryNextScan = now + BATTERY_RESCAN_MS;
        batteryService = IOServiceGetMatchingService(MACH_PORT_NULL, IOServiceMatching("AppleSmartBattery"));
    }
    if (!batteryService) return sample;
    CFMutableDictionaryRef properties = NULL;
    kern_return_t result = IORegistryEntryCreateCFProperties(batteryService, &properties, kCFAllocatorDefault, 0);
    if (result != KERN_SUCCESS || !properties) { editorBatteryRelease(); batteryNextScan = now; }
    if (result == KERN_SUCCESS && properties) {
        int64_t voltage = 0, current = 0;
        int voltageValid = editorBatteryNumber(properties, CFSTR("Voltage"), &voltage);
        int currentValid = editorBatteryNumber(properties, CFSTR("InstantAmperage"), &current);
        if (currentValid) current = editorBatterySignedCurrent(current);
        if (!currentValid || current < -100000 || current > 100000) {
            currentValid = editorBatteryNumber(properties, CFSTR("Amperage"), &current);
            if (currentValid) current = editorBatterySignedCurrent(current);
        }
        if (voltageValid && currentValid && voltage > 0 && voltage <= 100000 && current >= -100000 && current <= 100000) {
            sample.watts = (double)voltage * (double)current / 1000000.0;
            sample.powerValid = 1;
            sample.directionKnown = 1;
        }
    }
    if (properties) CFRelease(properties);
#elif defined(__linux__)
    static char batteryPath[PATH_MAX];
    static int64_t nextScan;
    int64_t now = editorNowMs();
    int64_t capacity;
    if (*batteryPath && (!editorBatteryReadNumber(batteryPath, "capacity", &capacity) || capacity < 0 || capacity > 100)) {
        batteryPath[0] = '\0'; nextScan = now;
    }
    if (!*batteryPath && now >= nextScan) {
        nextScan = now + BATTERY_RESCAN_MS;
        glob_t devices = {0};
        if (glob("/sys/class/power_supply/*/type", 0, NULL, &devices) == 0) {
            for (size_t i = 0; i < devices.gl_pathc; i++) {
                const char *path = devices.gl_pathv[i];
                char type[32];
                if (strlen(path) >= sizeof(batteryPath) || !editorBatteryReadText(path, "type", type, sizeof(type)) || strcmp(type, "Battery")) continue;
                if (!editorBatteryReadNumber(path, "capacity", &capacity) || capacity < 0 || capacity > 100) continue;
                memcpy(batteryPath, path, strlen(path) + 1);
                break;
            }
        }
        globfree(&devices);
    }
    if (*batteryPath) {
        const char *path = batteryPath;
        char status[32];
        int64_t power, voltage, current;
        sample.percent = (int)capacity;
        if (editorBatteryReadNumber(path, "power_now", &power)) {
            sample.watts = (double)power / 1000000.0;
            sample.powerValid = 1;
        } else if (editorBatteryReadNumber(path, "voltage_now", &voltage) && voltage > 0 && editorBatteryReadNumber(path, "current_now", &current)) {
            sample.watts = (double)voltage * (double)current / 1000000000000.0;
            sample.powerValid = 1;
        }
        if (sample.powerValid) {
            if (sample.watts < 0) sample.watts = -sample.watts;
            if (editorBatteryReadText(path, "status", status, sizeof(status))) {
                if (!strcmp(status, "Discharging")) { sample.watts = -sample.watts; sample.directionKnown = 1; }
                else if (!strcmp(status, "Charging")) sample.directionKnown = 1;
            }
        }
    }
#endif
    return sample;
}

static const char *editorBatteryIcon(int percent, int charging) {
#if NERD_BATTERY_ICONS
    static const char *const normal[] = {
        "\U000f008e",
        "\U000f007a",
        "\U000f007b",
        "\U000f007c",
        "\U000f007d",
        "\U000f007e",
        "\U000f007f",
        "\U000f0080",
        "\U000f0081",
        "\U000f0082",
        "\U000f0079"
    };
    static const char *const charge[] = {
        "\U000f089f",
        "\U000f089c",
        "\U000f0086",
        "\U000f0087",
        "\U000f0088",
        "\U000f089d",
        "\U000f0089",
        "\U000f089e",
        "\U000f008a",
        "\U000f008b",
        "\U000f0085"
    };
    if (percent < 0) return "\U000f0091";
    if (percent > 100) percent = 100;
    int level = percent / 10;
    return charging ? charge[level] : normal[level];
#else
    (void)percent;
    (void)charging;
    return "BAT";
#endif
}

static void editorFormatBattery(batterySample sample) {
    G.powerDirection = !sample.powerValid || !sample.directionKnown ? 0 : (sample.watts > 0.0) - (sample.watts < 0.0);
    G.batteryIcon = editorBatteryIcon(sample.percent, G.powerDirection > 0);
    if (sample.percent >= 0) snprintf(G.batteryText, sizeof(G.batteryText), "%d%%", sample.percent);
    else snprintf(G.batteryText, sizeof(G.batteryText), "--");
    if (!sample.powerValid) snprintf(G.powerText, sizeof(G.powerText), "--");
    else {
        double watts = sample.watts < 0.0 ? -sample.watts : sample.watts;
        if (watts < 0.005) watts = 0.0;
        snprintf(G.powerText, sizeof(G.powerText), sample.directionKnown ? "%.2f" : "%.2f?", watts);
    }
}

static int editorUsagePercent(long double used, long double total) {
    if (total <= 0 || used < 0 || used > total) return -1;
    return (int)(used * 100.0L / total + 0.5L);
}

static int editorCpuUsage(void) {
    static uint64_t previous[8];
    static int ready;
    uint64_t current[8] = {0};
#if defined(__APPLE__)
    host_cpu_load_info_data_t info;
    mach_msg_type_number_t count = HOST_CPU_LOAD_INFO_COUNT;
    mach_port_t host = mach_host_self();
    kern_return_t result = host_statistics(host, HOST_CPU_LOAD_INFO, (host_info_t)&info, &count);
    mach_port_deallocate(mach_task_self(), host);
    if (result != KERN_SUCCESS || count < HOST_CPU_LOAD_INFO_COUNT) { ready = 0; return -1; }
    current[0] = info.cpu_ticks[CPU_STATE_USER];
    current[1] = info.cpu_ticks[CPU_STATE_NICE];
    current[2] = info.cpu_ticks[CPU_STATE_SYSTEM];
    current[3] = info.cpu_ticks[CPU_STATE_IDLE];
#elif defined(__linux__)
    FILE *fp = fopen("/proc/stat", "r");
    if (!fp) { ready = 0; return -1; }
    unsigned long long ticks[8] = {0};
    int fields = fscanf(fp, "cpu %llu %llu %llu %llu %llu %llu %llu %llu", &ticks[0], &ticks[1], &ticks[2], &ticks[3], &ticks[4], &ticks[5], &ticks[6], &ticks[7]);
    fclose(fp);
    if (fields < 4) { ready = 0; return -1; }
    for (int i = 0; i < 8; i++) current[i] = ticks[i];
#else
    return -1;
#endif
    long double total = 0, busy = 0;
    int valid = ready;
    for (int i = 0; i < 8; i++) {
        if (current[i] < previous[i]) valid = 0;
        else {
            uint64_t delta = current[i] - previous[i];
            total += delta;
            if (i != 3 && i != 4) busy += delta;
        }
        previous[i] = current[i];
    }
    ready = 1;
    return valid ? editorUsagePercent(busy, total) : -1;
}

static int editorRamUsage(void) {
#if defined(__APPLE__)
    static uint64_t total;
    size_t length = sizeof(total);
    if (!total && (sysctlbyname("hw.memsize", &total, &length, NULL, 0) != 0 || !total)) { total = 0; return -1; }
    vm_statistics64_data_t vm;
    mach_msg_type_number_t count = HOST_VM_INFO64_COUNT;
    static vm_size_t page;
    mach_port_t host = mach_host_self();
    kern_return_t result = host_statistics64(host, HOST_VM_INFO64, (host_info64_t)&vm, &count);
    kern_return_t pageResult = page ? KERN_SUCCESS : host_page_size(host, &page);
    mach_port_deallocate(mach_task_self(), host);
    if (pageResult != KERN_SUCCESS) page = 0;
    if (result != KERN_SUCCESS || pageResult != KERN_SUCCESS || count < HOST_VM_INFO64_COUNT || !page) return -1;
    long double used = ((long double)vm.active_count + vm.wire_count + vm.compressor_page_count) * page;
    return editorUsagePercent(used, total);
#elif defined(__linux__)
    FILE *fp = fopen("/proc/meminfo", "r");
    if (!fp) return -1;
    unsigned long long total = 0, available = 0;
    int found = 0;
    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "MemTotal: %llu kB", &total) == 1) found |= 1;
        if (sscanf(line, "MemAvailable: %llu kB", &available) == 1) found |= 2;
        if (found == 3) break;
    }
    fclose(fp);
    if (found != 3 || available > total) return -1;
    return editorUsagePercent(total - available, total);
#else
    return -1;
#endif
}

static void editorUpdateResources(void) {
    int values[] = {editorCpuUsage(), editorRamUsage()};
    for (int i = 0; i < 2; i++) {
        if (G.resourceUsage[i] != values[i]) {
            G.resourceUsage[i] = values[i];
            G.resourceRevision++;
        }
    }
}

static void editorUpdateSystemStatus(void) {
    static time_t lastSecond;
    static int clockReady = 0;
    time_t now = time(NULL);
    if (!clockReady || now != lastSecond) {
        struct tm local;
        if (localtime_r(&now, &local) && strftime(G.clockText, sizeof(G.clockText), "%H:%M:%S", &local) != 0) {
            clockReady = 1;
        } else {
            snprintf(G.clockText, sizeof(G.clockText), "--:--:--");
        }
        lastSecond = now;
    }
    int64_t tick = editorNowMs();
    if (nextStatusSample == 0 || tick >= nextStatusSample) {
        if (signalPipe[0] >= 0) editorUpdateWindowSize();
        if (nextStatusSample == 0) nextStatusSample = tick;
        batterySample sample = editorBatterySample();
        editorUpdateResources();
        editorFormatBattery(sample);
        int64_t done = editorNowMs();
        nextStatusSample += ((done - nextStatusSample) / STATUS_INTERVAL_MS + 1) * STATUS_INTERVAL_MS;
    }
}

#if NERD_FILE_ICONS
struct fileIcon {
    const char *keys;
    const char *glyph;
    const char *color;
};

static int editorIconKeyMatches(const char *keys, const char *name) {
    size_t len = strlen(name);
    while (*keys) {
        size_t n = strcspn(keys, " ");
        if (n == len && strncasecmp(keys, name, n) == 0) return 1;
        keys += n;
        if (*keys) keys++;
    }
    return 0;
}

static const struct fileIcon *editorFileIcon(const char *name) {
    static const struct fileIcon filenames[] = {
        {"makefile gnumakefile bsdmakefile", "\uE673", MOCHA_TEAL},
        {"cmakelists.txt", "\uE794", MOCHA_TEAL},
        {"dockerfile containerfile .dockerignore", "\uE650", MOCHA_SKY},
        {".gitignore .gitattributes .gitmodules .gitconfig", "\uE702", MOCHA_PEACH},
        {".bashrc .bash_profile .bash_logout .zshrc .zprofile .zshenv .profile", "\uE795", MOCHA_GREEN},
        {".emacs", "\uE632", MOCHA_MAUVE},
        {".vimrc", "\uE62B", MOCHA_GREEN},
        {".editorconfig", "\uE652", MOCHA_TEAL},
        {"license copying", "\uF15C", MOCHA_YELLOW},
        {"readme", "\uE73E", MOCHA_BLUE},
    };
    static const struct fileIcon extensions[] = {
        {"c h", "\uE61E", MOCHA_BLUE},
        {"cc cpp cxx c++ cp hh hpp hxx h++ ipp tpp inl cppm ixx ccm", "\uE61D", MOCHA_SKY},
        {"rs", "\uE7A8", MOCHA_PEACH},
        {"go", "\uE627", MOCHA_SKY},
        {"py pyw pyi pyx pxd", "\uE606", MOCHA_YELLOW},
        {"js mjs cjs", "\uE60C", MOCHA_YELLOW},
        {"jsx tsx", "\uE625", MOCHA_SKY},
        {"ts mts cts", "\uE628", MOCHA_BLUE},
        {"java class", "\uE738", MOCHA_RED},
        {"kt kts", "\uE634", MOCHA_MAUVE},
        {"swift", "\uE699", MOCHA_PEACH},
        {"m mm", "\uE84D", MOCHA_BLUE},
        {"cs", "\uE648", MOCHA_GREEN},
        {"fs fsi fsx", "\uE65A", MOCHA_SKY},
        {"php phtml", "\uE73D", MOCHA_MAUVE},
        {"rb erb gemspec", "\uE739", MOCHA_RED},
        {"lua", "\uE620", MOCHA_BLUE},
        {"el", "\uE632", MOCHA_MAUVE},
        {"lisp lsp cl", "\uE6B0", MOCHA_PEACH},
        {"scm ss rkt", "\uE6B1", MOCHA_RED},
        {"clj cljs cljc edn", "\uE642", MOCHA_GREEN},
        {"fnl", "\uE6AF", MOCHA_GREEN},
        {"sh bash zsh fish ksh dash awk", "\uE795", MOCHA_GREEN},
        {"ps1 psm1 psd1", "\uE683", MOCHA_BLUE},
        {"bat cmd", "\uE629", MOCHA_SKY},
        {"asm s nasm inc", "\uE637", MOCHA_PEACH},
        {"zig zon", "\uE6A9", MOCHA_PEACH},
        {"d di", "\uE651", MOCHA_RED},
        {"dart", "\uE64C", MOCHA_SKY},
        {"hs lhs", "\uE61F", MOCHA_MAUVE},
        {"ex exs", "\uE62D", MOCHA_MAUVE},
        {"erl hrl", "\uE7B1", MOCHA_RED},
        {"ml mli", "\uE67A", MOCHA_PEACH},
        {"scala sc", "\uE737", MOCHA_RED},
        {"jl", "\uE624", MOCHA_MAUVE},
        {"r rmd", "\U000F07D4", MOCHA_BLUE},
        {"pl pm t", "\uE769", MOCHA_SKY},
        {"ada adb ads", "\uE6B5", MOCHA_BLUE},
        {"cr", "\uE62F", MOCHA_TEXT},
        {"elm", "\uE62C", MOCHA_TEAL},
        {"coffee", "\uE61B", MOCHA_YELLOW},
        {"groovy", "\uE775", MOCHA_TEAL},
        {"gradle", "\uE660", MOCHA_TEAL},
        {"f f90 f95 f03 f08 for", "\uE7DE", MOCHA_MAUVE},
        {"cob cbl", "\uF121", MOCHA_BLUE},
        {"v", "\uE6AC", MOCHA_SKY},
        {"vh sv svh vhd vhdl", "\uF121", MOCHA_TEAL},
        {"nim nims nimble", "\uE677", MOCHA_YELLOW},
        {"pro prolog", "\uE685", MOCHA_RED},
        {"purs", "\uE630", MOCHA_TEXT},
        {"cu cuh", "\uE64B", MOCHA_GREEN},
        {"html htm xhtml", "\uE736", MOCHA_PEACH},
        {"css scss sass less", "\uE749", MOCHA_BLUE},
        {"vue", "\uE6A0", MOCHA_GREEN},
        {"svelte", "\uE697", MOCHA_PEACH},
        {"astro", "\uE6B3", MOCHA_PEACH},
        {"json jsonc json5", "\uE80B", MOCHA_YELLOW},
        {"yaml yml", "\uE6A8", MOCHA_MAUVE},
        {"toml", "\uE6B2", MOCHA_PEACH},
        {"xml xsd xsl svg", "\uE619", MOCHA_PEACH},
        {"sql sqlite db", "\uE64D", MOCHA_TEAL},
        {"md markdown mdx mdown mkd", "\uE73E", MOCHA_BLUE},
        {"org", "\uE633", MOCHA_GREEN},
        {"tex sty cls", "\uE69B", MOCHA_TEAL},
        {"vim", "\uE62B", MOCHA_GREEN},
        {"cmake", "\uE794", MOCHA_TEAL},
        {"mk mak", "\uE673", MOCHA_TEAL},
        {"ini conf cfg properties desktop", "\uE615", MOCHA_OVERLAY},
        {"txt log", "\uE64E", MOCHA_SUBTEXT},
        {"csv tsv", "\uE64A", MOCHA_GREEN},
        {"diff patch", "\uE702", MOCHA_PEACH},
        {"tf tfvars", "\uE69A", MOCHA_MAUVE},
        {"proto", "\uF121", MOCHA_PINK},
        {"graphql gql", "\uE662", MOCHA_PINK},
        {"sol", "\uE8A6", MOCHA_SUBTEXT},
        {"pas pp lpr", "\uF121", MOCHA_BLUE},
        {"vala vapi", "\uE69E", MOCHA_MAUVE},
        {"matlab mlx", "\uE82A", MOCHA_PEACH},
        {"pdf", "\uE67D", MOCHA_RED},
        {"png jpg jpeg gif webp ico bmp", "\uE60D", MOCHA_MAUVE},
    };
    static const struct fileIcon fallback = {"", "\uf15b", MOCHA_SUBTEXT};
    for (size_t i = 0; i < sizeof(filenames) / sizeof(filenames[0]); i++) {
        if (editorIconKeyMatches(filenames[i].keys, name)) return &filenames[i];
    }
    const char *ext = strrchr(name, '.');
    if (!ext || ext == name || !ext[1]) return &fallback;
    ext++;
    if (strcmp(ext, "C") == 0 || strcmp(ext, "H") == 0) return &extensions[1];
    for (size_t i = 0; i < sizeof(extensions) / sizeof(extensions[0]); i++) {
        if (editorIconKeyMatches(extensions[i].keys, ext)) return &extensions[i];
    }
    return &fallback;
}
#endif

static void editorFormatFileSize(char *buf, size_t capacity, size_t bytes) {
    static const char *const units[] = {"B", "KiB", "MiB", "GiB", "TiB", "PiB", "EiB"};
    size_t unit = 0;
    double value = (double)bytes;
    while (value >= 1024.0 && unit + 1 < sizeof(units) / sizeof(units[0])) {
        value /= 1024.0;
        unit++;
    }
    if (unit == 0) snprintf(buf, capacity, " %zu B ", bytes);
    else snprintf(buf, capacity, " %.2f %s ", value, units[unit]);
}

static const char *editorClockIcon(const char *clock) {
    static const char *const icons[] = {
        "\U000F1456", "\U000F144B", "\U000F144C", "\U000F144D",
        "\U000F144E", "\U000F144F", "\U000F1450", "\U000F1451",
        "\U000F1452", "\U000F1453", "\U000F1454", "\U000F1455"
    };
    if (clock[0] < '0' || clock[0] > '9' || clock[1] < '0' || clock[1] > '9') return "\uF017";
    int hour = (clock[0] - '0') * 10 + clock[1] - '0';
    return hour < 24 ? icons[hour % 12] : "\uF017";
}

static int editorStatusIconExtra(void) {
    return NERD_STATUS_ICONS ? NERD_STATUS_ICON_WIDTH + 1 : 0;
}

static void editorDrawStatusIconLabel(abuf *ab, const char *glyph, const char *label) {
    if (NERD_STATUS_ICONS) {
        abAppend(ab, " ", 1);
        abAppend(ab, glyph, strlen(glyph));
    }
    editorDrawLabel(ab, label, (int)strlen(label));
}

static void editorDrawStatusBar(struct abuf *ab) {
    char position[80];
    if (E.hexView) snprintf(position, sizeof(position), " 0x%zX/%zX ", E.hexPos, E.hexLen);
    else snprintf(position, sizeof(position), " %d:%d ", E.cy + 1, E.cy < E.numrows ? editorRowCxToRx(&E.row[E.cy], E.cx) + 1 : 1);
    char encoding[32], fileSize[40], battery[24], power[32], clock[24];
    snprintf(encoding, sizeof(encoding), " %s ", E.hexView ? "HEX" : editorEncodingName());
    editorFormatFileSize(fileSize, sizeof(fileSize), E.hexView ? E.hexLen : E.textBytes);
    snprintf(battery, sizeof(battery), " %s ", G.batteryText);
    const char *batteryIcon = G.batteryIcon ? G.batteryIcon : "BAT";
    int iconWidth = strcmp(batteryIcon, "BAT") == 0 ? 3 : NERD_BATTERY_ICON_WIDTH;
    int batteryWidth = 1 + iconWidth + (int)strlen(battery);
    snprintf(power, sizeof(power), " %s ", G.powerText);
    snprintf(clock, sizeof(clock), " %s ", G.clockText);
    int clockWidth = (int)strlen(clock) + editorStatusIconExtra();
    int powerWidth = (int)strlen(power) + editorStatusIconExtra();
    const char *resourceNames[] = {"CPU", "RAM"};
    const char *resourceIcons[] = {"\uF2DB", "\U000F035B"};
    const char *resourceColors[] = {MOCHA_BLUE, MOCHA_TEAL};
    char resources[2][24];
    int resourceWidths[2], showResources[2] = {0};
    for (int i = 0; i < 2; i++) {
        char value[8];
        if (G.resourceUsage[i] < 0 || G.resourceUsage[i] > 100) snprintf(value, sizeof(value), "N/A");
        else snprintf(value, sizeof(value), "%d%%", G.resourceUsage[i]);
        if (NERD_STATUS_ICONS) snprintf(resources[i], sizeof(resources[i]), " %s ", value);
        else snprintf(resources[i], sizeof(resources[i]), " %s %s ", resourceNames[i], value);
        resourceWidths[i] = (int)strlen(resources[i]) + editorStatusIconExtra();
    }
    const char *modeLabel = " NORMAL ";
    const char *modeStyle = MOCHA_BLUE_BG MOCHA_DARK;
    if (E.hexView && E.mode != MODE_COMMAND && E.mode != MODE_SEARCH) {
        modeLabel = E.hexEditing ? " HEX EDIT " : " HEX ";
        modeStyle = E.hexEditing ? MOCHA_GREEN_BG MOCHA_DARK : MOCHA_MAUVE_BG MOCHA_DARK;
    } else if (E.mode == MODE_INSERT) {
        modeLabel = " INSERT "; modeStyle = MOCHA_GREEN_BG MOCHA_DARK;
    } else if (E.mode == MODE_VISUAL) {
        modeLabel = " VISUAL "; modeStyle = MOCHA_MAUVE_BG MOCHA_DARK;
    } else if (E.mode == MODE_SEARCH) {
        modeLabel = E.hexView ? " HEX SEARCH " : " SEARCH ";
        modeStyle = MOCHA_SEARCH_BG MOCHA_DARK;
    } else if (E.mode == MODE_COMMAND) {
        modeLabel = " COMMAND "; modeStyle = MOCHA_MAUVE_BG MOCHA_DARK;
    }
    int modeWidth = (int)strlen(modeLabel);
    int room = G.screencols > modeWidth ? G.screencols - modeWidth : 0;
    int used = 0;
    int showPosition = (int)strlen(position) <= room - used;
    if (showPosition) used += (int)strlen(position);
    int showClock = clockWidth <= room - used;
    if (showClock) used += clockWidth;
    int showEncoding = (int)strlen(encoding) <= room - used;
    if (showEncoding) used += (int)strlen(encoding);
    int showSize = (int)strlen(fileSize) <= room - used;
    if (showSize) used += (int)strlen(fileSize);
    int showBattery = batteryWidth <= room - used;
    if (showBattery) used += batteryWidth;
    int showPower = powerWidth <= room - used;
    if (showPower) used += powerWidth;
    for (int i = 0; i < 2; i++) {
        if (resourceWidths[i] <= room - used) { showResources[i] = 1; used += resourceWidths[i]; }
    }
    int showNew = E.newfile && 7 <= room - used;
    if (showNew) used += 7;
    abAppend(ab, modeStyle, strlen(modeStyle));
    editorDrawLabel(ab, modeLabel, G.screencols);
    abAppend(ab, MOCHA_SURFACE_BG MOCHA_TEXT, sizeof(MOCHA_SURFACE_BG MOCHA_TEXT) - 1);
    editorDrawSpaces(ab, room - used);
    if (showPosition || showEncoding || showSize || showNew) {
        abAppend(ab, MOCHA_FILE_INFO_BG MOCHA_LAVENDER, sizeof(MOCHA_FILE_INFO_BG MOCHA_LAVENDER) - 1);
    }
    if (showPosition) {
        editorDrawLabel(ab, position, (int)strlen(position));
    }
    if (showEncoding) {
        if (!E.hexView && E.encodingCounts[ENCODING_INVALID] > 0) abAppend(ab, MOCHA_RED, sizeof(MOCHA_RED) - 1);
        editorDrawLabel(ab, encoding, (int)strlen(encoding));
        abAppend(ab, MOCHA_LAVENDER, sizeof(MOCHA_LAVENDER) - 1);
    }
    if (showSize) {
        editorDrawLabel(ab, fileSize, (int)strlen(fileSize));
    }
    if (showNew) {
        editorDrawLabel(ab, " [new] ", 7);
    }
    if (showResources[0] || showResources[1]) abAppend(ab, MOCHA_RESOURCE_BG, sizeof(MOCHA_RESOURCE_BG) - 1);
    for (int i = 0; i < 2; i++) {
        if (!showResources[i]) continue;
        const char *color = (G.resourceUsage[i] < 0 || G.resourceUsage[i] > 100) ? MOCHA_OVERLAY : G.resourceUsage[i] >= 90 ? MOCHA_RED : G.resourceUsage[i] >= 75 ? MOCHA_PEACH : resourceColors[i];
        abAppend(ab, color, strlen(color));
        editorDrawStatusIconLabel(ab, resourceIcons[i], resources[i]);
    }
    if (showBattery || showPower) abAppend(ab, MOCHA_ENERGY_BG, sizeof(MOCHA_ENERGY_BG) - 1);
    if (showBattery) {
        abAppend(ab, MOCHA_GREEN, sizeof(MOCHA_GREEN) - 1);
        abAppend(ab, " ", 1);
        abAppend(ab, batteryIcon, strlen(batteryIcon));
        editorDrawLabel(ab, battery, (int)strlen(battery));
    }
    if (showPower) {
        if (strcmp(G.powerText, "--") == 0) abAppend(ab, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);
        else if (G.powerDirection > 0) abAppend(ab, MOCHA_GREEN, sizeof(MOCHA_GREEN) - 1);
        else if (G.powerDirection < 0) abAppend(ab, MOCHA_RED, sizeof(MOCHA_RED) - 1);
        else abAppend(ab, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);
        editorDrawStatusIconLabel(ab, "\uF0E7", power);
    }
    if (showClock) {
        abAppend(ab, MOCHA_MAUVE_BG MOCHA_DARK, sizeof(MOCHA_MAUVE_BG MOCHA_DARK) - 1);
        editorDrawStatusIconLabel(ab, editorClockIcon(G.clockText), clock);
    }
    abAppend(ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
}

static int editorTabNeedsDraw(void) {
    return tabDirty || E.dirty != tabLastDirty;
}

#define TAB_WIDTH 15

static const char *editorTabName(const editorConfig *b) {
    const char *name = strrchr(b->filename, '/');
    return name ? name + 1 : b->filename;
}

static int editorTabIconWidth(int width) {
#if NERD_FILE_ICONS
    if (width >= NERD_FILE_ICON_WIDTH + 7) return NERD_FILE_ICON_WIDTH + 1;
#endif
    (void)width;
    return 0;
}

static int editorTabNameWidth(const char *name, int limit) {
    int len = (int)strlen(name), rx = 0;
    for (int i = 0; i < len && rx <= limit;) {
        int width, cp;
        i += utf8Unit(name + i, len - i, rx, &width, &cp);
        rx += width;
    }
    return rx;
}

static int editorTabWidth(size_t index) {
    (void)index;
    int available = G.screencols - 2;
    if (available < 5) return 0;
    return available < TAB_WIDTH ? available : TAB_WIDTH;
}

static size_t editorTabFitEnd(size_t first) {
    int remaining = G.screencols - 2;
    size_t end = first;
    while (end < bufferCount) {
        int width = editorTabWidth(end);
        if (!width || width > remaining) break;
        remaining -= width;
        end++;
    }
    return end;
}

static void editorEnsureTabVisible(void) {
    if (!bufferCount) { tabFirst = 0; return; }
    if (tabFirst >= bufferCount) tabFirst = bufferCount - 1;
    if (activeIndex < tabFirst) tabFirst = activeIndex;
    if (G.screencols < 7) { tabFirst = activeIndex; return; }
    if (activeIndex >= editorTabFitEnd(tabFirst)) {
        tabFirst = activeIndex;
        int remaining = G.screencols - 2 - editorTabWidth(tabFirst);
        while (tabFirst && editorTabWidth(tabFirst - 1) <= remaining) {
            remaining -= editorTabWidth(--tabFirst);
        }
    }
    if (editorTabFitEnd(tabFirst) == bufferCount) {
        int remaining = G.screencols - 2;
        for (size_t i = tabFirst; i < bufferCount; i++) remaining -= editorTabWidth(i);
        while (tabFirst && editorTabWidth(tabFirst - 1) <= remaining) {
            remaining -= editorTabWidth(--tabFirst);
        }
    }
}

static void editorDrawTabline(abuf *ab) {
    editorPosition(ab, 1, 1);
    abAppend(ab, MOCHA_EDITOR_STYLE MOCHA_MANTLE_BG "\x1b[K", sizeof(MOCHA_EDITOR_STYLE MOCHA_MANTLE_BG "\x1b[K") - 1);
    if (tabFirst >= bufferCount) tabFirst = bufferCount ? bufferCount - 1 : 0;
    tabDrawFirst = tabFirst; tabDrawCount = 0;
    tabRightColumn = 2;
    size_t end = editorTabFitEnd(tabFirst);
    if (!bufferCount) {
        abAppend(ab, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);
        editorDrawLabel(ab, " [No file] ", G.screencols);
    } else if (end > tabFirst) {
        abAppend(ab, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);
        abAppend(ab, tabFirst ? "<" : " ", 1);
        for (size_t i = tabFirst; i < end; i++) {
            int tabWidth = editorTabWidth(i);
            editorConfig *b = buffers[i];
            int active = i == activeIndex;
            const char *bg = active ? MOCHA_SURFACE_BG : MOCHA_MANTLE_BG;
            abAppend(ab, bg, strlen(bg));
            abAppend(ab, " ", 1);
            int used = 1;
            const char *name = editorTabName(b);
#if NERD_FILE_ICONS
            if (editorTabIconWidth(tabWidth)) {
                if (!b->fileIcon) b->fileIcon = editorFileIcon(name);
                abAppend(ab, b->fileIcon->color, strlen(b->fileIcon->color));
                abAppend(ab, b->fileIcon->glyph, strlen(b->fileIcon->glyph));
                abAppend(ab, " ", 1);
                used += NERD_FILE_ICON_WIDTH + 1;
            }
#endif
            abAppend(ab, active ? MOCHA_TEXT : MOCHA_SUBTEXT, strlen(active ? MOCHA_TEXT : MOCHA_SUBTEXT));
            int nameLimit = tabWidth - used - 3;
            if (editorTabNameWidth(name, nameLimit) > nameLimit && nameLimit >= 2) {
                used += editorDrawLabel(ab, name, nameLimit - 1);
                const char *ellipsis = utf8Width(0x2026) == 1 ? "\u2026" : "~";
                abAppend(ab, ellipsis, strlen(ellipsis)); used++;
            } else used += editorDrawLabel(ab, name, nameLimit);
            editorDrawSpaces(ab, tabWidth - used - 3);
            const char *markColor = b->dirty ? MOCHA_PEACH : MOCHA_OVERLAY;
            const char *mark = b->dirty ? (utf8Width(0x25cf) == 1 ? "\u25CF" : "*")
                                       : (utf8Width(0xd7) == 1 ? "\u00D7" : "x");
            abAppend(ab, markColor, strlen(markColor));
            abAppend(ab, " ", 1);
            abAppend(ab, mark, strlen(mark));
            abAppend(ab, " ", 1);
            tabDrawCount++; tabRightColumn += tabWidth;
        }
        abAppend(ab, MOCHA_MANTLE_BG MOCHA_OVERLAY, sizeof(MOCHA_MANTLE_BG MOCHA_OVERLAY) - 1);
        abAppend(ab, tabFirst + tabDrawCount < bufferCount ? ">" : " ", 1);
    }
    abAppend(ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
    tabDirty = 0; tabLastDirty = E.dirty;
}

static int editorCommandOffset(int *columns) {
    int limit = G.screencols > 2 ? G.screencols - 2 : 0;
    int width = 0, offset = 0;
    for (int i = 0; i < E.commandLen;) {
        int w, cp;
        i += utf8Unit(E.command + i, E.commandLen - i, width, &w, &cp);
        width += w;
    }
    while (width > limit && offset < E.commandLen) {
        int w, cp;
        offset += utf8Unit(E.command + offset, E.commandLen - offset, 0, &w, &cp);
        width -= w;
    }
    *columns = width;
    return offset;
}

static int editorSearchOffset(int *columns) {
    const char *query = E.hexView ? E.hexSearch : E.search;
    int len = E.hexView ? E.hexSearchLen : E.searchLen;
    int prefix = E.hexView && query[0] == '/' ? 2 : 1;
    int limit = G.screencols > prefix + 1 ? G.screencols - prefix - 1 : 0;
    int width = 0, offset = prefix - 1;
    for (int i = offset; i < len;) {
        int w, cp;
        i += utf8Unit(query + i, len - i, width, &w, &cp);
        width += w;
    }
    while (width > limit && offset < len) {
        int w, cp;
        offset += utf8Unit(query + offset, len - offset, 0, &w, &cp);
        width -= w;
    }
    *columns = width;
    return offset;
}

static void editorQuit(int force);

static void editorLeaderQuit(void) {
    editorQuit(0);
}

typedef struct prefixBinding {
    int prefix, key, textOnly;
    const char *description;
    const char *shortDescription;
    void (*action)(void);
} prefixBinding;

static const prefixBinding prefixBindings[] = {
    {' ', 'w', 0, "Save current buffer", "Save", editorSave},
    {' ', 'q', 0, "Quit safely", "Quit", editorLeaderQuit},
    {'d', 'd', 1, "Delete current line", "Delete line", editorDeleteCurrentLine}
};

static int editorPrefixBindingAvailable(const prefixBinding *binding, int prefix) {
    return binding->prefix == prefix && E.mode == MODE_NORMAL && !E.hexEditing &&
           (!binding->textOnly || (!E.hexView && E.filename));
}

static size_t editorPrefixCount(int prefix) {
    size_t count = 0;
    for (size_t i = 0; i < sizeof(prefixBindings) / sizeof(prefixBindings[0]); i++) {
        if (editorPrefixBindingAvailable(&prefixBindings[i], prefix)) count++;
    }
    return count;
}

static int editorWhichKeyActive(void) {
    return E.pendingPrefix && editorPrefixCount(E.pendingPrefix) ? E.pendingPrefix : 0;
}

static const prefixBinding *editorPrefixItem(size_t index) {
    for (size_t i = 0; i < sizeof(prefixBindings) / sizeof(prefixBindings[0]); i++) {
        if (editorPrefixBindingAvailable(&prefixBindings[i], E.pendingPrefix) && index-- == 0)
            return &prefixBindings[i];
    }
    return NULL;
}

static int editorWhichKeyRows(void) {
    if (!editorWhichKeyActive()) return 0;
    int available = G.screenrows - 1;
    int preferred = G.terminalrows / 5;
    if (available <= 0) return 0;
    if (preferred < 1) preferred = 1;
    return available < preferred ? available : preferred;
}

typedef struct whichKeyLayout {
    int rows, columns, width;
    size_t capacity, pages, page;
} whichKeyLayout;

static whichKeyLayout editorWhichKeyLayout(int rows) {
    whichKeyLayout layout = {0};
    if (rows < 1 || G.screencols < 1) return layout;
    size_t count = editorPrefixCount(E.pendingPrefix);
    int columns = G.screencols / 28;
    if (columns < 1) columns = 1;
    int maxColumns = G.screencols / 7;
    if (maxColumns < 1) maxColumns = 1;
    size_t needed = (count + (size_t)rows - 1) / (size_t)rows;
    if ((size_t)columns < needed) columns = needed < (size_t)maxColumns ? (int)needed : maxColumns;
    if ((size_t)columns > count) columns = (int)count;
    if (columns < 1) columns = 1;
    layout.rows = rows;
    layout.columns = columns;
    layout.width = G.screencols / columns;
    if (layout.width > 28) layout.width = 28;
    layout.capacity = (size_t)rows * (size_t)columns;
    layout.pages = (count + layout.capacity - 1) / layout.capacity;
    layout.page = E.whichKeyPage < layout.pages ? E.whichKeyPage : (layout.pages ? layout.pages - 1 : 0);
    return layout;
}

static void editorDrawWhichKeyItem(abuf *ab, size_t index, int width) {
    if (width <= 0) return;
    const prefixBinding *binding = editorPrefixItem(index);
    if (!binding) return;
    char key[2] = {(char)binding->key, '\0'};
    abAppend(ab, MOCHA_MAUVE, sizeof(MOCHA_MAUVE) - 1);
    editorDrawLabel(ab, key, 1);
    if (width <= 2) { editorDrawSpaces(ab, width - 1); return; }
    abAppend(ab, MOCHA_SUBTEXT " ", sizeof(MOCHA_SUBTEXT " ") - 1);
    const char *description = width - 2 >= (int)strlen(binding->description) ? binding->description : binding->shortDescription;
    int used = editorDrawLabel(ab, description, width - 2);
    editorDrawSpaces(ab, width - 2 - used);
}

static void editorDrawWhichKeyLine(abuf *ab, whichKeyLayout layout, int row) {
    size_t first = layout.page * layout.capacity + (size_t)row * (size_t)layout.columns;
    for (int col = 0; col < layout.columns && first + (size_t)col < editorPrefixCount(E.pendingPrefix); col++) {
        editorDrawWhichKeyItem(ab, first + (size_t)col, layout.width);
    }
}

static void editorDrawWhichKeyCompact(abuf *ab) {
    editorDrawWhichKeyLine(ab, editorWhichKeyLayout(1), 0);
}

static void editorDrawWhichKey(abuf *ab) {
    int rows = editorWhichKeyRows();
    if (!rows) return;
    int first = G.screenrows + 2 - rows;
    whichKeyLayout layout = editorWhichKeyLayout(rows);
    for (int i = 0; i < rows; i++) {
        editorPosition(ab, first + i, 1);
        abAppend(ab, MOCHA_FILE_INFO_BG MOCHA_TEXT "\x1b[2K", sizeof(MOCHA_FILE_INFO_BG MOCHA_TEXT "\x1b[2K") - 1);
        editorDrawWhichKeyLine(ab, layout, i);
    }
    abAppend(ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
}

static void editorDrawMessageBar(struct abuf *ab) {
    abAppend(ab, MOCHA_MANTLE_BG MOCHA_SUBTEXT, sizeof(MOCHA_MANTLE_BG MOCHA_SUBTEXT) - 1);
    abAppend(ab, "\x1b[K", 3);
    if (E.mode == MODE_SEARCH) {
        abAppend(ab, MOCHA_YELLOW "/", sizeof(MOCHA_YELLOW "/") - 1);
        if (E.hexView && E.hexSearch[0] == '/' && G.screencols >= 2) abAppend(ab, "/", 1);
        abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
        int columns;
        int offset = editorSearchOffset(&columns);
        editorDrawLabel(ab, (E.hexView ? E.hexSearch : E.search) + offset, columns);
    } else if (E.mode == MODE_COMMAND) {
        abAppend(ab, MOCHA_MAUVE ":" MOCHA_TEXT, sizeof(MOCHA_MAUVE ":" MOCHA_TEXT) - 1);
        int columns;
        int offset = editorCommandOffset(&columns);
        editorDrawLabel(ab, E.command + offset, columns);
    } else if (editorWhichKeyActive() && !editorWhichKeyRows()) {
        editorDrawWhichKeyCompact(ab);
    } else if (time(NULL) - E.statusmsg_time < 5) {
        editorDrawLabel(ab, E.statusmsg, G.screencols);
    }
    abAppend(ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
}

static int editorHexMatches(size_t pos) {
    return E.hexPatternLen && pos <= E.hexLen && E.hexPatternLen <= E.hexLen - pos &&
           memcmp(E.hexData + pos, E.hexPattern, E.hexPatternLen) == 0;
}

static void editorHexMatchStyles(size_t base, int cols, unsigned char styles[16]) {
    if (!E.hexPatternLen || base >= E.hexLen) return;
    size_t count = E.hexLen - base < (size_t)cols ? E.hexLen - base : (size_t)cols;
    size_t back = E.hexPatternLen - 1;
    size_t first = base > back ? base - back : 0;
    for (size_t pos = first; pos < base + count; pos++) {
        if (!editorHexMatches(pos)) continue;
        size_t lo = pos > base ? pos : base;
        size_t end = pos + E.hexPatternLen;
        size_t hi = end < base + count ? end : base + count;
        unsigned char style = pos == E.hexPos ? 2 : 1;
        for (size_t i = lo; i < hi; i++) if (styles[i - base] < style) styles[i - base] = style;
    }
}

static int editorHexDecodeAt(size_t pos, int *cp) {
    if (pos >= E.hexLen) { *cp = -1; return 0; }
    size_t remain = E.hexLen - pos;
    return utf8Decode((const char *)E.hexData + pos, remain > 4 ? 4 : (int)remain, cp);
}

static int editorHexContinuation(size_t pos) {
    if ((E.hexData[pos] & 0xc0) != 0x80) return 0;
    for (size_t back = 1; back <= 3 && back <= pos; back++) {
        unsigned char c = E.hexData[pos - back];
        if ((c & 0xc0) == 0x80) continue;
        int cp;
        int n = editorHexDecodeAt(pos - back, &cp);
        return cp >= 0 && (size_t)n > back;
    }
    return 0;
}

static void editorHexPreviewStyle(abuf *ab, size_t base, int first, int count,
                                  const unsigned char styles[16], const char *fg, const char *bg, const char **lastColor) {
    unsigned char style = 0;
    for (int j = first; j < first + count; j++) {
        if (styles[j] > style) style = styles[j];
        if (base + (size_t)j < E.hexLen && E.hexPos == base + (size_t)j) style = 2;
    }
    const char *color = style == 2 ? MOCHA_CURRENT_MATCH_BG MOCHA_DARK :
                        style == 1 ? MOCHA_SEARCH_BG MOCHA_DARK : fg;
    if (*lastColor != color) {
        abAppend(ab, bg, strlen(bg));
        abAppend(ab, color, strlen(color));
        *lastColor = color;
    }
}

static void editorDrawHexAscii(abuf *ab, size_t base, int cols,
                               const unsigned char styles[16], const char *bg) {
    const char *lastColor = NULL;
    for (int j = 0; j < cols; j++) {
        size_t pos = base + (size_t)j;
        unsigned char c = pos < E.hexLen ? E.hexData[pos] : 0;
        char display = pos >= E.hexLen ? ' ' : c >= 32 && c <= 126 ? (char)c : '.';
        editorHexPreviewStyle(ab, base, j, 1, styles, MOCHA_SUBTEXT, bg, &lastColor);
        abAppend(ab, &display, 1);
    }
    abAppend(ab, bg, strlen(bg));
}

static void editorDrawHexPreview(abuf *ab, size_t base, int cols,
                                 const unsigned char styles[16], const char *bg) {
    const char *lastColor = NULL;
    for (int j = 0; j < cols;) {
        size_t pos = base + (size_t)j;
        if (pos >= E.hexLen) {
            editorHexPreviewStyle(ab, base, j, 1, styles, MOCHA_SUBTEXT, bg, &lastColor);
            abAppend(ab, " ", 1);
            j++;
            continue;
        }
        int cp;
        int n = editorHexDecodeAt(pos, &cp);
        int width = cp < 0 ? -1 : utf8Width(cp);
        if (cp == 0x2028 || cp == 0x2029) width = -1;
        if (cp >= 0 && width > 0 && width <= n && n <= cols - j) {
            editorHexPreviewStyle(ab, base, j, n, styles, n == 1 ? MOCHA_SUBTEXT : MOCHA_PEACH, bg, &lastColor);
            abAppend(ab, (const char *)E.hexData + pos, (size_t)n);
            for (int k = width; k < n; k++) {
                editorHexPreviewStyle(ab, base, j + k, 1, styles, MOCHA_SUBTEXT, bg, &lastColor);
                abAppend(ab, " ", 1);
            }
            j += n;
        } else {
            const char *fg = cp < 0 && !editorHexContinuation(pos) ? MOCHA_RED : MOCHA_OVERLAY;
            editorHexPreviewStyle(ab, base, j, 1, styles, fg, bg, &lastColor);
            abAppend(ab, ".", 1);
            j++;
        }
    }
    abAppend(ab, bg, strlen(bg));
}

static void editorDrawHexHeader(abuf *ab, int cols, int prefix, int preview) {
    editorPosition(ab, 2, 1);
    abAppend(ab, MOCHA_EDITOR_STYLE MOCHA_SURFACE_BG "\x1b[K", sizeof(MOCHA_EDITOR_STYLE MOCHA_SURFACE_BG "\x1b[K") - 1);
    if (prefix) {
        char label[32];
        snprintf(label, sizeof(label), "%-*s", prefix, "ADDRESS");
        abAppend(ab, MOCHA_BLUE, sizeof(MOCHA_BLUE) - 1);
        abAppend(ab, label, (size_t)prefix);
    }
    for (int j = 0; j < cols; j++) {
        int remain = G.screencols - prefix - 3 * j;
        if (remain <= 0) break;
        char label[4];
        snprintf(label, sizeof(label), "%02X", (unsigned)j);
        const char *style = E.hexPos % (size_t)cols == (size_t)j ? MOCHA_CURRENT_MATCH_BG MOCHA_DARK : MOCHA_SURFACE_BG MOCHA_MAUVE;
        abAppend(ab, style, strlen(style));
        abAppend(ab, label, remain >= 2 ? 2 : 1);
        abAppend(ab, MOCHA_SURFACE_BG, sizeof(MOCHA_SURFACE_BG) - 1);
        if (remain >= 3) abAppend(ab, " ", 1);
    }
    if (preview) {
        abAppend(ab, " ", 1);
        abAppend(ab, MOCHA_GREEN, sizeof(MOCHA_GREEN) - 1);
        const char *label = E.hexUtf8Preview ?
            (cols >= 5 ? "UTF-8" : cols >= 3 ? "UTF8" : "U") :
            (cols >= 5 ? "ASCII" : cols >= 3 ? "ASC" : "A");
        abAppend(ab, label, strlen(label));
    }
}

static void editorDrawHexRows(abuf *ab) {
    int cols = editorHexColumns(), prefix = editorHexPrefix();
    int preview = G.screencols >= prefix + 4 * cols + 2;
    size_t last = E.hexLen / (size_t)cols;
    editorDrawHexHeader(ab, cols, prefix, preview);
    for (int y = 0; y < editorHexHeight(); y++) {
        abuf *row = &renderScratch; row->len = 0;
        abAppend(row, MOCHA_EDITOR_STYLE "\x1b[K", sizeof(MOCHA_EDITOR_STYLE "\x1b[K") - 1);
        if ((size_t)y > last - E.hexTop) { editorRenderRow(ab, y + 2, row); continue; }
        size_t base = (E.hexTop + (size_t)y) * (size_t)cols;
        unsigned char styles[16] = {0};
        editorHexMatchStyles(base, cols, styles);
        const char *bg = E.hexPos / (size_t)cols == base / (size_t)cols ? MOCHA_SURFACE_BG : MOCHA_BASE_BG;
        abAppend(row, bg, strlen(bg));
        abAppend(row, "\x1b[K", 3);
        if (prefix) {
            char addr[32];
            snprintf(addr, sizeof(addr), "%0*zX  ", editorHexAddressWidth(), base);
            abAppend(row, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);
            abAppend(row, addr, strlen(addr));
        }
        const char *lastFG = NULL;
        for (int j = 0; j < cols; j++) {
            int remain = G.screencols - prefix - 3 * j;
            if (remain <= 0) break;
            int real = (size_t)j < E.hexLen - base;
            int selected = E.hexPos >= base && (size_t)j == E.hexPos - base;
            char value[4] = "  ";
            if (real) {
                unsigned char c = E.hexData[base + (size_t)j];
                value[0] = "0123456789ABCDEF"[c >> 4];
                value[1] = "0123456789ABCDEF"[c & 15];
            }
            else if ((size_t)j == E.hexLen - base) memcpy(value, "--", 2);
            if (selected && E.hexNibble >= 0) { value[0] = "0123456789ABCDEF"[E.hexNibble]; value[1] = real ? value[1] : '_'; }
            const char *style = selected || styles[j] == 2 ? MOCHA_CURRENT_MATCH_BG MOCHA_DARK : styles[j] == 1 ? MOCHA_SEARCH_BG MOCHA_DARK : MOCHA_TEXT;
            if (style != lastFG) abAppend(row, style, strlen(style));
            abAppend(row, value, remain >= 2 ? 2 : 1);
            if (selected || styles[j]) { abAppend(row, bg, strlen(bg)); lastFG = NULL; }
            else lastFG = style;
            if (remain >= 3) abAppend(row, " ", 1);
        }
        if (preview) {
            abAppend(row, MOCHA_OVERLAY "|", sizeof(MOCHA_OVERLAY "|") - 1);
            if (E.hexUtf8Preview) editorDrawHexPreview(row, base, cols, styles, bg);
            else editorDrawHexAscii(row, base, cols, styles, bg);
            abAppend(row, MOCHA_OVERLAY "|", sizeof(MOCHA_OVERLAY "|") - 1);
        }
        editorRenderRow(ab, y + 2, row);
    }
}

static void editorRefreshHex(abuf *ab) {
    static char clock[16], battery[16], power[24];
    static unsigned resourceRevision;
    static int direction, messageVisible, oldWhichKey;
    int whichKey = editorWhichKeyActive();
    int whichChanged = whichKey != oldWhichKey;
    int visible = time(NULL) - E.statusmsg_time < 5;
    if (!screenChanged && !E.hexChanged && !whichChanged && !editorTabNeedsDraw() && resourceRevision == G.resourceRevision && visible == messageVisible && direction == G.powerDirection && !strcmp(clock, G.clockText) && !strcmp(battery, G.batteryText) && !strcmp(power, G.powerText)) return;
    editorHexScroll();
    abAppend(ab, "\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE, sizeof("\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE) - 1);
    if (screenChanged) abAppend(ab, "\x1b[2J", 4);
    if (screenChanged || editorTabNeedsDraw()) editorDrawTabline(ab);
    if (screenChanged || whichChanged) editorRenderInvalidate();
    if (screenChanged || E.hexChanged || (whichChanged && !whichKey)) editorDrawHexRows(ab);
    if (whichKey && (whichChanged || screenChanged || E.hexChanged)) { editorDrawWhichKey(ab); editorRenderInvalidate(); }
    editorPosition(ab, G.screenrows + 2, 1);
    editorDrawStatusBar(ab);
    editorPosition(ab, G.screenrows + 3, 1);
    editorDrawMessageBar(ab);
    if (E.mode == MODE_SEARCH) {
        int columns;
        editorSearchOffset(&columns);
        int col = 2 + columns + (E.hexSearch[0] == '/');
        editorPosition(ab, G.screenrows + 3, col > G.screencols ? G.screencols : col);
    } else if (E.mode == MODE_COMMAND) {
        int columns;
        editorCommandOffset(&columns);
        int col = 2 + columns;
        editorPosition(ab, G.screenrows + 3, col > G.screencols ? G.screencols : col);
    } else {
        size_t cols = (size_t)editorHexColumns();
        int col = editorHexPrefix() + (int)(E.hexPos % cols) * 3 + 1 + (E.hexNibble >= 0);
        editorPosition(ab, (int)(E.hexPos / cols - E.hexTop) + 3, col > G.screencols ? G.screencols : col);
    }
    if (E.hexEditing || E.mode == MODE_COMMAND || E.mode == MODE_SEARCH) {
        abAppend(ab, "\x1b[6 q\x1b[?25h", sizeof("\x1b[6 q\x1b[?25h") - 1);
    }
    abAppend(ab, "\x1b[?2026l", sizeof("\x1b[?2026l") - 1);
    writeAll(ab->b, ab->len);
    screenChanged = E.hexChanged = 0;
    snprintf(clock, sizeof(clock), "%s", G.clockText);
    snprintf(battery, sizeof(battery), "%s", G.batteryText);
    snprintf(power, sizeof(power), "%s", G.powerText);
    resourceRevision = G.resourceRevision;
    direction = G.powerDirection; messageVisible = visible; oldWhichKey = whichKey;
}

static void editorRefreshScreen(void) {
    static abuf ab = {NULL, 0, 0};
    static int oldRowoff = -1, oldColoff = -1;
    static int oldCy = -1, oldRx = -1, oldRows = -1;
    static int oldDirty = -1, oldNew = -1, oldSyntax = -1;
    static int oldMode = -1, oldWhichKey;
    static visualRange oldVisual;
    static char oldClock[sizeof(G.clockText)] = "";
    static char oldBattery[sizeof(G.batteryText)] = "";
    static char oldPower[sizeof(G.powerText)] = "";
    static unsigned oldResourceRevision;
    static int oldPowerDirection = 0;
    static const char *oldEncoding = "";
    static char oldMessage[sizeof(E.command)] = "";
    editorUpdateSystemStatus();
    editorCheckExternalFiles();
    if (G.terminalrows == 0 || G.screencols == 0) return;
    ab.len = 0;
    if (G.screenrows == 0 || (E.hexView && editorHexHeight() == 0)) {
        if (!screenChanged) return;
        abAppend(&ab, "\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE "\x1b[2J", sizeof("\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE "\x1b[2J") - 1);
        tabDrawCount = 0; tabDirty = 1;
        const char msg[] = "Window too small";
        size_t len = sizeof(msg) - 1;
        if (len > (size_t)G.screencols) len = (size_t)G.screencols;
        editorPosition(&ab, 1, 1);
        abAppend(&ab, msg, len);
        abAppend(&ab, "\x1b[?2026l", 8);
        writeAll(ab.b, ab.len);
        screenChanged = 0;
        return;
    }
    if (E.hexView) { editorRefreshHex(&ab); return; }
    const char *encoding = editorEncodingName();
    int textChanged = E.syntaxDirty;
    static size_t previousBytes;
    editorScroll();
    indentScope oldGuide = E.guide;
    editorUpdateSyntax();
    if (E.syntaxLanguage == SYNTAX_MARKDOWN) editorScroll();
    editorGuideUpdate(textChanged || screenChanged, editorNowMs());
    int guideChanged = oldGuide.reveal != E.guide.reveal || oldGuide.first != E.guide.first || oldGuide.end != E.guide.end || oldGuide.column != E.guide.column || oldGuide.phase != E.guide.phase;
    if (textChanged && E.mode != MODE_SEARCH) E.matchY = E.matchX = -1;
    int whichKey = editorWhichKeyActive();
    int whichChanged = whichKey != oldWhichKey;
    int full = screenChanged || textChanged || E.searchChanged || oldColoff != E.coloff || oldRowoff < 0 || (whichChanged && !whichKey);
    int delta = full ? 0 : E.rowoff - oldRowoff;
    if (delta >= G.screenrows || delta <= -G.screenrows) full = 1;
    int syntax = E.parser != NULL && !E.syntaxLimited;
    visualRange visual = editorVisualRange();
    int visualChanged = editorVisualChanged(oldVisual, visual);
    int modeChanged = oldMode != (int)E.mode;
    int statusChanged = screenChanged || oldResourceRevision != G.resourceRevision || previousBytes != E.textBytes || modeChanged || oldCy != E.cy || oldRx != E.rx || oldRows != E.numrows || oldDirty != E.dirty || oldNew != E.newfile || oldSyntax != syntax ||
        strcmp(oldClock, G.clockText) != 0 || strcmp(oldBattery, G.batteryText) != 0 || strcmp(oldPower, G.powerText) != 0 || oldPowerDirection != G.powerDirection || strcmp(oldEncoding, encoding) != 0;
    const char *message = E.mode == MODE_SEARCH ? E.search : E.mode == MODE_COMMAND ? E.command : (time(NULL) - E.statusmsg_time < 5 ? E.statusmsg : "");
    int messageChanged = screenChanged || modeChanged || whichChanged || strcmp(oldMessage, message) != 0;
    int cursorVisible = E.mode == MODE_SEARCH || E.mode == MODE_COMMAND || (E.cy >= E.rowoff && E.cy - E.rowoff < G.screenrows && E.rx >= E.coloff && E.rx - E.coloff < G.screencols);
    int cursorChanged = oldCy != E.cy || oldRx != E.rx || oldRowoff != E.rowoff || oldColoff != E.coloff;
    if (!full && !delta && !statusChanged && !messageChanged && !cursorChanged && !guideChanged && !visualChanged && !whichChanged && !editorTabNeedsDraw()) return;
    abAppend(&ab, "\x1b[?2026h", 8);
    abAppend(&ab, "\x1b[?25l", 6);
    abAppend(&ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
    if (screenChanged) abAppend(&ab, "\x1b[2J", 4);
    if (screenChanged || editorTabNeedsDraw()) editorDrawTabline(&ab);
    if (screenChanged || whichChanged) editorRenderInvalidate();
    if (full) editorDrawRows(&ab, 0, G.screenrows);
    else {
        if (delta) editorDrawScroll(&ab, delta);
        if (oldCy != E.cy || guideChanged || visualChanged || (modeChanged && E.syntaxLanguage == SYNTAX_MARKDOWN)) {
            int first = delta < 0 ? -delta : 0;
            int end = delta > 0 ? G.screenrows - delta : G.screenrows;
            for (int y = first; y < end; y++) {
                int fileY = y + E.rowoff;
                if (((oldCy != E.cy || (modeChanged && E.syntaxLanguage == SYNTAX_MARKDOWN)) && (fileY == oldCy || fileY == E.cy)) || editorGuideRowChanged(&oldGuide, &E.guide, fileY) || (visualChanged && editorVisualRowChanged(oldVisual, visual, fileY))) editorDrawRows(&ab, y, y + 1);
            }
        }
    }
    if (whichKey && (whichChanged || full || delta || cursorChanged || guideChanged || visualChanged)) { editorDrawWhichKey(&ab); editorRenderInvalidate(); }
    if (statusChanged) {
        editorPosition(&ab, G.screenrows + 2, 1);
        editorDrawStatusBar(&ab);
    }
    if (messageChanged) {
        editorPosition(&ab, G.screenrows + 3, 1);
        editorDrawMessageBar(&ab);
    }
    if (E.mode == MODE_SEARCH) {
        int columns;
        editorSearchOffset(&columns);
        int col = columns + 2;
        editorPosition(&ab, G.screenrows + 3, col > G.screencols ? G.screencols : col);
    } else if (E.mode == MODE_COMMAND) {
        int columns;
        editorCommandOffset(&columns);
        int col = 2 + columns;
        if (col > G.screencols) col = G.screencols;
        editorPosition(&ab, G.screenrows + 3, col);
    } else if (cursorVisible) editorPosition(&ab, E.cy - E.rowoff + 2, E.rx - E.coloff + 1);
    if (modeChanged || screenChanged) {
        const char *style = E.mode == MODE_NORMAL || E.mode == MODE_VISUAL ? "\x1b[2 q" : "\x1b[6 q";
        abAppend(&ab, style, strlen(style));
    }
    if (cursorVisible && !whichKey) abAppend(&ab, "\x1b[?25h", 6);
    abAppend(&ab, "\x1b[?2026l", 8);
    writeAll(ab.b, ab.len);
    screenChanged = 0;
    E.searchChanged = 0;
    oldRowoff = E.rowoff;
    oldColoff = E.coloff;
    oldCy = E.cy;
    oldRx = E.rx;
    markdownDrawnBuffer = activeBuffer; markdownDrawnMode = E.mode; markdownDrawnFocus = E.cy;
    markdownDrawnRowoff = E.rowoff; markdownDrawnColoff = E.coloff;
    oldRows = E.numrows;
    previousBytes = E.textBytes;
    oldDirty = E.dirty;
    oldNew = E.newfile;
    oldSyntax = syntax;
    oldMode = (int)E.mode;
    oldWhichKey = whichKey;
    oldVisual = visual;
    snprintf(oldClock, sizeof(oldClock), "%s", G.clockText);
    snprintf(oldBattery, sizeof(oldBattery), "%s", G.batteryText);
    snprintf(oldPower, sizeof(oldPower), "%s", G.powerText);
    oldResourceRevision = G.resourceRevision;
    oldPowerDirection = G.powerDirection;
    oldEncoding = encoding;
    snprintf(oldMessage, sizeof(oldMessage), "%s", message);
}

static void editorSetStatusMessage(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(E.statusmsg, sizeof(E.statusmsg), fmt, ap);
    va_end(ap);
    E.statusmsg_time = time(NULL);
    if (E.hexView) E.hexChanged = 1;
}

static void editorMoveCursor(int key) {
    if (editorMarkdownStep(key)) return;
    erow *row = E.cy < E.numrows ? &E.row[E.cy] : NULL;
    int target = row ? editorRowCxToRx(row, E.cx) : 0;
    int displayTarget = editorViewCxToRx(E.cy, E.cx);
    switch (key) {
        case ARROW_LEFT:
            if (row && E.cx > 0) E.cx = editorRowPrevCx(row, E.cx);
            else if (E.cy > 0) {
                E.cy--;
                E.cx = E.row[E.cy].size;
            }
            break;
        case ARROW_RIGHT:
            if (row && E.cx < row->size) {
                int width, cp;
                E.cx += utf8Unit(row->chars + E.cx, row->size - E.cx, target, &width, &cp);
            } else if (row && row->eol != EOL_NONE) {
                E.cy++;
                E.cx = 0;
            }
            break;
        case ARROW_UP:
            if (E.cy > 0) E.cy--;
            E.cx = E.mode == MODE_NORMAL || E.mode == MODE_VISUAL ? editorViewRxToCx(E.cy, displayTarget, E.mode, E.cy) : E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], target) : 0;
            break;
        case ARROW_DOWN:
            if (E.cy < E.numrows && (E.cy < E.numrows - 1 || E.row[E.cy].eol != EOL_NONE)) E.cy++;
            E.cx = E.mode == MODE_NORMAL || E.mode == MODE_VISUAL ? editorViewRxToCx(E.cy, displayTarget, E.mode, E.cy) : E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], target) : 0;
            break;
    }
}

static void editorMouseClick(void) {
    if (G.mousey < 2 || G.mousey > G.screenrows + 1 || G.mousex < 1 || G.mousex > G.screencols) return;
    int last = editorLastRow();
    int focus = E.cy, mode = E.mode, top = E.rowoff, left = E.coloff;
    if (E.syntaxLanguage == SYNTAX_MARKDOWN && markdownDrawnBuffer == activeBuffer && !E.syntaxPaintDirty) {
        focus = markdownDrawnFocus; mode = markdownDrawnMode;
        top = markdownDrawnRowoff; left = markdownDrawnColoff;
        if (top > last) top = last;
    }
    int y = G.mousey - 2;
    E.cy = y > last - top ? last : top + y;
    int x = G.mousex - 1;
    int target = x > INT_MAX - left ? INT_MAX : left + x;
    E.cx = editorViewRxToCx(E.cy, target, mode, focus);
}

static void editorMouseScroll(int key) {
    if (G.screenrows <= 0 || G.screencols <= 0) return;
    int last = editorLastRow();
    int maxoff = last >= G.screenrows - 1 ? last - (G.screenrows - 1) : 0;
    if (key == MOUSE_UP) E.rowoff = E.rowoff > MOUSE_SCROLL_LINES ? E.rowoff - MOUSE_SCROLL_LINES : 0;
    else if (E.rowoff < maxoff) E.rowoff += maxoff - E.rowoff < MOUSE_SCROLL_LINES ? maxoff - E.rowoff : MOUSE_SCROLL_LINES;
    int bottom = E.rowoff + (last - E.rowoff < G.screenrows - 1 ? last - E.rowoff : G.screenrows - 1);
    int target = E.cy < E.rowoff ? E.rowoff : E.cy > bottom ? bottom : E.cy;
    if (target != E.cy) {
        int column = E.cy < E.numrows ? editorRowCxToRx(&E.row[E.cy], E.cx) : 0;
        E.cy = target;
        E.cx = E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], column) : 0;
    }
}

static void editorQuit(int force) {
    if (!force) {
        for (size_t i = 0; i < bufferCount; i++) {
            if (buffers[i]->dirty) {
                const char *name = strrchr(buffers[i]->filename, '/');
                editorSetStatusMessage(" Unsaved changes: %s (:write or :quit!)", name ? name + 1 : buffers[i]->filename);
                return;
            }
        }
    }
    exit(EXIT_SUCCESS);
}

static int editorProcessPrefixKey(int ch) {
    int prefix = editorWhichKeyActive();
    if (prefix) {
        for (size_t i = 0; i < sizeof(prefixBindings) / sizeof(prefixBindings[0]); i++) {
            const prefixBinding *binding = &prefixBindings[i];
            if (binding->key != ch || !editorPrefixBindingAvailable(binding, prefix)) continue;
            E.pendingPrefix = 0;
            E.whichKeyPage = 0;
            binding->action();
            return 1;
        }
        if (prefix == ' ' && ch == ' ') return 1;
        E.pendingPrefix = 0;
        E.whichKeyPage = 0;
        return 1;
    }
    E.pendingPrefix = 0;
    if (editorPrefixCount(ch)) {
        E.whichKeyPage = 0;
        E.pendingPrefix = ch;
        return 1;
    }
    return 0;
}

static void editorResetCommand(void) {
    E.commandCompleteIndex = -1;
    E.commandLen = 0;
    E.command[0] = '\0';
}

static void editorExecuteCommand(void) {
    char command[sizeof(E.command)];
    memcpy(command, E.command, (size_t)E.commandLen + 1);
    E.mode = MODE_NORMAL;
    editorResetCommand();
    if (strcmp(command, "write") == 0) editorSave();
    else if (strcmp(command, "quit") == 0) editorQuit(0);
    else if (strcmp(command, "hex") == 0) { if (E.filename) editorEnterHex(); else editorSetStatusMessage(" No file: :edit <file>"); }
    else if (strcmp(command, "text") == 0) { if (E.filename) editorLeaveHex(); else editorSetStatusMessage(" No file: :edit <file>"); }
    else if (strcmp(command, "quit!") == 0) editorQuit(1);
    else if (strcmp(command, "close") == 0) editorCloseBuffer(activeIndex, 0);
    else if (strcmp(command, "close!") == 0) editorCloseBuffer(activeIndex, 1);
    else if (strncmp(command, "edit ", 5) == 0) {
        char *name = command + 5;
        while (*name == ' ') name++;
        size_t len = strlen(name);
        if (len >= 2 && ((name[0] == '"' && name[len - 1] == '"') || (name[0] == '\'' && name[len - 1] == '\''))) { name[len - 1] = '\0'; name++; }
        if (*name) editorEditBuffer(name);
        else editorSetStatusMessage(" Usage: :edit <file>");
    } else if (strcmp(command, "edit") == 0) editorSetStatusMessage(" Usage: :edit <file>");
    else if (*command) editorSetStatusMessage(" Unknown command: %s", command);
}

static void editorCompleteCommand(void) {
    static const char *const commands[] = {"write", "quit", "hex", "text", "edit ", "close"};
    const int count = (int)(sizeof(commands) / sizeof(commands[0]));
    int match = -1;

    if (E.commandLen == 0 || E.commandCompleteIndex >= 0) {
        E.commandCompleteIndex = (E.commandCompleteIndex + 1) % count;
        match = E.commandCompleteIndex;
    } else {
        for (int i = 0; i < count; i++) {
            if (strncmp(commands[i], E.command, (size_t)E.commandLen) != 0) continue;
            if (match >= 0) return;
            match = i;
        }
    }

    if (match < 0) return;
    size_t len = strlen(commands[match]);
    if (len >= sizeof(E.command)) return;
    memcpy(E.command, commands[match], len + 1);
    E.commandLen = (int)len;
}

static void editorCommandAppend(int ch) {
    if (ch < 32 || ch == 127 || ch > 0x10ffff || (ch >= 0xd800 && ch <= 0xdfff)) return;
    char bytes[4];
    int n = utf8Encode(ch, bytes);
    if (n <= 0 || (size_t)E.commandLen + (size_t)n >= sizeof(E.command)) return;
    E.commandCompleteIndex = -1;
    memcpy(E.command + E.commandLen, bytes, (size_t)n);
    E.commandLen += n; E.command[E.commandLen] = '\0';
}

static void editorProcessCommandKey(int ch) {
    switch (ch) {
        case '\x1b':
            E.mode = MODE_NORMAL;
            editorResetCommand();
            break;
        case '\r':
        case '\n':
            editorExecuteCommand();
            break;
        case BACKSPACE:
            E.commandCompleteIndex = -1;
            if (E.commandLen > 0) {
                do { E.commandLen--; } while (E.commandLen > 0 && ((unsigned char)E.command[E.commandLen] & 0xc0u) == 0x80u);
                E.command[E.commandLen] = '\0';
            }
            break;
        case '\t':
            editorCompleteCommand();
            break;
        default:
            editorCommandAppend(ch);
            break;
    }
}

static int editorIsTextKey(int ch) {
    return ch == '\t' || (ch >= 32 && ch <= 0x10ffff && !(ch >= 0x7f && ch <= 0x9f));
}

static int editorSearchJump(int y, int x, int direction, int inclusive) {
    int bestY = -1, bestX = -1;
    if (E.searchLen > 0 && E.numrows > 0) {
        int first = direction > 0 ? (y < E.numrows ? y : 0) : (y < E.numrows ? y : E.numrows - 1);
        for (int step = 0; step <= E.numrows; step++) {
            int64_t index = (int64_t)first + (direction > 0 ? step : -step);
            int i = (int)((index % E.numrows + E.numrows) % E.numrows);
            erow *row = &E.row[i];
            int hit = -1;
            for (int j = editorFindInRow(row, 0); j >= 0; j = editorFindInRow(row, j + E.searchLen)) {
                if (step == 0 && i == y && (direction > 0 ? (j < x || (!inclusive && j == x)) : (j > x || (!inclusive && j == x)))) {
                    if (direction < 0) break;
                    continue;
                }
                hit = j;
                if (direction > 0) break;
            }
            if (hit >= 0) { bestY = i; bestX = hit; break; }
        }
    }
    E.matchY = bestY; E.matchX = bestX;
    E.searchChanged = 1;
    if (bestY < 0) return 0;
    E.cy = bestY;
    E.cx = editorRowRxToCx(&E.row[bestY], editorRowCxToRx(&E.row[bestY], bestX));
    return 1;
}

static void editorRestoreSearchPosition(void) {
    E.cy = E.searchStartY; E.cx = E.searchStartX;
    E.rowoff = E.searchStartRowoff; E.coloff = E.searchStartColoff;
}

static void editorSearchUpdate(void) {
    if (!editorSearchJump(E.searchStartY, E.searchStartX, 1, 1)) editorRestoreSearchPosition();
}

static void editorBeginSearch(void) {
    memcpy(E.previousSearch, E.search, (size_t)E.searchLen + 1);
    E.previousSearchLen = E.searchLen;
    E.previousMatchY = E.matchY; E.previousMatchX = E.matchX;
    E.searchStartY = E.cy; E.searchStartX = E.cx;
    E.searchStartRowoff = E.rowoff; E.searchStartColoff = E.coloff;
    E.searchLen = 0; E.search[0] = '\0';
    E.matchY = E.matchX = -1;
    E.searchChanged = 1;
    E.mode = MODE_SEARCH;
}

static void editorSearchAppend(int ch) {
    if (ch == '\t' || !editorIsTextKey(ch)) return;
    char bytes[4];
    int n = utf8Encode(ch, bytes);
    if (!n || (size_t)(E.searchLen + n) >= sizeof(E.search)) return;
    memcpy(E.search + E.searchLen, bytes, (size_t)n);
    E.searchLen += n; E.search[E.searchLen] = '\0';
    editorSearchUpdate();
}

static void editorProcessSearchKey(int ch) {
    switch (ch) {
        case '\x1b':
            memcpy(E.search, E.previousSearch, (size_t)E.previousSearchLen + 1);
            E.searchLen = E.previousSearchLen;
            E.matchY = E.previousMatchY; E.matchX = E.previousMatchX;
            editorRestoreSearchPosition();
            E.searchChanged = 1;
            E.mode = MODE_NORMAL;
            break;
        case '\r': case '\n':
            E.mode = MODE_NORMAL;
            if (E.searchLen && E.matchY < 0) editorSetStatusMessage(" Pattern not found");
            break;
        case BACKSPACE:
            if (E.searchLen > 0) {
                int last = 0, col = 0;
                for (int i = 0; i < E.searchLen;) {
                    int w, cp;
                    last = i;
                    i += utf8Unit(E.search + i, E.searchLen - i, col, &w, &cp);
                    col += w;
                }
                E.searchLen = last; E.search[last] = '\0';
                editorSearchUpdate();
            }
            break;
        default: editorSearchAppend(ch); break;
    }
}

static void editorHexMove(size_t distance, int forward) {
    E.hexNibble = -1;
    if (forward) E.hexPos += distance > E.hexLen - E.hexPos ? E.hexLen - E.hexPos : distance;
    else E.hexPos -= distance > E.hexPos ? E.hexPos : distance;
}

static void editorHexWheel(int forward) {
    size_t cols = (size_t)editorHexColumns(), last = E.hexLen / cols;
    size_t height = editorHexHeight() > 0 ? (size_t)editorHexHeight() : 1u;
    size_t maxTop = last >= height - 1 ? last - (height - 1) : 0;
    if (forward && E.hexTop < maxTop) E.hexTop++;
    if (!forward && E.hexTop) E.hexTop--;
    size_t row = E.hexPos / cols, column = E.hexPos % cols;
    if (row < E.hexTop) row = E.hexTop;
    if (row - E.hexTop >= height) row = E.hexTop + height - 1;
    size_t offset = row * cols;
    E.hexPos = offset + (column > E.hexLen - offset ? E.hexLen - offset : column);
    E.hexNibble = -1;
}

static int editorHexDigit(int ch) {
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
    if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
    return -1;
}

static void editorHexParseSearch(void) {
    E.hexPatternLen = 0; E.hexPatternInvalid = 0;
    if (E.hexSearch[0] == '/') {
        E.hexPatternLen = (size_t)(E.hexSearchLen - 1);
        memcpy(E.hexPattern, E.hexSearch + 1, E.hexPatternLen);
        return;
    }
    int high = -1;
    for (int i = 0; i < E.hexSearchLen; i++) {
        int ch = (unsigned char)E.hexSearch[i];
        if (ch == ' ' && high < 0) continue;
        int digit = editorHexDigit(ch);
        if (digit < 0) { E.hexPatternInvalid = 1; break; }
        if (high < 0) high = digit;
        else { E.hexPattern[E.hexPatternLen++] = (unsigned char)((high << 4) | digit); high = -1; }
    }
    if (high >= 0) E.hexPatternInvalid = 1;
    if (E.hexPatternInvalid) E.hexPatternLen = 0;
}

static int editorHexSearchRange(size_t lo, size_t hi, int forward) {
    if (lo > hi) return 0;
    if (forward) {
        while (lo <= hi) {
            const unsigned char *p = memchr(E.hexData + lo, E.hexPattern[0], hi - lo + 1);
            if (!p) return 0;
            size_t pos = (size_t)(p - E.hexData);
            if (editorHexMatches(pos)) { E.hexPos = pos; return 1; }
            if (pos == hi) break;
            lo = pos + 1;
        }
    } else {
        for (size_t pos = hi;; pos--) {
            if (editorHexMatches(pos)) { E.hexPos = pos; return 1; }
            if (pos == lo) break;
        }
    }
    return 0;
}

static int editorHexSearchJump(size_t start, int forward, int inclusive) {
    if (!E.hexPatternLen || E.hexPatternLen > E.hexLen) return 0;
    size_t last = E.hexLen - E.hexPatternLen;
    if (forward) {
        if (start <= last && (inclusive || start < last) && editorHexSearchRange(start + (inclusive ? 0 : 1), last, 1)) return 1;
        if (start > last) return editorHexSearchRange(0, last, 1);
        if (!inclusive || start > 0) return editorHexSearchRange(0, inclusive ? start - 1 : start, 1);
    } else {
        if (start > 0 && editorHexSearchRange(0, start - 1 < last ? start - 1 : last, 0)) return 1;
        if (start <= last) return editorHexSearchRange(start, last, 0);
    }
    return 0;
}

static void editorHexSearchUpdate(void) {
    editorHexParseSearch();
    E.hexPos = E.hexSearchStart; E.hexTop = E.hexSearchTop;
    editorHexSearchJump(E.hexSearchStart, 1, 1);
    E.hexChanged = 1;
}

static void editorHexBeginSearch(void) {
    memcpy(E.hexPreviousSearch, E.hexSearch, (size_t)E.hexSearchLen + 1);
    E.hexPreviousSearchLen = E.hexSearchLen;
    E.hexSearchStart = E.hexPos; E.hexSearchTop = E.hexTop;
    E.hexSearchLen = 0; E.hexSearch[0] = '\0';
    E.hexEditing = 0; E.hexNibble = -1; E.pendingPrefix = 0;
    E.mode = MODE_SEARCH;
    editorHexSearchUpdate();
}

static void editorHexSearchAppend(int ch) {
    if (ch == '\t' || !editorIsTextKey(ch)) return;
    char bytes[4];
    int n = utf8Encode(ch, bytes);
    if (!n || (size_t)(E.hexSearchLen + n) >= sizeof(E.hexSearch)) return;
    memcpy(E.hexSearch + E.hexSearchLen, bytes, (size_t)n);
    E.hexSearchLen += n; E.hexSearch[E.hexSearchLen] = '\0';
    editorHexSearchUpdate();
}

static void editorProcessHexSearchKey(int ch) {
    if (ch == '\x1b') {
        memcpy(E.hexSearch, E.hexPreviousSearch, (size_t)E.hexPreviousSearchLen + 1);
        E.hexSearchLen = E.hexPreviousSearchLen;
        E.hexPos = E.hexSearchStart; E.hexTop = E.hexSearchTop;
        editorHexParseSearch();
        E.mode = MODE_NORMAL; E.hexChanged = 1;
    } else if (ch == '\r' || ch == '\n') {
        E.mode = MODE_NORMAL; E.hexChanged = 1;
        if (E.hexPatternInvalid) editorSetStatusMessage(" Invalid hex pattern");
        else if (E.hexPatternLen && !editorHexMatches(E.hexPos)) editorSetStatusMessage(" Pattern not found");
    } else if (ch == BACKSPACE) {
        int last = 0, col = 0;
        for (int i = 0; i < E.hexSearchLen;) {
            int w, cp;
            last = i;
            i += utf8Unit(E.hexSearch + i, E.hexSearchLen - i, col, &w, &cp);
            col += w;
        }
        E.hexSearchLen = last; E.hexSearch[last] = '\0';
        editorHexSearchUpdate();
    } else editorHexSearchAppend(ch);
}

static void editorProcessHexKey(int ch) {
    E.hexChanged = 1;
    if (E.mode == MODE_SEARCH) { editorProcessHexSearchKey(ch); return; }
    if (E.mode == MODE_COMMAND) { editorProcessCommandKey(ch); return; }
    if (ch == '\x1b') { E.hexEditing = 0; E.hexNibble = -1; E.pendingPrefix = 0; return; }
    if (ch == ':') { E.hexEditing = 0; E.hexNibble = -1; E.pendingPrefix = 0; editorResetCommand(); E.mode = MODE_COMMAND; return; }
    size_t cols = (size_t)editorHexColumns();
    if (ch == ARROW_LEFT) { editorHexMove(1, 0); return; }
    if (ch == ARROW_RIGHT) { editorHexMove(1, 1); return; }
    if (ch == ARROW_UP) { editorHexMove(cols, 0); return; }
    if (ch == ARROW_DOWN) { editorHexMove(cols, 1); return; }
    if (ch == PAGE_UP || ch == PAGE_DOWN) { editorHexMove(cols * (size_t)(editorHexHeight() > 0 ? editorHexHeight() : 1), ch == PAGE_DOWN); return; }
    if (ch == MOUSE_UP || ch == MOUSE_DOWN) { if (editorHexHeight() > 0) editorHexWheel(ch == MOUSE_DOWN); return; }
    if (ch == MOUSE_CLICK) {
        if (!screenChanged && G.mousey >= 3 && G.mousey <= G.screenrows + 1) {
            size_t row = E.hexTop + (size_t)(G.mousey - 3);
            int x = G.mousex - 1 - editorHexPrefix();
            int byte = x >= 0 && x < (int)(3 * cols) ? x / 3 : -1;
            if (G.screencols >= editorHexPrefix() + (int)(4 * cols) + 2 && x > (int)(3 * cols) && x <= (int)(4 * cols)) byte = x - (int)(3 * cols) - 1;
            if (byte >= 0 && row <= E.hexLen / cols) {
                size_t base = row * cols;
                E.hexPos = base + ((size_t)byte > E.hexLen - base ? E.hexLen - base : (size_t)byte);
                E.hexNibble = -1;
            }
        }
        return;
    }
    if (E.hexEditing) {
        if (ch == BACKSPACE) { E.hexNibble = -1; return; }
        int digit = editorHexDigit(ch);
        if (digit < 0) return;
        if (E.hexNibble < 0) { E.hexNibble = digit; return; }
        unsigned char value = (unsigned char)((E.hexNibble << 4) | digit);
        if (E.hexPos == E.hexLen) {
            if (E.hexLen >= SIZE_MAX - 1) { E.hexNibble = -1; editorSetStatusMessage(" File too large"); return; }
            editorHexReserve(E.hexLen + 1);
            E.hexData[E.hexPos] = value; E.hexLen++; E.dirty = 1;
        } else if (E.hexData[E.hexPos] != value) { E.hexData[E.hexPos] = value; E.dirty = 1; }
        E.hexPos++; E.hexNibble = -1;
        return;
    }
    if (ch == 's') { E.hexUtf8Preview = !E.hexUtf8Preview; return; }
    if (ch == '/') { editorHexBeginSearch(); return; }
    if (ch == 'n' || ch == 'N') {
        if (E.hexPatternLen && !editorHexSearchJump(E.hexPos, ch == 'n', 0)) editorSetStatusMessage(" Pattern not found");
        return;
    }
    if (ch == 'i') { E.hexEditing = 1; return; }
    if ((ch == 'x' || ch == DEL_KEY) && E.hexPos < E.hexLen) {
        memmove(E.hexData + E.hexPos, E.hexData + E.hexPos + 1, E.hexLen - E.hexPos - 1);
        E.hexLen--; E.dirty = 1;
        return;
    }
}

static void editorActivateBuffer(size_t index) {
    if (index >= bufferCount) return;
    if (activeIndex != index) {
        E.pendingPrefix = 0;
        activeIndex = index; activeBuffer = buffers[index];
        screenChanged = 1;
        if (E.externalNotice) editorExternalNotice(E.externalNotice);
    }
    editorEnsureTabVisible();
    tabDirty = 1;
}

static void editorTabMouse(int ch) {
    if (screenChanged || !tabDrawCount) return;
    if (ch == MOUSE_UP || ch == MOUSE_DOWN) {
        if (ch == MOUSE_UP && tabFirst) { tabFirst--; tabDirty = 1; }
        if (ch == MOUSE_DOWN && editorTabFitEnd(tabFirst) < bufferCount) { tabFirst++; tabDirty = 1; }
        return;
    }
    if (ch != MOUSE_CLICK || G.mousex < 1 || G.mousex > G.screencols || tabDirty) return;
    if (G.mousex == 1) { if (tabFirst) { tabFirst--; tabDirty = 1; } return; }
    if (G.mousex == tabRightColumn) {
        if (tabFirst + tabDrawCount < bufferCount) { tabFirst++; tabDirty = 1; }
        return;
    }
    int column = 2;
    for (size_t i = tabDrawFirst; i < tabDrawFirst + tabDrawCount; i++) {
        int width = editorTabWidth(i);
        if (G.mousex >= column && G.mousex < column + width) {
            if (G.mousex == column + width - 2) editorCloseBuffer(i, 0);
            else editorActivateBuffer(i);
            return;
        }
        column += width;
    }
}

extern char **environ;

typedef struct clipboardSource {
    visualRange range;
    const char *bytes;
    size_t len;
    int newline;
} clipboardSource;

static void editorReapClipboard(void) {
    for (size_t i = 0; i < clipboardReapCount;) {
        pid_t result = waitpid(clipboardReap[i], NULL, WNOHANG);
        if (result > 0 || (result < 0 && errno == ECHILD)) clipboardReap[i] = clipboardReap[--clipboardReapCount];
        else i++;
    }
}

static int editorClipboardTimeLeft(int64_t deadline) {
    int64_t left = deadline - editorNowMs();
    return left > 0 && !stopSignal ? (int)left : 0;
}

static int editorClipboardSend(int fd, const char *data, size_t len, int64_t deadline) {
    while (len) {
        int left = editorClipboardTimeLeft(deadline);
        if (!left) return -1;
        size_t count = len > 65536 ? 65536 : len;
        ssize_t n = write(fd, data, count);
        if (n > 0) { data += n; len -= (size_t)n; continue; }
        if (n < 0 && errno == EINTR) continue;
        if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            struct pollfd p = {fd, POLLOUT, 0};
            int ready = poll(&p, 1, left);
            if (ready < 0 && errno == EINTR) continue;
            if (ready > 0 && (p.revents & POLLOUT) && !(p.revents & (POLLERR | POLLHUP | POLLNVAL))) continue;
        }
        return -1;
    }
    return 0;
}

static int editorClipboardCopy(char *const argv[], clipboardSource source, int64_t deadline) {
    editorReapClipboard();
    if (clipboardReapCount == sizeof(clipboardReap) / sizeof(clipboardReap[0]) || !editorClipboardTimeLeft(deadline)) return -1;
    int fd[2];
    if (pipe(fd) < 0) return -1;
    if (fcntl(fd[1], F_SETFL, O_NONBLOCK) < 0 || fcntl(fd[0], F_SETFD, FD_CLOEXEC) < 0 || fcntl(fd[1], F_SETFD, FD_CLOEXEC) < 0) {
        close(fd[0]); close(fd[1]); return -1;
    }
    posix_spawn_file_actions_t actions;
    int err = posix_spawn_file_actions_init(&actions);
    if (err) { close(fd[0]); close(fd[1]); return -1; }
    posix_spawnattr_t attr;
    err = posix_spawnattr_init(&attr);
    if (err) { posix_spawn_file_actions_destroy(&actions); close(fd[0]); close(fd[1]); return -1; }
    err = posix_spawnattr_setflags(&attr, POSIX_SPAWN_SETPGROUP);
    if (!err) err = posix_spawnattr_setpgroup(&attr, 0);
    if (!err) err = posix_spawn_file_actions_adddup2(&actions, fd[0], STDIN_FILENO);
    if (!err) err = posix_spawn_file_actions_addclose(&actions, fd[0]);
    if (!err) err = posix_spawn_file_actions_addclose(&actions, fd[1]);
    if (!err) err = posix_spawn_file_actions_addopen(&actions, STDOUT_FILENO, "/dev/null", O_WRONLY, 0);
    if (!err) err = posix_spawn_file_actions_addopen(&actions, STDERR_FILENO, "/dev/null", O_WRONLY, 0);
    pid_t pid;
    if (!err) err = posix_spawnp(&pid, argv[0], &actions, &attr, argv, environ);
    posix_spawnattr_destroy(&attr);
    posix_spawn_file_actions_destroy(&actions);
    close(fd[0]);
    if (err) { close(fd[1]); return -1; }
    int result = 0;
    if (source.range.active) {
        visualRange range = source.range;
        for (int y = range.firstY; y < E.numrows && y <= range.lastY; y++) {
            int first, end, newline;
            if (!editorVisualRow(range, y, &first, &end, &newline)) continue;
            if (editorClipboardSend(fd[1], E.row[y].chars + first, (size_t)(end - first), deadline) < 0 ||
                (newline && editorClipboardSend(fd[1], "\n", 1, deadline) < 0)) { result = -1; break; }
        }
    } else if (editorClipboardSend(fd[1], source.bytes, source.len, deadline) < 0 ||
               (source.newline && editorClipboardSend(fd[1], "\n", 1, deadline) < 0)) result = -1;
    close(fd[1]);
    int status;
    for (;;) {
        pid_t waited = waitpid(pid, &status, WNOHANG);
        if (waited == pid) return result == 0 && WIFEXITED(status) && WEXITSTATUS(status) == 0 ? 0 : -1;
        if (waited < 0 && errno != EINTR) return -1;
        int left = editorClipboardTimeLeft(deadline);
        if (result < 0 || !left) break;
        (void)poll(NULL, 0, left > 4 ? 4 : left);
    }
    (void)kill(-pid, SIGKILL);
    (void)kill(pid, SIGKILL);
    clipboardReap[clipboardReapCount++] = pid;
    editorReapClipboard();
    return -1;
}

static int editorClipboardWrite(clipboardSource source) {
    int result = -1;
    int64_t deadline = editorNowMs() + CLIPBOARD_TIMEOUT_MS;
#if defined(__APPLE__)
    char *argv[] = {"/usr/bin/pbcopy", NULL};
    result = editorClipboardCopy(argv, source, deadline);
#elif defined(__linux__)
    const char *wayland = getenv("WAYLAND_DISPLAY"), *display = getenv("DISPLAY");
    if (wayland && *wayland) {
        char *argv[] = {"wl-copy", "--type", "text/plain;charset=utf-8", NULL};
        result = editorClipboardCopy(argv, source, deadline);
    }
    if (result < 0 && display && *display && editorClipboardTimeLeft(deadline)) {
        char *xclip[] = {"xclip", "-selection", "clipboard", "-in", NULL};
        char *xsel[] = {"xsel", "--clipboard", "--input", NULL};
        result = editorClipboardCopy(xclip, source, deadline);
        if (result < 0) result = editorClipboardCopy(xsel, source, deadline);
    }
#endif
    return result;
}

static void editorCopyDeleted(const char *bytes, size_t len, int newline) {
    if (!len && !newline) return;
    if (editorClipboardWrite((clipboardSource){.bytes = bytes, .len = len, .newline = newline}) < 0)
        editorSetStatusMessage(" Deleted; clipboard unavailable");
}

static void editorVisualYank(void) {
    visualRange range = editorVisualRange();
    int first, end, newline;
    if (range.firstY == range.lastY && !editorVisualRow(range, range.firstY, &first, &end, &newline)) {
        editorSetStatusMessage(" Nothing selected"); return;
    }
    if (editorClipboardWrite((clipboardSource){.range = range}) < 0) {
        editorSetStatusMessage(" Clipboard unavailable: pbcopy / wl-copy / xclip / xsel"); return;
    }
    E.mode = MODE_NORMAL;
    editorSetStatusMessage(" Copied to system clipboard");
}

static void editorVisualDelete(void) {
    visualRange range = editorVisualRange();
    if (!range.active || range.firstY >= E.numrows) return;
    int startY = range.firstY, startX = range.firstX;
    int endY = range.lastY, endX, first, newline;
    if (endY >= E.numrows) {
        endY = E.numrows - 1;
        endX = E.row[endY].size;
        newline = E.row[endY].eol != EOL_NONE;
    } else {
        editorVisualRow(range, endY, &first, &endX, &newline);
    }
    if (startY == endY && startX == endX && !newline) return;
    int finalNewline = newline && endY == E.numrows - 1;
    if (newline && !finalNewline) { endY++; endX = 0; }
    erow *head = &E.row[startY], *tail = &E.row[endY];
    size_t suffix = (size_t)(tail->size - endX);
    if (suffix > (size_t)((INT_MAX - 1) / TAB_STOP - startX)) {
        editorSetStatusMessage(" Selection deletion would make line too long");
        return;
    }
    int eol = finalNewline ? EOL_NONE : tail->eol;
    if (editorClipboardWrite((clipboardSource){.range = range}) < 0)
        editorSetStatusMessage(" Deleted; clipboard unavailable");
    if (E.parser) {
        uint64_t removed = (uint64_t)endX;
        for (int y = startY; y < endY; y++) removed += (uint64_t)E.row[y].size + 1;
        removed -= (uint64_t)startX;
        if (removed > UINT32_MAX) editorSyntaxResetTree();
        else if (removed) editorSyntaxBeforeEdit(startY, startX, (uint32_t)removed, 0,
            (TSPoint){(uint32_t)endY, (uint32_t)endX},
            (TSPoint){(uint32_t)startY, (uint32_t)startX});
    }
    editorReserveChars(head, (size_t)startX + suffix + 1);
    memmove(head->chars + startX, tail->chars + endX, suffix);
    head->size = startX + (int)suffix;
    head->chars[head->size] = '\0';
    editorSetRowEol(head, eol);
    editorUpdateRow(head);
    for (int y = startY + 1; y <= endY; y++) {
        E.textBytes -= E.row[y].countedBytes;
        E.syntaxBytes -= (size_t)E.row[y].countedSize + 1;
        E.encodingCounts[E.row[y].encoding]--;
        editorFreeRow(&E.row[y]);
    }
    if (endY > startY) {
        memmove(E.row + startY + 1, E.row + endY + 1, (size_t)(E.numrows - endY - 1) * sizeof(erow));
        E.numrows -= endY - startY;
    }
    E.cy = startY;
    E.cx = editorRowBoundary(head, startX);
    E.dirty = 1;
    E.mode = MODE_NORMAL;
}

static void editorOpenBelow(void) {
    if (E.cy >= E.numrows) {
        editorInsertNewline();
    } else {
        erow *row = &E.row[E.cy];
        int indent = editorIndentWidth(row);
        int end = row->size;
        while (end > 0 && (row->chars[end - 1] == ' ' || row->chars[end - 1] == '\t')) end--;
        E.cx = row->size;
        if (end > 0 && E.syntaxLanguage == SYNTAX_C && E.parser &&
            strchr("{([", row->chars[end - 1]) && editorSyntaxContext() == 0 &&
            indent <= (INT_MAX - 1) / TAB_STOP - TAB_STOP) indent += TAB_STOP;
        if (indent > (INT_MAX - 1) / TAB_STOP) indent = 0;
        int eol = row->eol;
        if (eol == EOL_NONE) editorSetRowEol(row, E.eol);
        editorInsertRow(E.cy + 1, "", 0);
        E.cy++;
        E.cx = 0;
        editorSetRowEol(&E.row[E.cy], eol == EOL_NONE ? EOL_NONE : E.eol);
        editorInsertIndent(indent);
        E.dirty = 1;
    }
    E.mode = MODE_INSERT;
}

static void editorProcessKeypress(int ch) {
    static int mouseSelecting, pressX, pressY, anchorX, anchorY;
    if (ch == MOUSE_DRAG || ch == MOUSE_RELEASE) {
        if (!pasteActive && mouseHeld && !E.hexView && E.filename &&
            (E.mode == MODE_NORMAL || E.mode == MODE_INSERT || E.mode == MODE_VISUAL) &&
            !screenChanged && G.mousey >= 2 && G.mousey <= G.screenrows + 1 &&
            G.mousex >= 1 && G.mousex <= G.screencols &&
            (mouseSelecting || G.mousex != pressX || G.mousey != pressY)) {
            E.visualX = anchorX; E.visualY = anchorY;
            E.mode = MODE_VISUAL;
            E.pendingPrefix = 0;
            mouseSelecting = 1;
            editorMouseClick();
        }
        if (ch == MOUSE_RELEASE) mouseHeld = mouseSelecting = 0;
        return;
    }
    mouseHeld = mouseSelecting = 0;
    if (ch == PASTE_BEGIN) { E.pendingPrefix = 0; pasteActive = 1; pasteCR = 0; return; }
    if (ch == PASTE_END) { pasteActive = 0; pasteCR = 0; return; }
    if (!pasteActive) {
        int mouse = ch == MOUSE_CLICK || ch == MOUSE_UP || ch == MOUSE_DOWN;
        if (mouse && editorWhichKeyActive()) {
            int rows = editorWhichKeyRows();
            int hit = rows ? G.mousey >= G.screenrows + 2 - rows && G.mousey <= G.screenrows + 1 : G.mousey == G.screenrows + 3;
            if (hit && (ch == MOUSE_UP || ch == MOUSE_DOWN)) {
                whichKeyLayout layout = editorWhichKeyLayout(rows ? rows : 1);
                if (layout.pages > 1) {
                    size_t page = layout.page;
                    if (ch == MOUSE_UP && page) page--;
                    if (ch == MOUSE_DOWN && page + 1 < layout.pages) page++;
                    if (page != layout.page) { E.whichKeyPage = page; screenChanged = 1; }
                    return;
                }
            }
            E.pendingPrefix = 0;
            if (hit) return;
        }
        if (!mouse && editorProcessPrefixKey(ch)) return;
        if (G.mousey == 1 && mouse) { editorTabMouse(ch); return; }
    }
    if (pasteActive && E.mode == MODE_COMMAND) { editorCommandAppend(ch); return; }
    if (E.hexView) {
        if (!pasteActive) editorProcessHexKey(ch);
        else if (E.mode == MODE_SEARCH) editorHexSearchAppend(ch);
        return;
    }
    if (pasteActive) {
        if (E.mode == MODE_SEARCH) { editorSearchAppend(ch); return; }
        if (E.mode != MODE_INSERT) return;
        if (ch == '\r' || ch == '\n') {
            if (ch != '\n' || !pasteCR) editorInsertNewline();
            pasteCR = ch == '\r';
        } else {
            pasteCR = 0;
            if (editorIsTextKey(ch)) editorInsertChar(ch, 0);
        }
        return;
    }
    if (E.mode == MODE_SEARCH) {
        editorProcessSearchKey(ch);
        return;
    }
    if (E.mode == MODE_COMMAND) {
        editorProcessCommandKey(ch);
        return;
    }
    if (!E.filename && ch != ':' && ch != '\x1b') {
        if (ch == 'i' || ch == 'a' || ch == 'o' || ch == '/') editorSetStatusMessage(" No file: :edit <file>");
        return;
    }
    if (E.mode == MODE_NORMAL && ch == '/') { editorBeginSearch(); return; }
    if (E.mode == MODE_NORMAL && (ch == 'n' || ch == 'N')) {
        if (E.searchLen) {
            int y = E.cy, x = E.cx;
            if (!E.syntaxDirty && E.matchY == y && y < E.numrows && E.matchX >= 0 && E.cx == editorRowRxToCx(&E.row[y], editorRowCxToRx(&E.row[y], E.matchX))) x = E.matchX;
            if (!editorSearchJump(y, x, ch == 'n' ? 1 : -1, 0)) editorSetStatusMessage(" Pattern not found");
        }
        return;
    }
    if (E.mode == MODE_NORMAL && ch == ':') {
        editorResetCommand();
        E.mode = MODE_COMMAND;
        return;
    }
    if (ch == '\x1b') {
        E.mode = MODE_NORMAL;
        return;
    }
    if (E.mode == MODE_NORMAL && ch == 's' && E.syntaxLanguage == SYNTAX_MARKDOWN) {
        E.mdSourceView = !E.mdSourceView;
        E.coloff = 0; screenChanged = 1;
        editorSetStatusMessage(E.mdSourceView ? " Markdown: SOURCE" : " Markdown: RENDER");
        return;
    }
    if (E.mode == MODE_NORMAL && ch == 'v') {
        E.visualY = E.cy; E.visualX = E.cx;
        E.mode = MODE_VISUAL;
        return;
    }
    if (E.mode == MODE_VISUAL && ch == 'y') { editorVisualYank(); return; }
    if (E.mode == MODE_VISUAL && ch == 'x') { editorVisualDelete(); return; }
    if (E.mode == MODE_NORMAL && ch == 'x') { editorDeleteCurrentChar(); return; }
    if (E.mode == MODE_NORMAL && ch == 'o') { editorOpenBelow(); return; }
    if (E.mode == MODE_NORMAL && (ch == 'i' || ch == 'a')) {
        E.mode = MODE_INSERT;
        if (ch == 'a' && E.cy < E.numrows && E.cx < E.row[E.cy].size) editorMoveCursor(ARROW_RIGHT);
        return;
    }

    switch (ch) {
        case -1:
            break;
        case '\n':
        case '\r':
            if (E.mode == MODE_INSERT) editorSmartNewline();
            break;
        case BACKSPACE:
            if (E.mode == MODE_INSERT) editorDelChar();
            break;
        case DEL_KEY:

            if (E.mode == MODE_INSERT && E.cy < E.numrows &&
                (E.cx < E.row[E.cy].size || E.row[E.cy].eol != EOL_NONE)) {
                editorMoveCursor(ARROW_RIGHT);
                editorDelChar();
            }
            break;
        case MOUSE_CLICK:
            if (!screenChanged && G.mousey >= 2 && G.mousey <= G.screenrows + 1 &&
                G.mousex >= 1 && G.mousex <= G.screencols) {
                if (E.mode == MODE_VISUAL) E.mode = MODE_NORMAL;
                editorMouseClick();
                mouseHeld = 1;
                pressX = G.mousex; pressY = G.mousey;
                anchorX = E.cx; anchorY = E.cy;
            }
            break;
        case MOUSE_UP:
        case MOUSE_DOWN:
            editorMouseScroll(ch);
            break;
        case PAGE_UP:
        case PAGE_DOWN:
            {
                if (G.screenrows <= 0 || G.screencols <= 0) break;
                int target = E.cy < E.numrows ? editorRowCxToRx(&E.row[E.cy], E.cx) : 0;
                int last = editorLastRow();
                if (ch == PAGE_UP) E.cy = E.rowoff > G.screenrows ? E.rowoff - G.screenrows : 0;
                else {
                    int distance = G.screenrows - 1;
                    E.cy = distance > last - E.rowoff ? last : E.rowoff + distance;
                    E.cy += G.screenrows > last - E.cy ? last - E.cy : G.screenrows;
                }
                E.cx = E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], target) : 0;
            }
            break;
        case ARROW_UP:
        case ARROW_DOWN:
        case ARROW_LEFT:
        case ARROW_RIGHT:
            editorMoveCursor(ch);
            break;
        default:

            if (E.mode == MODE_INSERT && editorIsTextKey(ch)) editorInsertChar(ch, 1);
            break;
    }
}

static void editorFreeBuffer(void) {
    if (markdownDrawnBuffer == activeBuffer) markdownDrawnBuffer = NULL;
    editorFreeSyntax();
    for (int i = 0; i < E.numrows; i++) editorFreeRow(&E.row[i]);
    free(E.row); free(E.hexData); free(E.filename); free(E.canonicalPath);
    memset(&E, 0, sizeof(E));
}

enum externalNotice {
    EXTERNAL_NONE,
    EXTERNAL_CONFLICT,
    EXTERNAL_UNAVAILABLE,
    EXTERNAL_RELOAD_FAILED
};

static void editorExternalNotice(int notice) {
    if (notice == EXTERNAL_CONFLICT) editorSetStatusMessage(" File changed externally; unsaved changes kept");
    else if (notice == EXTERNAL_UNAVAILABLE) editorSetStatusMessage(" File unavailable on disk; buffer kept");
    else if (notice == EXTERNAL_RELOAD_FAILED) editorSetStatusMessage(" External reload failed; buffer kept (retrying)");
}

static void editorSetExternalNotice(int notice) {
    if (E.externalNotice == notice) return;
    E.externalNotice = notice;
    editorExternalNotice(notice);
}

static int editorReloadBuffer(void) {
    editorConfig *target = activeBuffer;
    editorConfig replacement = {0};
    int oldColumn = 0;
    if (!target->hexView && target->cy < target->numrows)
        oldColumn = editorRowCxToRx(&target->row[target->cy], target->cx);
    activeBuffer = &replacement;
    initEditor();
    int result = editorOpenFile(target->filename, 1, target->hexView);
    if (result == 0) {
        E.canonicalPath = realpath(E.filename, NULL);
        struct stat current;
        if (!E.canonicalPath || stat(E.filename, &current) < 0 ||
            !editorSameFile(&E.fileSnapshot, &current)) result = -1;
    }
    if (result < 0) {
        editorFreeBuffer();
        activeBuffer = target;
        return -1;
    }
    E.hexUtf8Preview = target->hexUtf8Preview;
    E.mdSourceView = target->mdSourceView;
    E.mode = target->mode == MODE_INSERT && !E.hexView ? MODE_INSERT : MODE_NORMAL;
    E.pendingPrefix = E.hexView == target->hexView && E.mode == MODE_NORMAL ? target->pendingPrefix : 0;
    E.whichKeyPage = E.pendingPrefix ? target->whichKeyPage : 0;
    if (E.hexView && target->hexView) {
        E.hexPos = target->hexPos < E.hexLen ? target->hexPos : E.hexLen;
        E.hexTop = target->hexTop;
        E.hexEditing = target->hexEditing;
    } else if (!E.hexView && !target->hexView) {
        int last = editorLastRow();
        E.cy = target->cy < last ? target->cy : last;
        E.cx = E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], oldColumn) : 0;
        E.rowoff = target->rowoff;
        E.coloff = target->coloff;
    }
    memcpy(E.search, target->search, sizeof(E.search));
    E.searchLen = target->searchLen;
    memcpy(E.hexSearch, target->hexSearch, sizeof(E.hexSearch));
    E.hexSearchLen = target->hexSearchLen;
    editorHexParseSearch();
    E.searchChanged = E.syntaxDirty = 1;
    E.dirty = 0;
    activeBuffer = target;
    editorFreeBuffer();
    *target = replacement;
    fileWatchDirty = 1;
    if (editorInitTreeSitter() >= 0) editorSetStatusMessage(" File reloaded from disk");
    return 0;
}

typedef struct fileWatchEntry {
    int descriptor;
    char *name;
} fileWatchEntry;

static fileWatchEntry *fileWatches;
static size_t fileWatchCount, fileWatchCapacity;

static void editorWatchFree(void) {
#if defined(__APPLE__)
    for (size_t i = 0; i < fileWatchCount; i++) close(fileWatches[i].descriptor);
#endif
    for (size_t i = 0; i < fileWatchCount; i++) free(fileWatches[i].name);
    free(fileWatches); fileWatches = NULL;
    fileWatchCount = fileWatchCapacity = 0;
    if (fileWatchFd >= 0) close(fileWatchFd);
    fileWatchFd = -1; fileWatchComplete = 0;
}

static void editorWatchRecord(int descriptor, const char *name) {
    if (fileWatchCount == fileWatchCapacity) {
        fileWatchCapacity = editorGrowCapacity(fileWatchCapacity, fileWatchCount + 1);
        fileWatches = xrealloc(fileWatches, fileWatchCapacity * sizeof(*fileWatches));
    }
    fileWatches[fileWatchCount++] = (fileWatchEntry){descriptor, name ? strdup(name) : NULL};
    if (name && !fileWatches[fileWatchCount - 1].name) die("file watch name");
}

static int editorWatchAdd(const char *path, const char *name) {
#if defined(__linux__)
    uint32_t mask = IN_ATTRIB | IN_MODIFY | IN_CLOSE_WRITE | IN_DELETE_SELF | IN_MOVE_SELF;
    if (name) mask |= IN_CREATE | IN_DELETE | IN_MOVED_FROM | IN_MOVED_TO | IN_ONLYDIR;
    int wd = inotify_add_watch(fileWatchFd, path, mask | IN_MASK_ADD);
    if (wd < 0) return 0;
    editorWatchRecord(wd, name);
    return 1;
#elif defined(__APPLE__)
    int fd = open(path, O_EVTONLY | O_CLOEXEC);
    if (fd < 0) return 0;
    struct kevent event;
    EV_SET(&event, (uintptr_t)fd, EVFILT_VNODE, EV_ADD | EV_CLEAR,
        NOTE_WRITE | NOTE_EXTEND | NOTE_ATTRIB | NOTE_DELETE | NOTE_RENAME | NOTE_REVOKE, 0, NULL);
    if (kevent(fileWatchFd, &event, 1, NULL, 0, NULL) < 0) { close(fd); return 0; }
    editorWatchRecord(fd, NULL);
    (void)name;
    return 1;
#else
    (void)path; (void)name;
    return 0;
#endif
}

static int editorWatchPath(const char *path) {
    const char *slash = strrchr(path, '/');
    const char *name = slash ? slash + 1 : path;
    if (!*name) return 0;
    char *parent;
    if (!slash) parent = strdup(".");
    else if (slash == path) parent = strdup("/");
    else parent = strndup(path, (size_t)(slash - path));
    if (!parent) die("watch parent");
    int directory = editorWatchAdd(parent, name);
    free(parent);
    int file = editorWatchAdd(path, NULL);
    return directory && (file || errno == ENOENT);
}

static void editorWatchEnsure(void) {
    int64_t now = editorNowMs();
    if (!fileWatchDirty && (fileWatchComplete || now < fileWatchRetry || !bufferCount)) return;
    editorWatchFree(); fileWatchDirty = 0;
    fileWatchRetry = now + 10000;
    if (!bufferCount) return;
#if defined(__linux__)
    fileWatchFd = inotify_init1(IN_NONBLOCK | IN_CLOEXEC);
#elif defined(__APPLE__)
    fileWatchFd = kqueue();
    if (fileWatchFd >= 0 && fcntl(fileWatchFd, F_SETFD, FD_CLOEXEC) < 0) { close(fileWatchFd); fileWatchFd = -1; }
#endif
    if (fileWatchFd < 0) return;
    fileWatchComplete = 1;
    for (size_t i = 0; i < bufferCount; i++) {
        editorConfig *b = buffers[i];
        if (!editorWatchPath(b->filename)) fileWatchComplete = 0;
        if (b->canonicalPath && strcmp(b->canonicalPath, b->filename) && !editorWatchPath(b->canonicalPath)) fileWatchComplete = 0;
    }
    if (!fileWatchCount) editorWatchFree();
    nextFileCheck = 0;
}

static void editorWatchRead(void) {
    int changed = 0;
#if defined(__linux__)
    union { struct inotify_event align; char data[16384]; } input;
    for (int batch = 0; batch < 8; batch++) {
        ssize_t n = read(fileWatchFd, input.data, sizeof(input.data));
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) break;
        for (size_t pos = 0; pos + sizeof(struct inotify_event) <= (size_t)n;) {
            const struct inotify_event *event = (const struct inotify_event *)(input.data + pos);
            size_t size = sizeof(*event) + event->len;
            if (size > (size_t)n - pos) break;
            pos += size;
            if (event->mask & IN_Q_OVERFLOW) { changed = fileWatchDirty = 1; continue; }
            for (size_t i = 0; i < fileWatchCount; i++) {
                fileWatchEntry *entry = &fileWatches[i];
                if (entry->descriptor != event->wd) continue;
                if (!entry->name || !event->len || !strcmp(entry->name, event->name)) {
                    changed = 1;
                    if (event->mask & (IN_IGNORED | IN_DELETE_SELF | IN_MOVE_SELF | IN_CREATE | IN_DELETE | IN_MOVED_TO | IN_MOVED_FROM)) fileWatchDirty = 1;
                    break;
                }
            }
        }
    }
#elif defined(__APPLE__)
    struct kevent events[32];
    struct timespec zero = {0};
    int n;
    for (int batch = 0; batch < 8 && (n = kevent(fileWatchFd, NULL, 0, events, 32, &zero)) > 0; batch++) {
        changed = 1;
        for (int i = 0; i < n; i++) {
            if ((events[i].flags & (EV_ERROR | EV_EOF)) || (events[i].fflags & (NOTE_DELETE | NOTE_RENAME | NOTE_REVOKE))) fileWatchDirty = 1;
        }
    }
#endif
    if (changed) nextFileCheck = 0;
}

static void editorCheckExternalFiles(void) {
    int64_t now = editorNowMs();
    if (now < nextFileCheck) return;
    nextFileCheck = now + (fileWatchComplete ? FILE_WATCH_FALLBACK_MS : FILE_CHECK_INTERVAL_MS);
    editorConfig *current = activeBuffer;
    for (size_t i = 0; i < bufferCount; i++) {
        activeBuffer = buffers[i];
        struct stat disk;
        if (stat(E.filename, &disk) < 0) {
            if (E.newfile && errno == ENOENT) E.externalNotice = EXTERNAL_NONE;
            else editorSetExternalNotice(EXTERNAL_UNAVAILABLE);
            continue;
        }
        if (!S_ISREG(disk.st_mode)) {
            editorSetExternalNotice(EXTERNAL_UNAVAILABLE);
            continue;
        }
        if (E.snapshotValid && editorSameFile(&E.fileSnapshot, &disk)) {
            E.externalNotice = EXTERNAL_NONE;
            continue;
        }
        if (E.dirty) {
            editorSetExternalNotice(EXTERNAL_CONFLICT);
            continue;
        }
        if (E.mode == MODE_COMMAND || E.mode == MODE_SEARCH || E.hexNibble >= 0 ||
            (activeBuffer == current && (pasteActive || mouseHeld))) {
            if (nextFileCheck > now + FILE_CHECK_INTERVAL_MS) nextFileCheck = now + FILE_CHECK_INTERVAL_MS;
            continue;
        }
        if (editorReloadBuffer() < 0) {
            editorSetExternalNotice(EXTERNAL_RELOAD_FAILED);
            if (nextFileCheck > now + FILE_CHECK_INTERVAL_MS) nextFileCheck = now + FILE_CHECK_INTERVAL_MS;
        }
        else if (activeBuffer == current) screenChanged = tabDirty = 1;
    }
    activeBuffer = current;
}

static void editorFreeAllBuffers(void) {
#if defined(__APPLE__)
    editorBatteryRelease();
#endif
    editorWatchFree();
    editorReapClipboard();
    editorRenderFree();
    for (size_t i = 0; i < bufferCount; i++) {
        activeBuffer = buffers[i];
        editorFreeBuffer();
        free(activeBuffer);
    }
    free(buffers); buffers = NULL; bufferCount = bufferCapacity = 0;
    activeBuffer = &initialBuffer;
    if (sharedQueryCursor) ts_query_cursor_delete(sharedQueryCursor);
    if (sharedBracketQuery) ts_query_delete(sharedBracketQuery);
    if (sharedCQuery) ts_query_delete(sharedCQuery);
    if (sharedNasmBracketQuery) ts_query_delete(sharedNasmBracketQuery);
    if (sharedNasmQuery) ts_query_delete(sharedNasmQuery);
    for (size_t i = 0; i < 2; i++) {
        if (sharedMarkdownCodeParsers[i]) ts_parser_delete(sharedMarkdownCodeParsers[i]);
        sharedMarkdownCodeParsers[i] = NULL;
    }
    if (sharedMarkdownCodeCursor) ts_query_cursor_delete(sharedMarkdownCodeCursor);
    sharedMarkdownCodeCursor = NULL;
    if (sharedMarkdownInlineCursor) ts_query_cursor_delete(sharedMarkdownInlineCursor);
    if (sharedMarkdownInlineParser) ts_parser_delete(sharedMarkdownInlineParser);
    if (sharedMarkdownInlineQuery) ts_query_delete(sharedMarkdownInlineQuery);
    if (sharedMarkdownQuery) ts_query_delete(sharedMarkdownQuery);
    sharedMarkdownInlineCursor = NULL; sharedMarkdownInlineParser = NULL;
    sharedMarkdownQuery = sharedMarkdownInlineQuery = NULL;
    sharedNasmBracketQuery = sharedNasmQuery = NULL;
    sharedQueryCursor = NULL; sharedBracketQuery = sharedCQuery = NULL;
}

static void initEditor(void) {
    E.mode = MODE_NORMAL;
    E.hexNibble = -1;
    E.matchY = E.matchX = -1;
    editorResetCommand();
    E.eol = EOL_LF;
    E.syntaxDirty = 1;
}

static int editorEditPath(const char *name) {
    char *canonical = realpath(name, NULL);
    if (!canonical && errno == ENOENT) canonical = editorNewFilePath(name);
    if (!canonical) { editorSetStatusMessage(" Open failed: %s", strerror(errno)); return -1; }
    for (size_t i = 0; i < bufferCount; i++) {
        if (!strcmp(buffers[i]->canonicalPath, canonical)) {
            free(canonical); editorActivateBuffer(i); return 0;
        }
    }
    if (bufferCount == bufferCapacity) {
        if (bufferCount >= SIZE_MAX / sizeof(*buffers) - 1) { free(canonical); editorSetStatusMessage(" Too many buffers"); return -1; }
        size_t capacity = editorGrowCapacity(bufferCapacity, bufferCount + 1);
        if (capacity > SIZE_MAX / sizeof(*buffers)) capacity = bufferCount + 1;
        buffers = xrealloc(buffers, capacity * sizeof(*buffers)); bufferCapacity = capacity;
    }
    editorConfig *previous = activeBuffer;
    editorConfig *candidate = xmalloc(sizeof(*candidate));
    memset(candidate, 0, sizeof(*candidate));
    activeBuffer = candidate; initEditor();
    E.canonicalPath = canonical;
    if (editorOpenFile(name, 0, -1) < 0) {
        int error = errno;
        editorFreeBuffer(); free(candidate); activeBuffer = previous;
        editorSetStatusMessage(" Open failed: %s", strerror(error));
        return -1;
    }
    if (previous != &initialBuffer) previous->pendingPrefix = 0;
    buffers[bufferCount] = candidate;
    activeIndex = bufferCount++;
    fileWatchDirty = 1;
    editorInitTreeSitter();
    screenChanged = tabDirty = 1;
    editorEnsureTabVisible();
    return 0;
}

static int editorEditBuffer(const char *name) {
    if (name[0] != '~' || name[1] != '/') return editorEditPath(name);
    const char *home = getenv("HOME");
    if (!home || !*home) { editorSetStatusMessage(" Open failed: HOME is not set"); return -1; }
    size_t n = strlen(home), m = strlen(name + 1);
    if (m >= SIZE_MAX - n) { editorSetStatusMessage(" Open failed: path too long"); return -1; }
    char *path = xmalloc(n + m + 1);
    memcpy(path, home, n); memcpy(path + n, name + 1, m + 1);
    int result = editorEditPath(path);
    free(path);
    return result;
}

static void editorCloseBuffer(size_t index, int force) {
    if (index >= bufferCount) { editorSetStatusMessage(" No buffer to close"); return; }
    editorConfig *target = buffers[index];
    if (target->dirty && !force) {
        if (index != activeIndex) editorActivateBuffer(index);
        E.mode = MODE_NORMAL; E.hexEditing = 0; E.hexNibble = -1; E.pendingPrefix = 0;
        editorResetCommand();
        editorSetStatusMessage(" Unsaved changes: :write or :close!");
        return;
    }
    fileWatchDirty = 1;
    if (bufferCount == 1) {
        activeBuffer = target; editorFreeBuffer(); free(target);
        bufferCount = activeIndex = tabFirst = 0;
        activeBuffer = &initialBuffer; memset(&E, 0, sizeof(E)); initEditor();
        screenChanged = tabDirty = 1;
        return;
    }
    editorConfig *previous = activeBuffer;
    activeBuffer = target; editorFreeBuffer(); free(target);
    memmove(buffers + index, buffers + index + 1, (bufferCount - index - 1) * sizeof(*buffers));
    bufferCount--;
    if (index == activeIndex) {
        if (activeIndex >= bufferCount) activeIndex = bufferCount - 1;
        activeBuffer = buffers[activeIndex];
        screenChanged = 1;
        if (E.externalNotice) editorExternalNotice(E.externalNotice);
    } else {
        if (index < activeIndex) activeIndex--;
        activeBuffer = previous;
    }
    if (tabFirst >= bufferCount) tabFirst = bufferCount - 1;
    editorEnsureTabVisible(); tabDirty = 1;
}

int main(int argc, char *argv[]) {

    setlocale(LC_CTYPE, "");
    if (wcwidth((wchar_t)0x4e2d) != 2) {
        if (!setlocale(LC_CTYPE, "C.UTF-8")) setlocale(LC_CTYPE, "en_US.UTF-8");
    }
    if (wcwidth((wchar_t)0x4e2d) != 2) {
        fprintf(stderr, "需要可用的 UTF-8 locale\n");
        return EXIT_FAILURE;
    }
    editorInstallSignals();
    enableRawMode();
    initEditor();
    for (int i = 0; i < 2; i++) G.resourceUsage[i] = -1;
    G.batteryIcon = "BAT";
    if (atexit(editorFreeAllBuffers) != 0) { errno = ENOMEM; die("atexit buffers"); }
    resizePending = 0;
    editorUpdateWindowSize();
    char startupError[sizeof(E.statusmsg)] = "";
    for (int i = 1; i < argc; i++) {
        if (editorEditBuffer(argv[i]) < 0) snprintf(startupError, sizeof(startupError), "%s", E.statusmsg);
    }
    if (bufferCount) editorActivateBuffer(0);
    if (*startupError) editorSetStatusMessage("%s", startupError);

    editorRefreshScreen();
    int64_t nextFrame = editorNowMs() + FRAME_INTERVAL_MS;
    int pendingFrame = 0;
    while (!stopSignal) {
        editorWatchEnsure();
        int64_t now = editorNowMs();
        int64_t wake = nextStatusSample < nextFileCheck ? nextStatusSample : nextFileCheck;
        if ((pendingFrame || (!E.hexView && E.guide.running && G.screenrows > 0 && G.screencols > 0)) && nextFrame < wake) wake = nextFrame;
        if (escapeDeadline && escapeDeadline < wake) wake = escapeDeadline;
        if (clipboardReapCount && now + 50 < wake) wake = now + 50;
        int timeout = wake <= now ? 0 : wake - now > INT_MAX ? INT_MAX : (int)(wake - now);
        if (inputPos < inputLen || resizePending) timeout = 0;
        struct pollfd fds[] = {{STDIN_FILENO, POLLIN, 0}, {signalPipe[0], POLLIN, 0}, {fileWatchFd, POLLIN, 0}};
        int ready = poll(fds, 3, timeout);
        if (stopSignal) break;
        if (ready < 0 && errno != EINTR) die("等待终端输入失败");
        if (ready > 0 && (fds[0].revents & (POLLERR | POLLNVAL | POLLHUP))) break;
        if (fds[1].revents & POLLIN) editorDrainSignalPipe();
        if (fds[2].revents & POLLIN) editorWatchRead();
        if (fds[2].revents & (POLLERR | POLLNVAL | POLLHUP)) { editorWatchFree(); nextFileCheck = 0; }
        if (resizePending) {
            resizePending = 0;
            if (editorUpdateWindowSize()) pendingFrame = 1;
        }
        editorReapClipboard();
        if (G.screenrows > 0 && G.screencols > 0 && screenChanged) editorScroll();
        int64_t batchEnd = editorNowMs() + FRAME_INTERVAL_MS / 2;
        for (int i = 0; i < INPUT_BATCH_MAX && !stopSignal; i++) {
            int key = editorReadKey();
            if (key != -1) {
                editorProcessKeypress(key);
                editorClampNormalCursor();
                if (G.screenrows > 0 && G.screencols > 0) editorScroll();
                pendingFrame = 1;
            } else if (inputPos == inputLen) break;
            if (editorNowMs() >= batchEnd) break;
        }
        now = editorNowMs();
        int timed = now >= nextStatusSample || now >= nextFileCheck;
        int animation = !E.hexView && E.guide.running && G.screenrows > 0 && G.screencols > 0;
        if (timed || ((pendingFrame || animation) && now >= nextFrame)) {
            editorRefreshScreen();
            int interval = !E.hexView && E.guide.running ? GUIDE_FRAME_INTERVAL_MS : FRAME_INTERVAL_MS;
            int64_t done = editorNowMs();
            nextFrame = now + interval;
            if (nextFrame <= done) nextFrame += ((done - nextFrame) / interval + 1) * interval;
            pendingFrame = 0;
        }
    }

    return stopSignal ? 128 + (int)stopSignal : 0;
}
