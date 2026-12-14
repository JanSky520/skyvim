#ifndef _FILE_OFFSET_BITS
#define _FILE_OFFSET_BITS 64
#endif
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
#include <dirent.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>
#include <signal.h>
#include <poll.h>
#include <spawn.h>
#include <sys/wait.h>
#include <tree_sitter/api.h>
#ifdef SKYVIM_IMAGE_JPEG
#include <jpeglib.h>
#include <setjmp.h>
#endif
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
#include <sys/syscall.h>
#include <sys/sysmacros.h>
#if !defined(STATX_BTIME) && defined(__has_include)
#if __has_include(<linux/stat.h>)
#include <linux/stat.h>
#endif
#endif
#include <glob.h>
#endif

extern const TSLanguage *tree_sitter_c(void);
extern const TSLanguage *tree_sitter_nasm(void);
extern const TSLanguage *tree_sitter_markdown(void);
extern const TSLanguage *tree_sitter_markdown_inline(void);
extern const TSLanguage *tree_sitter_html(void);
extern const TSLanguage *tree_sitter_css(void);
extern const TSLanguage *tree_sitter_make(void);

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
#ifndef MOUSE_SCROLL_COLUMNS
#define MOUSE_SCROLL_COLUMNS 3
#endif
#if MOUSE_SCROLL_COLUMNS < 1 || MOUSE_SCROLL_COLUMNS > 1024
#error "MOUSE_SCROLL_COLUMNS must be between 1 and 1024"
#endif
#define FRAME_INTERVAL_MS 16
#define HTML_PREVIEW_BYTES (256u * 1024u)
#define HTML_EDIT_PREVIEW_DELAY_MS 80
#define GUIDE_FRAME_INTERVAL_MS 8
#define SEARCH_SLICE_MS 3
#define SYNTAX_SLICE_MS 5
#define SYNTAX_EDIT_SLICE_MS 12
#define SYNTAX_RESUME_DELAY_MS 8
#define SYNTAX_PREVIEW_BYTES (32u * 1024u)
#define BRACKET_SCAN_SLICE_MS 2
#define GUIDE_FADE_MS 88
#define GUIDE_ROW_DELAY_MS 12
#define INPUT_BATCH_MAX 256
#define PASTE_BATCH_MAX 4096
#ifndef CLIPBOARD_TIMEOUT_MS
#define CLIPBOARD_TIMEOUT_MS 300
#endif
#ifndef CLIPBOARD_MAX_BYTES
#define CLIPBOARD_MAX_BYTES (16u * 1024u * 1024u)
#endif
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
#define ESC_TIMEOUT_MS 30
#define TERMINAL_SEQUENCE_TIMEOUT_MS 100
#ifndef SYNTAX_MAX_BYTES
#define SYNTAX_MAX_BYTES (4u * 1024u * 1024u)
#endif
#ifndef FILE_LOAD_MAX_BYTES
/* An explicit guard for this in-memory editor; 0 disables it. */
#define FILE_LOAD_MAX_BYTES (512ull * 1024ull * 1024ull)
#endif
#ifndef FILE_LOAD_MAX_ROWS
#define FILE_LOAD_MAX_ROWS 2000000u
#endif
#ifndef NERD_MARKDOWN_ICON_WIDTH
#define NERD_MARKDOWN_ICON_WIDTH NERD_FILE_ICON_WIDTH
#endif
#if NERD_MARKDOWN_ICON_WIDTH != 1 && NERD_MARKDOWN_ICON_WIDTH != 2
#error "NERD_MARKDOWN_ICON_WIDTH must be 1 or 2"
#endif
#ifndef UNDO_MAX_OPERATIONS
#define UNDO_MAX_OPERATIONS 100u
#endif
#ifndef UNDO_MAX_BYTES
#define UNDO_MAX_BYTES (16u * 1024u * 1024u)
#endif

#define MOCHA_TEXT "\x1b[38;2;205;214;244m"
#define MOCHA_SUBTEXT "\x1b[38;2;166;173;200m"
#define MOCHA_OVERLAY "\x1b[38;2;127;132;156m"
#define MOCHA_SURFACE2 "\x1b[38;2;88;91;112m"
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
#define MOCHA_HELP_BG "\x1b[48;2;43;47;68m"
#define MOCHA_EDITOR_STYLE "\x1b[0m" MOCHA_BASE_BG MOCHA_TEXT

#define MOCHA_TABLE_GRID "\x1b[38;2;141;148;196m"
#define MOCHA_TABLE_RULE "\x1b[38;2;121;193;207m"
#define MOCHA_TABLE_HEAD_BG "\x1b[48;2;44;48;73m"
#define MOCHA_TABLE_RULE_BG "\x1b[48;2;33;39;58m"
#define MOCHA_TABLE_STRIPE_BG "\x1b[48;2;36;39;58m"
#define MOCHA_OUTLINE_EDGE "\x1b[38;2;134;127;183m"
#define MOCHA_OUTLINE_HEAD_BG "\x1b[48;2;40;37;63m"
#define MOCHA_OUTLINE_CURRENT_BG "\x1b[48;2;40;48;68m"
#define MOCHA_QUOTE_BG "\x1b[48;2;32;42;53m"
#define MOCHA_QUOTE_ACTIVE_BG "\x1b[48;2;38;51;62m"
#define MOCHA_FENCE_HEAD_BG "\x1b[48;2;39;49;70m"
#define MOCHA_FENCE_ACTIVE_BG "\x1b[48;2;36;44;61m"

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
    MOUSE_LEFT,
    MOUSE_RIGHT,
    PASTE_BEGIN,
    PASTE_END,
    KEY_HOME,
    KEY_END,
    KEY_INSERT,
    KEY_SHIFT_TAB,
    KEY_TERMINAL_TOGGLE,
    KEY_TERMINAL_ESCAPE
};

enum editorMode {
    MODE_NORMAL = 0,
    MODE_INSERT,
    MODE_COMMAND,
    MODE_SEARCH,
    MODE_VISUAL
};

/* A completed editor shortcut dispatches the same command as the prompt.
   Printable input, mouse coordinates and prefix transitions are input state. */
#define EDITOR_COMMANDS(X) \
    X(WRITE, "write", "Save current buffer") \
    X(QUIT, "quit", "Quit safely") \
    X(HEX, "hex", "Switch to hex view") \
    X(IMAGE, "image", "Preview the current image file") \
    X(IMAGE_ZOOM_IN, "image-zoom-in", "Zoom in on the image preview") \
    X(IMAGE_ZOOM_OUT, "image-zoom-out", "Zoom out of the image preview") \
    X(IMAGE_INFO, "image-info", "Toggle image file information") \
    X(TEXT, "text", "Switch to text view") \
    X(EDIT, "edit", "Open file: edit <path>") \
    X(FILES, "files", "Browse and preview files") \
    X(CLOSE, "close", "Close current buffer") \
    X(TABLE_FORMAT, "tablefmt", "Format Markdown table") \
    X(MD_STATS, "mdstats", "Markdown statistics") \
    X(FOOTNOTE, "footnote", "Jump to footnote") \
    X(FOOTBACK, "footback", "Return from footnote") \
    X(FOLLOW, "follow", "Follow Markdown link") \
    X(BACK, "back", "Return to previous jump") \
    X(LINK_CHECK, "linkcheck", "Check Markdown link") \
    X(OUTLINE, "outline", "Toggle document outline") \
    X(WRAP, "wrap", "Enable Markdown soft wrap") \
    X(NOWRAP, "nowrap", "Disable soft wrap") \
    X(MD_EXT, "mdext", "Toggle extra Markdown rendering") \
    X(TERMINAL, "terminal", "Toggle terminal (optional bash or zsh)") \
    X(DELETE_LINE, "delete-line", "Delete current line") \
    X(DELETE_CHAR, "delete-char", "Delete character or hex byte") \
    X(DELETE_SELECTION, "delete-selection", "Delete and copy visual selection") \
    X(YANK_SELECTION, "yank-selection", "Copy visual selection") \
    X(UNDO, "undo", "Undo last edit") \
    X(INSERT, "insert", "Enter Insert or HEX edit") \
    X(APPEND, "append", "Insert after cursor") \
    X(OPEN_BELOW, "open-below", "Open a line below the cursor") \
    X(VISUAL, "visual", "Begin visual selection") \
    X(LEFT, "move-left", "Move left") \
    X(RIGHT, "move-right", "Move right") \
    X(UP, "move-up", "Move up") \
    X(DOWN, "move-down", "Move down") \
    X(PAGE_UP, "page-up", "Move one page up") \
    X(PAGE_DOWN, "page-down", "Move one page down") \
    X(SEARCH, "search", "Open search prompt") \
    X(HEX_SEARCH_TEXT, "hex-search-text", "Search for text bytes in HEX view") \
    X(SEARCH_NEXT, "search-next", "Go to next match") \
    X(SEARCH_PREV, "search-prev", "Go to previous match") \
    X(SOURCE, "source", "Toggle rendered view or source") \
    X(HTML_PREVIEW, "html-preview", "Toggle HTML preview") \
    X(FOLD, "fold", "Toggle fold or move to next table cell") \
    X(ACCEPT, "accept", "Accept current input or follow Markdown resource") \
    X(NEWLINE, "newline", "Insert a newline with indentation") \
    X(CANCEL, "cancel", "Cancel current input or leave the current mode") \
    X(ERASE_LEFT, "erase-left", "Erase left or cancel the pending HEX nibble") \
    X(ERASE_RIGHT, "erase-right", "Erase right") \
    X(INSERT_TAB, "insert-tab", "Move to next table cell or insert a tab") \
    X(COMPLETE, "complete-command", "Complete command prompt") \
    X(COMMAND, "command", "Open command prompt") \
    X(FOCUS_NEXT, "focus-next", "Cycle visible window focus") \
    X(KEYS, "help-keys", "Show all shortcuts") \
    X(COMMANDS, "help-commands", "Show all commands") \
    X(TASK, "toggle-task", "Toggle Markdown task at cursor") \
    X(MD_BOLD, "md-bold", "Toggle bold on selection") \
    X(MD_ITALIC, "md-italic", "Toggle italic on selection") \
    X(MD_STRIKE, "md-strike", "Toggle strikethrough on selection") \
    X(MD_HIGHLIGHT, "md-highlight", "Toggle highlight on selection") \
    X(MD_CODE, "md-code", "Toggle inline code on selection") \
    X(MD_LINK, "md-link", "Toggle Markdown link on selection") \
    X(MD_FOOTNOTE, "md-footnote", "Toggle footnote on selection") \
    X(MD_MATH, "md-math", "Toggle inline math on selection") \
    X(QUIT_FORCE, "quit!", "Quit without saving") \
    X(CLOSE_FORCE, "close!", "Close without saving")

typedef enum editorCommand {
    CMD_NONE,
#define COMMAND_ID(id, name, description) CMD_##id,
    EDITOR_COMMANDS(COMMAND_ID)
#undef COMMAND_ID
    CMD_COUNT
} editorCommand;

static void editorRunCommand(editorCommand command,const char *args);

/* Prefixes and help temporarily take over input within the current mode. */
typedef enum editorKeyPhase {
    KEY_IDLE = 0,
    KEY_PREFIX_WAIT,
    KEY_PREFIX_HINT,
    KEY_HELP_SHORTCUTS,
    KEY_HELP_COMMANDS
} editorKeyPhase;

typedef struct editorKeyState {
    editorKeyPhase phase;
    int prefix;
    int64_t hintAt;
    size_t page;
} editorKeyState;

enum { PREFIX_MARKDOWN = 0x120000 };

enum editorEol {
    EOL_NONE,
    EOL_LF,
    EOL_CRLF
};

enum syntaxLanguage {
    SYNTAX_NONE,
    SYNTAX_C,
    SYNTAX_NASM,
    SYNTAX_MARKDOWN,
    SYNTAX_HTML,
    SYNTAX_CSS,
    SYNTAX_MAKE
};

enum editorHighlight {
    HL_NORMAL = 0,
    HL_MAKE_TEXT, /* A value or recipe must yield to nested expansions. */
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
    HL_MD_FENCE,
    HL_MD_HIGHLIGHT, HL_MD_KEYCAP, HL_MD_UNDERLINE
};

enum editorEncoding {
    ENCODING_ASCII = 0,
    ENCODING_UTF8,
    ENCODING_INVALID,
    ENCODING_COUNT
};

typedef struct columnCheckpoint { int cx, rx; } columnCheckpoint;

enum markdownAttribute {
    MD_BOLD = 1, MD_ITALIC = 2, MD_UNDERLINE = 4, MD_STRIKE = 8, MD_KEYCAP = 16
};

enum markdownDisplayKind {
    MD_HIDE = 64, MD_BULLET, MD_CHECK, MD_UNCHECK, MD_QUOTE_BAR, MD_RULE,
    MD_FENCE_ICON, MD_TABLE_EDGE, MD_TABLE_LINE, MD_TABLE_CROSS, MD_PADDING, MD_HEADING_ICON,
    MD_LINK_ICON, MD_IMAGE_ICON, MD_FOOT_ICON, MD_FENCE_COUNT,
    MD_HEADING_1 = 80, MD_HEADING_6 = 85, MD_CODE_BG = 86,
    MD_CALLOUT_BG = 87, MD_CALLOUT_LABEL, MD_LIST_GUIDE, MD_TASK_COUNT,
    MD_TABLE_STYLE, MD_TABLE_CELL, MD_FENCE_HEADER, MD_INLINE_RANGE, MD_TASK_DONE,
    MD_INJECT_BASE = 96, MD_TABLE_TAIL = 160, MD_TABLE_TAB = 161, MD_MATH_GLYPH = 162,
    MD_IMAGE_PREVIEW = 163, MD_DEFINITION = 164, MD_DETAILS_LABEL = 165, MD_HTML_COMMENT = 166
};

enum markdownTableJunction {
    MD_JUNCTION_INNER, MD_JUNCTION_LEFT, MD_JUNCTION_RIGHT
};

typedef struct markdownRun {
    uint32_t from, to, hl;
} markdownRun;

#define MD_TABLE_COLS 32
#define MD_TABLE_CELL_VIRTUAL (1u << 26)
typedef struct markdownTableSpan {
    int from, left, end;
} markdownTableSpan;
typedef struct markdownWrappedCell {
    int from, to, width, alignment, first, count, virtualCell;
} markdownWrappedCell;
typedef struct markdownTableWrap {
    int columns, count, height, padding;
    size_t spanCount, spanCapacity;
    markdownTableSpan *spans;
    markdownWrappedCell cells[MD_TABLE_COLS];
} markdownTableWrap;

typedef struct markdownCheckpoint { int x, rx, previous; size_t op; } markdownCheckpoint;
typedef struct imageMetadata {
    unsigned width, height, depth;
    const char *colorModel;
} imageMetadata;
typedef struct imageFileDetails {
    unsigned dpiX, dpiY, orientation, iso;
    unsigned shutterNumerator, shutterDenominator;
    double aperture, focalLength;
    const char *scan, *transparency;
    char make[48], model[64], captured[24];
} imageFileDetails;
typedef struct markdownImage {
    struct stat file;
    unsigned width, height;
    imageMetadata metadata;
    int format, failed;
    char path[];
} markdownImage;
typedef struct markdownRowPaint {
    markdownCheckpoint *checkpoints; size_t checkpointCount,checkpointCapacity;
    int checkpointComplete, checkpointWidth, screenRule;
    markdownCheckpoint checkpointTail;
    markdownRun *old, *next;
    size_t oldCount, nextCount, oldCapacity, nextCapacity;
    int size;
    unsigned char *attrs;
    markdownRun *layout;
    size_t layoutCount, layoutCapacity;
    int heading, codeBlock, layoutTemporary, callout, quote, definition, tableStyle, tableWidth, fenceHeader, taskDone;
    markdownTableWrap *tableWrap;
    int imageFrom, imageTo, imageChecked;
    uint64_t imageRevision;
    markdownImage *image;
} markdownRowPaint;

typedef struct markdownSpan {
    TSPoint start, end;
    unsigned char hl;
} markdownSpan;

typedef struct markdownInlineCache {
    struct markdownInlineCache *next,*hashNext;
    uint64_t fingerprint;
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
    int hlSize, firstNonblank;
    size_t countedBytes;
    int countedSize, detailsCandidate;
    struct columnCheckpoint *columns;
    size_t columnCount, columnCapacity;
    int columnBuilt, columnRx;
    int size;
    char *chars;
    int simpleAscii;
    size_t nonPrintable, multibyte;
    unsigned char *hl;
    markdownRowPaint *mdPaint;
    int mdCacheTracked;
    uint64_t wrapStamp;
    int eol;
    enum editorEncoding encoding;
} erow;

typedef struct syntaxBracket {
    TSPoint point;
    unsigned char color;
    char token;
    size_t previous, mate;
} syntaxBracket;

typedef struct bracketScan {
    TSTreeCursor cursor;
    size_t top, depth;
    int active;
    int64_t resumeAt;
} bracketScan;

typedef struct indentScope {
    int first, end, column;
    int animFirst, animEnd;
    int elapsed, duration, fade;
    int64_t started;
} indentScope;

enum undoKind { UNDO_ROW_RESTORE, UNDO_ROW_INSERT, UNDO_ROW_REMOVE,
                UNDO_HEX_RESTORE, UNDO_HEX_INSERT, UNDO_HEX_REMOVE, UNDO_TEXT_REMOVE, UNDO_TEXT_INSERT, UNDO_EOL, UNDO_JOIN_SPLIT, UNDO_SPLIT_MERGE, UNDO_BYTE_RESTORE, UNDO_INLINE_REPLACE };
typedef struct undoChange {
    struct undoChange *next;
    size_t pos, len;
    int kind, eol;
    char data[];
} undoChange;
typedef struct undoTransaction {
    struct undoTransaction *next;
    undoChange *changes;
    size_t cost, hexPos;
    int cx, cy;
    uint64_t revision;
} undoTransaction;

/* Width cache is bounded per buffer; disjoint edits preserve valid slots. */
#define MD_TABLE_CACHE_SLOTS 8
#define MD_TABLE_ROWS 512
typedef struct markdownTableMetrics {
    uint64_t revision;
    int first, end, count, valid, indent;
    int width[MD_TABLE_COLS], alignment[MD_TABLE_COLS];
} markdownTableMetrics;

/* Fold metadata is view state, never part of the document or undo history. */
typedef struct markdownHeadingFold {
    int row, end, level, closed;
    int detailStart, labelFrom, labelTo;
} markdownHeadingFold;
typedef struct markdownHiddenRange {
    int start, end, hiddenBefore;
} markdownHiddenRange;

typedef struct mdNavEntry { char *key,*dest;int row,col; } mdNavEntry;
typedef struct mdNavIndex { mdNavEntry *slots;size_t capacity,count;uint64_t revision;int ready; } mdNavIndex;
/* Paged binary backing: immutable source spans and inline edited bytes. */
#ifndef HEX_PAGE_SIZE
#define HEX_PAGE_SIZE (64u * 1024u)
#endif
#ifndef HEX_CACHE_PAGES
#define HEX_CACHE_PAGES 64u
#endif
#ifndef HEX_PAGED_THRESHOLD
#define HEX_PAGED_THRESHOLD (16u * 1024u * 1024u)
#endif
#ifndef HEX_GLOBAL_CACHE_BYTES
#define HEX_GLOBAL_CACHE_BYTES (32u * 1024u * 1024u)
#endif
#if HEX_PAGE_SIZE < 256 || HEX_CACHE_PAGES < 1 || HEX_GLOBAL_CACHE_BYTES < HEX_PAGE_SIZE
#error Invalid binary cache configuration
#endif
#define HEX_EDIT_PAGE_SIZE 4096u
typedef struct hexEditPage {size_t refs,capacity;unsigned char data[];} hexEditPage;
typedef struct hexPiece {
    size_t length, offset;
    unsigned char value, added; /* 0=source, 1=repeat, 2=packed, 3=edit page */
    hexEditPage *edit;
} hexPiece;
typedef struct hexNode {
    struct hexNode *left, *right;
    hexPiece piece;
    size_t bytes, count;
    uint64_t priority;
} hexNode;
typedef struct hexPage {
    size_t number, length;
    uint64_t used;
    unsigned char *data;
} hexPage;
typedef struct hexStorage {
    int fd, failed;
    struct stat snapshot;
    hexNode *root, *freeNodes;
    size_t freeCount;
    size_t count, lastPage;
    uint64_t randomState;
    uint64_t clock;
    hexPage pages[HEX_CACHE_PAGES];
} hexStorage;

typedef struct textSearchJob {
    int active, row, y, x, direction, inclusive, overlap, offset, hit;
    int64_t step;
    uint64_t revision;
} textSearchJob;

typedef struct editorConfig {
    mdNavIndex mdReferences,mdFootDefinitions,mdFootReferences;
    size_t temporaryLoadLimit;
    int loadingRows;
    uint64_t navigationId;
    markdownHeadingFold *mdHeadings;
    markdownHiddenRange *mdHidden;
    size_t mdHeadingCount, mdHeadingCapacity, mdHiddenCount, mdHiddenCapacity, mdDetailCount;
    int mdDetailsCandidates;
    uint64_t mdHeadingRevision, mdStableBase;
    int mdStableCandidate, mdStableHeadings;
    char **mdAnchors; int *mdAnchorRows; size_t mdAnchorCapacity;
    uint64_t mdAnchorRevision;
    int mdHeadingValid;
    uint64_t mdRevision;
    markdownTableMetrics mdTables[MD_TABLE_CACHE_SLOTS];
    unsigned mdTableNext;
    int mdFootBackY, mdFootBackX, mdFootBackValid;
    uint64_t mdFootBackRevision;
    undoTransaction *undoHistory, *undoCurrent;
    size_t undoCount, undoBytes;
    uint64_t undoRevision, undoNextRevision, undoSavedRevision;
    int undoBlocked, undoStartX, undoStartY;
    size_t undoStartHex;
    erow *row;
    int cx;
    int cy;
    int rx;
    int numrows;
    int rowoff;
    int coloff;
    int mousePanX; /* independent horizontal viewport until the next keyboard action */
    enum editorMode mode;
    int visualY, visualX;
    int markdownLinkPrompt;
    char command[PATH_MAX + 16];
    int commandLen;
    int commandCompleteIndex, commandReturnMode;
    char search[256];
    int searchLen;
    char previousSearch[256];
    int previousSearchLen;
    int matchY, matchX;
    int previousMatchY, previousMatchX;
    int searchStartY, searchStartX;
    int searchStartRowoff, searchStartColoff, searchStartHtmlTop;
    int searchStartWrapTop,searchStartWrapWidth,searchStartWrapRendered,searchStartWrapImage;
    uint64_t searchStartWrapRevision;
    int searchCenterPending;
    int searchChanged;
    textSearchJob textSearchJob;
    int hexView;
    struct htmlPreview *htmlPreview;
    int htmlSourceView, htmlPreviewTop, htmlPositioned;
    int64_t htmlRenderAt;
    markdownImage *fileImage;
    int fileImageChecked, fileImageHidden;
    int fileImageZoom, fileImagePanX, fileImagePanY;
    int fileImageInfoHidden, fileImageInfoFocus, fileImageInfoDirty, fileImageInfoTop, fileImageInfoMaxTop;
    imageFileDetails fileImageDetails;
    unsigned char *hexData;
    hexStorage *hexPaged;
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
    struct {size_t lo[2],hi[2],scanned,matched,failure[256];unsigned char pattern[256];int count,range,forward,active;} hexSearchJob;
    editorKeyState keys;
    int dirty;
    int paintDirtyFrom, paintDirtyTo, paintDirtyValid;
    int eol;
    char *filename;
    struct stat fileSnapshot;
    int snapshotValid;
    int externalNotice;
    TSTree *syntaxTree, *syntaxParseBase;
    size_t syntaxInputLength;
    int syntaxLengthValid;
    size_t syntaxPrefixOffset;
    size_t *syntaxOffsets;
    size_t syntaxOffsetCount, syntaxOffsetCapacity;
    size_t syntaxBytes;
    int syntaxPrefixRow;
    int syntaxParseDirty;
    int64_t syntaxResumeAt;
    int syntaxPaintDirty;
    int syntaxPaintFirst, syntaxPaintEnd;
    int syntaxCacheFirst, syntaxCacheEnd;
    int *mdPaintRows; size_t mdPaintCount,mdPaintCapacity;
    syntaxBracket *syntaxBrackets;
    size_t syntaxBracketCount, syntaxBracketCapacity;
    int syntaxBracketsDirty;
    int bracketDirtyFirst, bracketDirtyEnd, bracketRematch;
    bracketScan bracketScan;
    indentScope guide;
    int guideCursorY, guideCursorX, guideValid;
    int newfile;
    enum syntaxLanguage syntaxLanguage;
    TSParser *parser;
    TSQuery *query;
    int syntaxDirty;
    int syntaxLimited;
    int mdSourceView;
    int mdViewInitialized, mdWrap, mdOutline,mdOutlineManual, mdExtensionsOff;
    size_t mdOutlineTop;
    int mdOutlineFocus, mdOutlineSelectedRow; /* independent keyboard selection */
    size_t *mdOutlineVisible;
    size_t mdOutlineCount, mdOutlineCapacity;
    int mdOutlineIndexValid;
    int mdWrapTop, mdWrapRow, mdWrapWidth, mdWrapRendered, mdWrapImage, mdWrapManualY;
    int preferredColumn, preferredColumnValid;
    uint64_t mdWrapRevision;
    int *mdMathBlocks; size_t mdMathCount, mdMathCapacity;
    uint64_t mdMathRevision; int mdMathReady;
    markdownInlineCache *mdInlineCache;
    markdownInlineCache *mdCacheBuckets[128];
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

typedef struct htmlPreviewCell {
    TSPoint source;
    int column;
    size_t byte;
} htmlPreviewCell;

typedef struct htmlPreviewLine {
    abuf paint;
    size_t first, end, prefix;
    int firstSource, lastSource, leading;
} htmlPreviewLine;

typedef struct htmlPreview {
    htmlPreviewLine *lines;
    size_t count, capacity;
    htmlPreviewCell *cells;
    size_t cellCount, cellCapacity;
    int width, sourceRows, limited;
    uint64_t revision;
} htmlPreview;

typedef struct editorGlobal {
    struct termios orig_termios;
    int screenrows;
    int terminalrows;
    int mousex;
    int mousey;
    int screencols;
    unsigned cellWidth, cellHeight;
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
static TSQuery *sharedHtmlQuery, *sharedCssQuery, *sharedMakeQuery;
static TSParser *sharedHtmlCssParser;
static TSQueryCursor *sharedHtmlCssCursor;
static TSParser *sharedMarkdownInlineParser;
static TSParser *sharedMarkdownCodeParsers[2];
static TSQueryCursor *sharedMarkdownCodeCursor;
static TSQueryCursor *sharedMarkdownInlineCursor;
static TSQueryCursor *sharedQueryCursor;
static editorGlobal G;
static editorConfig initialBuffer;
static editorConfig *activeBuffer = &initialBuffer;
static editorConfig *undoRecording;
#define E (*activeBuffer)

static void editorKeyReset(editorConfig *buffer) {
    buffer->keys = (editorKeyState){.phase = KEY_IDLE};
}

static int editorPrefixPending(void) {
    return E.keys.phase == KEY_PREFIX_WAIT || E.keys.phase == KEY_PREFIX_HINT;
}

static int editorHelpActive(void) {
    return E.keys.phase == KEY_HELP_SHORTCUTS || E.keys.phase == KEY_HELP_COMMANDS;
}

static editorConfig **buffers;
static size_t bufferCount, bufferCapacity, activeIndex, tabFirst;
static int tabDirty = 1, tabLastDirty = -1;
static int tabRightColumn;
static size_t tabDrawFirst, tabDrawCount;
static editorConfig *markdownDrawnBuffer;
static int markdownDrawnMode, markdownDrawnFocus, markdownDrawnRowoff, markdownDrawnColoff;
static void editorSyntaxBeforeEdit(int y, int x, uint32_t removed, uint32_t added, TSPoint oldEnd, TSPoint newEnd);
static int editorSyntaxContext(void);
static int editorSyntaxRainbowEnabled(void);
static void editorBuildHtmlPreview(int width);
static void editorFreeHtmlPreview(void);
static int editorHtmlRendered(void);
static int editorMarkdownPairContext(int *context, int *nasm);
static int editorFindBracketMate(int y, int x, TSPoint *mate);
static void editorFreeBuffer(void);
static void editorSyntaxResetTree(void);
static void editorSyntaxParse(void);
static void editorWrapInvalidateRow(editorConfig *buffer, int y, int column);
static void initEditor(void);
static int editorEditBuffer(const char *name);
static int editorEditExistingPath(const char *name);
static void editorActivateBuffer(size_t index);
static void editorEnsureTabVisible(void);
static void editorCloseBuffer(size_t index, int force);
static void editorCheckExternalFiles(void);
static void editorExternalNotice(int notice);
static int rawActive = 0;
static int kittyColorsActive = 0;
static int screenActive = 0;
static int screenChanged = 1;
static int kittyGraphics;
static int64_t kittyQueryUntil;
static unsigned kittyNextImageId;
static int imageDrawPending;
static void editorClearImages(void);
static int editorFilesActive(void);
static void editorOpenFiles(void);
static void editorCloseFiles(void);
static void filesFreeHistory(void);
static void filesNoteSavedFile(const struct stat *before, const struct stat *after);
static void editorTerminalResize(int rows);
static int editorTerminalLayout(void);
static int editorTerminalFocused(void);
static int editorTerminalDividerRow(void);
static void editorOutlineBlur(void);
static void editorFileImageInfoBlur(void);
static char terminalKeySequence[20];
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
typedef struct clipboardJob {
    pid_t pid;
    int fd, provider;
    char *data;
    size_t len, sent;
    int64_t deadline;
} clipboardJob;
static clipboardJob clipJob = {.fd = -1};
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
        editorClearImages();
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

static void editorChildSignal(int signo) {
    (void)signo;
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
    sa.sa_handler = editorChildSignal;
    sa.sa_flags = SA_NOCLDSTOP;
    if (sigaction(SIGCHLD, &sa, NULL) < 0) die("sigaction SIGCHLD");
    sa.sa_handler = SIG_IGN;
    sa.sa_flags = 0;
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

static void editorProbeImages(void) {
    const char *setting = getenv("SKYVIM_IMAGES");
    const char *term = getenv("TERM");
    if ((setting && !strcmp(setting, "0")) || !isatty(STDOUT_FILENO) ||
        !term || !strcmp(term, "dumb")) return;
    kittyNextImageId = (unsigned)getpid() * 2654435761u | 1u;
    kittyQueryUntil = editorNowMs() + 1500;
    char query[96];
    int n = snprintf(query, sizeof(query), "\x1b_Ga=q,i=%u,f=24,s=1,v=1;AAAA\x1b\\\x1b[c", kittyNextImageId);
    writeAll(query, (size_t)n);
}

/* Tree-sitter 0.25+ exposes a cooperative progress callback. ABI 15
   headers provide the options API; older library builds remain compatible. */
#ifndef SKYVIM_PARSE_BUDGET_MS
#define SKYVIM_PARSE_BUDGET_MS 40
#endif
#ifndef SKYVIM_TS_PARSE_OPTIONS
#if defined(TREE_SITTER_LANGUAGE_VERSION) && TREE_SITTER_LANGUAGE_VERSION >= 15
#define SKYVIM_TS_PARSE_OPTIONS 1
#else
#define SKYVIM_TS_PARSE_OPTIONS 0
#endif
#endif
#if SKYVIM_TS_PARSE_OPTIONS && SKYVIM_PARSE_BUDGET_MS > 0
static bool editorParseProgress(TSParseState *state){
    return stopSignal || editorNowMs()>=*(const int64_t *)state->payload;
}
#endif
static TSTree *editorParseWithBudget(TSParser *parser, const TSTree *old, TSInput input, int budget, int resumable) {
#if SKYVIM_TS_PARSE_OPTIONS && SKYVIM_PARSE_BUDGET_MS > 0
    int64_t deadline=editorNowMs()+budget;
    TSParseOptions options={.payload=&deadline,.progress_callback=editorParseProgress};
    TSTree *tree=ts_parser_parse_with_options(parser,old,input,options);
    if (!tree && !resumable) ts_parser_reset(parser);
    return tree;
#else
    (void)budget;
    (void)resumable;
    return ts_parser_parse(parser,old,input);
#endif
}

static TSTree *editorParseBudgeted(TSParser *parser,const TSTree *old,TSInput input){return editorParseWithBudget(parser,old,input,SKYVIM_PARSE_BUDGET_MS,0);}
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
    if (button == 66) return MOUSE_LEFT;
    if (button == 67) return MOUSE_RIGHT;
    return -1;
}

static int editorTerminalShortcut(const char *seq, size_t len) {
    /* CSI u / Kitty and xterm modifyOtherKeys represent Ctrl+/ explicitly. */
    if (len < 4 || memcmp(seq, "47", 2) || (seq[2]!=':' && seq[2]!=';')) return 0;
    size_t i = 2;
    while (i < len && (seq[i] == ':' || (seq[i] >= '0' && seq[i] <= '9'))) i++;
    if (i+2 > len || seq[i] != ';' || seq[i+1] != '5') return 0;
    i += 2;
    return i == len || (i+2 == len && seq[i] == ':' && seq[i+1] == '1');
}

static int editorTerminalSpecialKey(int kind,const char *seq,size_t len,int final) {
    if (!editorTerminalFocused()) return 0;
    int function = kind==2 && !len && final>='P' && final<='S';
    if (kind==1 && final=='~' && len==2) {
        static const char codes[][3]={"11","12","13","14","15","17","18","19","20","21","23","24"};
        for (size_t i=0;i<sizeof(codes)/sizeof(*codes);i++)
            if (!memcmp(seq,codes[i],2)) { function=1; break; }
    }
    int modified = kind==1 && len==3 && seq[0]=='1' && seq[1]==';' &&
                   seq[2]>='2' && seq[2]<='8' && strchr("ABCDHF",final);
    if (!function && !modified) return 0;
    terminalKeySequence[0]='\x1b';
    terminalKeySequence[1]=kind==2 ? 'O' : '[';
    memcpy(terminalKeySequence+2,seq,len);
    terminalKeySequence[len+2]=(char)final;
    terminalKeySequence[len+3]='\0';
    return KEY_TERMINAL_ESCAPE;
}

/* A decoder lookahead byte is still readable even when the OS input queue
   is empty. This matters when Escape is the last key in a frame's batch. */
static int keyPending = -1, pastePending = -1, replayUnderscore;
static int editorInputBuffered(void) {
    return inputPos < inputLen || keyPending >= 0 || pastePending >= 0 || replayUnderscore;
}

static int editorReadTerminalKey(void) {
    static int state = 0;
    static char seq[64];
    static size_t len = 0;
    static int overflow = 0;
    static int apcEscape = 0;
    static int pasteRead = 0;
    static size_t pasteMatch = 0;
    static size_t pasteReplay = 0, pasteReplayEnd = 0;
    static const char endPaste[] = "\x1b[201~";
    if (pasteRead) {
        for (;;) {
            if (pasteReplay < pasteReplayEnd) return (unsigned char)endPaste[pasteReplay++];
            int byte = pastePending >= 0 ? pastePending : editorReadByte();
            pastePending = -1;
            if (byte < 0) return -1;
            if (byte == (unsigned char)endPaste[pasteMatch]) {
                if (++pasteMatch == sizeof(endPaste) - 1) {
                    pasteMatch = 0; pasteRead = 0;
                    return PASTE_END;
                }
                continue;
            }
            if (pasteMatch) {
                pasteReplay = 0; pasteReplayEnd = pasteMatch; pasteMatch = 0;
                pastePending = byte;
                continue;
            }
            return byte;
        }
    }
    if (state == 0) {
        if (replayUnderscore) {
            replayUnderscore = 0;
            return '_';
        }
        int c = keyPending >= 0 ? keyPending : editorReadByte();
        keyPending = -1;
        if (c != '\x1b') { escapeDeadline = 0; return c; }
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
        if (first == '_' && (kittyGraphics || (kittyQueryUntil && editorNowMs() < kittyQueryUntil))) {
            state = 5;
        } else if (first != '[' && first != 'O') {
            escapeDeadline = 0;
            state = 0;
            keyPending = first;
            return '\x1b';
        } else {
            state = first == '[' ? 1 : 2;
            len = 0;
            overflow = 0;
        }
        escapeDeadline = editorNowMs() + TERMINAL_SEQUENCE_TIMEOUT_MS;
    }
    if (state == 5) {
        int c = editorReadByte();
        if (c == -1 && editorNowMs() < escapeDeadline) return -1;
        if (c != 'G') {
            state = 0;
            escapeDeadline = 0;
            replayUnderscore = 1;
            keyPending = c;
            return '\x1b';
        }
        state = 4;
        seq[0] = 'G';
        len = 1;
        overflow = apcEscape = 0;
    }
    for (;;) {
        int c = editorReadByte();
        if (c == -1) {
            if (escapeDeadline && editorNowMs() >= escapeDeadline) { state = 0; escapeDeadline = 0; }
            return -1;
        }
        escapeDeadline = editorNowMs() + ESC_TIMEOUT_MS;
        if (state == 4) {
            if (apcEscape && c == '\\') {
                char reply[48];
                int n = snprintf(reply, sizeof(reply), "Gi=%u;OK", kittyNextImageId);
                if (!kittyGraphics && kittyQueryUntil && !overflow && len == (size_t)n &&
                    !memcmp(seq, reply, len)) {
                    kittyGraphics = 1;
                    screenChanged = imageDrawPending = 1;
                }
                state = 0;
                escapeDeadline = 0;
                return -1;
            }
            apcEscape = c == '\x1b';
            if (!apcEscape) {
                if (len < sizeof(seq)) seq[len++] = (char)c;
                else overflow = 1;
            }
            continue;
        }
        if (c == '\x1b') {
            state = 0; keyPending = c;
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
                case 'H': return KEY_HOME;
                case 'F': return KEY_END;
                case 'Z': return KEY_SHIFT_TAB;
            }
        }
        if (kind == 1 && c == 'u' && editorTerminalShortcut(seq,len)) return KEY_TERMINAL_TOGGLE;
        if (kind == 1 && c == '~' && len == 7 && !memcmp(seq,"27;5;47",7)) return KEY_TERMINAL_TOGGLE;
        int special=editorTerminalSpecialKey(kind,seq,len,c);
        if (special) return special;
        if (kind == 1 && len == 3 && c == '~' && memcmp(seq, "200", 3) == 0) {
            pasteRead = 1; pasteMatch = 0;
            return PASTE_BEGIN;
        }
        if (kind == 1 && len == 1 && c == '~') {
            switch (seq[0]) {
                case '1': case '7': return KEY_HOME;
                case '2': return KEY_INSERT;
                case '3': return DEL_KEY;
                case '4': case '8': return KEY_END;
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
    unsigned cellWidth = ws.ws_col && ws.ws_xpixel >= ws.ws_col ? ws.ws_xpixel / ws.ws_col : 1;
    unsigned cellHeight = ws.ws_row && ws.ws_ypixel >= ws.ws_row ? ws.ws_ypixel / ws.ws_row : 2;
    int changed = G.terminalrows != ws.ws_row || G.screencols != ws.ws_col ||
        G.cellWidth != cellWidth || G.cellHeight != cellHeight;
    G.terminalrows = ws.ws_row;
    G.screencols = ws.ws_col;
    G.cellWidth = cellWidth;
    G.cellHeight = cellHeight;
    editorTerminalResize(editorTerminalLayout());
    if (changed) { E.mousePanX = 0; screenChanged = tabDirty = 1; editorEnsureTabVisible(); }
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

static int utf8Regional(int cp) { return cp >= 0x1f1e6 && cp <= 0x1f1ff; }
static int utf8EmojiBase(int cp) {
    return (cp >= 0x1f300 && cp <= 0x1faff) || (cp >= 0x2600 && cp <= 0x27bf) ||
           (cp >= 0x2300 && cp <= 0x23ff) || cp == 0x2764 || cp == 0x00a9 || cp == 0x00ae;
}
static int utf8Unit(const char *s, int len, int col, int *width, int *cp) {
    if (len > 0 && (unsigned char)s[0] >= 32 && (unsigned char)s[0] < 127 &&
        (len == 1 || (unsigned char)s[1] < 128)) {
        *cp = (unsigned char)s[0];
        *width = 1;
        return 1;
    }
    int n = utf8Decode(s, len, cp);
    if (!n) { *width = 0; return 0; }
    if (*cp == '\t') { *width = TAB_STOP - col % TAB_STOP; return n; }
    int w = utf8Width(*cp);
    *width = w > 0 ? w : 1;
    if (w < 0) return n;
    int emoji = utf8EmojiBase(*cp), regional = utf8Regional(*cp);
    int keycap = *cp == '#' || *cp == '*' || (*cp >= '0' && *cp <= '9');
    while (n < len) {
        if ((unsigned char)s[n] < 128) break;
        int next, k = utf8Decode(s + n, len - n, &next);
        if (regional && utf8Regional(next)) { n += k; *width = 2; regional = 0; continue; }
        if (next == 0x200d && emoji && n + k < len) {
            int joined, j = utf8Decode(s + n + k, len - n - k, &joined);
            if (utf8EmojiBase(joined)) { n += k + j; *width = 2; continue; }
        }
        if (emoji && next >= 0x1f3fb && next <= 0x1f3ff) { n += k; *width = 2; continue; }
        if (next == 0xfe0f && (emoji || keycap)) { n += k; *width = 2; continue; }
        if (next == 0x20e3 && keycap) { n += k; *width = 2; continue; }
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
    if (cx > row->size) cx = row->size;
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

static int markdownDetailsOpening(const char *tag) {
    return *tag == '<' && !strncasecmp(tag,"<details",8) &&
           (tag[8]=='>' || tag[8]==' ' || tag[8]=='\t');
}

static void bufferAccountRow(editorConfig *buffer, erow *row, int changedAt) {
    size_t bytes = (size_t)row->size + (row->eol == EOL_CRLF ? 2u : row->eol == EOL_LF ? 1u : 0u);
    buffer->textBytes -= row->countedBytes;
    buffer->textBytes += bytes;
    row->countedBytes = bytes;
    buffer->syntaxBytes -= (size_t)row->countedSize;
    buffer->syntaxBytes += (size_t)row->size;
    row->countedSize = row->size;
    /* The prefix before the edit remains valid, even when appending to a
       very long line that consists entirely of indentation. */
    if (changedAt <= row->firstNonblank)
        row->firstNonblank = changedAt + (int)strspn(row->chars + changedAt, " \t");
    int candidate = markdownDetailsOpening(row->chars + row->firstNonblank);
    buffer->mdDetailsCandidates += candidate - row->detailsCandidate;
    row->detailsCandidate = candidate;
}

static void editorUndoFreeTransaction(undoTransaction *t) {
    while (t->changes) {
        undoChange *c = t->changes;
        t->changes = c->next; free(c);
    }
    free(t);
}

static void editorUndoClear(void) {
    if (E.undoCurrent) editorUndoFreeTransaction(E.undoCurrent);
    while (E.undoHistory) {
        undoTransaction *t = E.undoHistory;
        E.undoHistory = t->next; editorUndoFreeTransaction(t);
    }
    E.undoCurrent = NULL; E.undoCount = E.undoBytes = 0; E.undoBlocked = 0;
}

static void editorUndoEvict(void) {
    undoTransaction **link = &E.undoHistory;
    if (!*link) return;
    while ((*link)->next) link = &(*link)->next;
    undoTransaction *t = *link; *link = NULL;
    E.undoBytes -= t->cost; E.undoCount--;
    editorUndoFreeTransaction(t);
}

static void editorUndoCommit(void) {
    if (E.undoCurrent) {
        E.undoCurrent->next = E.undoHistory;
        E.undoHistory = E.undoCurrent;
        E.undoCurrent = NULL; E.undoCount++;
    }
    while (E.undoCount > UNDO_MAX_OPERATIONS) editorUndoEvict();
    E.undoBlocked = 0;
}

static void editorUndoOverflow(void) {
    editorUndoClear(); E.undoBlocked = 1;
    editorSetStatusMessage(" Undo limit reached; history cleared for safety");
}

static void editorUndoRecord(int kind, size_t pos, const char *data, size_t len, int eol) {
    if (undoRecording != activeBuffer || E.undoBlocked) return;
    undoTransaction *t = E.undoCurrent;
    if (t && kind == UNDO_ROW_RESTORE && t->changes && t->changes->pos == pos &&
        (t->changes->kind == UNDO_ROW_RESTORE || t->changes->kind == UNDO_ROW_REMOVE)) return;
    if (!t) {
        uint64_t previous = E.undoRevision;
        E.undoRevision = ++E.undoNextRevision;
        if (UNDO_MAX_OPERATIONS == 0 || UNDO_MAX_BYTES < sizeof(*t)) { editorUndoOverflow(); return; }
        while (E.undoHistory && E.undoBytes > UNDO_MAX_BYTES - sizeof(*t)) editorUndoEvict();
        t = calloc(1, sizeof(*t));
        if (!t) { editorUndoOverflow(); return; }
        t->revision = previous; t->cx = E.undoStartX; t->cy = E.undoStartY; t->hexPos = E.undoStartHex;
        t->cost = sizeof(*t); E.undoBytes += t->cost; E.undoCurrent = t;
    }
    if(kind==UNDO_TEXT_REMOVE && t->changes && t->changes->kind==kind && t->changes->pos==pos &&
       (size_t)t->changes->eol+t->changes->len==(size_t)eol && len<=SIZE_MAX-t->changes->len){t->changes->len+=len;return;}
    size_t payload=(kind==UNDO_ROW_REMOVE||kind==UNDO_TEXT_REMOVE||kind==UNDO_EOL||kind==UNDO_JOIN_SPLIT||kind==UNDO_SPLIT_MERGE)?0:len;
    if (payload > UNDO_MAX_BYTES || sizeof(undoChange) > UNDO_MAX_BYTES - payload ||
        t->cost > UNDO_MAX_BYTES - payload - sizeof(undoChange)) { editorUndoOverflow(); return; }
    size_t cost = sizeof(undoChange) + payload;
    while (E.undoHistory && E.undoBytes > UNDO_MAX_BYTES - cost) editorUndoEvict();
    undoChange *c = malloc(cost);
    if (!c) { editorUndoOverflow(); return; }
    c->kind = kind; c->pos = pos; c->len = len; c->eol = eol;
    if (payload) memcpy(c->data, data, payload);
    c->next = t->changes; t->changes = c;
    t->cost += cost; E.undoBytes += cost;
}

#define MD_JUMP_MAX 100
typedef struct { uint64_t id, revision; int y,x,top,left; size_t hexPos,hexTop; int hex; int wrapTop,wrapWidth,wrapRendered,wrapImage; } mdJump;
static mdJump mdJumps[MD_JUMP_MAX];
static size_t mdJumpCount;
static void editorNavigationForget(void){
    size_t used=0;for(size_t i=0;i<mdJumpCount;i++)if(mdJumps[i].id!=E.navigationId)mdJumps[used++]=mdJumps[i];
    mdJumpCount=used;E.mdFootBackValid=0;
}
/* Navigation locations are transformed independently of undo history. */
static int mdEditRow(int *y,int at,int removed,int added){
    if(*y<at)return 1;
    if(*y-at<removed)return 0;
    *y+=added-removed;return 1;
}
static int mdEditColumn(int *x,int at,int removed,int added){
    if(*x<at)return 1;
    if(*x-at<removed)return 0;
    *x+=added-removed;return 1;
}
/* Document change observers. These never modify the text buffer. */
static void markdownPaintRowsChanged(editorConfig *buffer,int at,int removed,int added){
    size_t tracked=0;
    for(size_t i=0;i<buffer->mdPaintCount;i++){
        int row=buffer->mdPaintRows[i];
        if(mdEditRow(&row,at,removed,added))buffer->mdPaintRows[tracked++]=row;
    }
    buffer->mdPaintCount=tracked;
}
static void markdownTableRowsChanged(editorConfig *buffer,int at,int removed,int added){
    for(unsigned i=0;i<MD_TABLE_CACHE_SLOTS;i++){
        markdownTableMetrics *m=&buffer->mdTables[i];if(!m->valid)continue;
        if(at+removed<m->first){m->first+=added-removed;m->end+=added-removed;}
        else if(at<=m->end)m->valid=0;
    }
}
static void navigationRowsChanged(editorConfig *buffer,int at,int removed,int added){
    size_t used=0;
    for(size_t i=0;i<mdJumpCount;i++){
        mdJump j=mdJumps[i];
        if(j.id==buffer->navigationId&&!j.hex){
            if(!mdEditRow(&j.y,at,removed,added))continue;
            if(!mdEditRow(&j.top,at,removed,added)){j.top=at;j.wrapTop=0;}
        }
        mdJumps[used++]=j;
    }
    mdJumpCount=used;
    if(buffer->mdFootBackValid&&!mdEditRow(&buffer->mdFootBackY,at,removed,added))buffer->mdFootBackValid=0;
}
static void markdownFoldRowsChanged(editorConfig *buffer,int at,int removed,int added){
    buffer->mdOutlineIndexValid=0;
    size_t used=0;
    for(size_t i=0;i<buffer->mdHeadingCount;i++){
        markdownHeadingFold h=buffer->mdHeadings[i];
        if(!mdEditRow(&h.row,at,removed,added))continue;
        buffer->mdHeadings[used++]=h;
    }
    buffer->mdHeadingCount=used;
}
static void navigationInlineChanged(editorConfig *buffer,int y,int at,int removed,int added){
    size_t used=0;
    for(size_t i=0;i<mdJumpCount;i++){
        mdJump j=mdJumps[i];
        if(j.id==buffer->navigationId&&!j.hex&&j.y==y&&!mdEditColumn(&j.x,at,removed,added))continue;
        mdJumps[used++]=j;
    }
    mdJumpCount=used;
    if(buffer->mdFootBackValid&&buffer->mdFootBackY==y&&!mdEditColumn(&buffer->mdFootBackX,at,removed,added))buffer->mdFootBackValid=0;
}
/* Relocate surviving text before the primitive deletion can invalidate it. */
static void navigationRelocate(editorConfig *buffer,int from,int at,int to,int base){
    for(size_t i=0;i<mdJumpCount;i++){
        mdJump *j=&mdJumps[i];if(j->id==buffer->navigationId&&!j->hex&&j->y==from&&j->x>=at){j->y=to;j->x=base+(j->x-at);}
    }
    if(buffer->mdFootBackValid&&buffer->mdFootBackY==from&&buffer->mdFootBackX>=at){buffer->mdFootBackY=to;buffer->mdFootBackX=base+(buffer->mdFootBackX-at);}
}
static void documentRowsChanged(editorConfig *buffer,int at,int removed,int added){
    markdownPaintRowsChanged(buffer,at,removed,added);
    markdownTableRowsChanged(buffer,at,removed,added);
    navigationRowsChanged(buffer,at,removed,added);
    markdownFoldRowsChanged(buffer,at,removed,added);
}
static void editorUndoRow(erow *row, int kind) {
    editorUndoRecord(kind, (size_t)(row - E.row), row->chars, (size_t)row->size, row->eol);
}

static void editorMarkdownFoldInvalidate(void) {
    if (E.mdHiddenCount) { screenChanged = 1; E.syntaxPaintDirty=1; }
    E.mdHeadingCount = E.mdHiddenCount = E.mdDetailCount = 0;
    E.mdHeadingValid = 0;
    E.mdOutlineIndexValid=0;
}


static void editorSetRowEol(erow *row, int eol) {
    if (!E.loadingRows && row->eol != eol) editorUndoRecord(UNDO_EOL,(size_t)(row-E.row),NULL,0,row->eol);
    row->eol = eol;
    bufferAccountRow(activeBuffer, row, row->size);
}

/* Rendering dirtiness is distinct from a document revision. */
static void rendererMarkRows(editorConfig *buffer,int y,int structural){
    if(y<0)y=0;
    int end=structural?INT_MAX:y+1;
    if(!buffer->paintDirtyValid){buffer->paintDirtyFrom=y;buffer->paintDirtyTo=end;buffer->paintDirtyValid=1;}
    else {if(y<buffer->paintDirtyFrom)buffer->paintDirtyFrom=y;if(end>buffer->paintDirtyTo)buffer->paintDirtyTo=end;}
}

static void editorMarkdownResetCheckpoints(markdownRowPaint *paint) {
    paint->checkpointCount = 0;
    paint->checkpointComplete = 0;
    paint->checkpointTail = (markdownCheckpoint){.previous = -1};
}
static void editorMarkdownResetImage(markdownRowPaint *paint) {
    free(paint->image);
    paint->image = NULL;
    paint->imageChecked = 0;
}
static void editorMarkDisplay(int y,int structural){rendererMarkRows(activeBuffer,y,structural);}
static void markdownInvalidateFoldView(editorConfig *buffer){
    if(buffer->mdHiddenCount){if(buffer==activeBuffer)screenChanged=1;buffer->syntaxPaintDirty=1;}
    buffer->mdHiddenCount=0;buffer->mdHeadingValid=0;buffer->mdOutlineIndexValid=0;
}
static void navigationAdvanceRevision(editorConfig *buffer){
    for(size_t i=0;i<mdJumpCount;i++)if(mdJumps[i].id==buffer->navigationId&&!mdJumps[i].hex)mdJumps[i].revision=buffer->mdRevision;
    if(buffer->mdFootBackValid)buffer->mdFootBackRevision=buffer->mdRevision;
}
static void markdownInvalidateRowLayout(editorConfig *buffer,int y,int column){
    for(unsigned i=0;i<MD_TABLE_CACHE_SLOTS;i++){
        markdownTableMetrics *m=&buffer->mdTables[i];if(!m->valid)continue;
        if(y>=m->first-1 && y<=m->end)m->valid=0;
        else m->revision=buffer->mdRevision;
    }
    if(y>=0&&y<buffer->numrows)editorWrapInvalidateRow(buffer,y,column);
    if(y>=0&&y<buffer->numrows&&buffer->row[y].mdPaint) {
        markdownRowPaint *paint = buffer->row[y].mdPaint;
        editorMarkdownResetCheckpoints(paint);
        /* A new path can have exactly the same byte range as the old one. */
        if (column < paint->imageTo) editorMarkdownResetImage(paint);
    }
}
static void documentInvalidate(editorConfig *buffer,int y,int structural,int column){
    markdownInvalidateFoldView(buffer);
    buffer->mdRevision++;
    if (buffer->syntaxLanguage==SYNTAX_HTML && buffer->htmlPreview) {
        if (structural) buffer->htmlPreview->sourceRows=-1;
        buffer->htmlRenderAt=buffer->mode==MODE_INSERT && !structural ? editorNowMs()+HTML_EDIT_PREVIEW_DELAY_MS : 0;
    }
    navigationAdvanceRevision(buffer);
    markdownInvalidateRowLayout(buffer,y,column);
    rendererMarkRows(buffer,y,structural);
}

/* Text mutation boundary: pre-edit observers consume borrowed data immediately.
 * Syntax and undo retain their active-buffer adapters in this single C file. */
typedef enum { CHANGE_INLINE, CHANGE_INSERT_ROW, CHANGE_DELETE_ROW } editorChangeKind;
typedef struct editorChange {
    editorChangeKind kind;
    int row,column;
    int rows; /* Complete rows in a structural edit. Byte counts omit their line breaks. */
    const char *removed,*inserted;
    int removedLen,insertedLen;
    int undoKind; /* -1 for undo replay */
} editorChange;
/* Undo and parser adapters keep their original algorithms and transaction rules. */
static void undoBeforeTextChange(const editorChange *change){
    int y=change->row,x=change->column;
    switch(change->undoKind){
    case UNDO_ROW_REMOVE:editorUndoRecord(UNDO_ROW_REMOVE,(size_t)y,NULL,(size_t)change->rows,0);break;
    case UNDO_ROW_INSERT:case UNDO_ROW_RESTORE:editorUndoRow(&E.row[y],change->undoKind);break;
    case UNDO_TEXT_REMOVE:editorUndoRecord(UNDO_TEXT_REMOVE,(size_t)y,NULL,(size_t)change->insertedLen,x);break;
    case UNDO_TEXT_INSERT:editorUndoRecord(UNDO_TEXT_INSERT,(size_t)y,change->removed,(size_t)change->removedLen,x);break;
    case UNDO_BYTE_RESTORE:editorUndoRecord(UNDO_BYTE_RESTORE,(size_t)y,change->removed,1,x);break;
    case UNDO_INLINE_REPLACE:
        if(change->removedLen)editorUndoRecord(UNDO_TEXT_INSERT,(size_t)y,change->removed,(size_t)change->removedLen,x);
        if(change->insertedLen)editorUndoRecord(UNDO_TEXT_REMOVE,(size_t)y,NULL,(size_t)change->insertedLen,x);
        break;
    default:break;
    }
}
/* Keep cached code colors in source-byte coordinates until a new tree is ready. */
static void editorCodeColorsEdit(erow *row, int x, int removed, int added) {
    if (E.syntaxLanguage == SYNTAX_MARKDOWN || !row->hl) return;
    int suffix = row->size - x - removed;
    size_t size = (size_t)x + (size_t)added + (size_t)suffix;
    if (row->hlSize != row->size || size > SYNTAX_MAX_BYTES) {
        if (row->hlSize > x) row->hlSize = x;
        return;
    }
    if (size > row->hlCapacity) {
        row->hlCapacity = editorGrowCapacity(row->hlCapacity, size);
        row->hl = xrealloc(row->hl, row->hlCapacity);
    }
    if (added != removed)
        memmove(row->hl + x + added, row->hl + x + removed, (size_t)suffix);
    if (added) memset(row->hl + x, HL_NORMAL, (size_t)added);
    row->hlSize = (int)size;
}

static void syntaxBeforeTextChange(const editorChange *change){
    if(!E.parser)return;
    int y=change->row,x=change->column,removed=change->removedLen,added=change->insertedLen;
    if(change->kind!=CHANGE_INLINE) {
        uint32_t deleted = change->kind == CHANGE_DELETE_ROW ? (uint32_t)change->rows : 0;
        uint32_t inserted = change->kind == CHANGE_INSERT_ROW ? (uint32_t)change->rows : 0;
        editorSyntaxBeforeEdit(y, 0, (uint32_t)removed + deleted, (uint32_t)added + inserted,
            (TSPoint){(uint32_t)y + deleted, 0}, (TSPoint){(uint32_t)y + inserted, 0});
    } else {
        editorCodeColorsEdit(&E.row[y], x, removed, added);
        editorSyntaxBeforeEdit(y,x,(uint32_t)removed,(uint32_t)added,
            (TSPoint){(uint32_t)y,(uint32_t)x+(uint32_t)removed},(TSPoint){(uint32_t)y,(uint32_t)x+(uint32_t)added});
    }
}
/* A very narrow fast path: plain short body lines, no delimiters or
 * indentation changes. Reuse indexes only after the parser confirms there
 * was no structural change. All ambiguous edits use full invalidation. */
static int markdownPlainWords(const char *s,int n){
    for(int i=0;i<n;){int cp,k=utf8Decode(s+i,n-i,&cp);if(k<=0||cp<0||!(cp==' '||iswalnum((wint_t)cp)))return 0;i+=k;}
    return 1;
}
static int documentPlainEdit(const editorChange *c){
    if(E.syntaxLanguage!=SYNTAX_MARKDOWN||!E.syntaxTree||!E.parser||c->kind!=CHANGE_INLINE||c->row<0||c->row>=E.numrows||c->column<1)return 0;
    erow *r=&E.row[c->row];if(r->size>1024||r->size<1||r->chars[0]==' '||r->size-c->removedLen+c->insertedLen<1)return 0;
    if(c->column>r->size||c->removedLen>r->size-c->column||
       (c->column<r->size&&((unsigned char)r->chars[c->column]&0xc0u)==0x80u)||
       (c->column+c->removedLen<r->size&&((unsigned char)r->chars[c->column+c->removedLen]&0xc0u)==0x80u))return 0;
    if(!markdownPlainWords(r->chars,r->size)||!markdownPlainWords(c->inserted,c->insertedLen))return 0;
    /* A Setext heading is plain text: never treat one as body. */
    if(c->row+1<E.numrows){const char *next=E.row[c->row+1].chars;next+=strspn(next," \t");if(*next=='='||*next=='-')return 0;}
    return 1;
}
static void editorChangeBegin(const editorChange *change){
    if(E.loadingRows)return;
    if(documentPlainEdit(change)&&(E.mdStableCandidate||!E.syntaxParseDirty)){
        if(!E.mdStableCandidate){E.mdStableCandidate=1;E.mdStableBase=E.mdRevision;E.mdStableHeadings=E.mdHeadingValid&&E.mdHeadingRevision==E.mdRevision;}
    }else E.mdStableCandidate=0;
    int keepMath=change->undoKind==UNDO_BYTE_RESTORE&&!E.parser&&E.mdMathReady&&E.mdMathRevision==E.mdRevision;
    int y=change->row,structural=change->kind!=CHANGE_INLINE;
    if(structural)documentRowsChanged(activeBuffer,y,
        change->kind==CHANGE_DELETE_ROW ? change->rows : 0,
        change->kind==CHANGE_INSERT_ROW ? change->rows : 0);
    else if(change->undoKind!=UNDO_BYTE_RESTORE) navigationInlineChanged(activeBuffer,y,change->column,change->removedLen,change->insertedLen);
    if(structural)documentInvalidate(activeBuffer,y,1,0);
    undoBeforeTextChange(change);
    syntaxBeforeTextChange(change);
    if(!structural)documentInvalidate(activeBuffer,y,0,change->column);
    if(keepMath)E.mdMathRevision=E.mdRevision;
}
static size_t bufferPrintableAsciiPrefix(const char *s, size_t n) {
    const uint64_t high=UINT64_C(0x8080808080808080);
    const uint64_t spaces=UINT64_C(0x2020202020202020);
    const uint64_t ones=UINT64_C(0x0101010101010101);
    size_t used=0;
    while(n-used>=sizeof(uint64_t)){
        uint64_t word;
        memcpy(&word,s+used,sizeof(word));
        /* Isolate each byte's tests for high bits, controls and DEL. */
        if((word&high)||(((word|high)-spaces)&high)!=high||((word+ones)&high))break;
        used+=sizeof(word);
    }
    while(used<n&&(unsigned char)s[used]>=32&&(unsigned char)s[used]<127)used++;
    return used;
}

/* Row bookkeeping has no navigation, undo or layout side effects. */
static void bufferUpdateRow(editorConfig *buffer, erow *row) {
    row->wrapStamp=0;
    bufferAccountRow(buffer, row, 0);
    editorColumnsInvalidate(row, 0);
    if (row->size > (INT_MAX - 1) / TAB_STOP) {
        errno = EOVERFLOW;
        die("渲染行过长");
    }
    buffer->syntaxDirty = 1;
    buffer->encodingCounts[row->encoding]--;
    row->encoding = ENCODING_ASCII;
    row->simpleAscii = 1;
    row->nonPrintable=row->multibyte=0;
    for (int j = 0; j < row->size;) {
        unsigned char ch = (unsigned char)row->chars[j];
        if (ch >= 32 && ch < 127) { j+=(int)bufferPrintableAsciiPrefix(row->chars+j,(size_t)(row->size-j)); continue; }
        row->simpleAscii = 0;
        int cp;
        int n = utf8Decode(row->chars + j, row->size - j, &cp);
        row->nonPrintable+=(size_t)n;
        if (cp < 0) row->encoding = ENCODING_INVALID;
        else if (n > 1) {row->multibyte++;if(row->encoding==ENCODING_ASCII)row->encoding=ENCODING_UTF8;}
        j += n;
    }
    buffer->encodingCounts[row->encoding]++;
}

/* Only use local accounting for valid UTF-8 and edits on codepoint boundaries.
 * Invalid data or partial sequences fall back to the authoritative full scan. */
static int bufferScanValidText(const char *s, size_t n, int requireText,
                               size_t *nonPrintable, size_t *multibyte) {
    size_t controls = 0, unicode = 0;
    for (size_t i = 0; i < n;) {
        unsigned char c = (unsigned char)s[i];
        if (c >= 32 && c < 127) { i+=bufferPrintableAsciiPrefix(s+i,n-i); continue; }
        int cp, k = utf8Decode(s + i, n - i > 4 ? 4 : (int)(n - i), &cp);
        if (cp < 0 || (requireText && ((cp < 32 && cp != '\t' && cp != '\n' && cp != '\r') ||
                                      (cp >= 127 && cp <= 159)))) return 0;
        controls += (size_t)k;
        unicode += k > 1;
        i += (size_t)k;
    }
    *nonPrintable = controls;
    *multibyte = unicode;
    return 1;
}
static int bufferEncodingSlice(const char *s,int n,size_t *nonPrintable,size_t *multibyte){
    return bufferScanValidText(s, (size_t)n, 0, nonPrintable, multibyte);
}
static int bufferEncodingBoundary(const erow *r,int at){return at==0||at==r->size||((unsigned char)r->chars[at]&0xc0)!=0x80;}
static void bufferEncodingDelta(erow *r,size_t removedNP,size_t removedMB,size_t addedNP,size_t addedMB){
    E.encodingCounts[r->encoding]--;r->nonPrintable=r->nonPrintable-removedNP+addedNP;r->multibyte=r->multibyte-removedMB+addedMB;
    r->simpleAscii=!r->nonPrintable;r->encoding=r->multibyte?ENCODING_UTF8:ENCODING_ASCII;E.encodingCounts[r->encoding]++;E.syntaxDirty=1;
}
typedef struct textRowMetrics { size_t nonPrintable, multibyte; } textRowMetrics;

/* Reserve a contiguous gap, then initialize its rows in order. */
static void editorMakeRowGap(int at, int count, size_t bytes) {
    size_t required = (size_t)E.numrows + (size_t)count;
    if (bytes >= INT_MAX || required >= INT_MAX || required > SIZE_MAX / sizeof(erow)) {
        errno = EOVERFLOW;
        die("文件过大");
    }
    editorChangeBegin(&(editorChange){.kind=CHANGE_INSERT_ROW,.row=at,.rows=count,
        .insertedLen=(int)bytes,.undoKind=UNDO_ROW_REMOVE});
    if (required > E.rowCapacity) {
        E.rowCapacity = editorGrowCapacity(E.rowCapacity, required);
        if (E.rowCapacity > SIZE_MAX / sizeof(erow)) E.rowCapacity = required;
        E.row = xrealloc(E.row, sizeof(erow) * E.rowCapacity);
    }
    if (at < E.numrows)
        memmove(&E.row[at + count], &E.row[at], sizeof(erow) * (size_t)(E.numrows - at));
}

static void editorInitRow(int at, const char *s, size_t len, int eol, const textRowMetrics *metrics) {
    erow *row = &E.row[at];
    *row = (erow){.size = (int)len, .capacity = len + 1, .eol = eol, .encoding = ENCODING_ASCII};
    row->chars = xmalloc(len + 1);
    memcpy(row->chars, s, len);
    row->chars[len] = '\0';

    if (metrics) {
        row->nonPrintable = metrics->nonPrintable;
        row->multibyte = metrics->multibyte;
        row->simpleAscii = !row->nonPrintable;
        row->encoding = row->multibyte ? ENCODING_UTF8 : ENCODING_ASCII;
        E.encodingCounts[row->encoding]++;
        bufferAccountRow(activeBuffer, row, 0);
        E.syntaxDirty = 1;
    } else {
        E.encodingCounts[ENCODING_ASCII]++;
        bufferUpdateRow(activeBuffer, row);
    }

    E.numrows++;
    E.syntaxBytes++;
}

static void editorInsertRowWithMetrics(int at, const char *s, size_t len, int eol,
                                       const textRowMetrics *metrics) {
    if (at < 0 || at > E.numrows) return;
    editorMakeRowGap(at, 1, len);
    editorInitRow(at, s, len, eol, metrics);
}

static void editorInsertRow(int at, const char *s, size_t len) {
    editorInsertRowWithMetrics(at, s, len, EOL_NONE, NULL);
}

static void editorFreeRowHighlights(erow *row) {
    row->wrapStamp=0;
    free(row->hl);
    row->hl = NULL;
    row->hlCapacity = 0;
    row->hlSize = 0;
    if (row->mdPaint) {
        free(row->mdPaint->old);
        free(row->mdPaint->next);
        free(row->mdPaint->attrs);
        free(row->mdPaint->layout);
        free(row->mdPaint->checkpoints);
        free(row->mdPaint->image);
        if (row->mdPaint->tableWrap) {
            free(row->mdPaint->tableWrap->spans);
            free(row->mdPaint->tableWrap);
        }
        free(row->mdPaint);
        row->mdPaint = NULL;
    }
}

static void editorFreeRow(erow *row) {
    free(row->chars);
    editorFreeRowHighlights(row);
    free(row->columns);
}

static void bufferRemoveRows(int at, int count) {
    for (int y = at; y < at + count; y++) {
        E.textBytes -= E.row[y].countedBytes;
        E.mdDetailsCandidates -= E.row[y].detailsCandidate;
        E.syntaxBytes -= (size_t)E.row[y].countedSize + 1;
        E.encodingCounts[E.row[y].encoding]--;
        editorFreeRow(&E.row[y]);
    }
    E.numrows -= count;
    if (at < E.numrows)
        memmove(E.row + at, E.row + at + count, (size_t)(E.numrows - at) * sizeof(erow));
    E.syntaxDirty = 1;
    E.dirty = 1;
}

static void editorDelRow(int at) {
    if (at < 0 || at >= E.numrows) return;
    editorChangeBegin(&(editorChange){.kind=CHANGE_DELETE_ROW,.row=at,.rows=1,
        .removed=E.row[at].chars,.removedLen=E.row[at].size,.undoKind=UNDO_ROW_INSERT});
    bufferRemoveRows(at, 1);
}

static void editorRowInsertChar(erow *row, int at, const char *bytes, int n) {
    if (at < 0 || at > row->size) at = row->size;
    if (n > (INT_MAX - 1) / TAB_STOP - row->size) {
        errno = EOVERFLOW;
        die("行过长");
    }
    editorChangeBegin(&(editorChange){.kind=CHANGE_INLINE,.row=(int)(row-E.row),.column=at,
        .inserted=bytes,.insertedLen=n,.undoKind=UNDO_TEXT_REMOVE});
    size_t np=0,mb=0;
    int local=row->encoding!=ENCODING_INVALID&&bufferEncodingBoundary(row,at)&&bufferEncodingSlice(bytes,n,&np,&mb);
    int appendPrintable=local&&!np&&at==row->size;
    if (!appendPrintable) editorColumnsInvalidate(row, at);
    editorReserveChars(row, (size_t)row->size + (size_t)n + 1);
    memmove(row->chars + at + n, row->chars + at, (size_t)(row->size - at + 1));
    memcpy(row->chars + at, bytes, (size_t)n);
    row->size += n;
    bufferAccountRow(activeBuffer, row, at);
    if(local)bufferEncodingDelta(row,0,0,np,mb);
    else bufferUpdateRow(activeBuffer,row);
}

static void editorRowAppendString(erow *row, const char *s, size_t len) {
    if (len > (size_t)(INT_MAX - 1 - row->size)) {
        errno = EOVERFLOW;
        die("行过长");
    }
    editorChangeBegin(&(editorChange){.kind=CHANGE_INLINE,.row=(int)(row-E.row),.column=row->size,
        .inserted=s,.insertedLen=(int)len,.undoKind=UNDO_ROW_RESTORE});
    editorReserveChars(row, (size_t)row->size + len + 1);
    memcpy(&row->chars[row->size], s, len);
    row->size += (int)len;
    row->chars[row->size] = '\0';
    bufferUpdateRow(activeBuffer,row);
    E.dirty = 1;
}

static void editorRowDelChar(erow *row, int at) {
    if (at < 0 || at >= row->size) return;
    int width, cp;
    int n = utf8Unit(row->chars + at, row->size - at, editorRowCxToRx(row, at), &width, &cp);
    editorChangeBegin(&(editorChange){.kind=CHANGE_INLINE,.row=(int)(row-E.row),.column=at,
        .removed=row->chars+at,.removedLen=n,.undoKind=UNDO_TEXT_INSERT});
    size_t np=0,mb=0;
    int local=row->encoding!=ENCODING_INVALID&&bufferEncodingBoundary(row,at)&&bufferEncodingBoundary(row,at+n)&&bufferEncodingSlice(row->chars+at,n,&np,&mb);
    editorColumnsInvalidate(row,at);
    memmove(row->chars + at, row->chars + at + n, (size_t)(row->size - at - n + 1));
    row->size -= n;
    bufferAccountRow(activeBuffer, row, at);
    if(local)bufferEncodingDelta(row,np,mb,0,0);
    else bufferUpdateRow(activeBuffer,row);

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
    int syntaxAware = autoPair && E.parser && E.syntaxLanguage != SYNTAX_MARKDOWN &&
                      E.syntaxLanguage != SYNTAX_MAKE && c < 128 && strchr("()[]{}\"'", c) != NULL;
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
        editorUndoRecord(UNDO_JOIN_SPLIT,(size_t)E.cy,NULL,(size_t)E.cx,eol);
        editorConfig *recording=undoRecording;undoRecording=NULL;
        editorInsertRow(E.cy + 1, &row->chars[E.cx], (size_t)(row->size - E.cx));
        editorSetRowEol(&E.row[E.cy + 1], eol);
        row = &E.row[E.cy];
        editorSetRowEol(row, E.eol);
        navigationRelocate(activeBuffer,E.cy,E.cx,E.cy+1,0);
        editorChangeBegin(&(editorChange){.kind=CHANGE_INLINE,.row=E.cy,.column=E.cx,
            .removed=row->chars+E.cx,.removedLen=row->size-E.cx,.undoKind=UNDO_ROW_RESTORE});
        row->size = E.cx;
        row->chars[row->size] = '\0';
        bufferUpdateRow(activeBuffer,row);
        undoRecording=recording;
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

static int editorMarkdownProseRow(int y) {
    if (E.syntaxLanguage!=SYNTAX_MARKDOWN || E.hexView || y<0 || y>=E.numrows) return 0;
    if (E.parser) {
        editorSyntaxParse();
        if (!E.syntaxTree) return 0;
        TSPoint a={(uint32_t)y,0}, b={(uint32_t)y,(uint32_t)E.row[y].size};
        a.column=(uint32_t)E.row[y].firstNonblank;
        while(a.column<b.column && E.row[y].chars[a.column]=='>') {a.column++;a.column+=(uint32_t)strspn(E.row[y].chars+a.column," \t");}
        if (a.column>b.column) a.column=b.column;
        if (a.column<b.column) b.column=a.column+1;
        for (TSNode n=ts_node_descendant_for_point_range(ts_tree_root_node(E.syntaxTree),a,b); !ts_node_is_null(n); n=ts_node_parent(n)) {
            const char *t=ts_node_type(n);
            if (!strcmp(t,"fenced_code_block") || !strcmp(t,"indented_code_block") || !strcmp(t,"html_block")) return 0;
        }
        return 1;
    }
    /* Without a parser use a conservative bounded fence scan. */
    if (E.textBytes>SYNTAX_MAX_BYTES) return 0;
    char fence=0; int fenceLen=0;
    for (int i=0;i<=y;i++) {
        const char *p=E.row[i].chars; size_t lead=strspn(p," "); p+=lead;
        if (lead<=3 && (*p=='`'||*p=='~')) {
            int n=0; while(p[n]==*p)n++;
            if(n>=3) { if (!fence) {fence=*p;fenceLen=n;} else if(fence==*p && n>=fenceLen && !p[n+strspn(p+n," \t")]) { if(i==y)return 0; fence=0; } }
        }
        if (i==y && (fence || lead>=4)) return 0;
    }
    return 1;
}

typedef struct markdownListPrefix {int marker, after, task; unsigned number; char delim;} markdownListPrefix;
static int editorMarkdownListPrefix(erow *row, markdownListPrefix *m) {
    int x=row->firstNonblank; const char *p=row->chars;
    /* Also support list items nested in block quotes. */
    while(x<row->size && p[x]=='>') {x++;while(x<row->size&&(p[x]==' '||p[x]=='\t'))x++;}
    *m=(markdownListPrefix){.marker=x,.task=-1};
    if(x>=row->size)return 0;
    if(strchr("-+*",p[x])) m->delim=p[x++];
    else {int start=x; while(x<row->size && x-start<9 && p[x]>='0'&&p[x]<='9') m->number=m->number*10+(unsigned)(p[x++]-'0');
        if(x==start || x>=row->size || (p[x]!='.'&&p[x]!=')'))return 0; m->delim=p[x++];}
    if(x>=row->size || (p[x]!=' '&&p[x]!='\t'))return 0;
    while(x<row->size && (p[x]==' '||p[x]=='\t'))x++;
    if(x+3<=row->size && p[x]=='[' && (p[x+1]==' '||p[x+1]=='x'||p[x+1]=='X') && p[x+2]==']' && (x+3==row->size||p[x+3]==' '||p[x+3]=='\t')) {
        m->task=x+1;x+=3;while(x<row->size&&(p[x]==' '||p[x]=='\t'))x++;
    }
    m->after=x;return 1;
}
static void editorMarkdownReplaceRow(int y,const char *text,size_t len) {
    erow *row=&E.row[y]; if(len==(size_t)row->size && !memcmp(row->chars,text,len))return;
    if(len>INT_MAX-1)return;
    /* Callers supply independent text. Retain common UTF-8-aligned prefix and
       suffix so navigation and undo see only the actually replaced range. */
    int a=0,b=row->size,c=(int)len;
    while(a<b&&a<c&&row->chars[a]==text[a])a++;
    while(a>0&&(!bufferEncodingBoundary(row,a)||(a<c&&((unsigned char)text[a]&0xc0)==0x80)))a--;
    while(b>a&&c>a&&row->chars[b-1]==text[c-1]){b--;c--;}
    while(b<row->size&&c<(int)len&&(!bufferEncodingBoundary(row,b)||((unsigned char)text[c]&0xc0)==0x80)){b++;c++;}
    editorChangeBegin(&(editorChange){.kind=CHANGE_INLINE,.row=y,.column=a,.removed=row->chars+a,
        .removedLen=b-a,.inserted=text+a,.insertedLen=c-a,.undoKind=UNDO_INLINE_REPLACE});
    editorReserveChars(row,len+1);memmove(row->chars+c,row->chars+b,(size_t)(row->size-b)+1);
    memcpy(row->chars+a,text+a,(size_t)(c-a));row->chars[len]=0;row->size=(int)len;
    bufferUpdateRow(activeBuffer,row);E.dirty=1;
}
static int editorMarkdownContinueList(void) {
    if(!editorMarkdownProseRow(E.cy))return 0;
    erow *row=&E.row[E.cy]; markdownListPrefix m;
    if(!editorMarkdownListPrefix(row,&m)||E.cx!=row->size)return 0;
    if(m.after==row->size) { /* Empty item: remove its marker, keep parent indentation. */
        char *prefix=xmalloc((size_t)m.marker+1);memcpy(prefix,row->chars,(size_t)m.marker);
        editorMarkdownReplaceRow(E.cy,prefix,(size_t)m.marker);free(prefix);E.cx=m.marker;return 1;
    }
    char suffix[40];int n;
    if(m.delim=='.'||m.delim==')') {if(m.number>=999999999u)return 0;n=snprintf(suffix,sizeof(suffix),"%u%c %s",m.number+1,m.delim,m.task>=0?"[ ] ":"");}
    else n=snprintf(suffix,sizeof(suffix),"%c %s",m.delim,m.task>=0?"[ ] ":"");
    if(n<=0||n>=(int)sizeof(suffix))return 0;
    char *prefix=xmalloc((size_t)m.marker+(size_t)n);memcpy(prefix,row->chars,(size_t)m.marker);memcpy(prefix+m.marker,suffix,(size_t)n);
    editorInsertNewline();
    if(E.cy==E.numrows)editorInsertRow(E.cy,"",0);
    editorRowInsertChar(&E.row[E.cy],0,prefix,m.marker+n);free(prefix);E.cx=m.marker+n;E.dirty=1;return 1;
}
static int editorMarkdownTaskAvailable(void) {
    if(E.syntaxLanguage!=SYNTAX_MARKDOWN||E.hexView||E.cy<0||E.cy>=E.numrows)return 0;
    markdownListPrefix m;
    return editorMarkdownListPrefix(&E.row[E.cy],&m)&&m.task>=0&&editorMarkdownProseRow(E.cy);
}
/* Equal-width printable ASCII replacement preserves navigation coordinates. */
static void bufferReplaceAsciiByte(int y,int x,char value){
    erow *r=&E.row[y]; if(x<0||x>=r->size||r->chars[x]==value)return;
    editorChangeBegin(&(editorChange){.kind=CHANGE_INLINE,.row=y,.column=x,.removed=r->chars+x,.removedLen=1,.inserted=&value,.insertedLen=1,.undoKind=UNDO_BYTE_RESTORE});
    r->chars[x]=value; E.syntaxDirty=1; E.dirty=1;
}
static int editorMarkdownToggleTask(void) {
    if(!editorMarkdownProseRow(E.cy))return 0;
    erow *row=&E.row[E.cy];markdownListPrefix m;
    if(!editorMarkdownListPrefix(row,&m)||m.task<0)return 0;
    bufferReplaceAsciiByte(E.cy,m.task,row->chars[m.task]==' '?'x':' ');return 1;
}
static void editorSmartNewline(void) {
    if (E.syntaxLanguage==SYNTAX_MARKDOWN && editorMarkdownContinueList()) return;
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
    int opens = before && strchr("{([", before);
    int closes = after && base >= TAB_STOP && strchr("})]", after);
    int code = (opens || closes) && E.syntaxLanguage == SYNTAX_C && E.parser && editorSyntaxContext() == 0;
    int extra = code && opens ? TAB_STOP : 0;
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
    if (code && !extra && closes) base -= TAB_STOP;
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
    editorChangeBegin(&(editorChange){.kind=CHANGE_INLINE,.row=(int)(row-E.row),.column=at,
        .removed=row->chars+at,.removedLen=1,.undoKind=UNDO_TEXT_INSERT});
    memmove(row->chars + at, row->chars + at + 1, (size_t)(row->size - at));
    row->size--;
    bufferAccountRow(activeBuffer, row, at);
    if (row->simpleAscii) E.syntaxDirty = 1;
    else bufferUpdateRow(activeBuffer,row);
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
        char left = row->chars[E.cx];
        char right = E.cx + 1 < row->size ? row->chars[E.cx + 1] : 0;
        int emptyPair = (left == '(' && right == ')') || (left == '[' && right == ']') || (left == '{' && right == '}');
        if (E.mode == MODE_INSERT && emptyPair &&
            editorFindBracketMate(E.cy, E.cx, &mate) &&
            mate.row == (uint32_t)E.cy && mate.column == (uint32_t)(E.cx + 1)) {
            editorRowDelBracket(row, E.cx + 1);
            editorRowDelBracket(row, E.cx);
        } else editorRowDelChar(row, E.cx);
        E.cx = editorRowBoundary(row, E.cx);
    } else {
        E.cx = E.row[E.cy - 1].size;
        /* An empty left row needs a different split path on undo; retain
           its established snapshot behavior. */
        editorConfig *recording=undoRecording;
        if(E.cx>0){editorUndoRecord(UNDO_SPLIT_MERGE,(size_t)(E.cy-1),NULL,(size_t)E.cx,E.row[E.cy-1].eol);undoRecording=NULL;}
        editorRowAppendString(&E.row[E.cy - 1], row->chars, (size_t)row->size);
        editorSetRowEol(&E.row[E.cy - 1], row->eol);
        navigationRelocate(activeBuffer,E.cy,0,E.cy-1,E.cx);
        editorDelRow(E.cy);
        undoRecording=recording;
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

static char *editorPathWithResolvedParent(const char *filename) {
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
    return path;
}

static char *editorNewFilePath(const char *filename) {
    char *path = editorPathWithResolvedParent(filename);
    if (!path) return NULL;
    struct stat st;
    if (lstat(path, &st) == 0) {
        free(path);
        errno = EEXIST;
        return NULL;
    }
    if (errno != ENOENT) {
        int saved_errno = errno;
        free(path);
        errno = saved_errno;
        return NULL;
    }
    return path;
}

static int editorSameFileContents(const struct stat *a, const struct stat *b) {
    if (a->st_dev != b->st_dev || a->st_ino != b->st_ino || a->st_size != b->st_size) return 0;
#if defined(__APPLE__)
    return a->st_mtimespec.tv_sec == b->st_mtimespec.tv_sec && a->st_mtimespec.tv_nsec == b->st_mtimespec.tv_nsec;
#else
    return a->st_mtim.tv_sec == b->st_mtim.tv_sec && a->st_mtim.tv_nsec == b->st_mtim.tv_nsec;
#endif
}

static int editorSameFile(const struct stat *a, const struct stat *b) {
    if (!editorSameFileContents(a, b)) return 0;
#if defined(__APPLE__)
    return a->st_ctimespec.tv_sec == b->st_ctimespec.tv_sec && a->st_ctimespec.tv_nsec == b->st_ctimespec.tv_nsec;
#else
    return a->st_ctim.tv_sec == b->st_ctim.tv_sec && a->st_ctim.tv_nsec == b->st_ctim.tv_nsec;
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

/* The editor owns the backing fd; it is never written through. */
/* --- Binary storage: cache, pieces, byte access and streaming save. --- */
static size_t hexTreeBytes(const hexNode *n){return n?n->bytes:0;}
static size_t hexTreeCount(const hexNode *n){return n?n->count:0;}
static void hexTreePull(hexNode *n){n->bytes=hexTreeBytes(n->left)+n->piece.length+hexTreeBytes(n->right);n->count=1+hexTreeCount(n->left)+hexTreeCount(n->right);}
static void hexPieceRelease(hexPiece *p){if(p->added==3&&!--p->edit->refs)free(p->edit);p->edit=NULL;}
static hexNode *hexTreeNew(hexStorage *h,hexPiece p){
    if(p.added==3)p.edit->refs++;
    hexNode *n=h->freeNodes;
    if(n){h->freeNodes=n->left;h->freeCount--;}else n=xmalloc(sizeof(*n));
    uint64_t z=(h->randomState+=UINT64_C(0x9e3779b97f4a7c15));
    z=(z^(z>>30))*UINT64_C(0xbf58476d1ce4e5b9);z=(z^(z>>27))*UINT64_C(0x94d049bb133111eb);
    *n=(hexNode){.piece=p,.priority=z^(z>>31)};hexTreePull(n);return n;
}
static void hexTreeFree(hexNode *n){if(n){hexTreeFree(n->left);hexTreeFree(n->right);hexPieceRelease(&n->piece);free(n);}}
/* Bounded recycling pool: no large retained slabs after mass deletion. */
static void hexNodeRecycle(hexStorage *h,hexNode *n){
    hexPieceRelease(&n->piece);
    if(h->freeCount>=256){free(n);return;}
    n->left=h->freeNodes;n->right=NULL;h->freeNodes=n;h->freeCount++;
}
static void hexTreeRecycle(hexStorage *h,hexNode *n){if(n){hexTreeRecycle(h,n->left);hexTreeRecycle(h,n->right);hexNodeRecycle(h,n);}}
static hexNode *hexTreeMerge(hexNode *a,hexNode *b){
    if(!a)return b;if(!b)return a;
    if(a->priority>=b->priority){a->right=hexTreeMerge(a->right,b);hexTreePull(a);return a;}
    b->left=hexTreeMerge(a,b->left);hexTreePull(b);return b;
}
static unsigned char hexPieceAddedByte(const hexPiece *p,size_t i){
    if(p->added==3)return p->edit->data[p->offset+i];
    return p->added==1?p->value:(unsigned char)(p->offset>>(8*i));
}
static int hexPieceCombine(hexPiece *a,const hexPiece *b){
    if(!a->added&&!b->added){if(a->offset+a->length!=b->offset)return 0;a->length+=b->length;return 1;}
    if(!a->added||!b->added)return 0;
    if(a->added==1&&b->added==1&&a->value==b->value){a->length+=b->length;return 1;}
    if(a->added==3&&b->added==3&&a->edit==b->edit&&a->offset+a->length==b->offset){a->length+=b->length;return 1;}
    if(a->length>HEX_EDIT_PAGE_SIZE||b->length>HEX_EDIT_PAGE_SIZE-a->length)return 0;
    size_t length=a->length+b->length;
    if(length<=sizeof(size_t)&&a->added!=3&&b->added!=3){
        size_t packed=0;for(size_t i=0;i<a->length;i++)packed|=(size_t)hexPieceAddedByte(a,i)<<(8*i);
        for(size_t i=0;i<b->length;i++)packed|=(size_t)hexPieceAddedByte(b,i)<<(8*(a->length+i));
        a->offset=packed;a->length=length;a->added=2;return 1;
    }
    /* Unique blocks can grow in place; shared split blocks are immutable. */
    if(a->added==3&&a->edit->refs==1&&a->offset+length<=a->edit->capacity){
        for(size_t i=0;i<b->length;i++)a->edit->data[a->offset+a->length+i]=hexPieceAddedByte(b,i);
        a->length=length;return 1;
    }
    size_t cap=16;while(cap<length)cap*=2;
    hexEditPage *page=xmalloc(sizeof(*page)+cap);page->refs=1;page->capacity=cap;
    for(size_t i=0;i<a->length;i++)page->data[i]=hexPieceAddedByte(a,i);
    for(size_t i=0;i<b->length;i++)page->data[a->length+i]=hexPieceAddedByte(b,i);
    a->edit=page;a->offset=0;a->length=length;a->added=3;return 1;
}
static void hexTreeSplit(hexStorage *h,hexNode *n,size_t at,hexNode **a,hexNode **b){
    if(!n){*a=*b=NULL;return;}
    size_t left=hexTreeBytes(n->left), end=left+n->piece.length;
    if(at<=left){hexNode *tail;hexTreeSplit(h,n->left,at,a,&tail);n->left=NULL;hexTreePull(n);*b=hexTreeMerge(tail,n);return;}
    if(at>=end){hexNode *head;hexTreeSplit(h,n->right,at-end,&head,b);n->right=NULL;hexTreePull(n);*a=hexTreeMerge(n,head);return;}
    /* Preserve the old node for one fragment; merge the freshly randomized
       other fragment through the ancestor path to preserve heap ordering. */
    size_t cut=at-left;hexPiece p=n->piece;p.length-=cut;if(!p.added||p.added==3)p.offset+=cut;else if(p.added==2)p.offset>>=8*cut;
    hexNode *right=n->right;n->piece.length=cut;n->right=NULL;hexTreePull(n);
    *a=n;*b=hexTreeMerge(hexTreeNew(h,p),right);
}
static hexNode *hexTreeEdge(hexNode *n,int right){if(!n)return NULL;while(right?n->right:n->left)n=right?n->right:n->left;return n;}
static hexNode *hexTreePopEdge(hexNode *n,int right,hexNode **out){
    hexNode **child=right?&n->right:&n->left;
    if(*child){*child=hexTreePopEdge(*child,right,out);hexTreePull(n);return n;}
    *out=n;return right?n->left:n->right;
}
static hexNode *hexTreeJoin(hexStorage *h,hexNode *a,hexNode *b){
    hexNode *x=hexTreeEdge(a,1),*y=hexTreeEdge(b,0);
    hexPiece combined;
    if(x&&y&&(combined=x->piece,hexPieceCombine(&combined,&y->piece))){
        a=hexTreePopEdge(a,1,&x);b=hexTreePopEdge(b,0,&y);
        if(x->piece.edit!=combined.edit)hexPieceRelease(&x->piece);
        x->piece=combined;hexNodeRecycle(h,y);x->left=x->right=NULL;hexTreePull(x);
        return hexTreeMerge(hexTreeMerge(a,x),b);
    }return hexTreeMerge(a,b);
}
static hexNode *hexTreeFind(hexNode *n,size_t *pos){
    while(n){size_t left=hexTreeBytes(n->left);if(*pos<left)n=n->left;else if(*pos-left<n->piece.length){*pos-=left;return n;}else{*pos-=left+n->piece.length;n=n->right;}}return NULL;
}
static size_t hexGlobalPages;
static uint64_t hexGlobalClock;
static void hexPageRelease(hexPage *p){if(p->data){free(p->data);hexGlobalPages--;}*p=(hexPage){0};}
static void hexCacheOldest(hexStorage *h,hexPage **victim){
    if(!h)return;
    for(size_t i=0;i<HEX_CACHE_PAGES;i++){hexPage *p=&h->pages[i];if(p->data&&(!*victim||p->used<(*victim)->used))*victim=p;}
}
static int hexCacheMakeRoom(void){
    if(hexGlobalPages<HEX_GLOBAL_CACHE_BYTES/HEX_PAGE_SIZE)return 1;
    hexPage *victim=NULL;
    for(size_t i=0;i<bufferCount;i++)if(buffers[i]&&buffers[i]!=activeBuffer)hexCacheOldest(buffers[i]->hexPaged,&victim);
    hexCacheOldest(E.hexPaged,&victim);
    if(!victim)return 0;hexPageRelease(victim);return 1;
}
static void editorHexStorageFree(void) {
    E.hexSearchJob.active=0;
    hexStorage *h = E.hexPaged;
    if (!h) return;
    close(h->fd);
    for (size_t i = 0; i < HEX_CACHE_PAGES; i++) hexPageRelease(&h->pages[i]);
    hexTreeFree(h->root); while(h->freeNodes){hexNode *n=h->freeNodes;h->freeNodes=n->left;free(n);} free(h); E.hexPaged = NULL;
}
static void editorHexStorageInit(int fd, const struct stat *st, size_t length) {
    editorHexStorageFree();
    hexStorage *h = xmalloc(sizeof(*h)); memset(h, 0, sizeof(*h));
    h->fd = fd; h->snapshot = *st; h->lastPage = HEX_CACHE_PAGES;
    if (length) h->root=hexTreeNew(h,(hexPiece){.length=length});
    h->count=hexTreeCount(h->root);
    E.hexPaged = h; E.hexLen = length;
}
static int editorHexStorageError(int error) {
    if (E.hexPaged && !E.hexPaged->failed) {
        E.hexPaged->failed = error ? error : EIO;
        editorSetStatusMessage(" HEX backing changed/unreadable; save/edit refused");
    }
    errno = E.hexPaged ? E.hexPaged->failed : error;
    return -1;
}
static int editorHexStorageValidate(void) {
    hexStorage *h = E.hexPaged;
    if (!h) return 0;
    if (h->failed) { errno=h->failed; return -1; }
    struct stat st;
    if (fstat(h->fd,&st)<0) return editorHexStorageError(errno);
    if (!editorSameFile(&h->snapshot,&st)) return editorHexStorageError(EAGAIN);
    return 0;
}
static hexPage *editorHexPage(size_t number) {
    hexStorage *h=E.hexPaged;
    if (h->failed) { errno=h->failed; return NULL; }
    if (h->lastPage<HEX_CACHE_PAGES) {
        hexPage *p=&h->pages[h->lastPage];
        if(p->data && p->length && p->number==number) {p->used=++hexGlobalClock;return p;}
    }
    size_t victim=0;
    for(size_t i=0;i<HEX_CACHE_PAGES;i++) {
        hexPage *p=&h->pages[i];
        if(p->data && p->length && p->number==number) {h->lastPage=i;p->used=++hexGlobalClock;return p;}
        if(!p->length || p->used<h->pages[victim].used) victim=i;
    }
    if(editorHexStorageValidate()<0)return NULL;
    size_t offset=number*(size_t)HEX_PAGE_SIZE;
    size_t size=(size_t)h->snapshot.st_size;
    if(offset>=size){editorHexStorageError(EIO);return NULL;}
    size_t length=size-offset; if(length>HEX_PAGE_SIZE)length=HEX_PAGE_SIZE;
    hexPage *p=&h->pages[victim];
    if(!p->data){if(!hexCacheMakeRoom()){errno=ENOMEM;return NULL;}p->data=xmalloc(HEX_PAGE_SIZE);hexGlobalPages++;}
    p->length=0;
    for(size_t done=0;done<length;) {
        ssize_t n=pread(h->fd,p->data+done,length-done,(off_t)(offset+done));
        if(n<0&&errno==EINTR)continue;
        if(n<=0){editorHexStorageError(n<0?errno:EIO);return NULL;}
        done+=(size_t)n;
    }
    if(editorHexStorageValidate()<0)return NULL;
    p->number=number;p->length=length;p->used=++hexGlobalClock;h->lastPage=victim;return p;
}

static int hexTreeReadRange(hexNode *node,size_t pos,unsigned char *out,size_t length){
    if(!length)return 0;
    if(!node||pos>node->bytes||length>node->bytes-pos)return editorHexStorageError(EIO);
    size_t left=hexTreeBytes(node->left);
    if(pos<left){size_t n=left-pos;if(n>length)n=length;
        if(hexTreeReadRange(node->left,pos,out,n)<0)return -1;pos+=n;out+=n;length-=n;if(!length)return 0;}
    size_t end=left+node->piece.length;
    if(pos<end){hexPiece *p=&node->piece;size_t rel=pos-left,n=end-pos;if(n>length)n=length;
        if(p->added==1)memset(out,p->value,n);
        else if(p->added==2){for(size_t j=0;j<n;j++)out[j]=hexPieceAddedByte(p,rel+j);}
        else if(p->added==3)memcpy(out,p->edit->data+p->offset+rel,n);
        else {size_t offset=p->offset+rel;
            for(size_t done=0;done<n;){size_t at=offset+done;hexPage *page=editorHexPage(at/HEX_PAGE_SIZE);if(!page)return -1;
                size_t in=at%HEX_PAGE_SIZE;if(in>=page->length)return editorHexStorageError(EIO);size_t take=page->length-in;
                if(take>n-done)take=n-done;memcpy(out+done,page->data+in,take);done+=take;}}
        pos+=n;out+=n;length-=n;if(!length)return 0;
    }
    return hexTreeReadRange(node->right,pos-end,out,length);
}
static int editorHexRead(size_t pos, void *buffer, size_t length) {
    if(pos>E.hexLen || length>E.hexLen-pos){errno=EINVAL;return -1;}
    if(!length)return 0;
    if(!E.hexPaged){memcpy(buffer,E.hexData+pos,length);return 0;}
    if(E.hexPaged->failed){errno=E.hexPaged->failed;return -1;}
    return hexTreeReadRange(E.hexPaged->root,pos,buffer,length);
}
static int editorHexByte(size_t pos) {
    unsigned char byte;return editorHexRead(pos,&byte,1)<0?-1:byte;
}
/* Replace at most one byte. Added pieces store the current byte inline, not
   an append-only edit log; adjacent source ranges and equal added bytes merge. */
static void editorHexPieceEdit(size_t pos, int remove, int insert, unsigned char value) {
    hexStorage *h=E.hexPaged;hexNode *a,*b,*old=NULL;
    hexTreeSplit(h,h->root,pos,&a,&b);
    if(remove){hexTreeSplit(h,b,1,&old,&b);hexTreeRecycle(h,old);}
    if(insert)a=hexTreeJoin(h,a,hexTreeNew(h,(hexPiece){.length=1,.added=1,.value=value}));
    h->root=hexTreeJoin(h,a,b);h->count=hexTreeCount(h->root);E.hexLen=hexTreeBytes(h->root);
}
static int editorHexSaveData(int fd) {
    if(stopSignal){errno=EINTR;return -1;}
    if(!E.hexPaged)return writeFull(fd,(const char *)E.hexData,E.hexLen);
    if(editorHexStorageValidate()<0)return -1;
    unsigned char chunk[65536];
#if defined(SEEK_DATA) && defined(SEEK_HOLE)
    int sparseSupported=1;
    size_t knownDataEnd=0;
#if defined(__linux__) && !defined(SKYVIM_DISABLE_COPY_FILE_RANGE)
    int copySupported=1;
#endif
#endif
    for(size_t pos=0;pos<E.hexLen;){if(stopSignal){errno=EINTR;return -1;}size_t n=E.hexLen-pos;if(n>sizeof(chunk))n=sizeof(chunk);
#if defined(SEEK_DATA) && defined(SEEK_HOLE)
        if(sparseSupported&&pos>=knownDataEnd){
            size_t rel=pos;hexNode *node=hexTreeFind(E.hexPaged->root,&rel);
            if(node&&!node->piece.added&&node->piece.length-rel>=sizeof(chunk)){
                size_t span=node->piece.length-rel,offset=node->piece.offset+rel;
                off_t data=lseek(E.hexPaged->fd,(off_t)offset,SEEK_DATA);
                if(data<0&&errno!=ENXIO){if(errno==EINVAL||errno==ENOTSUP||errno==ENOSYS)sparseSupported=0;else return -1;}
                else if(data<0||(uintmax_t)data>offset){size_t skip=data<0?span:(size_t)data-offset;if(skip>span)skip=span;
                    if(lseek(fd,(off_t)skip,SEEK_CUR)<0)return -1;pos+=skip;continue;}
                else {off_t hole=lseek(E.hexPaged->fd,(off_t)offset,SEEK_HOLE);if(hole>=(off_t)offset){size_t len=(size_t)hole-offset;if(len>span)len=span;knownDataEnd=pos+len;}else if(errno==EINVAL||errno==ENOTSUP||errno==ENOSYS)sparseSupported=0;}
            }
        }
#if defined(__linux__) && !defined(SKYVIM_DISABLE_COPY_FILE_RANGE)
        if(copySupported&&sparseSupported&&pos<knownDataEnd){
            size_t rel=pos;hexNode *node=hexTreeFind(E.hexPaged->root,&rel);
            if(node&&!node->piece.added){
                size_t count=node->piece.length-rel;
                if(count>knownDataEnd-pos)count=knownDataEnd-pos;
                if(count>1024u*1024u)count=1024u*1024u;
                off_t source=(off_t)(node->piece.offset+rel);
                ssize_t copied=copy_file_range(E.hexPaged->fd,&source,fd,NULL,count,0);
                if(copied>0){pos+=(size_t)copied;continue;}
                if(copied<0&&errno==EINTR)continue;
                if(copied<0&&errno!=EXDEV&&errno!=EINVAL&&errno!=ENOSYS&&errno!=EOPNOTSUPP&&errno!=EPERM)return -1;
                copySupported=0;
            }
        }
#endif
#endif
        if(editorHexRead(pos,chunk,n)<0)return -1;
        size_t z=0;while(z<n && !chunk[z])z++;
        if(z==n){if(lseek(fd,(off_t)n,SEEK_CUR)<0)return -1;}
        else if(writeFull(fd,(const char *)chunk,n)<0)return -1;
        pos+=n;}
    if(ftruncate(fd,(off_t)E.hexLen)<0)return -1;
    return editorHexStorageValidate();
}
static void editorHexReserve(size_t needed) {
    if (needed <= E.hexCapacity) return;
    E.hexCapacity = editorGrowCapacity(E.hexCapacity, needed);
    E.hexData = xrealloc(E.hexData, E.hexCapacity);
}

static void editorHexReplace(size_t pos, unsigned char value) {
    E.hexSearchJob.active=0;
    if(E.hexPaged)editorHexPieceEdit(pos,1,1,value);else E.hexData[pos]=value;
}
/* Binary navigation tracks logical offsets, not backing-file offsets. */
static void navigationHexChanged(size_t pos,size_t removed,size_t inserted){
    for(size_t i=0;i<mdJumpCount;i++){
        mdJump *j=&mdJumps[i];
        if(j->id!=E.navigationId||!j->hex)continue;
        if(j->hexPos>=pos){
            size_t delta=j->hexPos-pos;
            j->hexPos=delta<removed?pos:pos+(delta-removed)+inserted;
        }
    }
}
static void editorHexInsertByte(size_t pos, unsigned char value) {
    E.hexSearchJob.active=0;
    navigationHexChanged(pos,0,1);
    if(E.hexPaged){editorHexPieceEdit(pos,0,1,value);return;}
    editorHexReserve(E.hexLen+1);
    memmove(E.hexData+pos+1,E.hexData+pos,E.hexLen-pos);E.hexData[pos]=value;E.hexLen++;
}
static void editorHexRemoveByte(size_t pos) {
    E.hexSearchJob.active=0;
    navigationHexChanged(pos,1,0);
    if(E.hexPaged){editorHexPieceEdit(pos,1,0,0);return;}
    memmove(E.hexData+pos,E.hexData+pos+1,E.hexLen-pos-1);E.hexLen--;
}
/* A probe or partial line may end inside a UTF-8 character. Defer at most
   three bytes to the next scan, keeping malformed sequences visible. */
static size_t editorTextPrefixLength(const char *data, size_t length, int truncated) {
    if (!truncated || !length) return length;
    size_t last = length - 1;
    while (last && length - last < 4 && ((unsigned char)data[last] & 0xc0u) == 0x80u) last--;
    int bytes = utf8LeadLength((unsigned char)data[last]);
    return bytes > 0 && (size_t)bytes > length - last ? last : length;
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

static void editorDiscardLoadedRows(void) {
    for (int i = 0; i < E.numrows; i++) editorFreeRow(&E.row[i]);
    free(E.row); E.row = NULL; E.numrows = 0; E.rowCapacity = 0;
    E.textBytes = E.syntaxBytes = 0;
    E.mdDetailsCandidates = 0;
    memset(E.encodingCounts, 0, sizeof(E.encodingCounts));
}

/* fd == -1 reads the logical HEX stream, including unsaved edits. Keep the
   backing and undo history intact until every row and the snapshot validate.
   Return 1 for binary or oversized lines, -1 for a read or allocation error. */
static int editorLoadText(int fd) {
    unsigned char chunk[65536];
    char *line = NULL;
    size_t used = 0, cap = 0, total = 0, checked = 0;
    textRowMetrics prefix = {0};
    int result = 0, firstEol = EOL_NONE;
    int oldSyntaxDirty = E.syntaxDirty;
    E.loadingRows = 1;
    for (;;) {
        ssize_t n;
        if (fd == -1) {
            size_t length = E.hexLen - total;
            if (length > sizeof(chunk)) length = sizeof(chunk);
            if (editorHexRead(total, chunk, length) < 0) { result = -1; break; }
            n = (ssize_t)length;
        } else {
            n = read(fd, chunk, sizeof(chunk));
            if (n < 0 && errno == EINTR) continue;
            if (n < 0) { result = -1; break; }
        }
        if ((size_t)n > SIZE_MAX - total || (E.temporaryLoadLimit && total + (size_t)n > E.temporaryLoadLimit) || (FILE_LOAD_MAX_BYTES && total + (size_t)n > FILE_LOAD_MAX_BYTES)) { errno = EFBIG; result = -1; break; }
        total += (size_t)n;
        size_t pos = 0;
        while (pos < (size_t)n || (!n && used)) {
            const unsigned char *lf = n ? memchr(chunk + pos, '\n', (size_t)n - pos) : NULL;
            size_t part = n ? (lf ? (size_t)(lf - (chunk + pos)) : (size_t)n - pos) : 0;
            if (part > (size_t)(INT_MAX - 1) / TAB_STOP - used) { result = 1; break; }
            const char *data = (const char *)chunk + pos;
            size_t size = used + part;
            if (used || !lf) {
                if (size > cap) {
                    size_t next = editorGrowCapacity(cap, size);
                    char *grown = realloc(line, next);
                    if (!grown) { result = -1; break; }
                    line = grown; cap = next;
                }
                if (part) memcpy(line + used, data, part);
                data = line;
            }
            if (E.numrows >= INT_MAX - 1 ||
                (FILE_LOAD_MAX_ROWS && (size_t)E.numrows >= FILE_LOAD_MAX_ROWS)) { result = 1; break; }
            int eol = lf ? EOL_LF : EOL_NONE;
            if (lf && size && data[size - 1] == '\r') { size--; eol = EOL_CRLF; }
            /* Detect binary data before buffering a giant unterminated line.
               Carry only an incomplete UTF-8 character or a possible CRLF. */
            size_t end = size;
            if (!lf && n) {
                end = editorTextPrefixLength(data, size, 1);
                if (end == size && data[end - 1] == '\r') end--;
            }
            textRowMetrics metrics;
            if (!bufferScanValidText(data + checked, end - checked, 1, &metrics.nonPrintable, &metrics.multibyte)) {
                result = 1; break;
            }
            if (used) {
                metrics.nonPrintable += prefix.nonPrintable;
                metrics.multibyte += prefix.multibyte;
            }
            if (!lf && n) {
                used = size; checked = end; prefix = metrics;
                break;
            }
            editorInsertRowWithMetrics(E.numrows, data, size, eol, &metrics);
            if (firstEol == EOL_NONE) firstEol = eol;
            pos += part + (lf != NULL);
            used = checked = 0;
        }
        if (result || !n) break;
    }
    if (!result && fd == -1 && editorHexStorageValidate() < 0) result = -1;
    int err = errno;
    free(line);
    E.loadingRows = 0;
    if (result) {
        editorDiscardLoadedRows();
        E.syntaxDirty = oldSyntaxDirty;
    } else {
        E.eol = firstEol == EOL_NONE ? EOL_LF : firstEol;
        documentInvalidate(activeBuffer, 0, 1, 0);
    }
    errno = err;
    return result;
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
    int hex = preferHex == 1 || (preferHex < 0 && editorBinaryExtension());
    uintmax_t fileSize=(uintmax_t)E.fileSnapshot.st_size;
    if(E.fileSnapshot.st_size<0 || fileSize>=SIZE_MAX || (E.temporaryLoadLimit && fileSize>E.temporaryLoadLimit)) {close(fd);errno=EFBIG;return -1;}
    /* Recognize extensionless binaries early without building a giant line. */
    if(!hex && preferHex<0 && fileSize>=HEX_PAGED_THRESHOLD){
        unsigned char probe[65536];ssize_t n;
        do {n=pread(fd,probe,sizeof(probe),0);}while(n<0&&errno==EINTR);
        if(n<0){error=errno;close(fd);errno=error;return -1;}
        size_t length = editorTextPrefixLength((const char *)probe, (size_t)n, (size_t)n < fileSize);
        size_t nonPrintable, multibyte;
        hex = !bufferScanValidText((const char *)probe, length, 1, &nonPrintable, &multibyte);
    }
    if(!hex && (FILE_LOAD_MAX_BYTES && fileSize>FILE_LOAD_MAX_BYTES)){close(fd);errno=EFBIG;return -1;}
    if (!hex) {
        int loaded = editorLoadText(fd);
        if (loaded < 0) error = errno;
        else if (loaded > 0) { hex = 1; if (lseek(fd, 0, SEEK_SET) < 0) error = errno; }
    }
    unsigned char chunk[65536];
    int paged=hex && !error && fileSize>=HEX_PAGED_THRESHOLD;
    if(paged && fcntl(fd,F_SETFD,FD_CLOEXEC)<0)error=errno;
    while (hex && !paged && !error) {
        ssize_t n = read(fd, chunk, sizeof(chunk));
        if (n < 0 && errno == EINTR) continue;
        if (n < 0) { error = errno; break; }
        if (!n) break;
        if ((size_t)n >= SIZE_MAX - E.hexLen || (E.temporaryLoadLimit && E.hexLen + (size_t)n > E.temporaryLoadLimit) || (FILE_LOAD_MAX_BYTES && E.hexLen + (size_t)n > FILE_LOAD_MAX_BYTES)) { error = EFBIG; break; }
        editorHexReserve(E.hexLen + (size_t)n);
        memcpy(E.hexData + E.hexLen, chunk, (size_t)n);
        E.hexLen += (size_t)n;
    }
    struct stat readEnd;
    if (!error && fstat(fd, &readEnd) < 0) error = errno;
    if (!error && !editorSameFile(&E.fileSnapshot, &readEnd)) error = EAGAIN;
    if (!error && stat(filename, &readEnd) < 0) error = errno;
    if (!error && !editorSameFile(&E.fileSnapshot, &readEnd)) error = EAGAIN;
    if(paged && !error)editorHexStorageInit(fd,&E.fileSnapshot,(size_t)fileSize);
    else if(close(fd)<0&&!error)error=errno;
    if (error) { errno = error; return -1; }
    if (hex) E.hexView = E.hexChanged = 1;
    else E.syntaxDirty = E.searchChanged = 1;
    return 0;
}

static int editorSaveText(int fd, size_t *len) {
    char chunk[65536]; size_t used = 0;
    for (int j = 0; j < E.numrows; j++) {
        erow *row = &E.row[j];
        const char *parts[] = {row->chars, row->eol == EOL_CRLF ? "\r\n" : "\n"};
        size_t lengths[] = {(size_t)row->size, row->eol == EOL_CRLF ? 2u : row->eol == EOL_LF ? 1u : 0u};
        for (int i = 0; i < 2; i++) {
            const char *data = parts[i]; size_t left = lengths[i];
            if (left > SIZE_MAX - *len) { errno = EOVERFLOW; return -1; }
            *len += left;
            while (left) {
                size_t n = left < sizeof(chunk) - used ? left : sizeof(chunk) - used;
                memcpy(chunk + used, data, n); used += n; data += n; left -= n;
                if (used == sizeof(chunk)) { if (writeFull(fd, chunk, used) < 0) return -1; used = 0; }
            }
        }
    }
    return writeFull(fd, chunk, used);
}

static void editorSave(void) {
    if (!E.filename) { editorSetStatusMessage(" No file to save: :edit <file>"); return; }
    const int was_new = E.newfile;
    if (!E.dirty && !was_new) {
        editorSetStatusMessage(" No changes to save");
        return;
    }

    char *path = was_new ? strdup(E.filename) : realpath(E.filename, NULL);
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

    if (!was_new) {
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
        if (E.hexPaged && fcntl(fd,F_SETFD,FD_CLOEXEC)<0) goto failed;
        if (editorHexSaveData(fd) < 0) goto failed;
        len = E.hexLen;
    } else if (editorSaveText(fd, &len) < 0) goto failed;

    if (was_new) {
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
    if (stopSignal) {errno=EINTR;goto failed;}
    struct stat written;
    if (fstat(fd, &written) < 0) goto failed;
    int cleanup_error = 0;
    if (was_new) {
        if (link(tmp, path) == -1) goto failed;
        if (unlink(tmp) == -1) cleanup_error = errno;
    } else {
        struct stat latest;
        struct stat byname;
        if (fstat(srcfd, &latest) < 0 || !editorSameFile(&st, &latest) || stat(path, &latest) < 0 || !editorSameFile(&st, &latest) || stat(E.filename, &byname) < 0 || !editorSameFile(&st, &byname)) { errno = EAGAIN; goto failed; }
        if (rename(tmp, path) == -1) goto failed;
    }

    if (srcfd >= 0) close(srcfd);
    E.snapshotValid = fstat(fd, &E.fileSnapshot) == 0;
    /* The newly saved inode becomes the immutable backing. Undo records
       remain valid because they contain bytes, not old piece references. */
    if(E.hexPaged && E.snapshotValid)editorHexStorageInit(fd,&E.fileSnapshot,E.hexLen);
    else {
        if(E.hexPaged)editorHexStorageError(EIO);
        if (close(fd) < 0 && !cleanup_error) cleanup_error = errno;
    }
    struct stat named;
    int replaced = !E.snapshotValid || stat(E.filename, &named) < 0 || !editorSameFile(&E.fileSnapshot, &named) ||
        written.st_dev != E.fileSnapshot.st_dev || written.st_ino != E.fileSnapshot.st_ino || written.st_size != E.fileSnapshot.st_size;
#if defined(__APPLE__)
    replaced |= written.st_mtimespec.tv_sec != E.fileSnapshot.st_mtimespec.tv_sec || written.st_mtimespec.tv_nsec != E.fileSnapshot.st_mtimespec.tv_nsec;
#else
    replaced |= written.st_mtim.tv_sec != E.fileSnapshot.st_mtim.tv_sec || written.st_mtim.tv_nsec != E.fileSnapshot.st_mtim.tv_nsec;
#endif
    if (!was_new && !replaced) filesNoteSavedFile(&st, &E.fileSnapshot);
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
    E.newfile = 0;
    E.dirty = 0;
    E.undoSavedRevision = E.undoRevision;
    E.externalNotice = 0;
    if (replaced) { E.dirty = 1; E.snapshotValid = 0; editorSetStatusMessage(" Saved, but target changed externally; buffer kept"); }
    else if (cleanup_error) editorSetStatusMessage(" Saved; directory sync/cleanup warning: %s", strerror(cleanup_error));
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

static const char htmlHighlightQuery[] =
    "[(tag_name) (erroneous_end_tag_name)] @keyword\n"
    "(attribute_name) @property\n"
    "(attribute_value) @string\n"
    "[(entity) (doctype)] @constant\n"
    "(comment) @comment\n"
    "(style_element (raw_text) @css)\n"
    "[\"<\" \">\" \"</\" \"/>\"] @operator\n";

static const char cssHighlightQuery[] =
    "[(tag_name) (universal_selector)] @type\n"
    "[(class_name) (id_name) (attribute_name) (property_name) (feature_name)] @property\n"
    "[(at_keyword) (important) \"@media\" \"@import\" \"@supports\" \"@keyframes\"] @keyword\n"
    "[(string_value) (color_value)] @string\n"
    "[(integer_value) (float_value)] @number\n"
    "(function_name) @function\n"
    "(comment) @comment\n"
    "[\"{\" \"}\" \":\" \";\" \",\" \">\"] @operator\n";

static const char makeHighlightQuery[] =
    "(comment) @comment\n"
    "[(string) (raw_text) (shell_text) (shell_command) (paths)] @make_text\n"
    "(arguments (text) @make_text)\n"
    "(RECIPEPREFIX_assignment (text) @make_text)\n"
    "(variable_assignment value: (text) @make_value)\n"
    "(targets) @type\n"
    "(variable_assignment target_or_pattern: (list) @type)\n"
    "[(prerequisites) (pattern_list)] @property\n"
    "(include_directive (list) @property)\n"
    "(variable_assignment name: (word) @constant)\n"
    "(shell_assignment name: (word) @constant)\n"
    "(define_directive name: (word) @constant)\n"
    "(ifdef_directive (word) @constant)\n"
    "(ifndef_directive (word) @constant)\n"
    "(undefine_directive (word) @constant)\n"
    "(export_directive (list) @constant)\n"
    "(unexport_directive (list) @constant)\n"
    "[(variable_reference) (automatic_variable) \"VPATH\" \".RECIPEPREFIX\"] @constant\n"
    "(substitution_reference text: (word) @constant)\n"
    "(function_call function: _ @function)\n"
    "(shell_function function: _ @function)\n"
    "[\"include\" \"-include\" \"sinclude\"] @preprocessor\n"
    "[\"ifeq\" \"ifneq\" \"ifdef\" \"ifndef\" \"else\" \"endif\" \"define\" \"endef\" \"vpath\"\n"
    " \"export\" \"unexport\" \"override\" \"undefine\" \"private\"] @keyword\n"
    "[\"=\" \":=\" \"::=\" \"?=\" \"+=\" \"!=\" \":\" \"::\" \"&:\" \"|\" \";\" \",\" \"@\" \"-\" \"+\"\n"
    " \"$\" \"$$\" \"(\" \")\" \"{\" \"}\" (escape)] @operator\n";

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
    "(pipe_table) @md_table\n"
    "(block_quote) @md_callout\n"
    "(list) @md_list\n"
    "(html_block) @md_html\n";

static const char markdownInlineHighlightQuery[] =
    "(emphasis) @md_emphasis\n"
    "(strong_emphasis) @md_strong\n"
    "(strikethrough) @md_strike\n"
    "[(link_text) (link_label) (link_destination) (image_description) (uri_autolink) (email_autolink)] @md_link\n"
    "(image) @md_image\n"
    "(inline_link [\"[\" \"]\" \"(\" \")\"] @md_link)\n"
    "(image [\"!\" \"[\" \"]\" \"(\" \")\"] @md_link)\n"
    "[(code_span) (link_title)] @md_code\n"
    "[(backslash_escape) (hard_line_break)] @md_marker\n"
    "(html_tag) @md_html_tag\n"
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
        {"make_text", HL_MAKE_TEXT},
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
        case HL_MAKE_TEXT: case HL_STRING: return MOCHA_GREEN;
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
        case HL_MD_HIGHLIGHT: return MOCHA_YELLOW;
        case HL_MD_KEYCAP: return MOCHA_TEXT;
        default: return MOCHA_TEXT;
    }
}

static void editorMarkdownFreeCacheEntry(markdownInlineCache *entry) {
    free(entry->ranges);
    free(entry->source);
    free(entry->spans);
    free(entry);
}

static void markdownClearBufferCache(editorConfig *buffer) {
    while (buffer->mdInlineCache) {
        markdownInlineCache *entry = buffer->mdInlineCache;
        buffer->mdInlineCache = entry->next;
        editorMarkdownFreeCacheEntry(entry);
    }
    buffer->mdCacheCount = buffer->mdCacheBytes = 0;
    memset(buffer->mdCacheBuckets,0,sizeof(buffer->mdCacheBuckets));
}
static void editorMarkdownClearCache(void){markdownClearBufferCache(activeBuffer);}
#ifndef MD_GLOBAL_CACHE_BYTES
#define MD_GLOBAL_CACHE_BYTES (16u*1024u*1024u)
#endif
static int markdownGlobalMakeRoom(size_t cost){
    if(cost>MD_GLOBAL_CACHE_BYTES)return 0;
    size_t total=E.mdCacheBytes;for(size_t i=0;i<bufferCount;i++)if(buffers[i]!=activeBuffer)total+=buffers[i]->mdCacheBytes;
    for(size_t i=0;i<bufferCount&&total>MD_GLOBAL_CACHE_BYTES-cost;i++)if(buffers[i]!=activeBuffer){total-=buffers[i]->mdCacheBytes;markdownClearBufferCache(buffers[i]);}
    if(total>MD_GLOBAL_CACHE_BYTES-cost){total-=E.mdCacheBytes;markdownClearBufferCache(activeBuffer);}
    return total<=MD_GLOBAL_CACHE_BYTES-cost;
}

static void editorSyntaxClear(void) {
    for(size_t i=0;i<E.mdPaintCount;i++){
        int y=E.mdPaintRows[i];if(y>=0&&y<E.numrows){editorFreeRowHighlights(&E.row[y]);E.row[y].mdCacheTracked=0;}
    }
    E.mdPaintCount=0;
}

static void editorMarkdownTrackPaint(erow *row){
    if(row->mdCacheTracked)return;
    if(E.mdPaintCount==E.mdPaintCapacity){
        E.mdPaintCapacity=editorGrowCapacity(E.mdPaintCapacity,E.mdPaintCount+1);
        E.mdPaintRows=xrealloc(E.mdPaintRows,E.mdPaintCapacity*sizeof(*E.mdPaintRows));
    }
    row->mdCacheTracked=1;E.mdPaintRows[E.mdPaintCount++]=(int)(row-E.row);
}
static void editorMarkdownCleanupPaint(int first,int end){
    size_t used=0;
    for(size_t i=0;i<E.mdPaintCount;i++){
        int y=E.mdPaintRows[i];if(y<0||y>=E.numrows)continue;
        erow *r=&E.row[y];
        if((r->mdPaint||r->hl) && y>=first && y<end){E.mdPaintRows[used++]=y;continue;}
        editorFreeRowHighlights(r);r->mdCacheTracked=0;
    }
    E.mdPaintCount=used;
}
#ifndef SKYVIM_GLOBAL_PAINT_BYTES
#define SKYVIM_GLOBAL_PAINT_BYTES (32u*1024u*1024u)
#endif
static size_t syntaxPaintCacheBytes(const editorConfig *buffer){
    size_t bytes=buffer->mdPaintCapacity*sizeof(*buffer->mdPaintRows);
    for(size_t i=0;i<buffer->mdPaintCount;i++){
        int y=buffer->mdPaintRows[i];if(y<0||y>=buffer->numrows)continue;
        const erow *row=&buffer->row[y];bytes+=row->hlCapacity;
        const markdownRowPaint *p=row->mdPaint;if(!p)continue;
        bytes+=sizeof(*p)+(p->attrs?row->hlCapacity:0)+(p->oldCapacity+p->nextCapacity+p->layoutCapacity)*sizeof(markdownRun)+p->checkpointCapacity*sizeof(markdownCheckpoint);
        if (p->tableWrap) bytes += sizeof(*p->tableWrap) + p->tableWrap->spanCapacity * sizeof(markdownTableSpan);
        if (p->image) bytes += sizeof(*p->image) + strlen(p->image->path) + 1;
    }return bytes;
}
static void syntaxReclaimBufferPaint(editorConfig *buffer){
    for(size_t i=0;i<buffer->mdPaintCount;i++){
        int y=buffer->mdPaintRows[i];if(y<0||y>=buffer->numrows)continue;
        editorFreeRowHighlights(&buffer->row[y]);buffer->row[y].mdCacheTracked=0;
    }
    free(buffer->mdPaintRows);buffer->mdPaintRows=NULL;buffer->mdPaintCount=buffer->mdPaintCapacity=0;
    buffer->syntaxCacheFirst=buffer->syntaxCacheEnd=0;buffer->syntaxPaintDirty=1;
}
static void syntaxReclaimInactivePaint(void){
    if (editorFilesActive()) return;
    size_t total=syntaxPaintCacheBytes(activeBuffer);
    for(size_t i=0;i<bufferCount;i++)if(buffers[i]&&buffers[i]!=activeBuffer)total+=syntaxPaintCacheBytes(buffers[i]);
    for(size_t i=0;i<bufferCount&&total>SKYVIM_GLOBAL_PAINT_BYTES;i++){
        editorConfig *b=buffers[i];if(!b||b==activeBuffer)continue;
        total-=syntaxPaintCacheBytes(b);syntaxReclaimBufferPaint(b);
    }
}
static void editorBracketScanReset(void) {
    if (E.bracketScan.active) {
        ts_tree_cursor_delete(&E.bracketScan.cursor);
        E.syntaxBracketCount = 0;
    }
    E.bracketScan = (bracketScan){0};
}
static void editorSyntaxResetTree(void) {
    editorBracketScanReset();
    if (E.syntaxResumeAt) ts_parser_reset(E.parser);
    E.syntaxResumeAt = 0; E.mdStableCandidate = 0;
    memset(E.mdTables, 0, sizeof(E.mdTables));
    editorMarkdownClearCache();
    if (E.syntaxTree) ts_tree_delete(E.syntaxTree);
    if (E.syntaxParseBase) ts_tree_delete(E.syntaxParseBase);
    E.syntaxTree = E.syntaxParseBase = NULL;
    free(E.syntaxBrackets);
    E.syntaxBrackets = NULL;
    E.syntaxBracketCount = E.syntaxBracketCapacity = 0;
    E.syntaxPrefixRow = 0; E.syntaxPrefixOffset = 0; E.syntaxLengthValid = 0;
    free(E.syntaxOffsets); E.syntaxOffsets = NULL;
    E.syntaxOffsetCount = E.syntaxOffsetCapacity = 0;
    E.bracketDirtyFirst = E.bracketRematch = 0;
    E.bracketDirtyEnd = INT_MAX;
    E.syntaxPaintFirst = E.syntaxPaintEnd = 0;
    editorMarkdownCleanupPaint(0,0);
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

static size_t editorBracketRowStart(uint32_t row) {
    size_t lo = 0, hi = E.syntaxBracketCount;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (E.syntaxBrackets[mid].point.row < row) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

static void editorInvalidateBrackets(int first, int end) {
    if (!E.syntaxBracketsDirty) {
        E.bracketDirtyFirst = first;
        E.bracketDirtyEnd = end;
    } else {
        if (first < E.bracketDirtyFirst) E.bracketDirtyFirst = first;
        if (end > E.bracketDirtyEnd) E.bracketDirtyEnd = end;
    }
    E.syntaxBracketsDirty = 1;
}

/* Brackets on touched rows will be queried again. Keep the coordinates of
   cached rows after an insertion/deletion in the new document's row space. */
static void editorBracketEdit(int y, TSPoint oldEnd, TSPoint newEnd, int delta) {
    if (E.syntaxLanguage == SYNTAX_MARKDOWN) return;
    if (delta && (!E.syntaxBracketsDirty || E.bracketDirtyEnd != INT_MAX)) {
        size_t first = editorBracketRowStart((uint32_t)y);
        size_t next = editorBracketRowStart(oldEnd.row + 1);
        if (first != next) {
            memmove(E.syntaxBrackets + first, E.syntaxBrackets + next,
                    (E.syntaxBracketCount - next) * sizeof(*E.syntaxBrackets));
            E.syntaxBracketCount -= next - first;
            E.bracketRematch = 1;
        }
        for (size_t i = first; i < E.syntaxBracketCount; i++)
            E.syntaxBrackets[i].point.row = (uint32_t)((int64_t)E.syntaxBrackets[i].point.row + delta);
        if (delta > 0 && E.syntaxBracketsDirty && E.bracketDirtyEnd > y)
            E.bracketDirtyEnd = E.bracketDirtyEnd > INT_MAX - delta ? INT_MAX : E.bracketDirtyEnd + delta;
    }
    editorInvalidateBrackets(y, newEnd.row >= INT_MAX ? INT_MAX : (int)newEnd.row + 1);
}

static void editorSyntaxBeforeEdit(int y, int x, uint32_t removed, uint32_t added, TSPoint oldEnd, TSPoint newEnd) {
    if (E.bracketScan.active || E.bracketScan.resumeAt) {
        editorBracketScanReset();
        E.bracketScan.resumeAt = editorNowMs() + SYNTAX_RESUME_DELAY_MS;
    }
    if (E.syntaxResumeAt) {
        /* The parser borrows row text. Reset before mutating it, and keep the
           previous tree available as the base for the new edit. */
        ts_parser_reset(E.parser);
        E.syntaxResumeAt = 0;
        E.syntaxTree = E.syntaxParseBase;
        E.syntaxParseBase = NULL;
    }
    E.syntaxParseDirty = E.syntaxPaintDirty = 1;
    int delta = (int)newEnd.row - (int)oldEnd.row;
    if (editorSyntaxRainbowEnabled()) editorBracketEdit(y, oldEnd, newEnd, delta);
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

/* A separate parser can color a bounded prefix while the full parse keeps
   its continuation. Only the full tree supplies editor commands and indexes. */
static const char *editorSyntaxPreviewRead(void *payload, uint32_t byteIndex, TSPoint point, uint32_t *bytesRead) {
    uint32_t limit = *(const uint32_t *)payload;
    if (byteIndex >= limit) { *bytesRead = 0; return ""; }
    const char *text = editorSyntaxRead(activeBuffer, byteIndex, point, bytesRead);
    if (*bytesRead > limit - byteIndex) *bytesRead = limit - byteIndex;
    return text;
}

static void editorFreeSyntax(void) {
    editorSyntaxClear();
    editorSyntaxResetTree();

    if (E.parser) ts_parser_delete(E.parser);
    E.query = NULL;
    E.parser = NULL;
    E.syntaxLanguage = SYNTAX_NONE;
}

static enum syntaxLanguage editorSyntaxLanguageForFilename(const char *filename) {
    const char *base = strrchr(filename, '/');
    base = base ? base + 1 : filename;
    if (!strcasecmp(base, "Makefile") || !strcasecmp(base, "GNUmakefile") ||
        !strcasecmp(base, "BSDmakefile") || !strcasecmp(base, "Makefile.in") ||
        !strcasecmp(base, "Makefile.am") || !strcasecmp(base, "Makefile.local")) return SYNTAX_MAKE;
    const char *ext = strrchr(base, '.');
    if (!ext) return SYNTAX_NONE;
    if (!strcasecmp(ext, ".md") || !strcasecmp(ext, ".markdown") || !strcasecmp(ext, ".mdown") || !strcasecmp(ext, ".mkd")) return SYNTAX_MARKDOWN;
    if (!strcasecmp(ext, ".asm") || !strcasecmp(ext, ".nasm") || !strcasecmp(ext, ".inc")) return SYNTAX_NASM;
    if (!strcmp(ext, ".c") || !strcmp(ext, ".h")) return SYNTAX_C;
    if (!strcasecmp(ext, ".html") || !strcasecmp(ext, ".htm")) return SYNTAX_HTML;
    if (!strcasecmp(ext, ".css")) return SYNTAX_CSS;
    if (!strcasecmp(ext, ".mk") || !strcasecmp(ext, ".mak") || !strcasecmp(ext, ".make")) return SYNTAX_MAKE;
    return SYNTAX_NONE;
}

static int editorInitTreeSitter(void) {
    if (E.hexView || !E.filename) return 0;
    const TSLanguage *language;
    TSQuery **shared;
    const char *query;
    E.syntaxLanguage = editorSyntaxLanguageForFilename(E.filename);
    if (E.syntaxLanguage == SYNTAX_MARKDOWN) {
        if (!E.mdViewInitialized) { E.mdViewInitialized=1; E.mdWrap=E.mdOutline=1; E.mdWrapRow=-1; }
        language = tree_sitter_markdown();
        shared = &sharedMarkdownQuery;
        query = markdownHighlightQuery;
    } else if (E.syntaxLanguage == SYNTAX_NASM) {
        language = tree_sitter_nasm();
        shared = &sharedNasmQuery;
        query = nasmHighlightQuery;
    } else if (E.syntaxLanguage == SYNTAX_C) {
        language = tree_sitter_c();
        shared = &sharedCQuery;
        query = cHighlightQuery;
    } else if (E.syntaxLanguage == SYNTAX_HTML) {
        language = tree_sitter_html();
        shared = &sharedHtmlQuery;
        query = htmlHighlightQuery;
    } else if (E.syntaxLanguage == SYNTAX_CSS) {
        language = tree_sitter_css();
        shared = &sharedCssQuery;
        query = cssHighlightQuery;
    } else if (E.syntaxLanguage == SYNTAX_MAKE) {
        language = tree_sitter_make();
        shared = &sharedMakeQuery;
        query = makeHighlightQuery;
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
    E.bracketDirtyEnd = INT_MAX;
    E.syntaxDirty = E.syntaxParseDirty = E.syntaxPaintDirty = E.syntaxBracketsDirty = 1;
    return 1;
}

static unsigned char editorMarkdownAttributes(unsigned char hl) {
    switch (hl) {
        case HL_MD_HEADING: case HL_MD_STRONG: return MD_BOLD;
        case HL_MD_EMPHASIS: return MD_ITALIC;
        case HL_MD_LINK: return MD_UNDERLINE;
        case HL_MD_STRIKE: return MD_STRIKE;
        case HL_MD_KEYCAP: return MD_KEYCAP | MD_BOLD;
        case HL_MD_UNDERLINE: return MD_UNDERLINE;
        default: return 0;
    }
}

static markdownHiddenRange *editorMarkdownHiddenAt(int y);
static void editorMarkdownAddRun(erow *row, uint32_t from, uint32_t to, uint32_t hl) {
    if(E.mdHiddenCount && editorMarkdownHiddenAt((int)(row-E.row)))return;
    if (from > to || (from == to && ((hl & 255u) < MD_HIDE || (hl & 255u) == MD_HIDE))) return;
    if (!row->mdPaint) { row->mdPaint = xmalloc(sizeof(*row->mdPaint)); *row->mdPaint = (markdownRowPaint){0}; }
    editorMarkdownTrackPaint(row);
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
    if ((x->hl&255u)==MD_TABLE_TAIL && (y->hl&255u)!=MD_TABLE_TAIL) return 1;
    if ((y->hl&255u)==MD_TABLE_TAIL && (x->hl&255u)!=MD_TABLE_TAIL) return -1;
    if ((x->from == x->to) != (y->from == y->to)) return x->from == x->to ? -1 : 1;
    if (x->to != y->to) return x->to > y->to ? -1 : 1;
    return x->hl < y->hl ? -1 : x->hl > y->hl;
}

static void editorMarkdownBuildLayout(markdownRowPaint *paint) {
    editorMarkdownResetCheckpoints(paint);
    paint->screenRule = 0;
    paint->layoutCount = 0;
    paint->heading = paint->codeBlock = paint->callout = paint->tableStyle = paint->tableWidth = paint->fenceHeader = paint->taskDone = 0;
    paint->quote = paint->definition = 0;
    editorMarkdownResetImage(paint);
    paint->imageFrom = paint->imageTo = 0;
    if (paint->tableWrap) paint->tableWrap->columns = 0;
    for (size_t i = 0; i < paint->nextCount; i++) {
        markdownRun run = paint->next[i];
        unsigned int kind = run.hl & 255u;
        if (kind >= MD_HEADING_1 && kind <= MD_HEADING_6) paint->heading = (int)(kind - MD_HEADING_1 + 1);
        else if (kind == MD_CODE_BG) paint->codeBlock = 1;
        else if (kind == MD_CALLOUT_BG) paint->callout = (int)(run.hl >> 8);
        else if (kind == MD_TABLE_STYLE) {
            paint->tableStyle = (int)((run.hl >> 8) & 15u);
            paint->tableWidth = (int)(run.hl >> 12);
        }
        else if (kind == MD_FENCE_HEADER) paint->fenceHeader = (int)(run.hl >> 8)+1;
        else if (kind == MD_TASK_DONE) paint->taskDone = (int)run.from+1;
        else if (kind == MD_IMAGE_PREVIEW && (!paint->imageTo || run.from < (uint32_t)paint->imageFrom)) {
            paint->imageFrom = (int)run.from;
            paint->imageTo = (int)run.to;
        }
        else if ((kind >= MD_HIDE && kind <= MD_FENCE_COUNT) || kind == MD_CALLOUT_LABEL || kind == MD_LIST_GUIDE || kind == MD_TASK_COUNT || kind == MD_TABLE_TAIL || kind == MD_TABLE_TAB || kind == MD_MATH_GLYPH || kind == MD_DEFINITION || kind == MD_DETAILS_LABEL) {
            if (kind == MD_RULE) paint->screenRule = 1;
            if (kind == MD_QUOTE_BAR) paint->quote = 1;
            if (kind == MD_DEFINITION) paint->definition = 1;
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
    /* Inline-range markers are only used by the extension scanner. */
    size_t kept=0;
    for (size_t i=0;i<paint->nextCount;i++)
        if ((paint->next[i].hl&255u)!=MD_INLINE_RANGE) paint->next[kept++]=paint->next[i];
    paint->nextCount=kept;
    if (!paint->nextCount) { if (paint->oldCount) editorMarkDisplay((int)(row-E.row),0); editorFreeRowHighlights(row); return; }
    int same = paint->size == row->size && paint->oldCount == paint->nextCount &&
        (!paint->nextCount || !memcmp(paint->old, paint->next, paint->nextCount * sizeof(*paint->next)));
    if (!same) editorMarkDisplay((int)(row-E.row),0);
    if (!same || paint->layoutTemporary) { row->wrapStamp=0; editorMarkdownBuildLayout(paint); }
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
    if (hl == MD_HTML_COMMENT) {
        if (E.mdExtensionsOff) return;
        hl = MD_HIDE;
    }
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

/* The Make grammar includes trailing comments in assignment text. Only a
   top-level, unescaped '#' starts one, never a '#' inside $(shell ...). */
static void editorPaintMakeValue(TSNode value) {
    TSPoint start = ts_node_start_point(value), end = ts_node_end_point(value);
    editorSyntaxPaintRange(start, end, HL_MAKE_TEXT);
    uint32_t first = (uint32_t)E.syntaxPaintFirst;
    for (uint32_t y = start.row > first ? start.row : first; y <= end.row && y < (uint32_t)E.syntaxPaintEnd; y++) {
        const erow *row = &E.row[y];
        uint32_t limit = y == end.row ? end.column : (uint32_t)row->size;
        if (limit > (uint32_t)row->size) limit = (uint32_t)row->size;
        for (uint32_t x = y == start.row ? start.column : 0; x < limit; x++) {
            if (row->chars[x] == '\\') { x++; continue; }
            if (row->chars[x] != '#') continue;
            TSPoint at = {y, x}, next = {y, x + 1};
            if (ts_node_eq(ts_node_named_descendant_for_point_range(value, at, next), value)) {
                editorSyntaxPaintRange(at, end, HL_COMMENT);
                return;
            }
        }
    }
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

static int editorSyntaxLiteralType(const char *type) {
    if (!strcmp(type, "comment")) return 1;
    if (!strcmp(type, "string_literal") || !strcmp(type, "system_lib_string")) return 2;
    if (!strcmp(type, "char_literal")) return 3;
    return 0;
}

static int editorSyntaxLiteralNode(TSNode node) {
    while (!ts_node_is_null(node)) {
        int literal = editorSyntaxLiteralType(ts_node_type(node));
        if (literal) return literal;
        node = ts_node_parent(node);
    }
    return 0;
}

static void editorMarkdownFoldRebuild(void);
static void markdownPreservePlainIndexes(void){
    uint64_t base=E.mdStableBase;
    if(E.mdMathReady&&E.mdMathRevision==base)E.mdMathRevision=E.mdRevision;
    if(E.mdStableHeadings){E.mdHeadingValid=1;E.mdHeadingRevision=E.mdRevision;if(E.mdAnchorCapacity&&E.mdAnchorRevision==base)E.mdAnchorRevision=E.mdRevision;
        for(size_t i=0;i<E.mdHeadingCount;i++)if(E.mdHeadings[i].closed){editorMarkdownFoldRebuild();break;}}
    mdNavIndex *indexes[]={&E.mdReferences,&E.mdFootDefinitions,&E.mdFootReferences};
    for(size_t i=0;i<sizeof(indexes)/sizeof(indexes[0]);i++)if(indexes[i]->ready&&indexes[i]->revision==base)indexes[i]->revision=E.mdRevision;
}
static void editorSyntaxParse(void) {
    if (!E.parser || !E.syntaxParseDirty) return;
    int resuming = E.syntaxResumeAt != 0;
    if (resuming && editorNowMs() < E.syntaxResumeAt) return;
    E.syntaxInputLength = E.syntaxBytes; E.syntaxLengthValid = 1;
    size_t len = E.syntaxInputLength;
    if (len > SYNTAX_MAX_BYTES) {
        if (!E.syntaxLimited) editorSetStatusMessage(" Tree-sitter paused: file exceeds %zu bytes", (size_t)SYNTAX_MAX_BYTES);
        if (!E.syntaxLimited) { screenChanged=1; editorSyntaxClear(); editorSyntaxResetTree(); }
        E.syntaxLimited = 1; E.syntaxParseDirty = 0;
        return;
    }
    if (E.syntaxLimited) editorSetStatusMessage(" Tree-sitter resumed");
    E.syntaxLimited = 0;
    TSInput input = {.payload = activeBuffer, .read = editorSyntaxRead, .encoding = TSInputEncodingUTF8};
    TSTree *base = resuming ? E.syntaxParseBase : E.syntaxTree;
    /* An edited tree usually finishes in one pass. Give it room to recover
       a changed block before falling back to short background slices. */
    int budget = base && !resuming ? SYNTAX_EDIT_SLICE_MS : SYNTAX_SLICE_MS;
    if (budget > SKYVIM_PARSE_BUDGET_MS) budget = SKYVIM_PARSE_BUDGET_MS;
    TSTree *tree = editorParseWithBudget(E.parser, base, input, budget, 1);
    if (!tree) {
        if (E.syntaxTree && E.syntaxLanguage == SYNTAX_MARKDOWN) {
            /* Markdown folds and virtual decorations depend on the new tree. */
            markdownInvalidateFoldView(activeBuffer);
            editorSyntaxClear();
            screenChanged = 1;
        }
        /* The edited tree is only the next parser input. Code drawing can
           keep the byte colors it has already painted while parsing catches up. */
        E.syntaxTree = NULL;
        E.syntaxParseBase = base;
        E.syntaxResumeAt = editorNowMs() + SYNTAX_RESUME_DELAY_MS;
        return;
    }
    int checkBrackets = editorSyntaxRainbowEnabled() && E.syntaxBracketsDirty &&
                        E.bracketDirtyEnd != INT_MAX;
    int checkIndexes = E.mdStableCandidate && !ts_node_has_error(ts_tree_root_node(tree));
    if (base && (checkBrackets || checkIndexes)) {
        uint32_t count = 0;
        TSRange *ranges = ts_tree_get_changed_ranges(base, tree, &count);
        if (checkIndexes && !count) markdownPreservePlainIndexes();
        if (checkBrackets) {
            for (uint32_t i = 0; i < count; i++) {
                uint32_t end = ranges[i].end_point.row;
                editorInvalidateBrackets((int)ranges[i].start_point.row, end >= INT_MAX ? INT_MAX : (int)end + 1);
            }
        }
        free(ranges);
    }
    if (base) ts_tree_delete(base);
    E.syntaxParseBase = NULL;
    E.syntaxResumeAt = 0;
    E.syntaxTree = tree;
    E.mdStableCandidate = 0;
    E.syntaxParseDirty = 0;
    E.syntaxPaintDirty = 1;
    if (resuming) {
        E.guideValid = 0;
        if (E.syntaxLanguage == SYNTAX_MARKDOWN) screenChanged = 1;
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

static char editorClosingBracket(char c) {
    return c == '(' ? ')' : c == '[' ? ']' : c == '{' ? '}' : 0;
}

static void editorPairBracket(size_t i, size_t *top, size_t *depth) {
    syntaxBracket *bracket = &E.syntaxBrackets[i];
    bracket->color = HL_BRACKET;
    bracket->previous = *top;
    bracket->mate = SIZE_MAX;
    if (editorClosingBracket(bracket->token)) {
        *top = i;
        (*depth)++;
    } else if (*top != SIZE_MAX && editorClosingBracket(E.syntaxBrackets[*top].token) == bracket->token) {
        (*depth)--;
        unsigned char color = (unsigned char)(HL_RAINBOW_0 + *depth % (HL_RAINBOW_COUNT - HL_RAINBOW_0));
        E.syntaxBrackets[*top].color = bracket->color = color;
        E.syntaxBrackets[*top].mate = i;
        bracket->mate = *top;
        *top = E.syntaxBrackets[*top].previous;
    } else {
        *top = SIZE_MAX;
        *depth = 0;
    }
}

static void editorPairBrackets(void) {
    size_t top = SIZE_MAX, depth = 0;
    for (size_t i = 0; i < E.syntaxBracketCount; i++) editorPairBracket(i, &top, &depth);
}

/* The first index can span the whole file. Walk it with a cursor that can
   stop between nodes and pair brackets as they arrive. */
static void editorBracketScan(int synchronous) {
    bracketScan *scan = &E.bracketScan;
    int64_t now = editorNowMs();
    if (!synchronous && now < scan->resumeAt) return;
    if (!scan->active) {
        E.syntaxBracketCount = 0;
        scan->cursor = ts_tree_cursor_new(ts_tree_root_node(E.syntaxTree));
        scan->top = SIZE_MAX;
        scan->depth = 0;
        scan->active = 1;
    }
    int64_t deadline = now + BRACKET_SCAN_SLICE_MS;
    for (unsigned visited = 0; !stopSignal; visited++) {
        if (visited && visited % 128 == 0 && !synchronous && editorNowMs() >= deadline) break;
        TSNode node = ts_tree_cursor_current_node(&scan->cursor);
        const char *type = ts_node_type(node);
        if (type[0] && !type[1] && strchr("()[]{}", type[0])) {
            TSPoint at = ts_node_start_point(node), end = ts_node_end_point(node);
            if (at.row == end.row && end.column == at.column + 1 && at.row < (uint32_t)E.numrows &&
                at.column < (uint32_t)E.row[at.row].size && E.row[at.row].chars[at.column] == type[0]) {
                if (E.syntaxBracketCount == E.syntaxBracketCapacity) {
                    E.syntaxBracketCapacity = editorGrowCapacity(E.syntaxBracketCapacity, E.syntaxBracketCount + 1);
                    E.syntaxBrackets = xrealloc(E.syntaxBrackets, E.syntaxBracketCapacity * sizeof(*E.syntaxBrackets));
                }
                size_t i = E.syntaxBracketCount++;
                E.syntaxBrackets[i] = (syntaxBracket){.point = at, .token = type[0]};
                editorPairBracket(i, &scan->top, &scan->depth);
            }
        } else if (!editorSyntaxLiteralType(type) && ts_tree_cursor_goto_first_child(&scan->cursor)) continue;
        while (!ts_tree_cursor_goto_next_sibling(&scan->cursor)) {
            if (!ts_tree_cursor_goto_parent(&scan->cursor)) {
                ts_tree_cursor_delete(&scan->cursor);
                *scan = (bracketScan){0};
                E.syntaxBracketsDirty = E.bracketRematch = 0;
                E.syntaxPaintDirty = 1;
                return;
            }
        }
    }
    scan->resumeAt = editorNowMs() + SYNTAX_RESUME_DELAY_MS;
}

static int editorSyntaxRainbowEnabled(void) {
    return E.syntaxLanguage == SYNTAX_C || E.syntaxLanguage == SYNTAX_NASM;
}

static void editorRainbowBrackets(int synchronous) {
    if (!E.syntaxBracketsDirty || !E.syntaxTree || !editorSyntaxRainbowEnabled()) return;
    if (E.bracketDirtyEnd == INT_MAX && (E.bracketScan.active || E.bracketScan.resumeAt || E.syntaxBytes > SYNTAX_PREVIEW_BYTES)) {
        editorBracketScan(synchronous);
        return;
    }
    TSQuery **bracketQuery = E.syntaxLanguage == SYNTAX_NASM ? &sharedNasmBracketQuery : &sharedBracketQuery;
    if (!*bracketQuery) {
        static const char query[] = "[\"(\" \")\" \"[\" \"]\" \"{\" \"}\"] @bracket";
        uint32_t offset = 0; TSQueryError error = TSQueryErrorNone;
        const TSLanguage *language = E.syntaxLanguage == SYNTAX_NASM ? tree_sitter_nasm() : tree_sitter_c();
        *bracketQuery = ts_query_new(language, query, (uint32_t)(sizeof(query) - 1), &offset, &error);
    }
    TSQueryCursor *cursor = editorSyntaxCursor();
    if (!cursor || !*bracketQuery) {
        E.syntaxBracketCount = 0;
        E.bracketDirtyFirst = 0;
        E.bracketDirtyEnd = INT_MAX;
        return;
    }
    uint32_t first = (uint32_t)E.bracketDirtyFirst;
    uint32_t end = (uint32_t)(E.bracketDirtyEnd < E.numrows ? E.bracketDirtyEnd : E.numrows);
    size_t start = editorBracketRowStart(first), next = editorBracketRowStart(end);
    if (first > end) start = next;
    int replaceAll = start == 0 && next == E.syntaxBracketCount;
    syntaxBracket local[64];
    syntaxBracket *found = replaceAll ? E.syntaxBrackets : local;
    size_t count = 0, capacity = replaceAll ? E.syntaxBracketCapacity : sizeof(local) / sizeof(*local);
    if (first < end) {
        ts_query_cursor_set_point_range(cursor, (TSPoint){first, 0}, (TSPoint){end, 0});
        ts_query_cursor_exec(cursor, *bracketQuery, ts_tree_root_node(E.syntaxTree));
        TSQueryMatch match;
        uint32_t capture;
        while (ts_query_cursor_next_capture(cursor, &match, &capture)) {
            TSNode node = match.captures[capture].node;
            TSPoint point = ts_node_start_point(node), finish = ts_node_end_point(node);
            if (point.row < first || point.row >= end || finish.row != point.row ||
                finish.column != point.column + 1 || point.column >= (uint32_t)E.row[point.row].size ||
                editorSyntaxLiteralNode(node)) continue;
            char token = E.row[point.row].chars[point.column];
            if (!editorClosingBracket(token) && token != ')' && token != ']' && token != '}') continue;
            if (count == capacity) {
                capacity = editorGrowCapacity(capacity, count + 1);
                if (found == local) {
                    found = xmalloc(capacity * sizeof(*found));
                    memcpy(found, local, count * sizeof(*found));
                } else found = xrealloc(found, capacity * sizeof(*found));
            }
            found[count++] = (syntaxBracket){.point = point, .token = token};
        }
    }
    if (replaceAll) {
        E.syntaxBrackets = found;
        E.syntaxBracketCount = count;
        E.syntaxBracketCapacity = capacity;
        editorPairBrackets();
    } else {
        int same = count == next - start;
        for (size_t i = 0; same && i < count; i++)
            same = found[i].token == E.syntaxBrackets[start + i].token;
        if (same) {
            for (size_t i = 0; i < count; i++) E.syntaxBrackets[start + i].point = found[i].point;
        } else {
            size_t total = E.syntaxBracketCount - (next - start) + count;
            if (total > E.syntaxBracketCapacity) {
                E.syntaxBracketCapacity = editorGrowCapacity(E.syntaxBracketCapacity, total);
                E.syntaxBrackets = xrealloc(E.syntaxBrackets, E.syntaxBracketCapacity * sizeof(*E.syntaxBrackets));
            }
            memmove(E.syntaxBrackets + start + count, E.syntaxBrackets + next,
                    (E.syntaxBracketCount - next) * sizeof(*E.syntaxBrackets));
            if (count) memcpy(E.syntaxBrackets + start, found, count * sizeof(*found));
            E.syntaxBracketCount = total;
        }
        if (!same || E.bracketRematch) editorPairBrackets();
        if (found != local) free(found);
    }
    E.syntaxBracketsDirty = E.bracketRematch = 0;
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
    if (E.syntaxLanguage == SYNTAX_MARKDOWN || E.syntaxLanguage == SYNTAX_MAKE) {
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
    if (E.parser) editorSyntaxParse();
    if (E.syntaxTree) {
        editorRainbowBrackets(1);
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
    if (E.syntaxBracketsDirty) return;
    for (size_t i = editorBracketRowStart((uint32_t)E.syntaxPaintFirst); i < E.syntaxBracketCount; i++) {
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

static uint64_t markdownCacheFingerprint(const char *s,size_t n){
    uint64_t h=UINT64_C(14695981039346656037);for(size_t i=0;i<n;i++){h^=(unsigned char)s[i];h*=UINT64_C(1099511628211);}return h;
}
static void markdownCacheUnlinkHash(markdownInlineCache *entry){
    markdownInlineCache **link=&E.mdCacheBuckets[entry->fingerprint%128];
    while(*link&&*link!=entry)link=&(*link)->hashNext;
    if(*link)*link=entry->hashNext;
}
static markdownInlineCache *editorMarkdownCacheFindKind(const TSRange *ranges, uint32_t count, uint32_t length, int kind) {
    if(!count||length>MD_CACHE_MAX_SOURCE||!E.mdCacheCount)return NULL;
    char source[MD_CACHE_MAX_SOURCE];
    if(!editorMarkdownSource(ranges[0],length,source,NULL))return NULL;
    uint64_t hash=markdownCacheFingerprint(source,length);
    for(markdownInlineCache *entry=E.mdCacheBuckets[hash%128];entry;entry=entry->hashNext){
        int same=entry->fingerprint==hash&&entry->kind==kind&&entry->sourceLength==length&&entry->rangeCount==count;
        for(uint32_t i=0;same&&i<count;i++){
            TSRange a=editorMarkdownRelativeRange(ranges[i],ranges[0].start_byte,ranges[0].start_point.row), b=entry->ranges[i];
            same=a.start_byte==b.start_byte&&a.end_byte==b.end_byte&&a.start_point.row==b.start_point.row&&a.start_point.column==b.start_point.column&&a.end_point.row==b.end_point.row&&a.end_point.column==b.end_point.column;
        }
        if(same&&!memcmp(source,entry->source,length)){
            markdownInlineCache **link=&E.mdInlineCache;
            while(*link!=entry)link=&(*link)->next;
            *link=entry->next;entry->next=E.mdInlineCache;E.mdInlineCache=entry;return entry;
        }
    }
    return NULL;
}
static markdownInlineCache *editorMarkdownCacheFind(const TSRange *ranges, uint32_t count, uint32_t length) {
    return editorMarkdownCacheFindKind(ranges, count, length, 0);
}

static void editorMarkdownCacheStore(markdownInlineCache *entry) {
    entry->cost = sizeof(*entry) + entry->sourceLength + (size_t)entry->rangeCount * sizeof(*entry->ranges) + entry->spanCapacity * sizeof(*entry->spans);
    if (entry->cost > MD_CACHE_MAX_BYTES || !markdownGlobalMakeRoom(entry->cost)) { editorMarkdownFreeCacheEntry(entry); return; }
    while (E.mdInlineCache && (E.mdCacheCount >= MD_CACHE_MAX_ENTRIES ||
                              E.mdCacheBytes > MD_CACHE_MAX_BYTES - entry->cost)) {
        markdownInlineCache **tail = &E.mdInlineCache;
        while ((*tail)->next) tail = &(*tail)->next;
        E.mdCacheBytes -= (*tail)->cost;
        E.mdCacheCount--;
        markdownCacheUnlinkHash(*tail);
        editorMarkdownFreeCacheEntry(*tail);
        *tail = NULL;
    }
    entry->fingerprint=markdownCacheFingerprint(entry->source,entry->sourceLength);
    size_t bucket=entry->fingerprint%128;entry->hashNext=E.mdCacheBuckets[bucket];E.mdCacheBuckets[bucket]=entry;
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
    } else if (!strcmp(type, "link_text") || !strcmp(type, "image_description")) {
        TSNode parent = ts_node_parent(node);
        if (ts_node_is_null(parent) || ts_node_has_error(parent)) return;
        int image = !strcmp(ts_node_type(parent), "image");
        if (!image && strcmp(ts_node_type(parent), "inline_link")) return;
        TSPoint a = ts_node_start_point(node), b = ts_node_end_point(node);
        TSPoint first = ts_node_start_point(parent), last = ts_node_end_point(parent);
        if (editorMarkdownPointBefore(a, b)) {
            int icon = 0;
            if (NERD_MARKDOWN_ICONS && first.row == a.row && first.column < a.column) {
                for (uint32_t j = 0; j < used; j++) {
                    if (!editorMarkdownPointBefore(first, ranges[j].start_point) && !editorMarkdownPointBefore(ranges[j].end_point, a)) {
                        unsigned char op = image ? MD_IMAGE_ICON : MD_LINK_ICON;
                        if (paint) editorSyntaxPaintRange(first, a, op);
                        editorMarkdownRemember(entry, first, a, op, ranges[0].start_point.row);
                        icon = 1; break;
                    }
                }
            }
            if (!icon) editorMarkdownInlineHide(first, a, ranges, used, entry, paint);
            editorMarkdownInlineHide(b, last, ranges, used, entry, paint);
        }
    }
}

static void markdownMarkLiteralSpan(unsigned char *mask,size_t length,uint32_t row,TSPoint a,TSPoint b,int strict){
    if(!mask||row<a.row||row>b.row)return;
    size_t first=row==a.row?(size_t)a.column+(size_t)strict:0;
    size_t end=row==b.row?b.column:length;
    if(end>length)end=length;
    if(first<end)memset(mask+first,1,end-first);
}
static int editorMarkdownDefinitionMarker(const erow *row) {
    const char *s = row->chars;
    int x = row->firstNonblank;
    return x <= 3 && s[x] == ':' && s[x+1] == ' ' && s[x+2] ? x : -1;
}

/* Check the complete inline node, including offscreen delimiters. A plain
   paragraph can span thousands of rows and exceed the inline cache limit. */
static int editorMarkdownPlainInline(TSPoint start, TSPoint end) {
    static const unsigned char delimiter[256] = {
        ['*']=1, ['_']=1, ['~']=1, ['[']=1, ['<']=1, ['`']=1, ['\\']=1, ['$']=1
    };
    if (end.row >= (uint32_t)E.numrows) return 0;
    for (uint32_t y = start.row; y <= end.row; y++) {
        const erow *row = &E.row[y];
        uint32_t first = y == start.row ? start.column : 0;
        uint32_t last = y == end.row ? end.column : (uint32_t)row->size;
        if (first > last || last > (uint32_t)row->size) return 0;
        /* Trailing spaces may mark a hard line break. */
        if (y != end.row && last && (row->chars[last-1] == ' ' || row->chars[last-1] == '\t')) return 0;
        for (uint32_t x = first; x < last; x++)
            if (delimiter[(unsigned char)row->chars[x]]) return 0;
    }
    return 1;
}

static int editorProcessMarkdownInlineProbe(TSNode node,const TSPoint *probe,unsigned char *mask,size_t maskLen) {
    uint32_t count = ts_node_named_child_count(node);
    uint32_t first = ts_node_start_byte(node), last = ts_node_end_byte(node);
    TSPoint start = ts_node_start_point(node), end = ts_node_end_point(node);
    if (first >= last) return 0;
    if (probe && last - first > MD_CACHE_MAX_SOURCE) {markdownMarkLiteralSpan(mask,maskLen,probe->row,start,end,0);return 1;}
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
    /* Record extension candidates only. Ordinary prose needs no new paint
       allocation; this also keeps the existing inline parser cache cheap. */
    if (!probe) for (uint32_t j=0;j<used;j++) {
        TSPoint a=ranges[j].start_point,b=ranges[j].end_point;
        uint32_t y=a.row>(uint32_t)E.syntaxPaintFirst?a.row:(uint32_t)E.syntaxPaintFirst;
        for (;y<(uint32_t)E.syntaxPaintEnd && y<=b.row && y<(uint32_t)E.numrows;y++) {
            erow *row=&E.row[y]; uint32_t n=(uint32_t)row->size;
            if (n>65536u) continue;
            uint32_t from=y==a.row?a.column:0,to=y==b.row?b.column:n;
            if (to>n) to=n;
            int term = !E.mdExtensionsOff && y+1<(uint32_t)E.numrows &&
                       editorMarkdownDefinitionMarker(&E.row[y+1])>=0;
            if (term && from<to) { editorMarkdownAddRun(row,from,to,MD_INLINE_RANGE); continue; }
            for (uint32_t x=from;x+1<to;x++) {
                if ((!E.mdExtensionsOff && row->chars[x] && strchr("~^:<", row->chars[x])) ||
                    (!E.mdExtensionsOff && row->chars[x]=='+' && row->chars[x+1]=='+') ||
                    row->chars[x]=='$' || (row->chars[x]=='=' && row->chars[x+1]=='=') || (row->chars[x]=='[' && row->chars[x+1]=='^') || (row->chars[x]=='<' && x+5<=to && !memcmp(row->chars+x,"<kbd>",5))) {
                    editorMarkdownAddRun(row,from,to,MD_INLINE_RANGE); break;
                }
            }
        }
    }
    if (!probe && !count && editorMarkdownPlainInline(start, end)) return 0;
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
                markdownMarkLiteralSpan(mask,maskLen,probe->row,span.start,span.end,1);
                if (editorMarkdownInsideCode(span.start, span.end, *probe)) { literal = 1; if(!mask)break; }
            }
        } else editorMarkdownReplay(entry, ranges[0].start_point.row);
        if (ranges != &single) free(ranges);
        return literal;
    }
    TSTree *tree = NULL;
    if (ts_parser_set_included_ranges(sharedMarkdownInlineParser, ranges, used)) {
        TSInput input = {.payload = activeBuffer, .read = editorSyntaxRead, .encoding = TSInputEncodingUTF8};
        ts_parser_reset(sharedMarkdownInlineParser);
        tree = editorParseBudgeted(sharedMarkdownInlineParser, NULL, input);
    }
    if (!tree) { if(probe)markdownMarkLiteralSpan(mask,maskLen,probe->row,ts_node_start_point(node),ts_node_end_point(node),0);if (ranges != &single) free(ranges); return probe != NULL; }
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
            if (len == 8 && !memcmp(name, "md_image", 8)) {
                TSPoint from = ts_node_start_point(cap.node), to = ts_node_end_point(cap.node);
                if (from.row == to.row && !ts_node_has_error(cap.node)) {
                    if (!probe) editorSyntaxPaintRange(from, to, MD_IMAGE_PREVIEW);
                    editorMarkdownRemember(&entry, from, to, MD_IMAGE_PREVIEW, ranges[0].start_point.row);
                }
                continue;
            }
            unsigned char hl = editorSyntaxType(name, len);
            if (len == 11 && !memcmp(name, "md_html_tag", 11)) {
                TSPoint at = ts_node_start_point(cap.node);
                if (ts_node_has_error(cap.node) || at.row >= (uint32_t)E.numrows ||
                    at.column >= (uint32_t)E.row[at.row].size ||
                    strncmp(E.row[at.row].chars+at.column,"<!--",4)) continue;
                hl = MD_HTML_COMMENT;
            }
            if ((len == 10 && !memcmp(name, "md_conceal", 10)) || !strcmp(ts_node_type(cap.node), "link_text") || !strcmp(ts_node_type(cap.node), "image_description")) {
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
                    if(hl==HL_MD_CODE){markdownMarkLiteralSpan(mask,maskLen,probe->row,from,to,1);
                        if(editorMarkdownInsideCode(from,to,*probe))literal=1;}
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
static int editorProcessMarkdownInline(TSNode node,const TSPoint *probe){return editorProcessMarkdownInlineProbe(node,probe,NULL,0);}

static int editorMarkdownFenceLanguage(TSNode node);

/* Fence labels are independent of installed Tree-sitter grammars. */
typedef struct markdownFenceIcon {
    const char *aliases, *glyph, *color;
} markdownFenceIcon;

static const markdownFenceIcon markdownFenceIcons[] = {
    {"", "\uF121", MOCHA_OVERLAY},
    {"python py python3 py3", "\uE606", MOCHA_YELLOW},
    {"c h", "\uE61E", MOCHA_BLUE},
    {"cpp c++ cxx cc hpp", "\uE61D", MOCHA_SKY},
    {"nasm asm assembly x86", "\uE637", MOCHA_PEACH},
    {"javascript js node jsx", "\uE60C", MOCHA_YELLOW},
    {"typescript ts tsx", "\uE628", MOCHA_BLUE},
    {"rust rs", "\uE7A8", MOCHA_PEACH},
    {"go golang", "\uE627", MOCHA_SKY},
    {"bash sh zsh fish shell console", "\uE795", MOCHA_GREEN},
    {"java", "\uE738", MOCHA_RED},
    {"kotlin kt", "\uE634", MOCHA_MAUVE},
    {"swift", "\uE699", MOCHA_PEACH},
    {"csharp cs c#", "\uE648", MOCHA_GREEN},
    {"lua", "\uE620", MOCHA_BLUE},
    {"elisp emacs-lisp", "\uE632", MOCHA_MAUVE},
    {"lisp common-lisp cl", "\uE6B0", MOCHA_PEACH},
    {"ruby rb", "\uE739", MOCHA_RED},
    {"php", "\uE73D", MOCHA_MAUVE},
    {"html html5", "\uE736", MOCHA_PEACH},
    {"css scss sass", "\uE749", MOCHA_BLUE},
    {"json jsonc json5", "\uE80B", MOCHA_YELLOW},
    {"yaml yml", "\uE6A8", MOCHA_MAUVE},
    {"toml", "\uE6B2", MOCHA_PEACH},
    {"xml svg", "\uE619", MOCHA_PEACH},
    {"sql sqlite", "\uE64D", MOCHA_TEAL},
    {"markdown md", "\uE73E", MOCHA_BLUE},
    {"vim vimscript", "\uE62B", MOCHA_GREEN},
    {"zig", "\uE6A9", MOCHA_PEACH},
    {"dockerfile docker", "\uE650", MOCHA_SKY},
    {"diff patch", "\uE702", MOCHA_PEACH},
    {"make makefile", "\uE673", MOCHA_TEAL},
    {"cmake", "\uE794", MOCHA_TEAL},
    {"powershell ps1 pwsh", "\uE683", MOCHA_BLUE},
    {"text txt plaintext", "\uE64E", MOCHA_SUBTEXT},
};

static unsigned int editorMarkdownFenceIconId(const char *label, size_t len) {
    if (!len) return 0;
    for (unsigned int i = 1; i < sizeof(markdownFenceIcons) / sizeof(markdownFenceIcons[0]); i++) {
        const char *key = markdownFenceIcons[i].aliases;
        while (*key) {
            size_t n = strcspn(key, " ");
            if (n == len && !strncasecmp(key, label, n)) return i;
            key += n;
            if (*key) key++;
        }
    }
    return 0;
}

static const markdownFenceIcon *editorMarkdownFenceIcon(unsigned int id) {
    if (id >= sizeof(markdownFenceIcons) / sizeof(markdownFenceIcons[0])) id = 0;
    return &markdownFenceIcons[id];
}

static void editorMarkdownDecorateFence(TSNode node, erow *row, uint32_t start, uint32_t end) {
    /* A delimiter is an opening fence only if it is the first delimiter
       of its own fenced block; the closing fence may be outside the viewport. */
    TSNode parent = ts_node_parent(node);
    int opening = 0;
    if (!ts_node_is_null(parent) && !strcmp(ts_node_type(parent), "fenced_code_block")) {
        uint32_t count = ts_node_named_child_count(parent);
        for (uint32_t i = 0; i < count; i++) {
            TSNode child = ts_node_named_child(parent, i);
            if (!strcmp(ts_node_type(child), "fenced_code_block_delimiter")) {
                opening = ts_node_eq(child, node);
                break;
            }
        }
    }
    editorMarkdownAddRun(row, start, end, MD_CODE_BG);
    if (!opening) {
        editorMarkdownAddRun(row, start, end, MD_HIDE);
        return;
    }
    TSPoint blockEnd = ts_node_end_point(parent);
    uint32_t lineEnd = blockEnd.row + (blockEnd.column != 0);
    uint32_t children = ts_node_named_child_count(parent);
    if (children) {
        TSNode lastNode = ts_node_named_child(parent, children - 1);
        if (!ts_node_eq(lastNode, node) && !strcmp(ts_node_type(lastNode), "fenced_code_block_delimiter"))
            lineEnd = ts_node_start_point(lastNode).row;
    }
    uint32_t startRow = ts_node_start_point(node).row;
    uint32_t lines = lineEnd > startRow ? lineEnd - startRow - 1 : 0;
    if (lines > 0x7fffffu) lines = 0x7fffffu;
    uint32_t first = end, limit = (uint32_t)row->size;
    while (first < limit && (row->chars[first] == ' ' || row->chars[first] == '\t')) first++;
    uint32_t last = first;
    while (last < limit && row->chars[last] != ' ' && row->chars[last] != '\t') last++;
    unsigned int id = editorMarkdownFenceIconId(row->chars + first, last - first);
    editorMarkdownAddRun(row,start,end,MD_FENCE_HEADER|(id<<8));
    unsigned int countInfo=lines|(first==last?0x800000u:0);
    editorMarkdownAddRun(row,limit,limit,MD_FENCE_COUNT|(countInfo<<8));
    if (NERD_MARKDOWN_ICONS) {
        editorMarkdownAddRun(row, start, first, MD_FENCE_ICON | (id << 8));
    } else {
        editorMarkdownAddRun(row, start, first, MD_HIDE);
    }
}

static void editorMarkdownHeadingIcon(erow *row, uint32_t at, unsigned int level) {
    if (level >= 1 && level <= 6 && at <= (uint32_t)row->size)
        editorMarkdownAddRun(row, at, at, MD_HEADING_ICON | (level << 8));
}

/* Decorations are cached with the syntax paint runs, never written to the buffer. */
typedef struct { const char *name, *icon, *fg, *bg; } markdownCalloutStyle;
static const markdownCalloutStyle mdCallouts[] = {
    {"NOTE", "\uF05A", MOCHA_BLUE, "\x1b[48;2;37;46;66m"},
    {"TIP", "\uF0EB", MOCHA_GREEN, "\x1b[48;2;38;55;47m"},
    {"IMPORTANT", "\uF02D", MOCHA_MAUVE, "\x1b[48;2;48;43;66m"},
    {"WARNING", "\uF071", MOCHA_YELLOW, "\x1b[48;2;56;53;45m"},
    {"CAUTION", "\uF06A", MOCHA_RED, "\x1b[48;2;57;43;58m"},
    {"BUG", "\uF188", MOCHA_RED, "\x1b[48;2;57;43;58m"},
    {"SUCCESS", "\uF058", MOCHA_GREEN, "\x1b[48;2;38;55;47m"},
    {"QUESTION", "\uF059", MOCHA_TEAL, "\x1b[48;2;37;51;60m"}
};
static unsigned int editorMarkdownCalloutId(const char *s, size_t len) {
    for (size_t i = 0; i < sizeof(mdCallouts)/sizeof(*mdCallouts); i++)
        if (strlen(mdCallouts[i].name) == len && !strncasecmp(s, mdCallouts[i].name, len)) return (unsigned int)i+1;
    return 0;
}
static void editorMarkdownCallout(TSNode node) {
    TSPoint a=ts_node_start_point(node), b=ts_node_end_point(node);
    if (a.row >= (uint32_t)E.numrows) return;
    erow *row=&E.row[a.row]; uint32_t x=a.column, n=(uint32_t)row->size;
    if (x>=n || row->chars[x++]!='>') return;
    while (x<n && (row->chars[x]==' ' || row->chars[x]=='\t')) x++;
    if (x+3>=n || row->chars[x]!='[' || row->chars[x+1]!='!') return;
    uint32_t end=x+2;
    while (end<n && end-x<=24 && row->chars[end]!=']') end++;
    if (end>=n || row->chars[end]!=']') return;
    unsigned int id=editorMarkdownCalloutId(row->chars+x+2,end-x-2);
    if (!id) return;
    uint32_t first=a.row>(uint32_t)E.syntaxPaintFirst?a.row:(uint32_t)E.syntaxPaintFirst;
    uint32_t stop=b.row+(b.column!=0);
    if (stop>(uint32_t)E.syntaxPaintEnd) stop=(uint32_t)E.syntaxPaintEnd;
    for (uint32_t y=first;y<stop;y++) {
        erow *line = &E.row[y];
        editorMarkdownAddRun(line, 0, (uint32_t)line->size, MD_CALLOUT_BG | (id << 8));
        /* Explicit prefixes on continuation lines share the callout's rail. */
        if (y != a.row && a.column < (uint32_t)line->size && line->chars[a.column] == '>')
            editorMarkdownAddRun(line, a.column, a.column + 1, MD_QUOTE_BAR);
    }
    if (a.row>=first && a.row<stop) editorMarkdownAddRun(row,x,end+1,MD_CALLOUT_LABEL|(id<<8));
}
static void editorMarkdownCountTasks(TSNode node, unsigned *done, unsigned *total, unsigned *budget, unsigned depth) {
    if (!*budget || depth>64 || *total>=4095) { *budget=0; return; }
    --*budget;
    const char *type=ts_node_type(node);
    if (!strcmp(type,"task_list_marker_checked")) { ++*done; ++*total; return; }
    if (!strcmp(type,"task_list_marker_unchecked")) { ++*total; return; }
    /* Inline text and code have no task markers. */
    if (!strcmp(type,"inline") || !strcmp(type,"fenced_code_block") || !strcmp(type,"indented_code_block")) return;
    uint32_t n=ts_node_named_child_count(node);
    for (uint32_t i=0;i<n && *budget;i++) editorMarkdownCountTasks(ts_node_named_child(node,i),done,total,budget,depth+1);
}
static void editorMarkdownList(TSNode node) {
    TSPoint a=ts_node_start_point(node);
    if (a.row<(uint32_t)E.syntaxPaintFirst || a.row>=(uint32_t)E.syntaxPaintEnd || a.row>=(uint32_t)E.numrows) return;
    TSNode parent=ts_node_parent(node);
    for (unsigned depth=0;depth<64 && !ts_node_is_null(parent);depth++,parent=ts_node_parent(parent))
        if (!strcmp(ts_node_type(parent),"list")) return;
    unsigned done=0,total=0,budget=8192;
    editorMarkdownCountTasks(node,&done,&total,&budget,0);
    if (!budget || !total) return;
    erow *row=&E.row[a.row];
    editorMarkdownAddRun(row,(uint32_t)row->size,(uint32_t)row->size,MD_TASK_COUNT|(done<<8)|(total<<20));
}
static unsigned editorMarkdownListDepth(TSNode node) {
    unsigned level=0;
    for (unsigned i=0;i<64;i++) {
        node=ts_node_parent(node); if (ts_node_is_null(node)) break;
        if (!strcmp(ts_node_type(node),"list")) ++level;
    }
    return level?level-1:0;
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
    } else if (!strcmp(type, "list_marker_minus") || !strcmp(type, "list_marker_star") || !strcmp(type, "list_marker_plus") || !strcmp(type,"list_marker_dot") || !strcmp(type,"list_marker_parenthesis")) {
        if (a.column < end) {
            unsigned depth=editorMarkdownListDepth(node);
            if (strchr("-+*",row->chars[a.column])) editorMarkdownAddRun(row,a.column,a.column+1,MD_BULLET|((depth%3)<<8));
            /* Preserve ordered markers. Draw one guide per nesting level,
               and only replace leading ASCII spaces, not content or tabs. */
            uint32_t lead=0;
            while (lead<a.column && row->chars[lead]==' ') lead++;
            unsigned guides=depth<lead?depth:lead;
            if (lead==a.column) for (unsigned i=0;i<guides;i++) {
                uint32_t at=(uint32_t)(((uint64_t)i*lead)/guides);
                editorMarkdownAddRun(row,at,at+1,MD_LIST_GUIDE|((i%3)<<8));
            }
        }
    } else if (!strcmp(type, "task_list_marker_checked") || !strcmp(type, "task_list_marker_unchecked")) {
        if (end >= a.column + 3) {
            int checked=!strcmp(type,"task_list_marker_checked");
            editorMarkdownAddRun(row,a.column,a.column+3,checked?MD_CHECK:MD_UNCHECK);
            if (checked) editorMarkdownAddRun(row,a.column+3,(uint32_t)row->size,MD_TASK_DONE);
        }
    } else if (!strcmp(type, "block_quote_marker")) {
        if (a.column < end && row->chars[a.column] == '>') editorMarkdownAddRun(row, a.column, a.column + 1, MD_QUOTE_BAR);
    } else if (!strcmp(type, "thematic_break")) {
        editorMarkdownAddRun(row, a.column, end, MD_RULE);
    } else if (!strcmp(type, "fenced_code_block_delimiter")) {
        editorMarkdownDecorateFence(node, row, a.column, end);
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
    TSTree *tree = editorParseBudgeted(*parser, NULL, input);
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

static int markdownMathScript(int c, int sub);
static void markdownMathGlyph(erow *r, int a, int b, int cp);

static int markdownInlineClear(const unsigned char *mask, int first, int last) {
    for (int x = first; x < last; x++) if ((mask[x] & 15) != 1) return 0;
    return 1;
}

static void editorMarkdownExtraInline(erow *row, unsigned char *mask) {
    const char *s = row->chars;
    int n = row->size;
    /* Bare URLs may be plain text in the grammar. Exclude their whole token. */
    for (int a = 0; a < n;) {
        int b = a;
        while (b < n && !isspace((unsigned char)s[b])) b++;
        for (int x = a; x < b; x++) {
            int url = (x + 3 <= b && !memcmp(s + x, "://", 3)) ||
                      (x + 7 <= b && !strncasecmp(s + x, "mailto:", 7)) ||
                      (x + 4 <= b && !strncasecmp(s + x, "www.", 4));
            if (url) { for (int j=a;j<b;j++) mask[j] |= 2; break; }
        }
        a = b + 1;
    }

    int marker = editorMarkdownDefinitionMarker(row);
    int y = (int)(row - E.row);
    if (marker >= 0 &&
        (mask[marker] & 15) == 1 && y > E.syntaxPaintFirst) {
        erow *term = &E.row[y-1];
        markdownRowPaint *p = term->mdPaint;
        int at = term->firstNonblank;
        if (p && at < term->size) {
            for (size_t i=0;i<p->nextCount;i++) {
                unsigned kind=p->next[i].hl&255u;
                int hasTerm=kind==MD_INLINE_RANGE && !strchr("#>|-`+*:",term->chars[at]);
                if (!hasTerm && kind!=MD_DEFINITION) continue;
                if (hasTerm) editorMarkdownAddRun(term,(uint32_t)at,(uint32_t)term->size,HL_MD_STRONG);
                editorMarkdownAddRun(row,(uint32_t)marker,(uint32_t)marker+1,MD_DEFINITION);
                mask[marker] |= 8;
                break;
            }
        }
    }
    static const struct {const char *name; int cp;} emoji[] = {
        {"rocket", 0x1f680}, {"warning", 0x26a0}, {"white_check_mark", 0x2705},
        {"x", 0x274c}, {"smile", 0x1f604}, {"fire", 0x1f525}, {"star", 0x2b50},
        {"thumbsup", 0x1f44d}, {"bulb", 0x1f4a1}, {"tada", 0x1f389}, {"heart", 0x2764}, {"bug", 0x1f41b}
    };
    int markEnd = 0, commentEnd = 0;
    for (int x = 0; x < n; x++) {
        char c = s[x];
        /* Check escapes only at possible openers. Walking backwards at every
           backslash would repeatedly scan the same run of backslashes. */
        if (c != '<' && c != ':' && c != '~' && c != '^' && c != '+') continue;
        if (((mask[x] & 15) != 1 && !(c=='~' && (mask[x]&15)==9)) ||
            editorMarkdownEscaped(row,x)) continue;
        if (c == '<' && x + 4 <= n && !memcmp(s+x,"<!--",4) && markdownInlineClear(mask,x,x+4)) {
            if (commentEnd < x+4) {
                const char *end = strstr(s+x+4,"-->");
                commentEnd = end ? (int)(end-s) : n;
            }
            if (commentEnd < n) {
                int stop = commentEnd + 3;
                editorMarkdownAddRun(row,x,stop,MD_HIDE);
                for (int j=x;j<stop;j++) mask[j] |= 8;
                x=stop-1;
            }
        } else if (c == ':' && x + 2 < n &&
                   (x==0 || (!isalnum((unsigned char)s[x-1]) && s[x-1]!='_'))) {
            int end = x + 1;
            while (end < n && end - x <= 24 && (isalnum((unsigned char)s[end]) || s[end]=='_')) end++;
            if (end > x+1 && end < n && s[end]==':' && markdownInlineClear(mask,x,end+1)) {
                for (size_t i=0;i<sizeof(emoji)/sizeof(*emoji);i++) {
                    if (strlen(emoji[i].name)==(size_t)(end-x-1) && !memcmp(s+x+1,emoji[i].name,(size_t)(end-x-1)) &&
                        utf8Width(emoji[i].cp) > 0) {
                        markdownMathGlyph(row,x,end+1,emoji[i].cp);
                        x=end;
                        break;
                    }
                }
            }
        } else if ((c == '~' || c == '^') && x > 0 && x + 2 < n &&
                   !isspace((unsigned char)s[x-1]) && s[x-1] != c && s[x-1] != '[' && s[x+1] != c) {
            int end = x + 1;
            while (end<n && end-x<=16 && markdownMathScript((unsigned char)s[end], c=='~') &&
                   (mask[end]&15)==1) end++;
            if (end>x+1 && end<n && s[end]==c && (end+1==n || s[end+1]!=c) &&
                ((mask[end]&15)==1 || (c=='~' && (mask[end]&15)==9))) {
                editorMarkdownAddRun(row,x,x+1,MD_HIDE);
                for (int j=x+1;j<end;j++) markdownMathGlyph(row,j,j+1,markdownMathScript((unsigned char)s[j],c=='~'));
                editorMarkdownAddRun(row,end,end+1,MD_HIDE);
                x=end;
            }
        } else if ((c=='+' && x+4<n && s[x+1]=='+' &&
                    (x==0 || (s[x-1]!='+' && s[x-1]!='_' && !isalnum((unsigned char)s[x-1]))) &&
                    !isspace((unsigned char)s[x+2]) && s[x+2]!='+') ||
                   (c=='<' && x+6<n && !strncasecmp(s+x,"<mark>",6))) {
            int underline = c=='+';
            int open = underline ? 2 : 6, close = underline ? 2 : 7;
            if (!underline && markEnd < x+open) {
                const char *end = strcasestr(s+x+open,"</mark>");
                markEnd = end ? (int)(end-s) : n;
            }
            const char *end = underline ? strstr(s+x+open,"++") : markEnd < n ? s+markEnd : NULL;
            if (!end) continue;
            int b = (int)(end-s), stop = b+close;
            if (b==x+open || stop-x>4096 ||
                (underline && (isspace((unsigned char)s[b-1]) || (stop<n && s[stop]=='+'))) ||
                !markdownInlineClear(mask,x,stop) || editorMarkdownEscaped(row,b)) continue;
            editorMarkdownAddRun(row,x,x+open,MD_HIDE);
            editorMarkdownAddRun(row,x+open,b,underline?HL_MD_UNDERLINE:HL_MD_HIGHLIGHT);
            editorMarkdownAddRun(row,b,stop,MD_HIDE);
            x=stop-1;
        }
    }
}

/* Bounded extension scanner: only actual inline ranges, never fenced code,
   code spans, links, or concealed syntax.  No parser dependency for ==text==. */
static void editorMarkdownExtensions(erow *row) {
    if (!row->mdPaint || row->size<3 || row->size>65536) return;
    const char *text = row->chars;
    int extra = !E.mdExtensionsOff && (strpbrk(text, "~^:<") || strstr(text, "++"));
    if (!extra && !strstr(text,"==") && !strstr(text,"[^") && !strstr(text,"<kbd>")) return;
    markdownRowPaint *p=row->mdPaint;
    int candidate=0;
    for (size_t i=0;i<p->nextCount;i++) if ((p->next[i].hl&255u)==MD_INLINE_RANGE) {candidate=1;break;}
    if (!candidate) return;
    static unsigned char scratch[65536];
    unsigned char *mask=scratch;memset(mask,0,(size_t)row->size);
    size_t n=p->nextCount;
    for (size_t i=0;i<n;i++) {
        markdownRun q=p->next[i]; unsigned kind=q.hl&255u;
        unsigned char flag=kind==MD_INLINE_RANGE?1:(kind==HL_MD_CODE || kind==MD_LINK_ICON || kind==MD_IMAGE_ICON || kind==MD_CODE_BG?2:kind==HL_MD_LINK?4:kind==MD_HIDE?8:0);
        if (flag) for (uint32_t j=q.from;j<q.to && j<(uint32_t)row->size;j++) mask[j]|=flag;
    }
    if (extra) editorMarkdownExtraInline(row, mask);
    int open=-1;
    for (int x=0;x<row->size;x++) {
        if (!(mask[x]&1) || (mask[x]&6)) { open=-1; continue; }
        /* Concealed emphasis delimiters may occur inside a highlight span. */
        if (mask[x]&8) continue;
        if (row->chars[x]=='<' && x+5<row->size && !memcmp(row->chars+x,"<kbd>",5) && !editorMarkdownEscaped(row,x)) {
            int end=x+5;
            while (end+6<=row->size && end-x<=256 && (mask[end]&7)==1 && row->chars[end]!='<') end++;
            if (end>x+5 && end+6<=row->size && !memcmp(row->chars+end,"</kbd>",6)) {
                int ok=1; for (int k=x;k<end+6;k++) if ((mask[k]&7)!=1) {ok=0;break;}
                if (ok) { editorMarkdownAddRun(row,x,x+5,MD_HIDE); editorMarkdownAddRun(row,x+5,end,HL_MD_KEYCAP); editorMarkdownAddRun(row,end,end+6,MD_HIDE); x=end+5; continue; }
            }
        }
        if (x+1>=row->size || (mask[x+1]&3)!=1) continue;
        if (!((row->chars[x]=='=' && row->chars[x+1]=='=') || (row->chars[x]=='[' && row->chars[x+1]=='^'))) continue;
        if (editorMarkdownEscaped(row,x)) continue;
        if (mask[x]==1 && mask[x+1]==1 && row->chars[x]=='=' && row->chars[x+1]=='=' && (x==0 || row->chars[x-1]!='=') && (x+2==row->size || row->chars[x+2]!='=')) {
            if (open>=0 && x>open+2 && row->chars[x-1]!=' ' && row->chars[x-1]!='\t') {
                editorMarkdownAddRun(row,open,open+2,MD_HIDE);
                editorMarkdownAddRun(row,open+2,x,HL_MD_HIGHLIGHT);
                editorMarkdownAddRun(row,x,x+2,MD_HIDE); open=-1;
            } else open=(x+2<row->size && row->chars[x+2]!=' ' && row->chars[x+2]!='\t')?x:-1;
            x++; continue;
        }
        if (row->chars[x]=='[' && row->chars[x+1]=='^' && mask[x]==1 && mask[x+1]==1 && NERD_MARKDOWN_ICONS) {
            int end=x+2;
            while (end<row->size && end-x<=130 && (mask[end]&3)==1 && row->chars[end]!=']' && row->chars[end]!=' ' && row->chars[end]!='\t' && row->chars[end]!='[') end++;
            if (end>x+2 && end<row->size && (mask[end]&3)==1 && row->chars[end]==']' && !editorMarkdownEscaped(row,end) && (end+1==row->size || (row->chars[end+1]!='(' && row->chars[end+1]!='['))) {
                editorMarkdownAddRun(row,x,x+2,MD_FOOT_ICON);
                editorMarkdownAddRun(row,x+2,end,HL_MD_LINK);
                editorMarkdownAddRun(row,end,end+1,MD_HIDE); x=end; open=-1;
            }
        }
    }
}

/* Math is a display-only extension. Unknown commands and unsupported groups
   remain source text. Only complete paired delimiters are concealed. */
static int markdownMathCommand(const char *s,int n){
    static const struct {const char *name; int cp;} symbols[]={
        {"Delta",0x0394},
        {"Gamma",0x0393},
        {"Lambda",0x039b},
        {"Leftarrow",0x21d0},
        {"Leftrightarrow",0x21d4},
        {"Omega",0x03a9},
        {"Phi",0x03a6},
        {"Pi",0x03a0},
        {"Psi",0x03a8},
        {"Rightarrow",0x21d2},
        {"Sigma",0x03a3},
        {"Theta",0x0398},
        {"Xi",0x039e},
        {"alpha",0x03b1},
        {"angle",0x2220},
        {"approx",0x2248},
        {"beta",0x03b2},
        {"cap",0x2229},
        {"cdot",0x22c5},
        {"cdots",0x22ef},
        {"chi",0x03c7},
        {"circ",0x2218},
        {"cup",0x222a},
        {"delta",0x03b4},
        {"div",0x00f7},
        {"dots",0x2026},
        {"emptyset",0x2205},
        {"epsilon",0x03b5},
        {"equiv",0x2261},
        {"eta",0x03b7},
        {"exists",0x2203},
        {"forall",0x2200},
        {"gamma",0x03b3},
        {"ge",0x2265},
        {"geq",0x2265},
        {"iint",0x222c},
        {"in",0x2208},
        {"infty",0x221e},
        {"int",0x222b},
        {"iota",0x03b9},
        {"kappa",0x03ba},
        {"lambda",0x03bb},
        {"ldots",0x2026},
        {"le",0x2264},
        {"leftarrow",0x2190},
        {"leftrightarrow",0x2194},
        {"leq",0x2264},
        {"mp",0x2213},
        {"mu",0x03bc},
        {"nabla",0x2207},
        {"ne",0x2260},
        {"neq",0x2260},
        {"notin",0x2209},
        {"nu",0x03bd},
        {"omega",0x03c9},
        {"oplus",0x2295},
        {"otimes",0x2297},
        {"parallel",0x2225},
        {"partial",0x2202},
        {"perp",0x22a5},
        {"phi",0x03c6},
        {"pi",0x03c0},
        {"pm",0x00b1},
        {"prod",0x220f},
        {"psi",0x03c8},
        {"rho",0x03c1},
        {"rightarrow",0x2192},
        {"sigma",0x03c3},
        {"sqrt",0x221a},
        {"subset",0x2282},
        {"subseteq",0x2286},
        {"sum",0x2211},
        {"supset",0x2283},
        {"tau",0x03c4},
        {"theta",0x03b8},
        {"times",0x00d7},
        {"to",0x2192},
        {"varepsilon",0x03b5},
        {"varphi",0x03d5},
        {"vartheta",0x03d1},
        {"xi",0x03be},
        {"zeta",0x03b6}
    };
    size_t lo=0,hi=sizeof(symbols)/sizeof(*symbols);
    while(lo<hi){size_t m=lo+(hi-lo)/2;int c=strncmp(s,symbols[m].name,(size_t)n);if(!c&&symbols[m].name[n]==0)return symbols[m].cp;if(c<0||!c)hi=m;else lo=m+1;}
    return 0;
}
static int markdownMathScript(int c,int sub){
    static const int sup[]={0x2070,0x00b9,0x00b2,0x00b3,0x2074,0x2075,0x2076,0x2077,0x2078,0x2079};
    if(c>='0'&&c<='9')return sub?0x2080+c-'0':sup[c-'0'];
    const char *keys="+-=()";const char *q=strchr(keys,c);if(c&&q)return (sub?0x208a:0x207a)+(int)(q-keys);
    if(sub){switch(c){case 'a':return 0x2090;case 'e':return 0x2091;case 'h':return 0x2095;case 'i':return 0x1d62;case 'j':return 0x2c7c;case 'k':return 0x2096;case 'l':return 0x2097;case 'm':return 0x2098;case 'n':return 0x2099;case 'o':return 0x2092;case 'p':return 0x209a;case 'r':return 0x1d63;case 's':return 0x209b;case 't':return 0x209c;case 'u':return 0x1d64;case 'v':return 0x1d65;case 'x':return 0x2093;default:return 0;}}
    switch(c){case 'n':return 0x207f;case 'i':return 0x2071;case 'a':return 0x1d43;case 'b':return 0x1d47;case 'm':return 0x1d50;case 'x':return 0x02e3;case 'y':return 0x02b8;case 'z':return 0x1dbb;default:return 0;}
}
static void markdownMathGlyph(erow *r,int a,int b,int cp){if(cp&&utf8Width(cp)>0)editorMarkdownAddRun(r,(uint32_t)a,(uint32_t)b,MD_MATH_GLYPH|((uint32_t)cp<<8));}
static void markdownMathContentRaw(erow *r,int a,int b){
    const char *s=r->chars;
    for(int x=a;x<b;){
        if(s[x]=='\\' && x+1<b){int e=x+1;while(e<b&&((s[e]>='a'&&s[e]<='z')||(s[e]>='A'&&s[e]<='Z')))e++;
            int cp=markdownMathCommand(s+x+1,e-x-1);
            if(cp){markdownMathGlyph(r,x,e,cp);x=e;continue;}
            /* simple fraction: retain numerator/denominator as source characters */
            if(e-x==5&&!memcmp(s+x,"\\frac",5)&&e<b&&s[e]=='{'){
                int m=e+1;while(m<b&&s[m]!='{'&&s[m]!='}')m++;
                if(m>e+1&&m+2<b&&s[m]=='}'&&s[m+1]=='{'){int z=m+2;while(z<b&&s[z]!='{'&&s[z]!='}')z++;
                    if(z>m+2&&z<b&&s[z]=='}'&&utf8Width(0x2044)>0){editorMarkdownAddRun(r,x,e+1,MD_HIDE);markdownMathContentRaw(r,e+1,m);markdownMathGlyph(r,m,m+2,0x2044);markdownMathContentRaw(r,m+2,z);editorMarkdownAddRun(r,z,z+1,MD_HIDE);x=z+1;continue;}}
            }
            x=e>x+1?e:x+2;continue;
        }
        if((s[x]=='^'||s[x]=='_')&&x+1<b){int sub=s[x]=='_',start=x+1,end=start+1,group=s[start]=='{';if(group){start++;end=start;while(end<b&&end-start<=32&&s[end]!='}')end++;}
            int ok=end>start&&end<=b&&(!group||(end<b&&s[end]=='}'));
            for(int j=start;ok&&j<end;j++){int cp=markdownMathScript((unsigned char)s[j],sub);if(!cp||utf8Width(cp)<=0)ok=0;}
            if(ok){editorMarkdownAddRun(r,x,start,MD_HIDE);for(int j=start;j<end;j++)markdownMathGlyph(r,j,j+1,markdownMathScript((unsigned char)s[j],sub));if(group)editorMarkdownAddRun(r,end,end+1,MD_HIDE);x=end+group;continue;}
        }
        x++;
    }
}
/* Bounded cache of source-relative math layout runs. Verify source bytes. */
#define MATH_CACHE_SLOTS 64u
#define MATH_CACHE_SOURCE 128u
#define MATH_CACHE_RUNS 128u
static struct {uint64_t hash;size_t len,count;char source[MATH_CACHE_SOURCE];markdownRun runs[MATH_CACHE_RUNS];int valid;} mathCache[MATH_CACHE_SLOTS];
static void markdownMathContent(erow *r,int a,int b){
    size_t len=(size_t)(b-a); if(!len||len>MATH_CACHE_SOURCE){markdownMathContentRaw(r,a,b);return;}
    uint64_t hash=1469598103934665603ULL;for(int x=a;x<b;x++){hash^=(unsigned char)r->chars[x];hash*=1099511628211ULL;}
    size_t k=(size_t)(hash%MATH_CACHE_SLOTS);
    if(mathCache[k].valid&&mathCache[k].hash==hash&&mathCache[k].len==len&&!memcmp(mathCache[k].source,r->chars+a,len)){
        for(size_t i=0;i<mathCache[k].count;i++){markdownRun q=mathCache[k].runs[i];editorMarkdownAddRun(r,q.from+(uint32_t)a,q.to+(uint32_t)a,q.hl);}return;
    }
    size_t before=r->mdPaint?r->mdPaint->nextCount:0;markdownMathContentRaw(r,a,b);
    size_t count=r->mdPaint?r->mdPaint->nextCount-before:0;
    if(count>MATH_CACHE_RUNS||(E.mdHiddenCount&&editorMarkdownHiddenAt((int)(r-E.row))))return;
    mathCache[k].valid=1;mathCache[k].hash=hash;mathCache[k].len=len;mathCache[k].count=count;memcpy(mathCache[k].source,r->chars+a,len);
    for(size_t i=0;i<count;i++){markdownRun q=r->mdPaint->next[before+i];q.from-=(uint32_t)a;q.to-=(uint32_t)a;mathCache[k].runs[i]=q;}
}
/* Remove preexisting visual substitutions wholly inside accepted math spans.
   Preserve block attributes and the inline mask used to recognize the formula. */
static void markdownMathClearSpan(erow *r,int a,int b){
    markdownRowPaint *p=r->mdPaint;if(!p)return;size_t n=0;
    for(size_t i=0;i<p->nextCount;i++){markdownRun q=p->next[i];unsigned k=q.hl&255u;
        int visual=(k>=MD_HIDE&&k<=MD_FENCE_COUNT)||k==MD_MATH_GLYPH;
        if(visual&&q.from>=(uint32_t)a&&q.to<=(uint32_t)b&&q.from!=q.to)continue;
        p->next[n++]=q;
    }p->nextCount=n;
}
static int markdownMathDelimiter(const erow *row) {
    int x = row->firstNonblank;
    if (row->size - x < 2 || row->chars[x] != '$' || row->chars[x+1] != '$') return 0;
    return strspn(row->chars + x + 2, " \t") == (size_t)(row->size - x - 2);
}
static void markdownMathIndex(void){
    if(E.mdMathReady&&E.mdMathRevision==E.mdRevision)return;
    E.mdMathReady=1;E.mdMathRevision=E.mdRevision;E.mdMathCount=0;int open=-1;
    if(E.textBytes>SYNTAX_MAX_BYTES||E.syntaxLanguage!=SYNTAX_MARKDOWN||E.hexView)return;
    char fence=0;int fenceLen=0;
    for(int y=0;y<E.numrows;y++){
        int prose=1;
        if(!E.parser){
            const char *q=E.row[y].chars;size_t lead=strspn(q," ");q+=lead;
            if(lead<=3&&(*q=='`'||*q=='~')){int n=0;while(q[n]==*q)n++;
                if(n>=3){if(!fence){fence=*q;fenceLen=n;}else if(fence==*q&&n>=fenceLen&&!q[n+strspn(q+n," \t")]){fence=0;prose=0;}}}
            if(fence||lead>=4)prose=0;
        }
        if(!prose || !markdownMathDelimiter(&E.row[y]) || (E.parser && !editorMarkdownProseRow(y)))continue;
        if(open<0)open=y;else{if(E.mdMathCount+2>E.mdMathCapacity){E.mdMathCapacity=editorGrowCapacity(E.mdMathCapacity,E.mdMathCount+2);E.mdMathBlocks=xrealloc(E.mdMathBlocks,E.mdMathCapacity*sizeof(*E.mdMathBlocks));}E.mdMathBlocks[E.mdMathCount++]=open;E.mdMathBlocks[E.mdMathCount++]=y;open=-1;}}
}
static int markdownMathBlockAt(int y){size_t lo=0,hi=E.mdMathCount/2;while(lo<hi){size_t m=lo+(hi-lo)/2;if(E.mdMathBlocks[2*m+1]<y)lo=m+1;else hi=m;}if(lo>=E.mdMathCount/2||E.mdMathBlocks[2*lo]>y)return 0;return y==E.mdMathBlocks[2*lo]||y==E.mdMathBlocks[2*lo+1]?1:2;}
static void editorMarkdownMath(erow *r,int block){
    if(!r->size||r->size>65536)return;
    markdownRowPaint *p=r->mdPaint;
    if(p)for(size_t i=0;i<p->nextCount;i++){unsigned k=p->next[i].hl&255u;if(k==MD_CODE_BG||k==MD_TABLE_STYLE||k==MD_FENCE_HEADER)return;}
    if(block){markdownMathClearSpan(r,0,r->size);if(block==1)editorMarkdownAddRun(r,0,r->size,MD_HIDE);else markdownMathContent(r,0,r->size);return;}
    if(!p||!strchr(r->chars,'$'))return;
    static unsigned char mask[65536];memset(mask,0,(size_t)r->size);
    for(size_t i=0;i<p->nextCount;i++){markdownRun q=p->next[i];unsigned k=q.hl&255u;unsigned flag=k==MD_INLINE_RANGE?1:(k==HL_MD_CODE||k==HL_MD_LINK||k==MD_LINK_ICON||k==MD_IMAGE_ICON)?2:0;if(flag)for(uint32_t j=q.from;j<q.to&&j<(uint32_t)r->size;j++)mask[j]|=flag;}
    static int pairs[65536];size_t count=0;
    int open=-1,delim=0;
    for(int x=0;x<r->size;x++){
        if(mask[x]!=1){open=-1;continue;}
        if(r->chars[x]!='$'||editorMarkdownEscaped(r,x))continue;
        int n=1;while(x+n<r->size&&r->chars[x+n]=='$')n++;
        if(n>2){open=-1;x+=n-1;continue;}
        if(open>=0&&delim==n&&x>open+n&&!isspace((unsigned char)r->chars[x-1])&&(n==2||x+n==r->size||!isdigit((unsigned char)r->chars[x+n]))){
            pairs[count++]=open;pairs[count++]=x+n;memset(mask+open,4,(size_t)(x+n-open));open=-1;
        }else{open=x+n<r->size&&!isspace((unsigned char)r->chars[x+n])?x:-1;delim=n;}
        x+=n-1;
    }
    if(!count)return;
    size_t used=0;for(size_t i=0;i<p->nextCount;i++){markdownRun q=p->next[i];unsigned k=q.hl&255u;
        if(q.from<q.to&&q.to<=(uint32_t)r->size&&mask[q.from]==4&&mask[q.to-1]==4&&((k>=MD_HIDE&&k<=MD_FENCE_COUNT)||k==MD_MATH_GLYPH)){
            /* Binary-search the accepted span containing the run. */
            size_t lo=0,hi=count/2;while(lo<hi){size_t m=lo+(hi-lo)/2;if(pairs[2*m+1]<=(int)q.from)lo=m+1;else hi=m;}
            if(lo<count/2&&pairs[2*lo]<=(int)q.from&&pairs[2*lo+1]>=(int)q.to)continue;
        }p->next[used++]=q;}p->nextCount=used;
    for(size_t i=0;i<count;i+=2){int a=pairs[i],b=pairs[i+1],n=r->chars[a+1]=='$'?2:1;editorMarkdownAddRun(r,a,a+n,MD_HIDE);markdownMathContent(r,a+n,b-n);editorMarkdownAddRun(r,b-n,b,MD_HIDE);}
}

typedef struct markdownTableCell { int from, to; } markdownTableCell;

static int editorMarkdownTableCells(erow *row, markdownTableCell cells[MD_TABLE_COLS], int *begin) {
    int a = 0, b = row->size, count = 0;
    if (b > 4096) return 0;
    while (a < b && (row->chars[a] == ' ' || row->chars[a] == '\t')) a++;
    *begin = a;
    while (b > a && (row->chars[b - 1] == ' ' || row->chars[b-1]=='\t')) b--;
    if (a < b && row->chars[a] == '|') a++;
    if (b > a && row->chars[b - 1] == '|' && !editorMarkdownEscaped(row, b - 1)) b--;
    if (a > b || (a == b && (a == 0 || b >= row->size || row->chars[a - 1] != '|' || row->chars[b] != '|'))) return 0;
    for (int x = a; x <= b; x++) {
        if (x < b && (row->chars[x] != '|' || editorMarkdownEscaped(row, x))) continue;
        if (count == MD_TABLE_COLS) return 0;
        int l = a, r = x;
        while (l < r && (row->chars[l] == ' ' || row->chars[l]=='\t')) l++;
        while (r > l && (row->chars[r - 1] == ' ' || row->chars[r-1]=='\t')) r--;
        cells[count++] = (markdownTableCell){l, r}; a = x + 1;
    }
    return count;
}

static int editorMarkdownOpWidth(markdownRun run);

static int editorMarkdownTableWidth(erow *row, markdownTableCell cell, int concealed) {
    int width = editorRowCxToRx(row, cell.to) - editorRowCxToRx(row, cell.from);
    if (concealed && row->mdPaint) {
        markdownRowPaint *paint = row->mdPaint;
        for (size_t i = 0; i < paint->layoutCount; i++) {
            markdownRun run = paint->layout[i];
            unsigned kind=run.hl&255u;
            if (run.from >= (uint32_t)cell.to) break;
            if (run.to <= (uint32_t)cell.from || (kind!=MD_HIDE && kind!=MD_LINK_ICON &&
                kind!=MD_IMAGE_ICON && kind!=MD_FOOT_ICON && kind!=MD_MATH_GLYPH)) continue;
            int a = run.from > (uint32_t)cell.from ? (int)run.from : cell.from;
            int b = run.to < (uint32_t)cell.to ? (int)run.to : cell.to;
            width -= editorRowCxToRx(row, b) - editorRowCxToRx(row, a);
            width += editorMarkdownOpWidth(run);
        }
    }
    return width < 0 ? 0 : width;
}

static void editorMarkdownTableOffscreen(TSNode node, int first, int end, int savedFirst, int savedEnd) {
    TSPoint a = ts_node_start_point(node), b = ts_node_end_point(node);
    if (a.row >= (uint32_t)end || b.row < (uint32_t)first) return;
    if (a.row >= (uint32_t)savedFirst && b.row < (uint32_t)savedEnd) return;
    if (!strcmp(ts_node_type(node), "pipe_table_cell")) {
        if (a.row < (uint32_t)savedFirst || a.row >= (uint32_t)savedEnd) editorProcessMarkdownInline(node, NULL);
        return;
    }
    uint32_t count = ts_node_named_child_count(node);
    for (uint32_t i = 0; i < count; i++) editorMarkdownTableOffscreen(ts_node_named_child(node, i), first, end, savedFirst, savedEnd);
}

static void editorMarkdownTable(TSNode table, int first, int end) {
    if (first < 0 || end > E.numrows || end - first < 2 || end - first > MD_TABLE_ROWS) return;
    markdownTableCell cells[MD_TABLE_COLS];
    int width[MD_TABLE_COLS] = {0}, alignment[MD_TABLE_COLS] = {0}, begin;
    int count = editorMarkdownTableCells(&E.row[first], cells, &begin), indent = 0;
    if (!count) return;
    markdownTableMetrics *cached=NULL;
    for (unsigned i=0;i<MD_TABLE_CACHE_SLOTS;i++) {
        markdownTableMetrics *m=&E.mdTables[i];
        if (m->valid && m->revision==E.mdRevision && m->first==first && m->end==end && m->count==count) {cached=m;break;}
    }
    if (cached) {memcpy(width,cached->width,sizeof(width));memcpy(alignment,cached->alignment,sizeof(alignment));indent=cached->indent;}
    else {
    size_t bytes = 0;
    for (int y = first; y < end; y++) {
        erow *row = &E.row[y]; bytes += (size_t)row->size;
        int actual=editorMarkdownTableCells(row,cells,&begin);
        if (bytes > 128u * 1024u || !actual || (y==first+1 && actual!=count)) return;
        if (actual>count) continue; /* keep overflow row readable, never conceal surplus source */
        int lead = editorRowCxToRx(row, begin);
        if (lead > indent) indent = lead;
        for (int i = 0; i < actual; i++) {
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
                if (w > width[i]) width[i] = w;
            }
        }
    }
    /* Use display width for small/medium tables, including offscreen cells.
       For very large tables keep the conservative raw-width policy. */
    if ((size_t)count * (size_t)(end - first) <= 2048u) {
        int savedFirst = E.syntaxPaintFirst, savedEnd = E.syntaxPaintEnd;
        for (int y = first; y < end; y++) if (y < savedFirst || y >= savedEnd) editorFreeRowHighlights(&E.row[y]);
        E.syntaxPaintFirst = first; E.syntaxPaintEnd = end;
        editorMarkdownTableOffscreen(table, first, end, savedFirst, savedEnd);
        E.syntaxPaintFirst = savedFirst; E.syntaxPaintEnd = savedEnd;
        memset(width, 0, sizeof(width));
        for (int y = first; y < end; y++) {
            erow *row = &E.row[y];
            if (y != first + 1) {
                if (y<savedFirst || y>=savedEnd) editorMarkdownExtensions(row);
                int actual=editorMarkdownTableCells(row, cells, &begin);
                if (row->mdPaint) { row->wrapStamp=0; editorMarkdownBuildLayout(row->mdPaint); row->mdPaint->layoutTemporary = 1; }
                for (int i = 0; i < actual && actual<=count; i++) {
                    int w = editorMarkdownTableWidth(row, cells[i], 1);
                    if (w > width[i]) width[i] = w;
                }
            }
            if (y < savedFirst || y >= savedEnd) editorFreeRowHighlights(row);
        }
    }
    for (int i = 0; i < count; i++) if (width[i] < 3) width[i] = 3;
    markdownTableMetrics *m=&E.mdTables[E.mdTableNext++ % MD_TABLE_CACHE_SLOTS];
    *m=(markdownTableMetrics){.revision=E.mdRevision,.first=first,.end=end,.count=count,.valid=1,.indent=indent};
    memcpy(m->width,width,sizeof(width)); memcpy(m->alignment,alignment,sizeof(alignment));
    }
    int total = 1 + indent;
    for (int i = 0; i < count; i++) total += width[i] + 3;
    for (int y = first > E.syntaxPaintFirst ? first : E.syntaxPaintFirst; y < end && y < E.syntaxPaintEnd; y++) {
        erow *row = &E.row[y];
        int actual=editorMarkdownTableCells(row, cells, &begin);
        if (!actual || actual>count) continue;
        if (row->mdPaint) { row->wrapStamp=0; editorMarkdownBuildLayout(row->mdPaint); row->mdPaint->layoutTemporary = 1; }
        unsigned style = (unsigned)(y==first?1:y==first+1?2:3+(y-first)%2);
        editorMarkdownAddRun(row,0,(uint32_t)row->size,MD_TABLE_STYLE|(style<<8)|((uint32_t)total<<12));
        for (int i = 0; i < count; i++) {
            markdownTableCell c = i < actual ? cells[i] : (markdownTableCell){row->size, row->size};
            uint32_t op = MD_TABLE_CELL | ((uint32_t)width[i] << 8) | ((uint32_t)alignment[i] << 24);
            if (i >= actual) op |= MD_TABLE_CELL_VIRTUAL;
            editorMarkdownAddRun(row, (uint32_t)c.from, (uint32_t)c.to, op);
        }
        if (y!=first+1) for (int i=0;i<actual;i++) {
            for (int x=cells[i].from;x<cells[i].to;x++) if (row->chars[x]=='\t') {
                int w=editorRowCxToRx(row,x+1)-editorRowCxToRx(row,x);
                editorMarkdownAddRun(row,x,x+1,MD_TABLE_TAB|((unsigned)w<<8));
            }
        }
        int padsL[MD_TABLE_COLS], padsR[MD_TABLE_COLS];
        for (int i = 0; i < actual; i++) {
            /* The horizontal layout packs each side of the padding into ten bits. */
            int natural = width[i] < 1020 ? width[i] : 1020;
            int w = editorMarkdownTableWidth(row, cells[i], 1), pad = natural - w;
            if (pad < 0) pad = 0;
            padsL[i] = 1 + (alignment[i] == 1 ? pad : alignment[i] == 2 ? pad / 2 : 0);
            padsR[i] = 1 + pad - (padsL[i] - 1);
        }
        if (y == first + 1) {
            int at = begin;
            for (int i = 0; i < count; i++) {
                unsigned edge = i == 0 ? MD_JUNCTION_LEFT : MD_JUNCTION_INNER;
                editorMarkdownAddRun(row, (uint32_t)at, (uint32_t)cells[i].from, MD_TABLE_CROSS | (edge << 8));
                int natural = width[i] < 1020 ? width[i] : 1020;
                editorMarkdownAddRun(row, (uint32_t)cells[i].from, (uint32_t)cells[i].to, MD_TABLE_LINE | ((uint32_t)(natural + 2) << 8));
                at = cells[i].to;
            }
            editorMarkdownAddRun(row, (uint32_t)at, (uint32_t)row->size, MD_TABLE_CROSS | (MD_JUNCTION_RIGHT << 8));
        } else {
            int at = begin;
            for (int i = 0; i < actual; i++) {
                int left = i ? padsR[i - 1] : 0, right = padsL[i];
                editorMarkdownAddRun(row, (uint32_t)at, (uint32_t)cells[i].from, MD_TABLE_EDGE | ((uint32_t)left << 8) | ((uint32_t)right << 18));
                at = cells[i].to;
            }
            editorMarkdownAddRun(row, (uint32_t)at, (uint32_t)row->size, MD_TABLE_EDGE | ((uint32_t)padsR[actual - 1] << 8));
            for (int i=actual;i<count;i++) {
                int natural = width[i] < 1020 ? width[i] : 1020;
                editorMarkdownAddRun(row,row->size,row->size,MD_TABLE_TAIL|((unsigned)(natural+3)<<8)|((unsigned)i<<20));
            }
        }
    }
}

static int editorLastRow(void);

/* An entry with level zero is a details fold. Keep it in the same source-row
   map as headings so scrolling, viewport hits and cursor reveal agree. */
static void editorMarkdownAddFold(markdownHeadingFold fold) {
    if (E.mdHeadingCount == E.mdHeadingCapacity) {
        E.mdHeadingCapacity = editorGrowCapacity(E.mdHeadingCapacity, E.mdHeadingCount + 1);
        E.mdHeadings = xrealloc(E.mdHeadings, E.mdHeadingCapacity * sizeof(*E.mdHeadings));
    }
    E.mdHeadings[E.mdHeadingCount++] = fold;
}

static int editorMarkdownHTMLAt(TSNode root, int y, int x) {
    TSPoint a = {(uint32_t)y, (uint32_t)x}, b = {a.row, a.column + 1};
    for (TSNode n=ts_node_descendant_for_point_range(root,a,b); !ts_node_is_null(n); n=ts_node_parent(n)) {
        if (!strcmp(ts_node_type(n), "html_block")) {
            TSPoint start = ts_node_start_point(n);
            erow *row = &E.row[start.row];
            return start.column <= (uint32_t)row->size && strncmp(row->chars+start.column,"<!--",4)!=0;
        }
    }
    return 0;
}

static void editorMarkdownCollectDetails(TSNode root) {
    markdownHeadingFold stack[32];
    size_t depth = 0;
    unsigned excess = 0;
    for (int y=0;y<E.numrows;y++) {
        const char *s = E.row[y].chars;
        int x = E.row[y].firstNonblank;
        const char *tag = s+x;
        if (*tag != '<') continue;
        if (E.row[y].detailsCandidate && editorMarkdownHTMLAt(root,y,x)) {
            const char *end = strchr(tag+8,'>');
            if (!end) continue;
            if (depth == sizeof(stack)/sizeof(*stack)) { excess++; continue; }
            const char *attrs = tag+8+strspn(tag+8," \t");
            int open = attrs < end && end-attrs >= 4 && !strncasecmp(attrs,"open",4) &&
                       (attrs+4==end || attrs[4]=='=' || isspace((unsigned char)attrs[4]));
            stack[depth++] = (markdownHeadingFold){.row=y, .closed=!open, .detailStart=y};
            tag = end+1+strspn(end+1," \t");
        }
        if (depth && !excess && !strncasecmp(tag,"<summary>",9) &&
            y <= stack[depth-1].detailStart+1 && editorMarkdownHTMLAt(root,y,(int)(tag-s))) {
            const char *end = strcasestr(tag+9,"</summary>");
            if (end && end > tag+9) {
                markdownHeadingFold *fold = &stack[depth-1];
                fold->row=y; fold->labelFrom=(int)(tag+9-s); fold->labelTo=(int)(end-s);
            }
        } else if (depth && !strncasecmp(tag,"</details>",10) && !tag[10+strspn(tag+10," \t")] &&
                   editorMarkdownHTMLAt(root,y,(int)(tag-s))) {
            if (excess) { excess--; continue; }
            markdownHeadingFold fold = stack[--depth];
            if (y <= fold.row) continue;
            fold.end = y+1;
            editorMarkdownAddFold(fold);
            E.mdDetailCount++;
        }
    }
}

static int editorMarkdownFoldOrder(const void *lhs, const void *rhs) {
    const markdownHeadingFold *a=lhs,*b=rhs;
    return (a->row>b->row)-(a->row<b->row);
}

static void editorMarkdownPaintDetails(void) {
    if (!E.mdDetailCount || !E.mdHeadingValid) return;
    for (size_t i=0;i<E.mdHeadingCount;i++) {
        const markdownHeadingFold *fold = &E.mdHeadings[i];
        if (fold->level || fold->end <= E.syntaxPaintFirst || fold->detailStart >= E.syntaxPaintEnd) continue;
        int rows[] = {fold->detailStart, fold->row, fold->end-1};
        for (int j=0;j<3;j++) {
            int y = rows[j];
            if (y<E.syntaxPaintFirst || y>=E.syntaxPaintEnd || (j==0 && y==fold->row)) continue;
            erow *row=&E.row[y];
            if (j==1) {
                editorMarkdownHeadingIcon(row,0,1);
                if (fold->labelTo>fold->labelFrom) {
                    editorMarkdownAddRun(row,0,fold->labelFrom,MD_HIDE);
                    editorMarkdownAddRun(row,fold->labelTo,(uint32_t)row->size,MD_HIDE);
                } else editorMarkdownAddRun(row,0,(uint32_t)row->size,MD_DETAILS_LABEL);
            } else editorMarkdownAddRun(row,0,(uint32_t)row->size,MD_HIDE);
        }
    }
}

static void editorMarkdownPaintComment(TSNode node) {
    TSPoint start=ts_node_start_point(node), end=ts_node_end_point(node);
    erow *first=&E.row[start.row];
    if (start.column > (uint32_t)first->size || strncmp(first->chars+start.column,"<!--",4)) return;
    for (uint32_t y=start.row; y<(uint32_t)E.numrows && (y<end.row || (y==end.row && end.column)); y++) {
        int a = y == start.row ? (int)start.column : 0;
        const char *close=strstr(E.row[y].chars+a+(y==start.row?4:0),"-->");
        if (close) {
            TSPoint stop={y,(uint32_t)(close-E.row[y].chars)+3};
            if (!editorMarkdownPointBefore(end,stop)) editorSyntaxPaintRange(start,stop,MD_HIDE);
            return;
        }
    }
}

/* Collect document-level headings from the real block syntax tree. Do not
   descend into fenced code, lists, quotes or other nested block containers. */
static int editorMarkdownFoldCollect(TSNode node, unsigned depth) {
    if (depth > 256 || ts_node_is_null(node)) return depth <= 256;
    const char *type = ts_node_type(node);
    TSPoint a = ts_node_start_point(node);
    int level = 0;
    if (!strcmp(type, "atx_heading") && a.row < (uint32_t)E.numrows) {
        erow *row = &E.row[a.row];
        uint32_t x = a.column;
        while (x < (uint32_t)row->size && row->chars[x] == '#') x++;
        if (x >= a.column && x - a.column >= 1 && x - a.column <= 6) level = (int)(x-a.column);
    } else if (!strcmp(type, "setext_heading")) {
        uint32_t n = ts_node_named_child_count(node);
        for (uint32_t i=0;i<n;i++) {
            const char *t=ts_node_type(ts_node_named_child(node,i));
            if (!strcmp(t,"setext_h1_underline")) level=1;
            else if (!strcmp(t,"setext_h2_underline")) level=2;
        }
    } else if (!strcmp(type,"document") || !strcmp(type,"section")) {
        uint32_t n=ts_node_named_child_count(node);
        for (uint32_t i=0;i<n;i++) if (!editorMarkdownFoldCollect(ts_node_named_child(node,i),depth+1)) return 0;
        return 1;
    }
    if (!level || a.row >= (uint32_t)E.numrows) return 1;
    if (E.mdHeadingCount && E.mdHeadings[E.mdHeadingCount-1].row >= (int)a.row) return 1;
    editorMarkdownAddFold((markdownHeadingFold){.row=(int)a.row, .end=E.numrows, .level=level});
    return 1;
}
static void editorMarkdownFoldRebuild(void);
static void editorMarkdownAnchorClear(void);
static int editorMarkdownFoldIndex(TSNode root) {
    editorMarkdownAnchorClear();
    markdownHeadingFold *old=E.mdHeadings;size_t count=E.mdHeadingCount;
    E.mdHeadings=NULL;E.mdHeadingCapacity=0;
    E.mdHeadingCount=E.mdHiddenCount=E.mdDetailCount=0; E.mdHeadingValid=0; E.mdOutlineIndexValid=0;
    if (!editorMarkdownFoldCollect(root,0)) { E.mdHeadingCount=0;free(old);return 0; }
    if (!E.mdExtensionsOff && E.mdDetailsCandidates) editorMarkdownCollectDetails(root);
    if (E.mdDetailCount) qsort(E.mdHeadings,E.mdHeadingCount,sizeof(*E.mdHeadings),editorMarkdownFoldOrder);
    size_t j=0;int closed=0;
    for(size_t i=0;i<E.mdHeadingCount;i++){
        markdownHeadingFold *h=&E.mdHeadings[i];
        while(j<count&&old[j].row<h->row)j++;
        if(j<count&&old[j].row==h->row&&old[j].level==h->level)h->closed=old[j].closed;
        if(h->closed)closed=1;
    }free(old);
    int next[7]; for (int i=1;i<=6;i++) next[i]=E.numrows;
    for (size_t i=E.mdHeadingCount;i>0;i--) {
        markdownHeadingFold *h=&E.mdHeadings[i-1];
        if (!h->level) continue;
        int end=E.numrows;
        for(int l=1;l<=h->level;l++) if(next[l]<end)end=next[l];
        h->end=end; next[h->level]=h->row;
    }
    E.mdHeadingRevision=E.mdRevision; E.mdHeadingValid=1;
    if(closed)editorMarkdownFoldRebuild();
    return 1;
}
static markdownHeadingFold *editorMarkdownFoldHeading(int y) {
    if (!E.mdHeadingValid || E.mdHeadingRevision!=E.mdRevision) return NULL;
    size_t lo=0,hi=E.mdHeadingCount;
    while(lo<hi){size_t m=lo+(hi-lo)/2;if(E.mdHeadings[m].row<y)lo=m+1;else hi=m;}
    return lo<E.mdHeadingCount && E.mdHeadings[lo].row==y?&E.mdHeadings[lo]:NULL;
}
static void editorMarkdownFoldRebuild(void) {
    E.mdOutlineIndexValid=0;
    E.mdHiddenCount=0;
    int covered=0, hidden=0;
    for(size_t i=0;i<E.mdHeadingCount;i++) {
        markdownHeadingFold *h=&E.mdHeadings[i];
        if(!h->closed || h->end<=h->row+1 || h->row<covered)continue;
        if(E.mdHiddenCount==E.mdHiddenCapacity){
            E.mdHiddenCapacity=editorGrowCapacity(E.mdHiddenCapacity,E.mdHiddenCount+1);
            E.mdHidden=xrealloc(E.mdHidden,E.mdHiddenCapacity*sizeof(*E.mdHidden));
        }
        E.mdHidden[E.mdHiddenCount++]=(markdownHiddenRange){h->row+1,h->end,hidden};
        hidden+=h->end-h->row-1; covered=h->end;
    }
    screenChanged=1;
    E.syntaxPaintDirty=1;
}
static int editorMarkdownFoldActive(void) {
    return E.mdHiddenCount && E.syntaxLanguage==SYNTAX_MARKDOWN && !E.hexView && !E.mdSourceView;
}
static markdownHiddenRange *editorMarkdownHiddenAt(int y) {
    if(!editorMarkdownFoldActive())return NULL;
    size_t lo=0,hi=E.mdHiddenCount;
    while(lo<hi){size_t m=lo+(hi-lo)/2;if(E.mdHidden[m].start<=y)lo=m+1;else hi=m;}
    return lo && y<E.mdHidden[lo-1].end?&E.mdHidden[lo-1]:NULL;
}
/* Source row <-> visible row, in O(log number of outer folds). */
static int editorFoldFileToView(int y) {
    if(!editorMarkdownFoldActive())return y;
    size_t lo=0,hi=E.mdHiddenCount;
    while(lo<hi){size_t m=lo+(hi-lo)/2;if(E.mdHidden[m].start<=y)lo=m+1;else hi=m;}
    if(!lo)return y;
    markdownHiddenRange *f=&E.mdHidden[lo-1];
    if(y<f->end)return f->start-1-f->hiddenBefore;
    return y-f->hiddenBefore-(f->end-f->start);
}
static int editorFoldViewToFile(int y) {
    if(!editorMarkdownFoldActive())return y;
    size_t lo=0,hi=E.mdHiddenCount;
    while(lo<hi){size_t m=lo+(hi-lo)/2;markdownHiddenRange *f=&E.mdHidden[m];if(f->start-f->hiddenBefore<=y)lo=m+1;else hi=m;}
    if(!lo)return y;
    markdownHiddenRange *f=&E.mdHidden[lo-1];
    int hidden=f->hiddenBefore+f->end-f->start;
    return y>INT_MAX-hidden?INT_MAX:y+hidden;
}
static int editorFoldScreenFile(int top,int screenY) {
    int v=editorFoldFileToView(top);
    return editorFoldViewToFile(v>INT_MAX-screenY?INT_MAX:v+screenY);
}
/* Return the next hidden interval at/after y, or NULL. */
static markdownHiddenRange *editorMarkdownFoldNextHidden(int y) {
    if(!editorMarkdownFoldActive())return NULL;
    size_t lo=0,hi=E.mdHiddenCount;
    while(lo<hi){size_t m=lo+(hi-lo)/2;if(E.mdHidden[m].end<=y)lo=m+1;else hi=m;}
    return lo<E.mdHiddenCount?&E.mdHidden[lo]:NULL;
}
static int editorMarkdownFoldSkipHidden(int y) {
    markdownHiddenRange *f=editorMarkdownHiddenAt(y);
    return f?f->end:y;
}
static void editorMarkdownFoldReveal(int y) {
    if(!editorMarkdownHiddenAt(y))return;
    for(size_t i=0;i<E.mdHeadingCount;i++){
        markdownHeadingFold *h=&E.mdHeadings[i];
        if(h->closed && h->row<y && y<h->end)h->closed=0;
    }
    editorMarkdownFoldRebuild();
}
static int editorMarkdownToggleFold(void) {
    if(E.hexView || E.syntaxLanguage!=SYNTAX_MARKDOWN || E.mdSourceView || E.mode!=MODE_NORMAL)return 0;
    if(!E.mdHeadingValid || E.mdHeadingRevision!=E.mdRevision){
        editorSyntaxParse();
        if(!E.syntaxTree || E.syntaxLimited || !editorMarkdownFoldIndex(ts_tree_root_node(E.syntaxTree)))return 0;
    }
    markdownHeadingFold *h=editorMarkdownFoldHeading(E.cy);
    if(!h)return 0;
    if(h->end<=h->row+1){editorSetStatusMessage(" No section content to fold");return 1;}
    h->closed=!h->closed;
    editorMarkdownFoldRebuild();
    editorSetStatusMessage(h->closed?" Folded %d source lines":" Expanded %d source lines",h->end-h->row-1);
    return 1;
}

static void editorPaintHtmlCss(TSNode node, int64_t deadline) {
    TSRange range={.start_byte=ts_node_start_byte(node),.end_byte=ts_node_end_byte(node),
        .start_point=ts_node_start_point(node),.end_point=ts_node_end_point(node)};
    if (range.end_byte-range.start_byte>16384 || editorNowMs()>=deadline) return;
    if (!sharedCssQuery) {
        TSQueryError error;
        uint32_t offset;
        sharedCssQuery=ts_query_new(tree_sitter_css(),cssHighlightQuery,sizeof(cssHighlightQuery)-1,&offset,&error);
    }
    if (!sharedHtmlCssParser) {
        TSParser *parser=ts_parser_new();
        if (parser && ts_parser_set_language(parser,tree_sitter_css())) sharedHtmlCssParser=parser;
        else if (parser) ts_parser_delete(parser);
    }
    if (!sharedHtmlCssCursor) sharedHtmlCssCursor=ts_query_cursor_new();
    int64_t remaining=deadline-editorNowMs();
    if (remaining<=0 || !sharedCssQuery || !sharedHtmlCssParser || !sharedHtmlCssCursor ||
        !ts_parser_set_included_ranges(sharedHtmlCssParser,&range,1)) return;
    TSInput input={.payload=activeBuffer,.read=editorSyntaxRead,.encoding=TSInputEncodingUTF8};
    TSTree *css=editorParseWithBudget(sharedHtmlCssParser,NULL,input,(int)remaining,0);
    if (!css) return;
    TSQueryCursor *cursor=sharedHtmlCssCursor;
    ts_query_cursor_set_point_range(cursor,(TSPoint){(uint32_t)E.syntaxPaintFirst,0},(TSPoint){(uint32_t)E.syntaxPaintEnd,0});
    ts_query_cursor_exec(cursor,sharedCssQuery,ts_tree_root_node(css));
    TSQueryMatch match;
    while (editorNowMs()<deadline && ts_query_cursor_next_match(cursor,&match))
        for (uint16_t i=0;i<match.capture_count;i++) {
            TSQueryCapture cap=match.captures[i];
            uint32_t length;
            const char *name=ts_query_capture_name_for_id(sharedCssQuery,cap.index,&length);
            editorSyntaxPaint(cap.node,editorSyntaxType(name,length));
        }
    ts_tree_delete(css);
}

static void editorPaintCode(TSNode root, int first, int end, int preview) {
    /* Keep the old visible colors so a local edit can repaint just the rows
       it affects, including other rows reached by a changed comment/string. */
    static unsigned char oldColors[128 * 1024];
    size_t saved = 0;
    int compare = !screenChanged;
    TSQueryCursor *cursor = editorSyntaxCursor();
    if (!cursor || E.syntaxPaintFirst == E.syntaxPaintEnd) return;
    for (int y = E.syntaxPaintFirst; y < E.syntaxPaintEnd; y++) {
        erow *row = &E.row[y];
        if (compare && y >= first && y < end && row->size && row->hlSize == row->size &&
            (size_t)row->size <= sizeof(oldColors) - saved) {
            memcpy(oldColors + saved, row->hl, (size_t)row->size);
            saved += (size_t)row->size;
        }
        if (!row->size) continue;
        if ((size_t)row->size > row->hlCapacity) {
            row->hlCapacity = editorGrowCapacity(row->hlCapacity, (size_t)row->size);
            row->hl = xrealloc(row->hl, row->hlCapacity);
        }
        editorMarkdownTrackPaint(row);
        memset(row->hl, HL_NORMAL, (size_t)row->size);
    }
    ts_query_cursor_set_point_range(cursor, (TSPoint){(uint32_t)E.syntaxPaintFirst, 0},
                                           (TSPoint){(uint32_t)E.syntaxPaintEnd, 0});
    ts_query_cursor_exec(cursor, E.query, root);
    TSQueryMatch match;
    int64_t cssDeadline=0;
    while (ts_query_cursor_next_match(cursor, &match)) {
        for (uint16_t i = 0; i < match.capture_count; i++) {
            TSQueryCapture cap = match.captures[i];
            uint32_t len = 0;
            const char *name = ts_query_capture_name_for_id(E.query, cap.index, &len);
            if (E.syntaxLanguage==SYNTAX_HTML && len==3 && !memcmp(name,"css",3)) {
                if (!preview) {
                    if (!cssDeadline) cssDeadline=editorNowMs()+3;
                    editorPaintHtmlCss(cap.node,cssDeadline);
                }
            } else if (E.syntaxLanguage == SYNTAX_NASM && len == 9 && !memcmp(name, "directive", 9))
                editorPaintNasmDirective(cap.node);
            else if (E.syntaxLanguage == SYNTAX_MAKE && len == 10 && !memcmp(name, "make_value", 10))
                editorPaintMakeValue(cap.node);
            else editorSyntaxPaint(cap.node, editorSyntaxType(name, len));
        }
    }
    if (!preview) editorSyntaxPaintRainbow();
    size_t offset = 0;
    for (int y = E.syntaxPaintFirst; y < E.syntaxPaintEnd; y++) {
        erow *row = &E.row[y];
        size_t size = (size_t)row->size;
        if (compare && y >= first && y < end && size) {
            if (row->hlSize == row->size && size <= sizeof(oldColors) - offset) {
                if (memcmp(oldColors + offset, row->hl, size)) editorMarkDisplay(y, 0);
                offset += size;
            } else editorMarkDisplay(y, 0);
        }
        row->hlSize = row->size;
    }
}

static TSTree *editorCodePreview(int first) {
    if (first >= E.syntaxPaintEnd || editorSyntaxOffset(first) >= SYNTAX_PREVIEW_BYTES) return NULL;
    int last = E.syntaxPaintEnd;
    if (E.numrows - last > SYNTAX_MARGIN) last += SYNTAX_MARGIN;
    else last = E.numrows;
    size_t bytes = editorSyntaxOffset(last);
    uint32_t limit = bytes < SYNTAX_PREVIEW_BYTES ? (uint32_t)bytes : SYNTAX_PREVIEW_BYTES;
    TSParser *parser = ts_parser_new();
    if (!parser) return NULL;
    TSTree *tree = NULL;
    if (ts_parser_set_language(parser, ts_parser_language(E.parser))) {
        TSInput input = {.payload = &limit, .read = editorSyntaxPreviewRead, .encoding = TSInputEncodingUTF8};
        int budget = SYNTAX_SLICE_MS < SKYVIM_PARSE_BUDGET_MS ? SYNTAX_SLICE_MS : SKYVIM_PARSE_BUDGET_MS;
        tree = editorParseWithBudget(parser, NULL, input, budget, 0);
    }
    ts_parser_delete(parser);
    return tree;
}

static void editorUpdateSyntax(void) {
    E.syntaxDirty = 0;
    if (!E.parser) return;
    editorSyntaxParse();
    int code = E.syntaxLanguage != SYNTAX_MARKDOWN;
    if (!E.syntaxTree && (!code || E.syntaxLimited || E.mdPaintCount)) return;
    if (code && E.syntaxTree) editorRainbowBrackets(0);
    if(E.syntaxLanguage==SYNTAX_MARKDOWN && (E.mdHeadingCount || E.mdOutline || (!E.mdExtensionsOff && E.mdDetailsCandidates)) && !E.mdHeadingValid && !E.syntaxParseDirty){
        editorMarkdownFoldIndex(ts_tree_root_node(E.syntaxTree));
        editorMarkdownFoldReveal(E.cy);
        if(E.mdOutline)screenChanged=1;
    }
    int first = E.rowoff < E.numrows ? E.rowoff : E.numrows;
    int end=first;
    if(G.screenrows>0){
        int last=editorFoldFileToView(editorLastRow());
        int top=editorFoldFileToView(first);
        int bottom=top+(G.screenrows-1<last-top?G.screenrows-1:last-top);
        end=editorFoldViewToFile(bottom);
        end=end<E.numrows?end+1:E.numrows;
    }
    if (!E.syntaxPaintDirty && first >= E.syntaxPaintFirst && end <= E.syntaxPaintEnd) return;
    E.syntaxPaintFirst = first > SYNTAX_MARGIN ? first - SYNTAX_MARGIN : 0;
    E.syntaxPaintEnd = E.numrows - end > SYNTAX_MARGIN ? end + SYNTAX_MARGIN : E.numrows;
    E.syntaxPaintDirty = 0;
    editorMarkdownCleanupPaint(E.syntaxPaintFirst,E.syntaxPaintEnd);
    E.syntaxCacheFirst = E.syntaxPaintFirst;
    E.syntaxCacheEnd = E.syntaxPaintEnd;
    if (code) {
        TSTree *preview = E.syntaxTree ? NULL : editorCodePreview(first);
        TSTree *tree = preview ? preview : E.syntaxTree;
        if (tree) editorPaintCode(ts_tree_root_node(tree), first, end, preview != NULL);
        if (preview) ts_tree_delete(preview);
        syntaxReclaimInactivePaint();
        return;
    }
    size_t used=0;
    for(size_t i=0;i<E.mdPaintCount;i++){
        int y=E.mdPaintRows[i];
        if(editorMarkdownHiddenAt(y)){editorFreeRowHighlights(&E.row[y]);E.row[y].mdCacheTracked=0;}
        else E.mdPaintRows[used++]=y;
    }
    E.mdPaintCount=used;
    for (int y = E.syntaxPaintFirst; y < E.syntaxPaintEnd; y++) {
        int visible=editorMarkdownFoldSkipHidden(y);
        if(visible!=y){y=visible-1;continue;}
        erow *row = &E.row[y];
        if (row->mdPaint) row->mdPaint->nextCount = 0;
    }
    TSQueryCursor *cursor = editorSyntaxCursor();
    if (!cursor || E.syntaxPaintFirst == E.syntaxPaintEnd) return;
    TSNode tables[64]; size_t tableCount = 0;
    for(int queryFirst=E.syntaxPaintFirst;queryFirst<E.syntaxPaintEnd;){
        queryFirst=editorMarkdownFoldSkipHidden(queryFirst);
        if(queryFirst>=E.syntaxPaintEnd)break;
        markdownHiddenRange *next=editorMarkdownFoldNextHidden(queryFirst);
        int queryEnd=next && next->start<E.syntaxPaintEnd?next->start:E.syntaxPaintEnd;
        ts_query_cursor_set_point_range(cursor,(TSPoint){(uint32_t)queryFirst,0},(TSPoint){(uint32_t)queryEnd,0});
        ts_query_cursor_exec(cursor,E.query,ts_tree_root_node(E.syntaxTree));
        TSQueryMatch match;
        while (ts_query_cursor_next_match(cursor, &match)) {
            for (uint16_t i = 0; i < match.capture_count; i++) {
                TSQueryCapture cap = match.captures[i];
                if(E.mdHiddenCount && editorMarkdownHiddenAt((int)ts_node_start_point(cap.node).row))continue;
                uint32_t nameLen = 0;
                const char *name = ts_query_capture_name_for_id(E.query, cap.index, &nameLen);
                if (nameLen == 9 && !memcmp(name, "md_inline", 9))
                    editorProcessMarkdownInline(cap.node, NULL);
                else {
                    if (nameLen==10 && !memcmp(name,"md_callout",10)) editorMarkdownCallout(cap.node);
                    else if (nameLen==7 && !memcmp(name,"md_list",7)) editorMarkdownList(cap.node);
                    else if (nameLen==7 && !memcmp(name,"md_html",7)) {
                        if (!E.mdExtensionsOff) editorMarkdownPaintComment(cap.node);
                    }
                    else if (nameLen == 8 && !memcmp(name, "md_table", 8)) {
                        if (tableCount < sizeof(tables) / sizeof(*tables)) tables[tableCount++] = cap.node;
                    } else {
                        editorSyntaxPaint(cap.node, editorSyntaxType(name, nameLen));
                        editorMarkdownDecorateBlock(cap.node);
                        if (!strcmp(ts_node_type(cap.node), "code_fence_content")) editorMarkdownInject(cap.node);
                        else if (!strcmp(ts_node_type(cap.node), "indented_code_block")) editorSyntaxPaint(cap.node, MD_CODE_BG);
                    }
                }
            }
        }
        queryFirst=queryEnd;
    }
    editorMarkdownPaintDetails();
    for (int y=E.syntaxPaintFirst;y<E.syntaxPaintEnd;y++) {
        int visible=editorMarkdownFoldSkipHidden(y);
        if(visible!=y){y=visible-1;continue;}
        editorMarkdownExtensions(&E.row[y]);
    }
    for (size_t i = 0; i < tableCount; i++) {
        TSPoint a = ts_node_start_point(tables[i]), b = ts_node_end_point(tables[i]);
        if (a.row<(uint32_t)E.numrows && (uint32_t)E.row[a.row].firstNonblank>=a.column && !ts_node_has_error(tables[i])) editorMarkdownTable(tables[i], (int)a.row, (int)b.row + (b.column != 0));
    }
    markdownMathIndex();
    for (int y=E.syntaxPaintFirst;y<E.syntaxPaintEnd;y++) {
        int visible=editorMarkdownFoldSkipHidden(y);
        if(visible!=y){y=visible-1;continue;}
        editorMarkdownMath(&E.row[y],markdownMathBlockAt(y));
        editorMarkdownFinishRow(&E.row[y]);
    }
    syntaxReclaimInactivePaint();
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
    unsigned int id = editorMarkdownFenceIconId(s, n);
    if (id == editorMarkdownFenceIconId("c", 1)) return 1;
    if (id == editorMarkdownFenceIconId("nasm", 4)) return 2;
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

/* Absolute text line numbers; the HEX view retains its address column. */
static int editorGutterWidth(void) {
    if (E.hexView) return 0;
    int digits = 2;
    unsigned int last = (unsigned int)editorLastRow() + 1u;
    while (last >= 100u) { digits++; last /= 10u; }
    int width = digits + 2; /* one leading space and one trailing space */
    return G.screencols >= width + 2 ? width : 0;
}

static int editorOutlineWidth(void) {
    if(E.hexView || E.syntaxLanguage!=SYNTAX_MARKDOWN || !E.mdOutline || G.screencols<72)return 0;
    int w=G.screencols/3;return w>36?36:w;
}

static int editorFilePreviewActive(void);

static int editorFileImageInfoWidth(void) {
    if (G.screencols < 38 || E.fileImageInfoHidden || !editorFilePreviewActive()) return 0;
    int width = G.screencols / 3;
    return width < 22 ? 22 : width > 44 ? 44 : width;
}

static int editorBodyWidth(void) { return G.screencols-editorOutlineWidth()-editorFileImageInfoWidth(); }
static int editorOutlineRows(void) { return G.terminalrows>3 ? G.terminalrows-3 : 0; }

static int editorStatusScreenRow(void) { return G.terminalrows-1; }
static int editorMessageScreenRow(void) { return editorStatusScreenRow()+1; }

static int editorTextColumns(void) {
    int cols = editorBodyWidth()-editorGutterWidth();
    return cols > 0 ? cols : 1;
}

/* Mouse input refers to the last displayed frame. */
static int drawnGutterWidth;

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
    if(total>=HEX_PAGED_THRESHOLD){
        FILE *tmp=tmpfile();struct stat st;size_t written=0;int fd=-1;
        if(tmp && editorSaveText(fileno(tmp),&written)==0 && written==total && fstat(fileno(tmp),&st)==0)
            fd=fcntl(fileno(tmp),F_DUPFD_CLOEXEC,0);
        int saved=errno;if(tmp)fclose(tmp);
        if(fd<0){editorSetStatusMessage(" HEX temporary backing failed: %s",strerror(saved));return;}
        if(fstat(fd,&st)<0){int err=errno;close(fd);editorSetStatusMessage(" HEX backing failed: %s",strerror(err));return;}
        editorHexStorageInit(fd,&st,total);
    }
    editorUndoClear();
    editorMarkdownFoldInvalidate();
    E.mdRevision++;editorNavigationForget();
    if(!E.hexPaged)editorHexReserve(total);
    editorSyntaxResetTree();
    for (int i = 0; i < E.numrows; i++) {
        erow *row = &E.row[i];
        if(!E.hexPaged){
            if (row->size) memcpy(E.hexData + E.hexLen, row->chars, (size_t)row->size);
            E.hexLen += (size_t)row->size;
            if (row->eol == EOL_CRLF) E.hexData[E.hexLen++] = '\r';
            if (row->eol != EOL_NONE) E.hexData[E.hexLen++] = '\n';
        }
        editorFreeRow(row);
    }
    free(E.row); E.row = NULL; E.numrows = 0; E.rowCapacity = 0; E.textBytes = E.syntaxBytes = 0;
    E.mdDetailsCandidates = 0;
    E.mdPaintCount=0;
    memset(E.encodingCounts, 0, sizeof(E.encodingCounts));
    E.hexPos = cursor; E.hexTop = 0; E.hexNibble = -1;
    E.textSearchJob.active=0;
    E.hexView = E.hexChanged = screenChanged = 1;
    E.hexEditing = 0; editorKeyReset(activeBuffer);
    E.matchY = E.matchX = -1;
}

/* Reject invalid or newline-dense HEX input before allocating row objects.
   This also keeps a failed conversion cheap when the last byte is invalid. */
static int editorHexTextFits(void) {
    unsigned char data[65536];
    size_t rows = 0, start = 0;
    for (size_t pos = 0; pos < E.hexLen;) {
        size_t n = E.hexLen - pos;
        if (n > sizeof(data)) n = sizeof(data);
        if (editorHexRead(pos, data, n) < 0) return 0;
        n = editorTextPrefixLength((const char *)data, n, n < E.hexLen - pos);
        size_t nonPrintable, multibyte;
        if (!bufferScanValidText((const char *)data, n, 1, &nonPrintable, &multibyte)) return 0;
        for (size_t i = 0; i < n;) {
            if (data[i] != '\n') {
                const unsigned char *lf = memchr(data + i, '\n', n - i);
                if (!lf) break;
                i = (size_t)(lf - data);
            }
            if (pos + i - start > (size_t)(INT_MAX - 1) / TAB_STOP) return 0;
            start = pos + i + 1;
            i++;
            rows++;
            if (rows >= INT_MAX - 1 || (FILE_LOAD_MAX_ROWS && rows > FILE_LOAD_MAX_ROWS)) return 0;
        }
        pos += n;
        if (pos - start > (size_t)(INT_MAX - 1) / TAB_STOP) return 0;
    }
    return !FILE_LOAD_MAX_ROWS || rows + (start < E.hexLen) <= FILE_LOAD_MAX_ROWS;
}

static void editorLeaveHex(void) {
    if (!E.hexView) return;
    if ((FILE_LOAD_MAX_BYTES && E.hexLen > FILE_LOAD_MAX_BYTES) || editorHexStorageValidate() < 0) {
        editorSetStatusMessage(" HEX backing unavailable or text size limit");
        return;
    }
    int loaded = editorHexTextFits() ? editorLoadText(-1) : 1;
    if (loaded != 0) {
        if (loaded > 0) editorSetStatusMessage(" Invalid UTF-8 or text size limit; staying in HEX");
        else editorSetStatusMessage(" Text conversion failed: %s", strerror(errno));
        return;
    }
    editorUndoClear();
    editorNavigationForget();
    size_t cursor = E.hexPos;
    E.cx = E.cy = E.rowoff = E.coloff = 0;
    while (E.cy < E.numrows) {
        erow *row = &E.row[E.cy];
        if (cursor < row->countedBytes || row->eol == EOL_NONE) {
            E.cx = editorRowBoundary(row, cursor > (size_t)row->size ? row->size : (int)cursor);
            break;
        }
        cursor -= row->countedBytes;
        E.cy++;
    }
    editorHexStorageFree();
    free(E.hexData);
    E.hexData = NULL; E.hexLen = E.hexCapacity = 0;
    E.hexView = E.hexEditing = 0; E.hexNibble = -1;
    E.syntaxDirty = E.searchChanged = 1;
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

static size_t editorViewportTop(size_t row,size_t last,size_t height,size_t rowsBefore) {
    size_t top=row>rowsBefore?row-rowsBefore:0;
    size_t maxTop=last>=height-1?last-(height-1):0;
    return top<maxTop?top:maxTop;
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
        (row->mdPaint->layoutCount || row->mdPaint->heading || row->mdPaint->codeBlock || row->mdPaint->callout || row->mdPaint->tableStyle || row->mdPaint->oldCount) &&
        row->size <= 65536 && !((mode == MODE_INSERT || mode == MODE_SEARCH) && y == focus);
}

static int editorMarkdownAnnotation(uint32_t op, char buf[64]) {
    unsigned kind=op&255u;
    if (kind==MD_FENCE_COUNT) {
        unsigned n=(op>>8)&0x7fffffu;
        return snprintf(buf,64,"%s  [%u %s]",op&0x80000000u?"code":"",n,n==1?"line":"lines");
    }
    unsigned done=(op>>8)&4095u,total=op>>20;
    unsigned filled=total?done*10/total:0;
    char bar[11]; for (unsigned i=0;i<10;i++) bar[i]=i<filled?'#':'-'; bar[10]=0;
    return snprintf(buf,64,"  [%s] %u/%u %u%%",bar,done,total,total?done*100/total:0);
}
static int editorMarkdownOpWidth(markdownRun run) {
    unsigned int kind = run.hl & 255u;
    if (kind == MD_HIDE) return 0;
    if (kind == MD_DETAILS_LABEL) return (int)sizeof("Details") - 1;
    if (kind == MD_MATH_GLYPH) { int w=utf8Width((int)(run.hl>>8)); return w>0?w:1; }
    if (kind == MD_RULE) return editorTextColumns();
    if (kind == MD_FENCE_ICON || kind==MD_LINK_ICON || kind==MD_IMAGE_ICON || kind==MD_FOOT_ICON) return NERD_MARKDOWN_ICON_WIDTH + 1;
    if (kind==MD_FENCE_COUNT || kind==MD_TASK_COUNT) { char text[64]; return editorMarkdownAnnotation(run.hl,text); }
    if (kind==MD_CALLOUT_LABEL) { unsigned id=run.hl>>8; return id && id<=sizeof(mdCallouts)/sizeof(*mdCallouts)?(int)strlen(mdCallouts[id-1].name)+(NERD_MARKDOWN_ICONS?NERD_MARKDOWN_ICON_WIDTH+1:0):0; }
    if (kind == MD_HEADING_ICON) return 2; /* one Unicode triangle + space */
    if (kind == MD_TABLE_EDGE) return 1 + (int)((run.hl >> 8) & 1023u) + (int)(run.hl >> 18);
    if (kind == MD_TABLE_TAIL) return (int)((run.hl>>8)&4095u);
    if (kind == MD_TABLE_LINE || kind == MD_PADDING || kind == MD_TABLE_TAB) return (int)(run.hl >> 8);
    return 1;
}

typedef struct markdownDisplayUnit {
    int from, to, rx, width, cp;
    uint32_t op;
} markdownDisplayUnit;

typedef markdownCheckpoint markdownIterator;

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

/* Extend the index only as far as the requested position. Strict preceding lookup preserves
   zero-width tokens and virtual units at the same column. */
static markdownIterator editorMarkdownSeek(erow *row, int target, int byRx) {
    markdownRowPaint *p = row->mdPaint;
    if (p->screenRule) {
        int columns = editorTextColumns();
        if (p->checkpointWidth != columns) {
            editorMarkdownResetCheckpoints(p);
            p->checkpointWidth = columns;
        }
    }
    markdownIterator *tail = &p->checkpointTail;
    int stride = row->size / 2048 + 64;
    int last = p->checkpointCount ? p->checkpoints[p->checkpointCount - 1].x : 0;
    while (!p->checkpointComplete && (byRx ? tail->rx : tail->x) < target) {
        markdownDisplayUnit unit;
        if (!editorMarkdownNext(row, tail, &unit)) { p->checkpointComplete = 1; break; }
        if (unit.width && unit.from < unit.to) tail->previous = unit.from;
        if (tail->x - last < stride || tail->x >= row->size) continue;
        if (p->checkpointCount == p->checkpointCapacity) {
            p->checkpointCapacity = editorGrowCapacity(p->checkpointCapacity, p->checkpointCount + 1);
            p->checkpoints = xrealloc(p->checkpoints, p->checkpointCapacity * sizeof(*p->checkpoints));
        }
        p->checkpoints[p->checkpointCount++] = *tail;
        last = tail->x;
    }
    size_t lo = 0, hi = p->checkpointCount;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        int pos = byRx ? p->checkpoints[mid].rx : p->checkpoints[mid].x;
        if (pos < target) lo = mid + 1; else hi = mid;
    }
    return lo ? p->checkpoints[lo - 1] : (markdownIterator){.previous = -1};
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
            if (run.from==run.to && (int)run.from==row->size && cx==row->size) return rx;
            if (cx < (int)run.to) return rx + ((run.hl & 255u) == MD_TABLE_EDGE ? (int)((run.hl >> 8) & 1023u) : 0);
            rx += editorMarkdownOpWidth(run); x = (int)run.to;
        }
        return rx + cx - x;
    }
    markdownIterator it = editorMarkdownSeek(row,cx,0); markdownDisplayUnit u;
    while (editorMarkdownNext(row, &it, &u)) {
        if (u.from==u.to && u.from==row->size && cx==row->size) return u.rx;
        if (cx < u.to) {
            if ((u.op & 255u) == MD_TABLE_EDGE) return u.rx + (int)((u.op >> 8) & 1023u);
            return u.rx;
        }
    }
    return it.rx;
}

static int editorMarkdownRxToCx(erow *row, int rx) {
    if (rx<=0) rx=0;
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
                if (run.from == run.to && (int)run.from >= row->size && row->size) return editorRowPrevCx(row,row->size);
                if ((run.hl&255u)==MD_TABLE_EDGE) { int left=(int)((run.hl>>8)&1023u); if (rx-col>left && run.to<(uint32_t)row->size) return (int)run.to; if (rx-col<left && run.from>0) return editorRowPrevCx(row,(int)run.from); }
                return (int)run.from;
            }
            col += width; x = (int)run.to;
        }
        int remaining = rx - col;
        return remaining > row->size - x ? row->size : x + remaining;
    }
    markdownIterator it = editorMarkdownSeek(row,rx,1); markdownDisplayUnit u;
    while (editorMarkdownNext(row, &it, &u)) {
        if (u.width && rx < u.rx + u.width) {
            int x = u.from;
            if ((u.op&255u)==MD_TABLE_EDGE) {int left=(int)((u.op>>8)&1023u); if (rx-u.rx>left && u.to<row->size) return u.to; if (rx-u.rx<left && u.from>0) return editorRowPrevCx(row,u.from);}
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
    markdownIterator it = editorMarkdownSeek(row, cx, 0);
    markdownDisplayUnit u;
    int previous = it.previous;
    while (editorMarkdownNext(row, &it, &u)) {
        if (!u.width || u.from == u.to) continue;
        if (cx < u.from) return direction < 0 && previous >= 0 ? previous : u.from;
        if (cx < u.to) return u.from;
        previous = u.from;
    }
    return previous >= 0 ? previous : cx;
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


/* Table and image segments index visual sublines. Prose uses display columns. */
typedef struct mdScreenLine {int y, left, end, more, wrapped, table, image, indent;} mdScreenLine;
static mdScreenLine *mdDrawnLines; static size_t mdDrawnCapacity; static int mdDrawnCount,mdDrawnOutlineWidth;static size_t mdDrawnOutlineFirst;static uint64_t mdDrawnOutlineRevision;
static size_t *mdDrawnBodyLen;
static int mdDrawColumns;
static int editorWrapActive(void){return !E.hexView&&E.syntaxLanguage==SYNTAX_MARKDOWN&&E.mdWrap;}
static int editorImagesActive(void) {
    return kittyGraphics && !E.hexView && E.syntaxLanguage == SYNTAX_MARKDOWN &&
        !E.mdSourceView && !E.syntaxLimited && G.screenrows >= 4;
}
static int editorFilePreviewActive(void) {
    return kittyGraphics && E.hexView && E.fileImage && !E.fileImage->failed &&
           !E.fileImageHidden && !E.dirty && !E.hexEditing;
}

static int editorHtmlRendered(void) {
    return !E.hexView && E.syntaxLanguage==SYNTAX_HTML && !E.htmlSourceView && E.syntaxBytes<=HTML_PREVIEW_BYTES;
}
static int editorVisualLayoutActive(void) { return editorWrapActive() || editorImagesActive(); }
static markdownImage *editorMarkdownImageAt(int y);
static void editorLoadFilePreview(void);

static int editorFitImage(const markdownImage *image, int available, int maxRows, int *columns) {
    unsigned cellWidth = G.cellWidth ? G.cellWidth : 1;
    unsigned cellHeight = G.cellHeight ? G.cellHeight : 2;
    if (cellWidth > 1) {
        unsigned natural = (image->width + cellWidth - 1) / cellWidth;
        if (natural < (unsigned)available) available = (int)natural;
    }
    uint64_t height = ((uint64_t)available * cellWidth * image->height +
                       (uint64_t)cellHeight * image->width - 1) / ((uint64_t)cellHeight * image->width);
    if (height > (unsigned)maxRows) {
        height = maxRows;
        uint64_t width = (height * cellHeight * image->width +
                          (uint64_t)cellWidth * image->height - 1) / ((uint64_t)cellWidth * image->height);
        if (width < (unsigned)available) available = (int)width;
    }
    if (columns) *columns = available;
    return (int)height;
}

/* Zoom percentages are relative to the initial fit. Store the offset from
   the center per buffer and clip the enlarged image to the available cells. */
static const int fileImageZoomLevels[] = {25, 33, 50, 67, 80, 100, 125, 150, 200, 300, 400, 600, 800};
enum { FILE_IMAGE_FIT = 5 };

static int editorFileImageZoom(void) {
    return fileImageZoomLevels[FILE_IMAGE_FIT + E.fileImageZoom];
}

static const char *editorFileImageFormat(void) {
    return E.fileImage->format == 100 ? "PNG" : "JPEG";
}

typedef struct fileImageLayout {
    int columns, rows, fullColumns, fullRows;
} fileImageLayout;

static fileImageLayout editorFileImageLayout(int maxRows) {
    fileImageLayout view = {0};
    int available = editorBodyWidth();
    if (maxRows <= 0 || available <= 0) return view;
    int fitColumns, fitRows = editorFitImage(E.fileImage, available, maxRows, &fitColumns);
    int zoom = editorFileImageZoom();
    view.fullColumns = (fitColumns * zoom + 50) / 100;
    view.fullRows = (fitRows * zoom + 50) / 100;
    if (view.fullColumns < 1) view.fullColumns = 1;
    if (view.fullRows < 1) view.fullRows = 1;
    view.columns = view.fullColumns < available ? view.fullColumns : available;
    view.rows = view.fullRows < maxRows ? view.fullRows : maxRows;
    return view;
}

static int editorClampImagePan(int offset, int hidden) {
    int before = hidden / 2, after = hidden - before;
    return offset < -before ? -before : offset > after ? after : offset;
}

static int editorImageSize(int y, int *columns) {
    markdownImage *image = editorMarkdownImageAt(y);
    return image ? editorFitImage(image, editorTextColumns(), G.screenrows / 2, columns) : 0;
}

static mdScreenLine editorImageSegment(int y, int part, int height) {
    return (mdScreenLine){.y=y, .left=part, .end=part+1, .more=part+1<height, .wrapped=1, .image=1};
}

static int editorSameScreenLine(mdScreenLine a, mdScreenLine b) {
    return a.y == b.y && a.left == b.left && a.image == b.image;
}

static void editorTableAddSpan(markdownTableWrap *table, markdownWrappedCell *cell,
                               markdownIterator start, int end) {
    if (table->spanCount == table->spanCapacity) {
        table->spanCapacity = editorGrowCapacity(table->spanCapacity, table->spanCount + 1);
        table->spans = xrealloc(table->spans, table->spanCapacity * sizeof(*table->spans));
    }
    int limit = start.rx + cell->width;
    table->spans[table->spanCount++] = (markdownTableSpan){start.x, start.rx, end < limit ? end : limit};
    if (++cell->count > table->height) table->height = cell->count;
}

static void editorTableWrapCell(erow *row, markdownTableWrap *table, markdownWrappedCell *cell) {
    if (cell->virtualCell) return;
    cell->first = (int)table->spanCount;
    markdownIterator it = editorMarkdownSeek(row, cell->from, 0);
    markdownIterator start = {.x = -1}, space = {.x = -1};
    for (;;) {
        markdownIterator before = it;
        markdownDisplayUnit unit;
        if (!editorMarkdownNext(row, &it, &unit) || unit.from >= cell->to) {
            if (start.x < 0) start = (markdownIterator){.x = cell->from, .rx = before.rx};
            editorTableAddSpan(table, cell, start, before.rx);
            return;
        }
        if (unit.from < cell->from) continue;
        if (start.x < 0) start = before;
        if (unit.width && unit.rx > start.rx && it.rx - start.rx > cell->width) {
            markdownIterator cut = space.x > start.x && space.rx - start.rx >= cell->width / 2 ? space : before;
            editorTableAddSpan(table, cell, start, cut.rx);
            it = start = cut;
            space.x = -1;
        } else if (!unit.op && (unit.cp == ' ' || unit.cp == '\t')) {
            space = it;
        }
    }
}

/* Column widths depend only on the table metrics and viewport, so header,
   rule and body rows agree even when their cells take different line counts. */
static markdownTableWrap *editorWrappedTable(int y) {
    if (!editorWrapActive() || y < 0 || y >= E.numrows) return NULL;
    erow *row = &E.row[y];
    markdownRowPaint *paint = row->mdPaint;
    if (!paint || !paint->tableStyle) return NULL;
    int columns = editorTextColumns();
    if (paint->tableWidth <= columns || !editorMarkdownRendered(row, y, E.mode, E.cy)) return NULL;
    markdownTableWrap *table = paint->tableWrap;
    if (table && table->columns == columns) return table->height ? table : NULL;
    if (!table) {
        paint->tableWrap = table = xmalloc(sizeof(*table));
        *table = (markdownTableWrap){0};
    }
    table->columns = columns;
    table->count = table->height = 0;
    table->spanCount = 0;
    int natural[MD_TABLE_COLS];
    for (size_t i = 0; i < paint->oldCount && table->count < MD_TABLE_COLS; i++) {
        markdownRun run = paint->old[i];
        if ((run.hl & 255u) != MD_TABLE_CELL) continue;
        int c = table->count++;
        natural[c] = (int)((run.hl >> 8) & 65535u);
        table->cells[c] = (markdownWrappedCell){
            .from = (int)run.from, .to = (int)run.to, .width = 3,
            .alignment = (int)((run.hl >> 24) & 3u), .virtualCell = !!(run.hl & MD_TABLE_CELL_VIRTUAL)
        };
    }
    if (!table->count || columns < 1 + 4 * table->count) return NULL;
    table->padding = columns >= 1 + 6 * table->count;
    int remaining = columns - 1 - (4 + 2 * table->padding) * table->count;
    while (remaining > 0) {
        int before = remaining;
        for (int i = 0; i < table->count && remaining; i++)
            if (table->cells[i].width < natural[i]) { table->cells[i].width++; remaining--; }
        if (remaining == before) break;
    }
    table->height = 1;
    if (paint->tableStyle != 2)
        for (int i = 0; i < table->count; i++) editorTableWrapCell(row, table, &table->cells[i]);
    return table;
}

static const markdownTableSpan *editorTableSpan(const markdownTableWrap *table,
                                                const markdownWrappedCell *cell, int part) {
    return part < cell->count ? &table->spans[cell->first + part] : NULL;
}

static int editorTableLeftPadding(const markdownTableWrap *table,
                                  const markdownWrappedCell *cell, int length) {
    int extra = cell->width - length;
    return table->padding + (cell->alignment == 1 ? extra : cell->alignment == 2 ? extra / 2 : 0);
}

static int editorTableCursor(const markdownTableWrap *table, erow *row, int cx, int rx, int *col) {
    int part = 0, x = 1;
    *col = 0;
    for (int i = 0; i < table->count; i++) {
        const markdownWrappedCell *cell = &table->cells[i];
        if (cell->virtualCell || cx < cell->from) break;
        if (cell->count) {
            int lo = 0, hi = cell->count;
            while (lo + 1 < hi) {
                int mid = lo + (hi - lo) / 2;
                if (editorTableSpan(table, cell, mid)->from <= cx) lo = mid;
                else hi = mid;
            }
            part = lo;
            const markdownTableSpan *span = editorTableSpan(table, cell, part);
            int length = span->end - span->left;
            int offset = rx - span->left;
            if (offset < 0) offset = 0;
            if (offset >= length) offset = length > 0 ? length - 1 : 0;
            *col = x + editorTableLeftPadding(table, cell, length) + offset;
            if (cx <= cell->to) break;
        } else if (row->mdPaint->tableStyle == 2) {
            *col = x + table->padding;
            if (cx <= cell->to) break;
        }
        x += cell->width + 2 * table->padding + 1;
    }
    return part;
}

/* Blank continuation cells and padding have no source character. Pick the
   closest occupied cell on that subline for clicking and vertical movement. */
static int editorTableHit(const markdownTableWrap *table, erow *row, int part, int col) {
    int x = 1, best = INT_MAX, cx = 0;
    for (int i = 0; i < table->count; i++) {
        const markdownWrappedCell *cell = &table->cells[i];
        const markdownTableSpan *span = editorTableSpan(table, cell, part);
        if (span || row->mdPaint->tableStyle == 2) {
            int length = span ? span->end - span->left : cell->width;
            int left = x + editorTableLeftPadding(table, cell, length);
            int right = left + (length > 0 ? length - 1 : 0);
            int hit = col < left ? left : col > right ? right : col;
            int distance = col >= hit ? col - hit : hit - col;
            if (distance < best) {
                best = distance;
                cx = span && length ? editorMarkdownRxToCx(row, span->left + hit - left) : cell->from;
                if (!distance) break;
            }
        }
        x += cell->width + 2 * table->padding + 1;
    }
    return cx;
}

static int editorWrapRow(int y){
    if(!editorWrapActive()||y<0||y>=E.numrows)return 0;
    erow *r=&E.row[y];markdownRowPaint *p=r->mdPaint;
    if(p&&p->size==r->size){
        if(p->codeBlock||p->fenceHeader)return 0;
        if(p->tableStyle)return E.mdSourceView || ((E.mode==MODE_INSERT || E.mode==MODE_SEARCH) && y==E.cy);
    }
    if(p&&p->size==r->size&&!E.syntaxPaintDirty)return 1;
    if(E.syntaxTree&&!E.syntaxParseDirty){TSPoint a={(uint32_t)y,0},b={(uint32_t)y,(uint32_t)(r->size?1:0)};
        for(TSNode n=ts_node_descendant_for_point_range(ts_tree_root_node(E.syntaxTree),a,b);!ts_node_is_null(n);n=ts_node_parent(n)){
            const char *t=ts_node_type(n);if(!strcmp(t,"fenced_code_block")||!strcmp(t,"indented_code_block"))return 0;}}
    return 1;
}

/* The offset is a display column. Rendered bullets and checkboxes can be
   narrower than the Markdown source that they replace. */
static int editorWrapIndent(erow *row, int rendered, int width) {
    int limit = width / 2;
    if (limit > 24) limit = 24;
    if (!limit) return 0;
    const char *s = row->chars;
    if (!*s || (*s != ' ' && *s != '\t' && *s != '>' && !strchr("-+*:0123456789", *s))) return 0;
    markdownListPrefix list;
    int bytes;
    if (editorMarkdownListPrefix(row, &list)) bytes = list.after;
    else {
        bytes = row->firstNonblank;
        int quote = s[bytes] == '>';
        if (!quote && !(s[bytes] == ':' && rendered && row->mdPaint->definition)) return 0;
        do {
            bytes++;
            bytes += (int)strspn(s + bytes, " \t");
        } while (quote && s[bytes] == '>');
    }
    int indent = rendered ? editorMarkdownCxToRx(row, bytes) : editorRowCxToRx(row, bytes);
    return indent < limit ? indent : limit;
}

static mdScreenLine editorWrapSegmentRaw(int y,int start){
    int cols=editorTextColumns();mdScreenLine v={.y=y,.left=E.coloff,.end=E.coloff>INT_MAX-cols?INT_MAX:E.coloff+cols};
    if(!editorWrapRow(y))return v;
    erow *r=&E.row[y];v.wrapped=1;v.left=start<0?0:start;
    int rendered=editorMarkdownRendered(r,y,E.mode,E.cy)&&r->mdPaint->layoutCount;
    if (v.left) {
        v.indent = editorWrapIndent(r, rendered, cols);
        cols -= v.indent;
    }
    int limit=v.left>INT_MAX-cols?INT_MAX:v.left+cols, end=v.left, space=-1, overflow=0;
    if(!rendered&&r->simpleAscii){end=r->size<limit?r->size:limit;if(end<v.left)end=v.left;overflow=r->size>end;
        if(overflow&&r->size<=65536)for(int x=end;x>v.left+cols/2;x--)if(r->chars[x-1]==' '){space=x;break;}
    }else{
        markdownIterator it={0};markdownDisplayUnit u;
        if(rendered)it=editorMarkdownSeek(r,v.left,1);else{it.x=editorRowRxToCx(r,v.left);it.rx=editorRowCxToRx(r,it.x);}
        for(;;){
            if(rendered){if(!editorMarkdownNext(r,&it,&u))break;}
            else{if(it.x>=r->size)break;u=(markdownDisplayUnit){.from=it.x,.rx=it.rx};int n=utf8Unit(r->chars+it.x,r->size-it.x,it.rx,&u.width,&u.cp);it.x+=n;it.rx+=u.width;u.to=it.x;}
            if(!u.width||u.rx+u.width<=v.left)continue;
            if(u.rx+u.width>limit){overflow=1;end=u.rx>v.left?u.rx:limit;break;}
            end=u.rx+u.width;if(!u.op&&(u.cp==' '||u.cp=='\t')&&end>v.left+cols/2)space=end;
        }
    }
    if(overflow&&space>v.left&&space<end)end=space;
    if(overflow&&end<=v.left)end=limit;
    v.end=end;v.more=overflow;
    /* An insert caret at a full-width line end needs its own screen cell. */
    if(!v.more&&end==limit&&E.mode==MODE_INSERT&&y==E.cy&&E.cx==r->size)v.more=1;
    return v;
}
#ifndef WRAP_CACHE_SLOTS
#define WRAP_CACHE_SLOTS 16u
#endif
#ifndef WRAP_CACHE_SEGMENTS
#define WRAP_CACHE_SEGMENTS 4096u
#endif
#if WRAP_CACHE_SLOTS < 1 || WRAP_CACHE_SEGMENTS < 1
#error Invalid wrap cache configuration
#endif
static uint64_t wrapStampClock,wrapCacheClock;
typedef struct wrapCacheEntry {
    uint64_t stamp,used,owner;
    int width,rendered,caret,complete,checkIndent;
    size_t count,capacity,stride,scanned;
    mdScreenLine last,*segments;
} wrapCacheEntry;
static wrapCacheEntry wrapCache[WRAP_CACHE_SLOTS];
static void editorWrapInvalidateRow(editorConfig *buffer,int y,int column){
    erow *row=&buffer->row[y];
    uint64_t stamp=row->wrapStamp;
    row->wrapStamp=0;
    if(!stamp||column<1024||column>row->size||row->size<=65536||row->simpleAscii||
       buffer!=activeBuffer||!editorWrapActive())return;
    int checkIndent=strchr(" \t>-+*:0123456789",(unsigned char)row->chars[0])!=NULL;
    int before=-1;
    for(size_t i=0;i<WRAP_CACHE_SLOTS;i++){
        wrapCacheEntry *c=&wrapCache[i];
        if(c->stamp!=stamp||c->rendered||!c->scanned)continue;
        if(before<0)before=editorRowCxToRx(row,editorRowPrevCx(row,column));
        /* Word wrapping can inspect characters beyond the chosen break.
           Keep only source checkpoints whose lookahead precedes the edit. */
        int safe=before-c->width-TAB_STOP;
        if(c->last.end>safe||!c->last.more){
            size_t lo=0,hi=c->count;
            while(lo<hi){size_t m=lo+(hi-lo)/2;if(c->segments[m].end<=safe)lo=m+1;else hi=m;}
            if(!lo||!c->segments[lo-1].more)continue;
            c->count=lo;
            c->last=c->segments[lo-1];
            c->scanned=(lo-1)*c->stride+1;
        }
        if(!row->wrapStamp)row->wrapStamp=++wrapStampClock;
        c->stamp=row->wrapStamp;
        c->complete=0;
        c->checkIndent|=checkIndent&&c->last.left>0;
        if(!c->checkIndent&&E.mdWrapRow==y&&!E.mdWrapImage&&E.mdWrapWidth==c->width&&E.mdWrapTop<c->last.end)
            E.mdWrapRevision=E.mdRevision;
    }
}

static void editorWrapCacheRelease(uint64_t owner){
    for(size_t i=0;i<WRAP_CACHE_SLOTS;i++)if(wrapCache[i].owner==owner){free(wrapCache[i].segments);wrapCache[i]=(wrapCacheEntry){0};}
}
static void editorWrapCacheAppend(wrapCacheEntry *c,mdScreenLine v){
    size_t index=c->scanned++;
    c->last=v;
    c->complete=!v.more||v.end<=v.left;
    if(index%c->stride)return;
    /* Keep checkpoints across the whole row within the original cache cap. */
    if(c->count==WRAP_CACHE_SEGMENTS){
        for(size_t i=2;i<c->count;i+=2)c->segments[i/2]=c->segments[i];
        c->count=(c->count+1)/2;
        c->stride*=2;
        if(index%c->stride||c->count==WRAP_CACHE_SEGMENTS)return;
    }
    if(c->count==c->capacity){
        size_t n=editorGrowCapacity(c->capacity,c->count+1);
        if(n>WRAP_CACHE_SEGMENTS)n=WRAP_CACHE_SEGMENTS;
        c->segments=xrealloc(c->segments,n*sizeof(*c->segments));c->capacity=n;
    }
    c->segments[c->count++]=v;
}
static wrapCacheEntry *editorWrapCache(int y){
    erow *r=&E.row[y];if(!r->wrapStamp)r->wrapStamp=++wrapStampClock;
    int width=editorTextColumns(),rendered=editorMarkdownRendered(r,y,E.mode,E.cy)&&r->mdPaint->layoutCount,caret=E.mode==MODE_INSERT&&E.cy==y&&E.cx==r->size;
    /* A text edit or a different paint layout clears this row's stamp.
       A document edit elsewhere does not change these segments. */
    size_t slot=0;for(size_t i=0;i<WRAP_CACHE_SLOTS;i++){
        wrapCacheEntry *c=&wrapCache[i];
        if(c->stamp==r->wrapStamp&&c->width==width&&c->rendered==rendered&&c->caret==caret){
            if(c->checkIndent&&c->last.indent!=editorWrapIndent(r,0,width)){slot=i;break;}
            c->checkIndent=0;c->used=++wrapCacheClock;return c;
        }
        if(c->used<wrapCache[slot].used)slot=i;
    }
    wrapCacheEntry *c=&wrapCache[slot];c->stamp=r->wrapStamp;c->owner=E.navigationId;c->width=width;c->rendered=rendered;c->caret=caret;
    c->count=c->scanned=0;c->stride=1;c->complete=c->checkIndent=0;c->used=++wrapCacheClock;return c;
}
static mdScreenLine editorWrapSegment(int y,int start){
    markdownTableWrap *table = editorWrappedTable(y);
    if (table) {
        int part = start < table->height ? start : table->height - 1;
        return (mdScreenLine){.y=y, .left=part, .end=part+1, .more=part+1<table->height, .wrapped=1, .table=1};
    }
    if(!editorWrapRow(y))return editorWrapSegmentRaw(y,start);
    erow *r=&E.row[y];
    if(r->simpleAscii&&(!editorMarkdownRendered(r,y,E.mode,E.cy)||!r->mdPaint->layoutCount))return editorWrapSegmentRaw(y,start);
    wrapCacheEntry *c=editorWrapCache(y);size_t lo=0,hi=c->count;
    if(c->scanned&&c->last.left==start){mdScreenLine v=c->last;v.y=y;return v;}
    while(lo<hi){size_t m=lo+(hi-lo)/2;if(c->segments[m].left<start)lo=m+1;else hi=m;}
    if(lo<c->count&&c->segments[lo].left==start){mdScreenLine v=c->segments[lo];v.y=y;return v;}
    mdScreenLine v=editorWrapSegmentRaw(y,start);
    if(!c->complete&&start==(c->scanned?c->last.end:0)){
        editorWrapCacheAppend(c,v);
    }return v;
}
static mdScreenLine editorWrapAt(int y,int rx){
    if (editorWrappedTable(y)) return editorWrapSegment(y, rx == INT_MAX ? INT_MAX : 0);
    if(editorWrapRow(y)){erow *r=&E.row[y];if(r->size>65536&&r->simpleAscii&&
       (!editorMarkdownRendered(r,y,E.mode,E.cy)||!r->mdPaint->layoutCount)){
        int cols=editorTextColumns(), continuation=cols-editorWrapIndent(r,0,cols);
        if(rx>r->size)rx=r->size;
        int at=rx<cols?0:cols+(rx-cols)/continuation*continuation;
        if(at==r->size&&at>0&&!(E.mode==MODE_INSERT&&E.cy==y&&E.cx==r->size))at=at==cols?0:at-continuation;
        return editorWrapSegment(y,at);
    }}
    if(!editorWrapRow(y))return editorWrapSegment(y,0);
    wrapCacheEntry *c=editorWrapCache(y);
    while(!c->complete&&(!c->scanned||c->last.end<=rx)){
        int start=c->scanned?c->last.end:0;mdScreenLine v=editorWrapSegmentRaw(y,start);
        editorWrapCacheAppend(c,v);
    }
    mdScreenLine v=c->last;
    if(rx<v.left){
        size_t lo=0,hi=c->count;
        while(lo<hi){size_t m=lo+(hi-lo)/2;if(c->segments[m].left<=rx)lo=m+1;else hi=m;}
        v=c->segments[lo?lo-1:0];
    }
    v.y=y;
    while(v.more&&v.end<=rx&&v.end>v.left)v=editorWrapSegmentRaw(y,v.end);
    return v;
}
static mdScreenLine editorWrapNextLine(mdScreenLine v){
    if (v.image && v.more) return editorImageSegment(v.y, v.end, editorImageSize(v.y, NULL));
    if(v.more&&v.end>v.left)return editorWrapSegment(v.y,v.end);
    if (!v.image) {
        int height = editorImageSize(v.y, NULL);
        if (height) return editorImageSegment(v.y, 0, height);
    }
    int next=editorFoldScreenFile(v.y,1);if(next<=v.y&&v.y<INT_MAX)next=v.y+1;
    return editorWrapSegment(next,0);
}
static mdScreenLine editorWrapPreviousLine(mdScreenLine v){
    if (v.image) return v.left > 0 ? editorImageSegment(v.y, v.left - 1, editorImageSize(v.y, NULL)) :
                                     editorWrapAt(v.y, INT_MAX);
    if(v.table&&v.left>0)return editorWrapSegment(v.y,v.left-1);
    if(v.wrapped&&v.left>0)return editorWrapAt(v.y,v.left-1);
    int prev=editorFoldFileToView(v.y);if(prev<=0)return editorWrapSegment(0,0);
    int y=editorFoldViewToFile(prev-1);
    int height = editorImageSize(y, NULL);
    if (height) return editorImageSegment(y, height - 1, height);
    if(editorWrapRow(y)&&E.row[y].simpleAscii&&E.row[y].size>65536)return editorWrapAt(y,E.row[y].size);
    return editorWrapAt(y,INT_MAX);
}
static int editorWrapRenderedAt(int y){
    if (editorWrappedTable(y)) return 2;
    return y>=0&&y<E.numrows&&editorMarkdownRendered(&E.row[y],y,E.mode,E.cy);
}
static void editorWrapTopSet(mdScreenLine v){E.rowoff=v.y;E.mdWrapRow=v.y;E.mdWrapTop=v.wrapped?v.left:0;E.mdWrapImage=v.image;E.mdWrapWidth=editorTextColumns();E.mdWrapRevision=E.mdRevision;E.mdWrapRendered=editorWrapRenderedAt(v.y);}
static mdScreenLine editorWrapTopLine(void){
    if(E.rowoff>editorLastRow())E.rowoff=editorLastRow();if(E.rowoff<0)E.rowoff=0;
    E.rowoff=editorFoldViewToFile(editorFoldFileToView(E.rowoff));
    if(E.mdWrapRow!=E.rowoff||E.mdWrapWidth!=editorTextColumns()||E.mdWrapRevision!=E.mdRevision||E.mdWrapRendered!=editorWrapRenderedAt(E.rowoff)){
        E.mdWrapTop=0; E.mdWrapImage=0;
    }
    if (E.mdWrapImage) {
        int height = editorImageSize(E.rowoff, NULL);
        if (height) {
            int part = E.mdWrapTop < height ? E.mdWrapTop : height - 1;
            mdScreenLine v = editorImageSegment(E.rowoff, part, height);
            editorWrapTopSet(v);
            return v;
        }
        E.mdWrapTop = 0;
    }
    mdScreenLine v=editorWrapSegment(E.rowoff,E.mdWrapTop);editorWrapTopSet(v);return v;
}
static int editorWrapScreenCursor(mdScreenLine top,int *col){
    int rx=E.rx;
    int part = -1, tableColumn = 0;
    for(int sy=0;sy<G.screenrows;sy++,top=editorWrapNextLine(top)){
        if(top.y>E.cy)break;
        if (top.y != E.cy || top.image) continue;
        if (top.table) {
            if (part < 0) part = editorTableCursor(editorWrappedTable(E.cy), &E.row[E.cy], E.cx, rx, &tableColumn);
            if (part == top.left) { *col = tableColumn; return sy; }
        } else if (!top.wrapped || (rx>=top.left && (!top.more || rx<top.end))) {
            *col=rx-top.left+top.indent;return sy;
        }
    }return -1;
}

static mdScreenLine editorWrapCaret(int *column) {
    int rx = editorViewCxToRx(E.cy, E.cx);
    markdownTableWrap *table = editorWrappedTable(E.cy);
    if (table) {
        int part = editorTableCursor(table, &E.row[E.cy], E.cx, rx, column);
        return editorWrapSegment(E.cy, part);
    }
    mdScreenLine line = editorWrapAt(E.cy, rx);
    *column = rx - line.left + line.indent;
    return line;
}

/* Place the caret relative to the body, counting visible wrapped segments.
   Near either end of the file, keep as much context on screen as possible. */
static void editorPlaceCaret(int center) {
    int height=G.screenrows>0?G.screenrows:1;
    int above=center?height/2:0;
    if(!editorVisualLayoutActive()){
        int last=editorFoldFileToView(editorLastRow());
        int row=editorFoldFileToView(E.cy);
        E.rowoff=editorFoldViewToFile((int)editorViewportTop((size_t)row,(size_t)last,(size_t)height,(size_t)above));
        return;
    }
    int column;
    mdScreenLine caret=center?editorWrapCaret(&column):editorWrapSegment(E.cy,0);
    mdScreenLine top=caret, scan=caret;
    int count=1, last=editorLastRow();
    while(count<=above){
        mdScreenLine prev=editorWrapPreviousLine(top);
        if(editorSameScreenLine(prev,top))break;
        top=prev;count++;
    }
    while(count<height){
        mdScreenLine next=editorWrapNextLine(scan);
        if(next.y>last||editorSameScreenLine(next,scan))break;
        scan=next;count++;
    }
    while(count<height){
        mdScreenLine prev=editorWrapPreviousLine(top);
        if(editorSameScreenLine(prev,top))break;
        top=prev;count++;
    }
    editorWrapTopSet(top);
}

static int editorScreenLineCx(mdScreenLine line, int col, int mode, int focus) {
    if (line.image) {
        markdownRowPaint *paint = E.row[line.y].mdPaint;
        return paint ? paint->imageFrom : 0;
    }
    if (line.table) {
        markdownTableWrap *table = editorWrappedTable(line.y);
        return table ? editorTableHit(table, &E.row[line.y], line.left, col) :
                       editorViewRxToCx(line.y, col, mode, focus);
    }
    if (col < 0) return editorViewRxToCx(line.y, 0, mode, focus);
    col = col < line.indent ? 0 : col - line.indent;
    if (line.wrapped && line.more && col >= line.end - line.left)
        col = line.end - line.left - 1;
    int rx = col > INT_MAX - line.left ? INT_MAX : line.left + col;
    return editorViewRxToCx(line.y, rx, mode, focus);
}

static void editorWrapFollow(void){
    mdScreenLine top=editorWrapTopLine();int col;
    if(E.mdWrapManualY||editorWrapScreenCursor(top,&col)>=0)return;
    mdScreenLine cur=editorWrapCaret(&col);
    if(cur.y<top.y||(cur.y==top.y&&(top.image||cur.left<top.left))){editorWrapTopSet(cur);return;}
    int height=G.screenrows>0?G.screenrows:1;
    for(int i=1;i<height;i++){mdScreenLine prev=editorWrapPreviousLine(cur);if(editorSameScreenLine(prev,cur))break;cur=prev;}
    editorWrapTopSet(cur);
}
static int editorWrapMoveVertical(int key){
    if(!editorWrapActive()||(key!=ARROW_UP&&key!=ARROW_DOWN))return 0;
    int column;
    mdScreenLine cur=editorWrapCaret(&column);
    mdScreenLine next=key==ARROW_UP?editorWrapPreviousLine(cur):editorWrapNextLine(cur);
    while (next.image) next = key==ARROW_UP ? editorWrapPreviousLine(next) : editorWrapNextLine(next);
    if(next.y>editorLastRow()||editorSameScreenLine(next,cur))return 1;
    int local=E.preferredColumnValid?E.preferredColumn:column;if(local<0)local=0;
    E.preferredColumn=local;E.preferredColumnValid=1;
    int oldY=E.cy;
    if(E.mode==MODE_INSERT&&next.y!=oldY){E.cy=next.y;E.cx=-1;next=key==ARROW_UP?editorWrapAt(next.y,INT_MAX):editorWrapSegment(next.y,0);}
    int target=editorScreenLineCx(next,local,E.mode,next.y);E.cy=next.y;E.cx=target;return 1;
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
    markdownIterator it = editorMarkdownSeek(row, E.cx, 0);
    markdownDisplayUnit u;
    int previous = it.previous;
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

static int editorPanRowWidth(int y, int limit);
static int editorVisiblePanWidth(int limit) {
    int wrap = editorVisualLayoutActive(), widest = 0;
    mdScreenLine line = wrap ? editorWrapTopLine() : (mdScreenLine){0};
    for (int y = 0; y < G.screenrows && widest < limit; y++) {
        int fileY = wrap ? line.y : editorFoldScreenFile(E.rowoff, y);
        if (fileY >= E.numrows) break;
        if (!wrap || !line.wrapped) {
            int width = editorPanRowWidth(fileY, limit);
            if (width > widest) widest = width;
        }
        if (wrap) line = editorWrapNextLine(line);
    }
    return widest;
}

static void editorClampPan(void) {
    if (!E.mousePanX || E.coloff <= 0 || G.screenrows <= 0) return;
    if (E.syntaxLanguage==SYNTAX_MARKDOWN && E.syntaxPaintDirty && E.parser) return;
    int columns=editorTextColumns();
    int limit=E.coloff>INT_MAX-columns?INT_MAX:E.coloff+columns;
    int widest=editorVisiblePanWidth(limit);
    int maxoff=widest>columns?widest-columns:0;
    if(E.coloff>maxoff)E.coloff=maxoff;
}

static void editorScroll(void) {
    if (E.hexView) { editorHexScroll(); return; }
    int columns = editorTextColumns();
    editorClampNormalCursor();
    E.rx = 0;
    if (E.cy < E.numrows) E.rx = editorViewCxToRx(E.cy, E.cx);

    editorMarkdownFoldReveal(E.cy);
    if(editorVisualLayoutActive()){
        editorWrapFollow();
        if(E.mousePanX){editorClampPan();
        }else if(!editorWrappedTable(E.cy)&&!editorWrapRow(E.cy)&&!E.mousePanX){if(E.rx<E.coloff)E.coloff=E.rx;if(E.rx-E.coloff>=columns)E.coloff=E.rx-columns+1;
            if(E.cy<E.numrows&&E.cx<E.row[E.cy].size){int width,cp;utf8Unit(E.row[E.cy].chars+E.cx,E.row[E.cy].size-E.cx,E.rx,&width,&cp);if(width<=columns&&width>columns-(E.rx-E.coloff))E.coloff=E.rx-(columns-width);}}
        return;
    }
    int height=G.screenrows>0?G.screenrows:1;
    int last=editorFoldFileToView(editorLastRow());
    int top=editorFoldFileToView(E.rowoff), cursor=editorFoldFileToView(E.cy);
    int maxoff=last>=height-1?last-(height-1):0;
    if(top>maxoff)top=maxoff;
    if(cursor<top)top=cursor;
    if(cursor-top>=height)top=cursor-height+1;
    E.rowoff=editorFoldViewToFile(top);
    if (E.mousePanX) { editorClampPan(); return; } /* do not snap back to an off-screen caret */
    if (E.syntaxLanguage == SYNTAX_MARKDOWN && !E.mdSourceView && E.mode == MODE_NORMAL && E.syntaxPaintDirty) return;
    if (E.rx < E.coloff) E.coloff = E.rx;
    if (E.rx - E.coloff >= columns) E.coloff = E.rx - columns + 1;
    if (E.cy < E.numrows && E.cx < E.row[E.cy].size) {
        erow *row = &E.row[E.cy];
        int width, cp;
        utf8Unit(row->chars + E.cx, row->size - E.cx, E.rx, &width, &cp);
        if (width <= columns && width > columns - (E.rx - E.coloff))
            E.coloff = E.rx - (columns - width);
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

static int editorFindInRowThrough(const erow *row, int start, int last) {
    if (E.searchLen == 0 || E.searchLen > row->size) return -1;
    if (last > row->size - E.searchLen) last = row->size - E.searchLen;
    /* Filter on the first byte, switching to the last if a common prefix
       gives a false hit. Bound repeated comparisons on dense input. */
    int probe = 0, tail = E.searchLen - 1;
    for (int tries = 0; start <= last; tries++) {
        if (tries == 8) {
            const char *match = memmem(row->chars + start, (size_t)(last - start + E.searchLen),
                                       E.search, (size_t)E.searchLen);
            return match ? (int)(match - row->chars) : -1;
        }
        const char *p = memchr(row->chars + start + probe, (unsigned char)E.search[probe],
                               (size_t)(last - start + 1));
        if (!p) return -1;
        p -= probe;
        int i = (int)(p - row->chars);
        if (!tail || !memcmp(p, E.search, (size_t)E.searchLen)) return i;
        if (p[tail] != E.search[tail]) probe = tail;
        else if (p[0] != E.search[0]) probe = 0;
        start = i + 1;
    }
    return -1;
}

static int editorSearchOverlaps(void) {
    for (int i=1;i<E.searchLen;i++)
        if(!memcmp(E.search,E.search+i,(size_t)(E.searchLen-i)))return 1;
    return 0;
}

/* For needles without a prefix/suffix overlap, every match is canonical
   regardless of scan direction. Skip empty spans before walking backward. */
static int editorFindInRowBackward(const erow *row,int first,int last) {
    if(first>last)return -1;
    int tail=E.searchLen-1;
    const char *start=memchr(row->chars+first,(unsigned char)E.search[0],(size_t)(last-first+1));
    if(!start)return -1;
    if(tail && !memchr(start+tail,(unsigned char)E.search[tail],(size_t)(row->chars+last-start+1)))return -1;
    for(const char *p=row->chars+last;;p--){
        if(*p==E.search[0]&&p[tail]==E.search[tail]&&!memcmp(p,E.search,(size_t)E.searchLen))return (int)(p-row->chars);
        if(p==start)return -1;
    }
}

typedef struct paintSearch { int next, match; } paintSearch;
enum { PAINT_SEARCH_ROWS = 8, PAINT_SEARCH_POINTS = 512 };
static struct {
    uint64_t stamp, used;
    int built, next[PAINT_SEARCH_POINTS];
} paintSearchCache[PAINT_SEARCH_ROWS];
static uint64_t paintSearchClock;
static char paintSearchNeedle[sizeof(E.search)];
static int paintSearchLen, paintSearchOverlaps;

/* Resume the canonical nonoverlapping scan near the viewport. Each checkpoint
   skips only matches ending at or before its boundary, so a match crossing
   that boundary remains eligible, even for self-overlapping patterns. */
static paintSearch editorPaintSearchStart(erow *row, int from) {
    paintSearch scan = {.match = -1};
    if (!E.searchLen || from < 4096 || E.searchLen > row->size) return scan;
    if (paintSearchLen != E.searchLen || memcmp(paintSearchNeedle, E.search, (size_t)E.searchLen)) {
        memcpy(paintSearchNeedle, E.search, (size_t)E.searchLen);
        paintSearchLen = E.searchLen;
        paintSearchOverlaps = editorSearchOverlaps();
        memset(paintSearchCache, 0, sizeof(paintSearchCache));
    }
    if (!paintSearchOverlaps) {
        scan.next = from - E.searchLen + 1;
        return scan;
    }
    int stride = row->size / PAINT_SEARCH_POINTS + 1;
    if (stride < 4096) stride = 4096;
    int point = from / stride;
    if (!row->wrapStamp) row->wrapStamp = ++wrapStampClock;
    size_t slot = 0;
    for (size_t i = 0; i < PAINT_SEARCH_ROWS; i++) {
        if (paintSearchCache[i].stamp == row->wrapStamp) { slot = i; break; }
        if (paintSearchCache[i].used < paintSearchCache[slot].used) slot = i;
    }
    if (paintSearchCache[slot].stamp != row->wrapStamp) {
        paintSearchCache[slot].stamp = row->wrapStamp;
        paintSearchCache[slot].built = 0;
        paintSearchCache[slot].next[0] = 0;
    }
    paintSearchCache[slot].used = ++paintSearchClock;
    for (int i = paintSearchCache[slot].built + 1; i <= point; i++) {
        int next = paintSearchCache[slot].next[i - 1], stop = i * stride - E.searchLen;
        int hit;
        while ((hit = editorFindInRowThrough(row, next, stop)) >= 0) next = hit + E.searchLen;
        paintSearchCache[slot].next[i] = next > stop ? next : stop + 1;
        paintSearchCache[slot].built = i;
    }
    scan.next = paintSearchCache[slot].next[point];
    return scan;
}

static int editorPaintSearchMatch(const erow *row, paintSearch *scan, int from, int to) {
    if (!E.searchLen) return -1;
    int end = row->size - E.searchLen;
    while (scan->match < 0 || scan->match + E.searchLen <= from) {
        if (scan->next >= to || scan->next > end) return -1;
        int last = end - scan->next > 255 ? scan->next + 255 : end;
        if (last < to - 1) last = to - 1 < end ? to - 1 : end;
        scan->match = editorFindInRowThrough(row, scan->next, last);
        scan->next = scan->match >= 0 ? scan->match + E.searchLen : last + 1;
    }
    return scan->match < to ? scan->match : -1;
}

static int editorIndentWidth(const erow *row) {
    if (row->simpleAscii) return row->firstNonblank;
    int width = 0;
    for (int i = 0; i < row->firstNonblank; i++) {
        char c = row->chars[i];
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

static void editorGuideStart(indentScope *guide, int64_t now) {
    int viewEnd = E.rowoff + (G.screenrows < E.numrows - E.rowoff ? G.screenrows : E.numrows - E.rowoff);
    guide->animFirst = guide->first > E.rowoff ? guide->first : E.rowoff;
    guide->animEnd = guide->end < viewEnd ? guide->end : viewEnd;
    int rows = guide->animEnd - guide->animFirst;
    if (rows <= 0 || !INDENT_ANIMATION_MS) return;

    /* Overlap adjacent fades. Only a long sweep needs the full time budget. */
    int64_t duration = GUIDE_FADE_MS + (int64_t)(rows - 1) * GUIDE_ROW_DELAY_MS;
    guide->duration = duration < INDENT_ANIMATION_MS ? (int)duration : INDENT_ANIMATION_MS;
    guide->fade = guide->duration < GUIDE_FADE_MS ? guide->duration : GUIDE_FADE_MS;
    guide->started = now;
}

static void editorGuideUpdate(int force, int64_t now) {
    if (force || !E.guideValid || E.guideCursorY != E.cy || E.guideCursorX != E.cx) {
        indentScope next = editorGuideFind();
        E.guideCursorY = E.cy; E.guideCursorX = E.cx; E.guideValid = 1;
        if (next.first != E.guide.first || next.column != E.guide.column) {
            editorGuideStart(&next, now);
            E.guide = next;
        } else {
            /* Editing inside a block can move its end without entering a new scope. */
            E.guide.end = next.end;
        }
    }
    if (E.guide.elapsed < E.guide.duration) {
        int64_t elapsed = now - E.guide.started;
        if (elapsed > E.guide.elapsed)
            E.guide.elapsed = elapsed < E.guide.duration ? (int)elapsed : E.guide.duration;
    }
}

/* Opacity in percent. Start visibly on the first frame, then ease out. */
static int editorGuideOpacity(const indentScope *guide, int y) {
    if (y < guide->first || y >= guide->end) return 0;
    if (guide->elapsed >= guide->duration || y < guide->animFirst || y >= guide->animEnd) return 100;
    int span = guide->animEnd - guide->animFirst - 1;
    int delay = span ? (int)((int64_t)(y - guide->animFirst) * (guide->duration - guide->fade) / span) : 0;
    int t = guide->elapsed - delay;
    if (t < 0) return 0;
    if (t >= guide->fade) return 100;
    int left = guide->fade - t, square = guide->fade * guide->fade;
    return 100 - (80 * left * left + square - 1) / square;
}

static int editorGuideOnRow(const indentScope *guide, int y) {
    return editorGuideOpacity(guide, y) > 0;
}

static int editorGuideRowChanged(const indentScope *old, const indentScope *next, int y) {
    int before = editorGuideOpacity(old, y), after = editorGuideOpacity(next, y);
    return before != after || (after && old->column != next->column);
}

static void editorDrawGuideGlyph(abuf *ab, int y) {
    int opacity = editorGuideOpacity(&E.guide, y);
    if (opacity == 100) {
        abAppend(ab, MOCHA_OUTLINE_EDGE, sizeof(MOCHA_OUTLINE_EDGE) - 1);
    } else {
        /* Blend the same outline color into the normal or active row background. */
        int r = y == E.cy ? 49 : 30, g = y == E.cy ? 50 : 30, b = y == E.cy ? 68 : 46;
        char color[32];
        int len = snprintf(color, sizeof(color), "\x1b[38;2;%d;%d;%dm",
                           r + (134-r)*opacity/100, g + (127-g)*opacity/100, b + (183-b)*opacity/100);
        abAppend(ab, color, (size_t)len);
    }
    const char *glyph = utf8Width(0x254e) == 1 ? "╎" : utf8Width(0x250a) == 1 ? "┊" : ":";
    abAppend(ab, glyph, strlen(glyph));
}

static void editorDrawIndent(abuf *ab, int from, int to, int indent, int y, const char *restore) {
    if (E.guide.column < from || E.guide.column >= to || E.guide.column >= indent) {
        editorDrawSpaces(ab, to - from); return;
    }
    editorDrawSpaces(ab, E.guide.column - from);
    editorDrawGuideGlyph(ab, y);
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
    static const char *colors[] = {MOCHA_MAUVE, MOCHA_BLUE, MOCHA_TEAL, MOCHA_PEACH, MOCHA_YELLOW, MOCHA_GREEN};
    return level >= 1 && level <= 6 ? colors[level - 1] : MOCHA_TEXT;
}

static void editorMarkdownGlyph(abuf *ab, const char *glyph, const char *fallback) {
    int width, cp;
    utf8Unit(glyph, (int)strlen(glyph), 0, &width, &cp);
    const char *s = width == 1 && utf8Width(cp) == 1 ? glyph : fallback;
    abAppend(ab, s, strlen(s));
}

static void editorMarkdownDrawHeadingIcon(abuf *ab, int closed) {
    editorMarkdownGlyph(ab, closed ? "▶" : "▼", closed ? ">" : "v");
}

static void editorMarkdownDrawJunction(abuf *ab, unsigned edge) {
    const char *glyph = edge == MD_JUNCTION_LEFT ? "├" : edge == MD_JUNCTION_RIGHT ? "┤" : "┼";
    editorMarkdownGlyph(ab, glyph, "+");
}

static const char *editorMarkdownTableBorder(int tableStyle, int active) {
    if (tableStyle == 2) return MOCHA_TABLE_RULE;
    if (active) return MOCHA_SKY;
    return tableStyle == 1 ? MOCHA_LAVENDER : MOCHA_TABLE_GRID;
}

static unsigned editorMarkdownLinkKind(const erow *row,int from) {
    /* Parse only a bounded inline destination; unknown/reference links use the generic glyph. */
    int end=row->size; if (end-from>4096) end=from+4096;
    int x=from; while (x+1<end && !(row->chars[x]==']' && row->chars[x+1]=='(' && !editorMarkdownEscaped(row,x))) x++;
    if (x+1>=end) return 0;
    x+=2; while (x<end && (row->chars[x]==' ' || row->chars[x]=='<')) x++;
    int b=x; while (b<end && row->chars[b]!=')' && row->chars[b]!=' ' && row->chars[b]!='>' && row->chars[b]!='\t') b++;
    const char *d=row->chars+x; int n=b-x;
    if (n>0 && d[0]=='#') return 7;
    if (n>=7 && !strncasecmp(d,"mailto:",7)) return 4;
    if ((n>=19 && !strncasecmp(d,"https://github.com/",19)) || (n>=18 && !strncasecmp(d,"http://github.com/",18))) return 1;
    int path=n; for (int i=0;i<n;i++) if (d[i]=='?' || d[i]=='#') {path=i;break;}
    if (path>=4 && !strncasecmp(d+path-4,".pdf",4)) return 3;
    if ((path>=4 && (!strncasecmp(d+path-4,".png",4)||!strncasecmp(d+path-4,".jpg",4)||!strncasecmp(d+path-4,".gif",4)||!strncasecmp(d+path-4,".svg",4))) || (path>=5 && !strncasecmp(d+path-5,".webp",5))) return 5;
    if ((path>=4 && (!strncasecmp(d+path-4,".mp4",4)||!strncasecmp(d+path-4,".mov",4)||!strncasecmp(d+path-4,".mkv",4))) || (n>=24&&!strncasecmp(d,"https://www.youtube.com/",24)) || (n>=17&&!strncasecmp(d,"https://youtu.be/",17))) return 8;
    if (path>=5 && !strncasecmp(d+path-5,".jpeg",5))return 5;
    if ((n>=8 && !strncasecmp(d,"https://",8)) || (n>=7 && !strncasecmp(d,"http://",7))) return 2;
    if (n && d[n-1]=='/') return 6;
    return 0;
}
static void editorMarkdownDrawUnit(abuf *ab, markdownDisplayUnit u, int from, int to) {
    unsigned int kind = u.op & 255u;
    if (kind == MD_DETAILS_LABEL) {
        abAppend(ab, &"Details"[from - u.rx], (size_t)(to - from));
        return;
    }
    if(kind==MD_MATH_GLYPH){
        char bytes[4]; int n=utf8Encode((int)(u.op>>8),bytes);
        if(n && from==u.rx && to==u.rx+u.width)abAppend(ab,bytes,(size_t)n);
        else editorDrawSpaces(ab,to-from);
        return;
    }
    int left = kind == MD_TABLE_EDGE ? (int)((u.op >> 8) & 1023u) : 0;
    if (kind==MD_FENCE_COUNT || kind==MD_TASK_COUNT) {
        char text[64]; editorMarkdownAnnotation(u.op,text);
        if (kind==MD_FENCE_COUNT) abAppend(ab,text+from-u.rx,(size_t)(to-from));
        else for (int x=from-u.rx;x<to-u.rx;x++) {
            if (x>=3 && x<13) editorMarkdownGlyph(ab,text[x]=='#'?"█":"░",text[x]=='#'?"#":"-");
            else abAppend(ab,text+x,1);
        }
        return;
    }
    if (kind==MD_CALLOUT_LABEL) {
        unsigned id=u.op>>8; const markdownCalloutStyle *c=&mdCallouts[id-1];
        int start=u.rx, iconEnd=start+(NERD_MARKDOWN_ICONS?NERD_MARKDOWN_ICON_WIDTH+1:0);
        if (from<iconEnd) {
            int limit=to<iconEnd?to:iconEnd;
            if (from==start && limit>=start+NERD_MARKDOWN_ICON_WIDTH) { abAppend(ab,c->icon,strlen(c->icon)); editorDrawSpaces(ab,limit-start-NERD_MARKDOWN_ICON_WIDTH); }
            else editorDrawSpaces(ab,limit-from);
        }
        if (to>iconEnd) { int a=from>iconEnd?from:iconEnd; abAppend(ab,c->name+a-iconEnd,(size_t)(to-a)); }
        return;
    }
    if (kind == MD_FENCE_ICON || kind == MD_HEADING_ICON || kind==MD_LINK_ICON || kind==MD_IMAGE_ICON || kind==MD_FOOT_ICON) {
        /* Do not emit half of a wide Nerd Font glyph when clipped. */
        int iconEnd = u.rx + (kind==MD_HEADING_ICON ? 1 : (NERD_MARKDOWN_ICONS ? NERD_MARKDOWN_ICON_WIDTH : 1));
        if (from == u.rx && to >= iconEnd) {
            if (kind == MD_HEADING_ICON) editorMarkdownDrawHeadingIcon(ab, (u.op >> 16)&1u);
            else { const char *links[]={"\uF0C1","\uF09B","\uF0AC","\uF1C1","\uF0E0","\uF03E","\uF07B","\uF292","\uF03D"}; const char *glyph = kind==MD_LINK_ICON?links[(u.op>>8)<=8?(u.op>>8):0]:kind==MD_IMAGE_ICON?"\uF03E":kind==MD_FOOT_ICON?"\uF02D":editorMarkdownFenceIcon(u.op >> 8)->glyph; abAppend(ab, glyph, strlen(glyph)); }
            editorDrawSpaces(ab, to - iconEnd);
        } else editorDrawSpaces(ab, to - from);
        return;
    }
    for (int col = from; col < to; col++) {
        int at = col - u.rx;
        if (kind == MD_TABLE_TAIL) { if (at==u.width-1) editorMarkdownGlyph(ab,"│","|"); else abAppend(ab," ",1); }
        else if (kind == MD_TABLE_TAB) abAppend(ab," ",1);
        else if (kind == MD_TABLE_EDGE && at != left) abAppend(ab, " ", 1);
        else if (kind == MD_TABLE_EDGE || kind == MD_QUOTE_BAR) editorMarkdownGlyph(ab, "│", "|");
        else if (kind == MD_TABLE_CROSS) editorMarkdownDrawJunction(ab, u.op >> 8);
        else if (kind == MD_RULE) {
            int mid=u.width/2;
            if (u.width>=9 && at==mid) editorMarkdownGlyph(ab,"◆","*");
            else if (u.width>=9 && (at==mid-2 || at==mid+2)) editorMarkdownGlyph(ab,"·",".");
            else if (u.width>=9 && (at==mid-1 || at==mid+1)) abAppend(ab," ",1);
            else editorMarkdownGlyph(ab,"─","-");
        } else if (kind == MD_TABLE_LINE) editorMarkdownGlyph(ab, "─", "-");
        else if (kind == MD_DEFINITION) editorMarkdownGlyph(ab, "↳", ":");
        else if (kind == MD_BULLET) {
            static const char *glyphs[]={"●","◆","▪"}; editorMarkdownGlyph(ab,glyphs[(u.op>>8)%3],"*");
        } else if (kind==MD_LIST_GUIDE) editorMarkdownGlyph(ab,"│","|");
        else if (kind == MD_CHECK) editorMarkdownGlyph(ab, "☑", "x");
        else if (kind == MD_UNCHECK) editorMarkdownGlyph(ab, "☐", "o");
        else abAppend(ab, " ", 1);
    }
}

static const char *editorMarkdownRowBackground(const erow *row, int active) {
    const markdownRowPaint *paint = row->mdPaint;
    static const char *headingBG[] = {
        "\x1b[48;2;47;39;67m", "\x1b[48;2;34;43;65m", "\x1b[48;2;33;48;54m",
        "\x1b[48;2;49;41;47m", "\x1b[48;2;47;43;44m", "\x1b[48;2;34;46;47m"
    };
    if (paint->codeBlock) return paint->fenceHeader ? MOCHA_FENCE_HEAD_BG : active ? MOCHA_FENCE_ACTIVE_BG : MOCHA_MANTLE_BG;
    if (paint->tableStyle == 1) return MOCHA_TABLE_HEAD_BG;
    if (paint->tableStyle == 2) return MOCHA_TABLE_RULE_BG;
    if (paint->tableStyle) return paint->tableStyle == 3 ? MOCHA_TABLE_STRIPE_BG : MOCHA_BASE_BG;
    if (paint->callout) return mdCallouts[paint->callout-1].bg;
    if (paint->heading) return headingBG[paint->heading-1];
    if (paint->quote) return active ? MOCHA_QUOTE_ACTIVE_BG : MOCHA_QUOTE_BG;
    return active ? MOCHA_SURFACE_BG : MOCHA_BASE_BG;
}

enum markdownRangePaint { MARKDOWN_CELL, MARKDOWN_ROW, MARKDOWN_PREVIEW };

static void editorDrawMarkdownRange(abuf *ab, erow *row, int start, int columns,
                                    const char *rowBG, enum markdownRangePaint paintMode) {
    if (columns <= 0) return;
    int limit = start > INT_MAX - columns ? INT_MAX : start + columns;
    markdownRowPaint *paint = row->mdPaint;
    int y = (int)(row - E.row);
    int wholeRow = paintMode != MARKDOWN_CELL;
    int selectedFirst, selectedEnd, selectedNewline;
    int selected = editorVisualRow(editorVisualRange(), y, &selectedFirst, &selectedEnd, &selectedNewline);
    const char *lineBG = wholeRow ? (y == E.cy ? MOCHA_SURFACE_BG : MOCHA_BASE_BG) : rowBG;
    const char *oldBG = lineBG, *oldFG = MOCHA_TEXT;
    const char *tableBorder = editorMarkdownTableBorder(paint->tableStyle, y == E.cy);
    uint32_t cellFrom=0,cellTo=0; int hasCell=0;
    if (wholeRow && paint->tableStyle && paint->tableStyle!=2 && y==E.cy) for (size_t i=0;i<paint->oldCount;i++) {
        markdownRun run=paint->old[i];
        if ((run.hl&255u)==MD_TABLE_CELL && !(run.hl&MD_TABLE_CELL_VIRTUAL) && E.cx>=(int)run.from && E.cx<=(int)run.to) {cellFrom=run.from;cellTo=run.to;hasCell=1;break;}
    }
    int oldAttrs = 0;
    if (strcmp(rowBG,lineBG)) {
        abAppend(ab,rowBG,strlen(rowBG));
        if (paintMode == MARKDOWN_ROW) abAppend(ab,"\x1b[K",3);
        oldBG=rowBG;
    }
    markdownIterator it = {0}; markdownDisplayUnit u;
    if (start > 0) {
        if(paint->layoutCount)it=editorMarkdownSeek(row,start,1);
        else {it.x = editorRowRxToCx(row,start); it.rx = editorRowCxToRx(row,it.x);}
    }
    paintSearch search = editorPaintSearchStart(row, it.x);
    while (editorMarkdownNext(row, &it, &u)) {
        if (u.rx >= limit) break;
        if (!u.width || u.rx + u.width <= start) continue;
        int left = u.rx > start ? u.rx : start;
        int right = u.rx + u.width < limit ? u.rx + u.width : limit;
        int match = editorPaintSearchMatch(row, &search, u.from, u.to);
        int style = match >= 0 ? (E.matchY == y && E.matchX == match ? 2 : 1) : 0;
        if (selected && u.from < selectedEnd && u.to > selectedFirst) style = 3;
        unsigned char hl = row->hl && u.from < row->size ? row->hl[u.from] : HL_NORMAL;
        int attrs = paint->attrs && u.from < row->size ? paint->attrs[u.from] : editorMarkdownAttributes(hl);
        const char *fg = editorSyntaxToColor(hl);
        const char *bg = rowBG;
        if (!paint->codeBlock && hl==HL_MD_CODE) bg=MOCHA_SURFACE_BG;
        if (hasCell && u.from<(int)cellTo && u.to>(int)cellFrom) bg=MOCHA_RESOURCE_BG;
        if (paint->taskDone && u.from>=paint->taskDone-1 && !u.op && hl!=HL_MD_CODE) { fg=MOCHA_OVERLAY; attrs|=MD_STRIKE; }
        if (paint->tableStyle == 1) {
            if (hl == HL_NORMAL) fg = MOCHA_LAVENDER;
            attrs |= MD_BOLD;
        }
        if (attrs&MD_KEYCAP) {bg=MOCHA_SURFACE_BG; fg=MOCHA_TEXT;}
        if (hl==HL_MD_HIGHLIGHT) {bg=MOCHA_SEARCH_BG; fg=MOCHA_DARK;}
        if (paint->heading) { if (hl!=HL_MD_HIGHLIGHT) fg = editorMarkdownHeadingColor(paint->heading); attrs |= MD_BOLD; }
        if (paint->fenceHeader && !u.op) { fg=editorMarkdownFenceIcon((unsigned)paint->fenceHeader-1)->color; attrs|=MD_BOLD; }
        if (u.op) {
            unsigned int kind = u.op & 255u;
            fg = kind == MD_HEADING_ICON ? editorMarkdownHeadingColor((int)(u.op >> 8)) :
                kind == MD_FENCE_ICON ? editorMarkdownFenceIcon(u.op >> 8)->color :
                kind == MD_CHECK ? MOCHA_GREEN : kind == MD_UNCHECK ? MOCHA_LAVENDER :
                kind==MD_BULLET || kind==MD_LIST_GUIDE ? ((u.op>>8)%3==0?MOCHA_MAUVE:(u.op>>8)%3==1?MOCHA_BLUE:MOCHA_GREEN) :
                kind==MD_CALLOUT_LABEL ? mdCallouts[(u.op>>8)-1].fg :
                kind==MD_QUOTE_BAR ? (paint->callout?mdCallouts[paint->callout-1].fg:MOCHA_TEAL) :
                kind==MD_LINK_ICON || kind==MD_FOOT_ICON ? MOCHA_BLUE : kind==MD_IMAGE_ICON?MOCHA_TEAL:
                kind==MD_TABLE_EDGE || kind==MD_TABLE_LINE || kind==MD_TABLE_CROSS || kind==MD_TABLE_TAIL ? tableBorder :
                kind==MD_FENCE_COUNT ? MOCHA_SUBTEXT : kind==MD_TASK_COUNT ? MOCHA_TEAL :
                kind==MD_RULE ? MOCHA_OUTLINE_EDGE : kind==MD_MATH_GLYPH ? MOCHA_TEAL :
                kind==MD_DEFINITION || kind==MD_DETAILS_LABEL ? MOCHA_LAVENDER : MOCHA_OVERLAY;
            attrs = kind==MD_CALLOUT_LABEL?MD_BOLD:0;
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
        if ((u.op&255u)==MD_TABLE_EDGE && hasCell && !style) {
            /* Colour only the padding belonging to this cell, not its
               neighbour or the vertical separator.  Also covers empty cells. */
            int border=u.rx+(int)((u.op>>8)&1023u);
            for (int x=left;x<right;x++) {
                const char *padBG=((x<border && u.from==(int)cellTo) || (x>border && u.to==(int)cellFrom))?MOCHA_RESOURCE_BG:rowBG;
                if (strcmp(padBG,oldBG)) { abAppend(ab,padBG,strlen(padBG)); oldBG=padBG; }
                editorMarkdownDrawUnit(ab,u,x,x+1);
            }
        } else if (u.op) {
            if ((u.op&255u)==MD_LINK_ICON) u.op|=editorMarkdownLinkKind(row,u.from)<<8;
            if ((u.op&255u)==MD_HEADING_ICON) {
                markdownHeadingFold *h=editorMarkdownFoldHeading(y);
                if(h && h->closed && editorMarkdownFoldActive())u.op|=1u<<16;
            }
            editorMarkdownDrawUnit(ab, u, left, right);
        }
        else if (u.cp == '\t' || left != u.rx || right != u.rx + u.width) editorDrawSpaces(ab, right - left);
        else {
            int width = utf8Width(u.cp);
            if (width <= 0) abAppend(ab, "?", 1);
            if (width >= 0) abAppend(ab, row->chars + u.from, (size_t)(u.to - u.from));
        }
    }
    if (wholeRow && selectedNewline && it.rx >= start && it.rx < limit) abAppend(ab, MOCHA_VISUAL_BG " ", sizeof(MOCHA_VISUAL_BG " ") - 1);
    if (oldAttrs) abAppend(ab, "\x1b[22;23;24;29m", sizeof("\x1b[22;23;24;29m") - 1);
    abAppend(ab, lineBG, strlen(lineBG)); abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
}

static void editorDrawWrappedTableRow(abuf *ab, erow *row, const markdownTableWrap *table, int part, int eraseToEnd) {
    int rule = row->mdPaint->tableStyle == 2;
    int active = row == &E.row[E.cy];
    const char *rowBG = editorMarkdownRowBackground(row, active);
    const char *border = editorMarkdownTableBorder(row->mdPaint->tableStyle, active);
    size_t borderLen = strlen(border);
    abAppend(ab, rowBG, strlen(rowBG));
    if (eraseToEnd) abAppend(ab, "\x1b[K", 3);
    abAppend(ab, border, borderLen);
    if (rule) editorMarkdownDrawJunction(ab, MD_JUNCTION_LEFT);
    else editorMarkdownGlyph(ab, "│", "|");
    for (int i = 0; i < table->count; i++) {
        const markdownWrappedCell *cell = &table->cells[i];
        int width = cell->width + 2 * table->padding;
        if (rule) {
            editorMarkdownDrawUnit(ab, (markdownDisplayUnit){.width=width,.op=MD_TABLE_LINE},0,width);
        } else {
            const markdownTableSpan *span = editorTableSpan(table, cell, part);
            int size = span ? span->end - span->left : 0;
            int left = editorTableLeftPadding(table, cell, size);
            const char *cellBG = active && !cell->virtualCell && E.cx >= cell->from && E.cx <= cell->to ? MOCHA_RESOURCE_BG : rowBG;
            abAppend(ab, cellBG, strlen(cellBG));
            editorDrawSpaces(ab, left);
            if (size) {
                abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
                editorDrawMarkdownRange(ab, row, span->left, size, cellBG, MARKDOWN_CELL);
            }
            editorDrawSpaces(ab, width - left - size);
            abAppend(ab, rowBG, strlen(rowBG));
            abAppend(ab, border, borderLen);
        }
        if (rule) editorMarkdownDrawJunction(ab, i + 1 == table->count ? MD_JUNCTION_RIGHT : MD_JUNCTION_INNER);
        else editorMarkdownGlyph(ab, "│", "|");
    }
    abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
}

static void editorDrawRow(abuf *ab, erow *row, int eraseToEnd) {
    int columns = mdDrawColumns>0?mdDrawColumns:editorTextColumns();
    int fileY = (int)(row - E.row);
    if (editorMarkdownRendered(row, fileY, E.mode, E.cy)) {
        editorDrawMarkdownRange(ab, row, E.coloff, columns, editorMarkdownRowBackground(row, fileY == E.cy),
                                eraseToEnd ? MARKDOWN_ROW : MARKDOWN_PREVIEW);
        return;
    }
    int guideVisible = INDENT_GUIDES && editorGuideOnRow(&E.guide, fileY) && E.guide.column >= E.coloff && E.guide.column - E.coloff < columns;
    int indent = guideVisible ? editorIndentWidth(row) : 0;
    int selectedFirst, selectedEnd, selectedNewline;
    int selected = editorVisualRow(editorVisualRange(), fileY, &selectedFirst, &selectedEnd, &selectedNewline);
    if (row->simpleAscii && !row->hl && !E.searchLen && !guideVisible && !selected) {
        if (E.coloff < row->size) {
            int n = row->size - E.coloff;
            if (n > columns) n = columns;
            abAppend(ab, row->chars + E.coloff, (size_t)n);
        }
        return;
    }
    int rx = 0;
    unsigned char current = HL_NORMAL;
    int searchStyle = 0, markdownStyle = 0;
    const char *lineBG = E.cy < E.numrows && row == &E.row[E.cy] ? MOCHA_SURFACE_BG : MOCHA_BASE_BG;
    int start = row->simpleAscii ? (E.coloff < row->size ? E.coloff : row->size) : 0;
    rx = start;
    if (!row->simpleAscii && E.coloff > 0) {
        start = editorRowRxToCx(row, E.coloff);
        rx = editorRowCxToRx(row, start);
    }
    paintSearch search = editorPaintSearchStart(row, start);
    int colorEnd = E.syntaxLanguage == SYNTAX_MARKDOWN ? row->size : row->hlSize;
    for (int j = start; j < row->size;) {
        int width, cp;
        int n;
        if (row->simpleAscii) { n = width = 1; cp = (unsigned char)row->chars[j]; }
        else n = utf8Unit(row->chars + j, row->size - j, rx, &width, &cp);
        int left = rx - E.coloff;
        int right = left + width;
        if (left >= columns) break;
        if (right > 0) {
            int style = 0;
            int match = editorPaintSearchMatch(row, &search, j, j + n);
            if (match >= 0) {
                style = E.matchY >= 0 && E.matchY < E.numrows && row == &E.row[E.matchY] && match == E.matchX ? 2 : 1;
            }
            if (selected && j < selectedEnd && j + n > selectedFirst) style = 3;
            unsigned char hl = row->hl && j < colorEnd ? row->hl[j] : HL_NORMAL;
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
            if (left >= 0 && right <= columns) {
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
                int end = right > columns ? columns : right;
                if (!style && rx < indent && cp == '\t') editorDrawIndent(ab, begin + E.coloff, end + E.coloff, indent, fileY, editorSyntaxToColor(hl));
                else editorDrawSpaces(ab, end - begin);
            }
        }
        rx += width;
        j += n;
    }
    if (markdownStyle) abAppend(ab, "\x1b[22;23;24;29m", sizeof("\x1b[22;23;24;29m") - 1);
    if (selectedNewline && rx >= E.coloff && rx - E.coloff < columns) {
        abAppend(ab, MOCHA_VISUAL_BG MOCHA_TEXT " ", sizeof(MOCHA_VISUAL_BG MOCHA_TEXT " ") - 1);
        searchStyle = 3;
    }
    if (guideVisible && rx == indent && rx <= E.guide.column && row->firstNonblank == row->size && !searchStyle && E.guide.column < INT_MAX) {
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
    free(mdDrawnBodyLen);mdDrawnBodyLen=NULL;free(mdDrawnLines);mdDrawnLines=NULL;mdDrawnCount=mdDrawnOutlineWidth=0;mdDrawnCapacity=0;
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

/* During a fade only the guide cell changes. Invalidate the cached full
   row so a later scope change cannot leave the glyph behind. */
static void editorDrawGuideCell(abuf *ab, int y, int fileY, int gutter) {
    int left = E.guide.column - E.coloff;
    if (left < 0 || left >= editorTextColumns() || fileY < 0 || fileY >= E.numrows) return;
    erow *row = &E.row[fileY];
    if (row->firstNonblank != row->size && E.guide.column >= editorIndentWidth(row)) return;
    editorPosition(ab, y + 2, gutter + left + 1);
    if (fileY == E.cy) abAppend(ab, MOCHA_SURFACE_BG, sizeof(MOCHA_SURFACE_BG) - 1);
    editorDrawGuideGlyph(ab, fileY);
    if (fileY == E.cy) abAppend(ab, MOCHA_BASE_BG, sizeof(MOCHA_BASE_BG) - 1);
    if ((size_t)(y + 1) < renderRowCount) renderRows[y + 1].len = 0;
}

static const char *editorMarkdownGutterAccent(int y) {
    if (y >= E.numrows) return NULL;
    erow *row = &E.row[y];
    if (!editorMarkdownRendered(row, y, E.mode, E.cy)) return NULL;
    const markdownRowPaint *paint = row->mdPaint;
    if (paint->heading) return editorMarkdownHeadingColor(paint->heading);
    if (paint->fenceHeader) return MOCHA_BLUE;
    if (paint->codeBlock) return MOCHA_TABLE_GRID;
    return NULL;
}

static void editorDrawPositionLabelColor(abuf *ab,int active) {
    const char *fg=active ? MOCHA_SUBTEXT : MOCHA_SURFACE2;
    abAppend(ab,fg,strlen(fg));
}

/* One active Git snapshot. Never pass unsaved text to a subprocess. */
#define GIT_MAX_BYTES (4u * 1024u * 1024u)
#define GIT_MAX_ROWS 150000
#define GIT_MAX_EDITS 1024
enum gitSign { GIT_NONE, GIT_ADD, GIT_CHANGE, GIT_DELETE, GIT_TOP_DELETE };
typedef struct gitDiff {
    unsigned char *signs;
    int rows, added, changed, removed;
} gitDiff;

typedef struct gitLine {
    int offset, length, newline;
} gitLine;

enum gitTask { GIT_IDLE, GIT_DISCOVER, GIT_BLOB, GIT_IGNORE };
static struct {
    uint64_t owner, revision;
    size_t bytes;
    char path[PATH_MAX], directory[PATH_MAX], branch[PATH_MAX];
    char head[PATH_MAX], common[PATH_MAX], ref[PATH_MAX], packed[PATH_MAX];
    struct stat stamps[3];
    int64_t checkAt, diffAt, deadline;
    int ready, statusDirty, fd;
    enum gitTask task;
    pid_t pid;
    abuf output, base;
    gitLine *lines;
    int count;
    gitDiff diff;
} gitView = {.fd=-1};

static int gitCurrent(void) {
    return gitView.owner && E.navigationId==gitView.owner && E.canonicalPath &&
        !strcmp(gitView.path,E.canonicalPath);
}

static void gitHunk(gitDiff *diff, int at, int old, int count) {
    int common=old<count?old:count;
    diff->changed+=common;
    diff->added+=count-common;
    diff->removed+=old-common;
    if (common) memset(diff->signs+at,GIT_CHANGE,(size_t)common);
    if (count>common) memset(diff->signs+at+common,GIT_ADD,(size_t)(count-common));
    if (old && !count) diff->signs[at?at-1:0]=at?GIT_DELETE:GIT_TOP_DELETE;
}

static int gitLineEqual(int a, int b) {
    gitLine line=gitView.lines[a];
    erow *row=&E.row[b];
    return line.length==row->size && line.newline==(row->eol!=EOL_NONE) &&
        (!line.length || !memcmp(gitView.base.b+line.offset,row->chars,(size_t)line.length));
}

/* Myers shortest edit path. Each diagonal stores the furthest base row
   reached with d edits, of which j are deletions. Common ends cost no trace. */
static void gitCompare(gitDiff *diff, int rows) {
    int start=0, a=gitView.count, b=rows;
    while (start<a && start<b && gitLineEqual(start,start)) start++;
    while (a>start && b>start && gitLineEqual(a-1,b-1)) { a--; b--; }
    a-=start; b-=start;
    if (!a || !b) { gitHunk(diff,start,a,b); return; }

    int limit=a+b<GIT_MAX_EDITS?a+b:GIT_MAX_EDITS;
    int *trace=xmalloc((size_t)(limit+1)*(limit+2)/2*sizeof(int));
    trace[0]=0;
    for (int d=1;d<=limit;d++) {
        int *cur=trace+d*(d+1)/2, *prev=cur-d;
        for (int j=0;j<=d;j++) {
            int del=j && (j==d || prev[j-1]>=prev[j]);
            int x=prev[j-del]+del, y=x+d-2*j;
            while (x<a && y<b && gitLineEqual(start+x,start+y)) { x++; y++; }
            cur[j]=x;
            if (x!=a || y!=b) continue;
            int right=a, bottom=b;
            for (;d;d--) {
                prev=trace+d*(d-1)/2;
                del=j && (j==d || prev[j-1]>=prev[j]);
                j-=del;
                int px=prev[j], py=px+d-1-2*j;
                if (px+del<x) {
                    gitHunk(diff,start+y,right-x,bottom-y);
                    right=px+del; bottom=py+1-del;
                }
                x=px; y=py;
            }
            gitHunk(diff,start+y,right-x,bottom-y);
            free(trace);
            return;
        }
    }
    free(trace);
    /* Bound work on wholesale rewrites. Preserve unchanged lines in
       position even when the edit distance exceeds the trace budget. */
    int common=a<b?a:b;
    for (int i=0;i<common;i++)
        if (!gitLineEqual(start+i,start+i)) gitHunk(diff,start+i,1,1);
    gitHunk(diff,start+common,a-common,b-common);
}

static void gitSetDiff(gitDiff next) {
    gitDiff *old=&gitView.diff;
    int end=old->rows>next.rows?old->rows:next.rows;
    for (int i=0;i<end;i++) {
        int before=i<old->rows?old->signs[i]:0;
        int after=i<next.rows?next.signs[i]:0;
        if (before!=after) editorMarkDisplay(i,0);
    }
    free(old->signs);
    *old=next;
    gitView.statusDirty=1;
}

static void gitUpdateDiff(void) {
    gitView.diffAt=0;
    gitDiff next={0};
    if (gitView.ready && !E.hexView && E.textBytes<=GIT_MAX_BYTES && E.numrows<=GIT_MAX_ROWS) {
        int rows=E.numrows;
        if (rows && !E.row[rows-1].size && E.row[rows-1].eol==EOL_NONE) rows--;
        next.rows=rows?rows:1;
        next.signs=xmalloc((size_t)next.rows);
        memset(next.signs,0,(size_t)next.rows);
        gitCompare(&next,rows);
    }
    gitSetDiff(next);
}

static void gitDrawSign(abuf *ab, int sign) {
    const char *color=sign==GIT_ADD?MOCHA_GREEN:sign==GIT_CHANGE?MOCHA_BLUE:MOCHA_RED;
    abAppend(ab,color,strlen(color));
    if (sign==GIT_TOP_DELETE) editorMarkdownGlyph(ab,"▔","-");
    else if (sign==GIT_DELETE) editorMarkdownGlyph(ab,"▁","-");
    else editorMarkdownGlyph(ab,"▎",sign==GIT_ADD?"+":"~");
}

static void editorDrawGutter(abuf *ab, int fileY, int active, int width, int last, const char *accent) {
    if (!width) return;
    const char *bg=active ? MOCHA_SURFACE_BG : MOCHA_MANTLE_BG;
    abAppend(ab,bg,strlen(bg));
    editorDrawPositionLabelColor(ab,active);
    int labelWidth = width - (accent != NULL);
    if (fileY <= last) {
        char label[32];
        int n = snprintf(label, sizeof(label), " %*u ", width - 2, (unsigned int)fileY + 1u);
        int sign=fileY>=0 && fileY<gitView.diff.rows && gitView.owner==E.navigationId ? gitView.diff.signs[fileY] : 0;
        if (sign) {
            gitDrawSign(ab,sign);
            editorDrawPositionLabelColor(ab,active);
        }
        int skip=sign!=0;
        if (n == width) abAppend(ab, label+skip, (size_t)(labelWidth-skip));
        else editorDrawSpaces(ab, labelWidth-skip);
    } else editorDrawSpaces(ab, labelWidth);
    if (accent) {
        abAppend(ab, accent, strlen(accent));
        editorMarkdownGlyph(ab, "▏", "|");
    }
    const char *style = active ? MOCHA_SURFACE_BG MOCHA_TEXT : MOCHA_BASE_BG MOCHA_TEXT;
    abAppend(ab, style, strlen(style));
}

static int editorDrawLabel(abuf *ab,const char *label,int limit);
/* Outline and body use the same outer hidden ranges. Cache only the visible
   heading indices when folding is active; uncollapsed documents need no map.
   Fold rebuild/invalidation and structural edits invalidate the cached map. */
static size_t editorOutlineCount(void){
    if(!E.mdHeadingValid||E.mdHeadingRevision!=E.mdRevision)return 0;
    if(!editorMarkdownFoldActive() && !E.mdDetailCount)return E.mdHeadingCount;
    if(!E.mdOutlineIndexValid){
        size_t used=0,hidden=0;
        for(size_t i=0;i<E.mdHeadingCount;i++){
            if (!E.mdHeadings[i].level) continue;
            int y=E.mdHeadings[i].row;
            while(hidden<E.mdHiddenCount&&E.mdHidden[hidden].end<=y)hidden++;
            if(hidden<E.mdHiddenCount&&E.mdHidden[hidden].start<=y)continue;
            if(used==E.mdOutlineCapacity){
                E.mdOutlineCapacity=editorGrowCapacity(E.mdOutlineCapacity,used+1);
                E.mdOutlineVisible=xrealloc(E.mdOutlineVisible,E.mdOutlineCapacity*sizeof(*E.mdOutlineVisible));
            }
            E.mdOutlineVisible[used++]=i;
        }
        E.mdOutlineCount=used;E.mdOutlineIndexValid=1;
    }
    return E.mdOutlineCount;
}
static markdownHeadingFold *editorOutlineHeading(size_t i){
    if(i>=editorOutlineCount())return NULL;
    return &E.mdHeadings[editorMarkdownFoldActive() || E.mdDetailCount ? E.mdOutlineVisible[i] : i];
}
static size_t editorOutlineCurrent(void){
    size_t lo=0,hi=editorOutlineCount();
    while(lo<hi){size_t m=lo+(hi-lo)/2;if(editorOutlineHeading(m)->row<=E.cy)lo=m+1;else hi=m;}
    return lo?lo-1:SIZE_MAX;
}
/* Selection is anchored by source row, not a pointer or visible index. */
static size_t editorOutlineSelection(void){
    size_t lo=0,hi=editorOutlineCount();
    if(!hi)return SIZE_MAX;
    while(lo<hi){size_t m=lo+(hi-lo)/2;if(editorOutlineHeading(m)->row<=E.mdOutlineSelectedRow)lo=m+1;else hi=m;}
    return lo?lo-1:0;
}
static size_t editorOutlineFirst(void){
    size_t count=editorOutlineCount(),current=editorOutlineCurrent();
    int rows=editorOutlineRows();
    size_t room=rows>1?(size_t)rows-1:0;
    if(current==SIZE_MAX)current=0;
    size_t first=E.mdOutlineManual?E.mdOutlineTop:current>room/2?current-room/2:0;
    size_t cap=count>room?count-room:0;
    if(E.mdOutlineFocus&&room){
        size_t selected=editorOutlineSelection();
        if(selected!=SIZE_MAX){
            if(selected<first)first=selected;
            else if(selected-first>=room)first=selected-room+1;
        }
    }
    return first<cap?first:cap;
}
static void editorOutlineDrawRow(abuf *ab, int sy, int width, size_t first, size_t selected) {
    char pos[32];
    int n = snprintf(pos, sizeof(pos), "\x1b[%dG", G.screencols - width + 1);
    abAppend(ab, pos, (size_t)n);

    size_t index = sy > 0 ? first + (size_t)sy - 1 : SIZE_MAX;
    markdownHeadingFold *heading = sy > 0 ? editorOutlineHeading(index) : NULL;
    int current = heading && index == selected;
    int divider = editorTerminalDividerRow() == sy+2;
    const char *bg = !sy ? MOCHA_OUTLINE_HEAD_BG : current ? MOCHA_OUTLINE_CURRENT_BG : MOCHA_MANTLE_BG;
    const char *edge = divider ? MOCHA_OUTLINE_EDGE : current ? MOCHA_SKY : !sy ? MOCHA_LAVENDER : MOCHA_OUTLINE_EDGE;
    abAppend(ab, bg, strlen(bg));
    abAppend(ab, edge, strlen(edge));
    editorMarkdownGlyph(ab, divider ? "┤" : current ? "┃" : "│", divider ? "+" : "|");

    int room = width - 1, used = 0;
    if (!sy) {
        const char *title = E.mdOutlineFocus ? MOCHA_SKY "\x1b[1m" : MOCHA_LAVENDER "\x1b[1m";
        abAppend(ab, title, strlen(title));
        used = editorDrawLabel(ab, E.mdOutlineFocus ? " OUTLINE [KEY]" : " OUTLINE", room);
        abAppend(ab, "\x1b[22m", 5);
    } else if (heading) {
        int indent = heading->level;
        if (indent > room - 3) indent = room - 3;
        if (indent < 0) indent = 0;
        editorDrawSpaces(ab, indent);
        const char *marker = current ? MOCHA_SKY : editorMarkdownHeadingColor(heading->level);
        abAppend(ab, marker, strlen(marker));
        editorMarkdownDrawHeadingIcon(ab, heading->closed);
        abAppend(ab, " ", 1);
        used = indent + 2;
        const char *fg = current ? MOCHA_TEXT : MOCHA_SUBTEXT;
        abAppend(ab, fg, strlen(fg));
        const char *title = E.row[heading->row].chars;
        title += strspn(title, " \t");
        title += strspn(title, "#");
        title += strspn(title, " \t");
        if (room > used) used += editorDrawLabel(ab, title, room - used);
    } else if (sy == 1) {
        abAppend(ab, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);
        used = editorDrawLabel(ab, E.mdHeadingValid ? " (no headings)" : " (parsing...)", room);
    }
    editorDrawSpaces(ab, room - used);
    abAppend(ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
}
static void editorDrawRows(abuf *ab, int begin, int end) {
    int gutter = editorGutterWidth(), last = editorLastRow();
    int columns = editorTextColumns();
    int wrap=editorVisualLayoutActive(),outline=editorOutlineWidth();size_t outlineFirst=outline?editorOutlineFirst():0;
    size_t selected=outline?(E.mdOutlineFocus?editorOutlineSelection():editorOutlineCurrent()):SIZE_MAX;
    mdScreenLine segment=wrap?editorWrapTopLine():editorWrapSegment(E.rowoff,0);
    /* Partial redraws are only used after the previous frame map matches. */
    if(wrap&&begin>0&&begin<mdDrawnCount)segment=mdDrawnLines[begin];
    if((wrap||outline)&&G.screenrows>0&&(size_t)G.screenrows>mdDrawnCapacity){mdDrawnCapacity=editorGrowCapacity(mdDrawnCapacity,(size_t)G.screenrows);mdDrawnLines=xrealloc(mdDrawnLines,mdDrawnCapacity*sizeof(*mdDrawnLines));mdDrawnBodyLen=xrealloc(mdDrawnBodyLen,mdDrawnCapacity*sizeof(*mdDrawnBodyLen));}
    if(begin==0&&end==G.screenrows){mdDrawnCount=wrap||outline?G.screenrows:0;mdDrawnOutlineWidth=outline;mdDrawnOutlineFirst=outlineFirst;mdDrawnOutlineRevision=E.mdRevision;}
    for (int y = begin; y < end; y++) {
        abuf *row = &renderScratch; row->len = 0;
        abAppend(row, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
        int fileY=wrap?segment.y:editorFoldScreenFile(E.rowoff,y);
        mdScreenLine v=wrap?segment:editorWrapSegment(fileY,0);
        if(wrap&&!v.wrapped){v.left=E.coloff;v.end=E.coloff>INT_MAX-columns?INT_MAX:E.coloff+columns;}
        if((wrap||outline)&&(size_t)y<mdDrawnCapacity)mdDrawnLines[y]=v;
        int active = fileY == E.cy;
        if (active) abAppend(row, MOCHA_SURFACE_BG, sizeof(MOCHA_SURFACE_BG) - 1);
        abAppend(row, "\x1b[2K", 4);
        const char *accent = gutter && !v.image ? editorMarkdownGutterAccent(fileY) : NULL;
        editorDrawGutter(row, v.image || (v.wrapped&&v.left>0) ? last+1 : fileY, active, gutter, last, accent);
        if (fileY > last) {
            abAppend(row, MOCHA_OVERLAY "~" MOCHA_TEXT, sizeof(MOCHA_OVERLAY "~" MOCHA_TEXT) - 1);
        } else if (v.table) {
            editorDrawWrappedTableRow(row, &E.row[fileY], editorWrappedTable(fileY), v.left, 1);
        } else if (!v.image && fileY < E.numrows) {
            int saved=E.coloff;
            if (v.indent) {
                erow *source = &E.row[fileY];
                int rendered = editorMarkdownRendered(source, fileY, E.mode, E.cy);
                const char *lineBG = active ? MOCHA_SURFACE_BG : MOCHA_BASE_BG;
                const char *bg = rendered ? editorMarkdownRowBackground(source, active) : lineBG;
                abAppend(row, bg, strlen(bg));
                int filled = 0;
                const markdownRowPaint *paint = source->mdPaint;
                if (rendered && paint->quote) {
                    const char *fg = paint->callout ? mdCallouts[paint->callout-1].fg : MOCHA_TEAL;
                    abAppend(row, fg, strlen(fg));
                    markdownIterator it = {0};
                    markdownDisplayUnit unit;
                    while (it.rx < v.indent && editorMarkdownNext(source,&it,&unit)) {
                        if ((unit.op & 255u)!=MD_QUOTE_BAR) continue;
                        editorDrawSpaces(row, unit.rx-filled);
                        editorMarkdownGlyph(row, "│", "|");
                        filled = unit.rx+1;
                    }
                    abAppend(row, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
                }
                editorDrawSpaces(row, v.indent-filled);
                if (bg != lineBG) abAppend(row, lineBG, strlen(lineBG));
            }
            if(v.wrapped){E.coloff=v.left;mdDrawColumns=v.end-v.left;if(mdDrawColumns<=0)mdDrawColumns=1;}
            editorDrawRow(row,&E.row[fileY],1);mdDrawColumns=0;E.coloff=saved;
        }
        /* A trailing newline (or empty file) has a real editable blank line. */
        if (active) abAppend(row, MOCHA_BASE_BG, sizeof(MOCHA_BASE_BG) - 1);
        if(outline){mdDrawnBodyLen[y]=row->len;editorOutlineDrawRow(row,y,outline,outlineFirst,selected);}
        editorRenderRow(ab, y + 1, row);
        if(wrap)segment=editorWrapNextLine(segment);
    }
}

/* Redraw only the outline suffix of a cached physical row. If an overlay
   invalidated that row, fall back to the existing full-row renderer. */
static void editorOutlineRefreshRow(abuf *ab,int y,int width,size_t first,size_t selected){
    if(y<0||y>=mdDrawnCount||(size_t)(y+1)>=renderRowCount||!renderRows[y+1].len||mdDrawnBodyLen[y]>renderRows[y+1].len){editorDrawRows(ab,y,y+1);return;}
    abuf *old=&renderRows[y+1],*part=&renderScratch;part->len=0;
    editorOutlineDrawRow(part,y,width,first,selected);
    size_t prefix=mdDrawnBodyLen[y];if(old->len-prefix==part->len&&!memcmp(old->b+prefix,part->b,part->len))return;
    editorPosition(ab,y+2,G.screencols-width+1);abAppend(ab,part->b,part->len);
    old->len=prefix;abAppend(old,part->b,part->len);
}

static void editorDrawOutlineTail(abuf *ab,int width,size_t first,size_t selected) {
    int rows=editorOutlineRows();
    for (int y=G.screenrows;y<rows;y++) {
        editorPosition(ab,y+2,G.screencols-width+1);
        editorOutlineDrawRow(ab,y,width,first,selected);
    }
}

/* A cheap frame-map check prevents a partial draw if focus/source layout
   changed the number or boundaries of screen rows. */
static int editorWrapFrameMatches(void){
    if(!editorVisualLayoutActive())return 1;
    if(mdDrawnCount!=G.screenrows)return 0;
    mdScreenLine v=editorWrapTopLine();
    for(int y=0;y<G.screenrows;y++,v=editorWrapNextLine(v)){
        mdScreenLine o=mdDrawnLines[y];if(o.y!=v.y||(v.wrapped&&o.left!=v.left)||(v.more&&o.end!=v.end)||o.more!=v.more||o.wrapped!=v.wrapped||o.table!=v.table||o.image!=v.image||o.indent!=v.indent)return 0;
    }return 1;
}
#define MD_VISIBLE_IMAGES 32
typedef struct kittyPlacement {
    struct stat file;
    uint64_t buffer;
    unsigned id;
    int fileRow, screenRow, column, columns, rows;
    unsigned sourceX, sourceY, sourceWidth, sourceHeight;
} kittyPlacement;

static kittyPlacement kittyPlacements[MD_VISIBLE_IMAGES];
static unsigned char *editorImagePayload(const markdownImage *image, size_t *length);

static size_t editorDeleteImage(char command[static 64], unsigned id) {
    return (size_t)snprintf(command, 64, "\x1b_Ga=d,d=I,i=%u,q=2\x1b\\", id);
}

static void editorClearImages(void) {
    for (size_t i = 0; i < MD_VISIBLE_IMAGES; i++) {
        if (!kittyPlacements[i].id) continue;
        char command[64];
        size_t n = editorDeleteImage(command, kittyPlacements[i].id);
        (void)writeFull(STDOUT_FILENO, command, n);
        kittyPlacements[i].id = 0;
    }
    imageDrawPending = 0;
}

static void editorSendImage(abuf *ab, unsigned id, const markdownImage *image,
                            const unsigned char *data, size_t length) {
    static const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    /* 3072 bytes make a full 4096-character chunk without padding. */
    for (size_t offset = 0; offset < length;) {
        char chunk[4096], command[128];
        size_t bytes = length - offset > 3072 ? 3072 : length - offset;
        int more = offset + bytes < length;
        int n = offset == 0 ?
            snprintf(command, sizeof(command), "\x1b_Ga=t,f=%d,s=%u,v=%u,i=%u,q=2,m=%d;",
                     image->format, image->width, image->height, id, more) :
            snprintf(command, sizeof(command), "\x1b_Gq=2,m=%d;", more);
        size_t j = 0;
        for (size_t i = 0; i < bytes; i += 3) {
            unsigned a = data[offset + i];
            unsigned b = i + 1 < bytes ? data[offset + i + 1] : 0;
            unsigned c = i + 2 < bytes ? data[offset + i + 2] : 0;
            chunk[j++] = alphabet[a >> 2];
            chunk[j++] = alphabet[((a & 3u) << 4) | (b >> 4)];
            chunk[j++] = i + 1 < bytes ? alphabet[((b & 15u) << 2) | (c >> 6)] : '=';
            chunk[j++] = i + 2 < bytes ? alphabet[c & 63u] : '=';
        }
        abAppend(ab, command, (size_t)n);
        abAppend(ab, chunk, j);
        abAppend(ab, "\x1b\\", 2);
        offset += bytes;
    }
}

static void editorImageSlice(unsigned pixels, int total, int offset, int visible,
                             unsigned *start, unsigned *length) {
    *start = (unsigned)((uint64_t)pixels * offset / total);
    unsigned end = (unsigned)(((uint64_t)pixels * (offset + visible) + total - 1) / total);
    *length = end - *start;
}

static void editorPlaceImage(abuf *ab, const kittyPlacement *place) {
    editorPosition(ab, place->screenRow + 2, place->column);
    char command[160];
    int n = snprintf(command, sizeof(command), "\x1b_Ga=p,i=%u,p=1,q=2,C=1,c=%d,r=%d,x=%u,y=%u,w=%u,h=%u\x1b\\",
                     place->id, place->columns, place->rows, place->sourceX, place->sourceY,
                     place->sourceWidth, place->sourceHeight);
    abAppend(ab, command, (size_t)n);
}

/* Reconcile placements after drawing the body, leaving the prompt, outline
   and Which-Key overlay outside the image rectangles. */
static void editorDrawImages(abuf *ab, int overlayRows, int redraw) {
    if (editorFilesActive()) return;
    kittyPlacement wanted[MD_VISIBLE_IMAGES];
    markdownImage *assets[MD_VISIBLE_IMAGES];
    int slots[MD_VISIBLE_IMAGES], kept[MD_VISIBLE_IMAGES] = {0};
    size_t count = 0;
    int bodyRows = G.screenrows - overlayRows;
    if (editorFilePreviewActive()) {
        fileImageLayout view = editorFileImageLayout(bodyRows);
        if (view.rows && view.columns) {
            markdownImage *image = E.fileImage;
            int hiddenX = view.fullColumns - view.columns, hiddenY = view.fullRows - view.rows;
            E.fileImagePanX = editorClampImagePan(E.fileImagePanX, hiddenX);
            E.fileImagePanY = editorClampImagePan(E.fileImagePanY, hiddenY);
            kittyPlacement *place = &wanted[count];
            *place = (kittyPlacement){.file=image->file, .buffer=E.navigationId, .fileRow=-1,
                .screenRow=(bodyRows-view.rows)/2, .column=(editorBodyWidth()-view.columns)/2+1,
                .columns=view.columns, .rows=view.rows};
            editorImageSlice(image->width, view.fullColumns, hiddenX/2+E.fileImagePanX,
                             view.columns, &place->sourceX, &place->sourceWidth);
            editorImageSlice(image->height, view.fullRows, hiddenY/2+E.fileImagePanY,
                             view.rows, &place->sourceY, &place->sourceHeight);
            assets[count++] = image;
        }
    }
    int limit = editorImagesActive() ? bodyRows : 0;
    if (limit > mdDrawnCount) limit = mdDrawnCount;
    for (int y = 0; y < limit && count < MD_VISIBLE_IMAGES;) {
        mdScreenLine line = mdDrawnLines[y];
        if (!line.image) { y++; continue; }
        int first = y++;
        while (y < limit && mdDrawnLines[y].image && mdDrawnLines[y].y == line.y) y++;
        markdownImage *image = editorMarkdownImageAt(line.y);
        int columns, height = editorImageSize(line.y, &columns);
        if (!image || !height) continue;
        kittyPlacement *place = &wanted[count];
        *place = (kittyPlacement){.file=image->file, .buffer=E.navigationId, .fileRow=line.y,
            .screenRow=first, .column=editorGutterWidth()+1, .columns=columns, .rows=y-first,
            .sourceWidth=image->width};
        editorImageSlice(image->height, height, line.left, place->rows, &place->sourceY, &place->sourceHeight);
        assets[count++] = image;
    }
    for (size_t j = 0; j < count; j++) {
        const kittyPlacement *place = &wanted[j];
        slots[j] = -1;
        for (size_t i = 0; i < MD_VISIBLE_IMAGES; i++) {
            const kittyPlacement *old = &kittyPlacements[i];
            if (!kept[i] && old->id && old->buffer == place->buffer && old->fileRow == place->fileRow &&
                editorSameFile(&old->file, &place->file)) {
                slots[j] = (int)i;
                kept[i] = 1;
                break;
            }
        }
    }
    for (size_t i = 0; i < MD_VISIBLE_IMAGES; i++) {
        if (kept[i] || !kittyPlacements[i].id) continue;
        char command[64];
        size_t n = editorDeleteImage(command, kittyPlacements[i].id);
        abAppend(ab, command, n);
        kittyPlacements[i].id = 0;
    }
    imageDrawPending = 0;
    int triedUpload = 0;
    for (size_t i = 0; i < count; i++) {
        kittyPlacement *place = &wanted[i];
        int slot = slots[i];
        if (slot < 0) {
            if (triedUpload) { imageDrawPending = 1; continue; }
            triedUpload = 1;
            size_t length;
            unsigned char *data = editorImagePayload(assets[i], &length);
            if (!data) {
                assets[i]->failed = 1;
                imageDrawPending = 1;
                continue;
            }
            for (slot = 0; slot < MD_VISIBLE_IMAGES && kittyPlacements[slot].id; slot++) {}
            if (slot == MD_VISIBLE_IMAGES) { free(data); break; }
            if (++kittyNextImageId == 0) ++kittyNextImageId;
            place->id = kittyNextImageId;
            editorSendImage(ab, place->id, assets[i], data, length);
            free(data);
        }
        kittyPlacement *old = &kittyPlacements[slot];
        if (!place->id) place->id = old->id;
        if (redraw || !old->id || old->screenRow != place->screenRow || old->column != place->column ||
            old->columns != place->columns || old->rows != place->rows ||
            old->sourceX != place->sourceX || old->sourceY != place->sourceY ||
            old->sourceWidth != place->sourceWidth || old->sourceHeight != place->sourceHeight)
            editorPlaceImage(ab, place);
        *old = *place;
    }
}

static void editorDrawScroll(abuf *ab, int delta) {
    /* Terminal scroll moves the cached screen rows too. Keep surviving rows. */
    if (renderRowCount > (size_t)G.screenrows && delta && abs(delta) < G.screenrows) {
        int step = abs(delta);
        for (int k = 0; k < step; k++) {
            if (delta > 0) {
                abuf first = renderRows[1];
                memmove(renderRows + 1, renderRows + 2, (size_t)(G.screenrows - 1) * sizeof(*renderRows));
                renderRows[G.screenrows] = first; renderRows[G.screenrows].len = 0;
            } else {
                abuf last = renderRows[G.screenrows];
                memmove(renderRows + 2, renderRows + 1, (size_t)(G.screenrows - 1) * sizeof(*renderRows));
                renderRows[1] = last; renderRows[1].len = 0;
            }
        }
    } else editorRenderInvalidate();
    char buf[64];
    int n = snprintf(buf, sizeof(buf), "\x1b[2;%dr\x1b[2;1H\x1b[%d%c\x1b[r",
                     G.screenrows + 1, delta > 0 ? delta : -delta, delta > 0 ? 'S' : 'T');
    if (n > 0 && (size_t)n < sizeof(buf)) abAppend(ab, buf, (size_t)n);
    if (delta > 0) editorDrawRows(ab, G.screenrows - delta, G.screenrows);
    else editorDrawRows(ab, 0, -delta);
}

static int editorDrawLabelBytes(abuf *ab, const char *label, int len, int limit) {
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

static int editorDrawLabel(abuf *ab, const char *label, int limit) {
    return editorDrawLabelBytes(ab, label, (int)strlen(label), limit);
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
        /* The dashboard has no status bar. Keep the resize fallback alive. */
        if (!bufferCount) {
            nextStatusSample = tick + STATUS_INTERVAL_MS;
            return;
        }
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
        {"makefile gnumakefile bsdmakefile makefile.in makefile.am makefile.local", "\uE673", MOCHA_TEAL},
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
        {"mk mak make", "\uE673", MOCHA_TEAL},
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

static void editorFormatFileSize(char *buf, size_t capacity, uintmax_t bytes) {
    static const char *const units[] = {"B", "KiB", "MiB", "GiB", "TiB", "PiB", "EiB"};
    size_t unit = 0;
    double value = (double)bytes;
    while (value >= 1024.0 && unit + 1 < sizeof(units) / sizeof(units[0])) {
        value /= 1024.0;
        unit++;
    }
    if (unit == 0) snprintf(buf, capacity, "%ju B", bytes);
    else snprintf(buf, capacity, "%.2f %s", value, units[unit]);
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

/* The embedded terminal owns its PTY and screen. Child escape sequences
   update this grid and are never sent through to the outer terminal. */
enum terminalAttr {
    TERM_BOLD=1, TERM_DIM=2, TERM_ITALIC=4, TERM_UNDERLINE=8,
    TERM_INVERSE=16, TERM_CONCEAL=32, TERM_STRIKE=64
};
typedef struct terminalStyle {
    uint32_t fg, bg;
    unsigned attrs;
} terminalStyle;
typedef struct terminalCell {
    terminalStyle style;
    int cp, combining[2];
    signed char width; /* -1 is the trailing cell of a wide character. */
} terminalCell;
typedef struct terminalCursor {
    int x, y, pendingWrap;
    terminalStyle style;
} terminalCursor;
typedef struct terminalGrid {
    terminalCell *cells;
    terminalCursor cursor, saved;
    int top, bottom, head;
} terminalGrid;
typedef struct terminalHistory {
    terminalCell *cells;
    int cols;
} terminalHistory;

#define TERMINAL_HISTORY 2048
#define TERMINAL_HISTORY_BYTES (8u * 1024u * 1024u)
#define TERMINAL_MAX_CELLS (1024u * 1024u)
#define TERMINAL_INPUT_LIMIT (512u * 1024u)
#define TERMINAL_READ_BYTES (64u * 1024u)
#define TERMINAL_READ_SLICE_MS 2
#define TERMINAL_ECHO_WINDOW_MS 40
enum terminalParserState { TERM_TEXT, TERM_ESCAPE, TERM_CSI, TERM_STRING, TERM_STRING_ESC, TERM_CHARSET };
static struct {
    int fd, visible, focused, dirty, rows, cols, paneRows;
    int dirtyFirst, dirtyEnd;
    pid_t pid;
    char shellName[32];
    terminalGrid normal, alternate;
    int alt, wrap, origin, insert, showCursor, appCursor, bracketedPaste, pasting;
    int cursorShape, charset, selectCharset, lineDrawing[2];
    terminalHistory history[TERMINAL_HISTORY];
    int historyHead, historyCount, scrollback;
    size_t historyBytes;
    unsigned char *tabs;
    enum terminalParserState parser;
    int stringBell, csiOverflow, utfLen, utfNeed;
    char csi[128], utf[4];
    size_t csiLen;
    abuf input;
    size_t inputSent;
    int64_t echoUntil;
    struct winsize size;
} terminal = {.fd=-1};

static terminalGrid *terminalCurrentGrid(void) {
    return terminal.alt ? &terminal.alternate : &terminal.normal;
}

static terminalCell *terminalRow(const terminalGrid *grid,int y) {
    int physical=grid->head+y;
    if (physical>=terminal.rows) physical-=terminal.rows;
    return grid->cells+(size_t)physical*terminal.cols;
}

static void terminalDamage(int first,int end) {
    if (terminal.dirtyFirst==terminal.dirtyEnd) terminal.dirtyFirst=first;
    else if (first<terminal.dirtyFirst) terminal.dirtyFirst=first;
    if (end>terminal.dirtyEnd) terminal.dirtyEnd=end;
    terminal.dirty=1;
}

static void terminalSetScrollback(int offset) {
    if (offset==terminal.scrollback) return;
    terminal.scrollback=offset;
    terminalDamage(0,terminal.rows);
}

static terminalCell terminalBlank(const terminalGrid *grid) {
    return (terminalCell){.style.bg=grid->cursor.style.bg};
}

static void terminalClearCells(terminalCell *cells, size_t count, terminalCell blank) {
    if (!blank.style.bg) memset(cells,0,count*sizeof(*cells));
    else for (size_t i=0;i<count;i++) cells[i]=blank;
}

static void terminalClearHistory(void) {
    for (int i=1;i<=terminal.historyCount;i++) {
        int slot=(terminal.historyHead+TERMINAL_HISTORY-i)%TERMINAL_HISTORY;
        free(terminal.history[slot].cells);
        terminal.history[slot]=(terminalHistory){0};
    }
    terminal.historyHead=terminal.historyCount=0;
    terminal.historyBytes=0;
    terminalSetScrollback(0);
}

static void terminalRemember(const terminalCell *row) {
    size_t bytes=(size_t)terminal.cols*sizeof(*row);
    if (bytes>TERMINAL_HISTORY_BYTES) return;
    terminalCell *cells=NULL;
    while (terminal.historyCount==TERMINAL_HISTORY || terminal.historyBytes>TERMINAL_HISTORY_BYTES-bytes) {
        int oldest=(terminal.historyHead+TERMINAL_HISTORY-terminal.historyCount)%TERMINAL_HISTORY;
        terminalHistory *line=&terminal.history[oldest];
        if (!cells && line->cols==terminal.cols) cells=line->cells;
        else free(line->cells);
        terminal.historyBytes-=(size_t)line->cols*sizeof(*row);
        *line=(terminalHistory){0};
        terminal.historyCount--;
    }
    if (!cells) cells=xmalloc(bytes);
    memcpy(cells,row,bytes);
    terminal.history[terminal.historyHead]=(terminalHistory){cells,terminal.cols};
    terminal.historyHead=(terminal.historyHead+1)%TERMINAL_HISTORY;
    terminal.historyCount++;
    terminal.historyBytes+=bytes;
    if (terminal.scrollback && terminal.scrollback<terminal.historyCount) terminal.scrollback++;
    if (terminal.scrollback>terminal.historyCount) terminal.scrollback=terminal.historyCount;
}

static int terminalClamp(int n, int lo, int hi) { return n<lo ? lo : n>hi ? hi : n; }

static void terminalResizeGrid(terminalGrid *grid,int rows,int cols) {
    terminalCell *cells=xmalloc((size_t)rows*cols*sizeof(*cells));
    terminalClearCells(cells,(size_t)rows*cols,(terminalCell){0});
    int shift=grid->cursor.y>=rows ? grid->cursor.y-rows+1 : 0;
    int copyCols=cols<terminal.cols ? cols : terminal.cols;
    if (grid->cells) {
        if (grid==&terminal.normal) for (int y=0;y<shift;y++)
            terminalRemember(terminalRow(grid,y));
        for (int y=0;y<rows && y+shift<terminal.rows;y++) {
            terminalCell *dest=cells+(size_t)y*cols;
            memcpy(dest,terminalRow(grid,y+shift),(size_t)copyCols*sizeof(*cells));
            if (dest[cols-1].width==2) dest[cols-1]=(terminalCell){0};
        }
    }
    free(grid->cells);
    grid->cells=cells;
    grid->head=0;
    grid->cursor.x=terminalClamp(grid->cursor.x,0,cols-1);
    grid->cursor.y=terminalClamp(grid->cursor.y-shift,0,rows-1);
    grid->cursor.pendingWrap=0;
    grid->saved.x=terminalClamp(grid->saved.x,0,cols-1);
    grid->saved.y=terminalClamp(grid->saved.y-shift,0,rows-1);
    grid->saved.pendingWrap=0;
    grid->top=0;
    grid->bottom=rows-1;
}

static struct winsize terminalWindowSize(int rows,int cols) {
    unsigned short width=cols*G.cellWidth>USHRT_MAX ? 0 : (unsigned short)(cols*G.cellWidth);
    unsigned short height=rows*G.cellHeight>USHRT_MAX ? 0 : (unsigned short)(rows*G.cellHeight);
    return (struct winsize){.ws_row=(unsigned short)rows,.ws_col=(unsigned short)cols,
                            .ws_xpixel=width,.ws_ypixel=height};
}

static void editorTerminalResize(int rows) {
    int cols=editorBodyWidth();
    if (!rows || cols<1 || (!terminal.normal.cells && terminal.fd<0)) return;
    if (terminal.rows!=rows || terminal.cols!=cols) {
        terminalResizeGrid(&terminal.normal,rows,cols);
        terminalResizeGrid(&terminal.alternate,rows,cols);
        terminal.tabs=xrealloc(terminal.tabs,(size_t)cols);
        for (int x=terminal.cols;x<cols;x++) terminal.tabs[x]=(x%8==0);
        terminal.rows=rows;
        terminal.cols=cols;
        terminalDamage(0,rows);
    }
    struct winsize size=terminalWindowSize(rows,cols);
    if (terminal.fd>=0 && memcmp(&size,&terminal.size,sizeof(size)) &&
        ioctl(terminal.fd,TIOCSWINSZ,&size)==0) terminal.size=size;
}

static int editorTerminalLayout(void) {
    int rows=G.terminalrows/4;
    int available=editorOutlineRows()-3; /* two body rows and the divider */
    if (rows>available) rows=available>0 ? available : 0;
    if ((size_t)rows*editorBodyWidth()>TERMINAL_MAX_CELLS) rows=0;
    terminal.paneRows=terminal.visible ? rows : 0;
    G.screenrows=editorOutlineRows()-terminal.paneRows-(terminal.paneRows>0);
    return rows;
}

static int editorTerminalFirstRow(void) {
    return editorStatusScreenRow()-terminal.paneRows;
}

static int editorTerminalDividerRow(void) {
    return terminal.paneRows ? editorTerminalFirstRow()-1 : 0;
}

static void terminalReset(void) {
    terminalClearHistory();
    terminalGrid *grids[]={&terminal.normal,&terminal.alternate};
    for (size_t i=0;i<sizeof(grids)/sizeof(*grids);i++) {
        terminalGrid *grid=grids[i];
        terminalClearCells(grid->cells,(size_t)terminal.cols*terminal.rows,(terminalCell){0});
        grid->cursor=grid->saved=(terminalCursor){0};
        grid->top=grid->head=0; grid->bottom=terminal.rows-1;
    }
    for (int x=0;x<terminal.cols;x++) terminal.tabs[x]=(x%8==0);
    terminal.alt=terminal.appCursor=terminal.bracketedPaste=terminal.origin=terminal.insert=0;
    terminal.wrap=terminal.showCursor=1;
    terminal.cursorShape=6;
    terminal.charset=terminal.selectCharset=terminal.lineDrawing[0]=terminal.lineDrawing[1]=0;
    terminal.parser=TERM_TEXT;
    terminal.utfLen=0;
    terminalDamage(0,terminal.rows);
}

static int terminalQueue(const char *bytes,size_t n) {
    if (terminal.fd<0 || !n) return 0;
    size_t pending=terminal.input.len-terminal.inputSent;
    if (n>TERMINAL_INPUT_LIMIT-pending) {
        editorSetStatusMessage(" Terminal input queue full");
        return 0;
    }
    if (terminal.inputSent && (terminal.input.len+n>TERMINAL_INPUT_LIMIT || !pending)) {
        if (pending) memmove(terminal.input.b,terminal.input.b+terminal.inputSent,pending);
        terminal.input.len=pending;
        terminal.inputSent=0;
    }
    abAppend(&terminal.input,bytes,n);
    return 1;
}

static void terminalQueueKey(const char *bytes,size_t n) {
    if (terminalQueue(bytes,n) && !terminal.pasting)
        terminal.echoUntil=editorNowMs()+TERMINAL_ECHO_WINDOW_MS;
}

static void terminalScroll(terminalGrid *grid,int top,int bottom,int count) {
    if (!count) return;
    int height=bottom-top+1;
    int up=count>0, lines=terminalClamp(up ? count : -count,1,height);
    size_t rowBytes=(size_t)terminal.cols*sizeof(terminalCell);
    /* Rotate the full grid and clear only newly exposed rows. */
    if (height==terminal.rows) {
        if (up && !terminal.alt) for (int y=0;y<lines;y++) terminalRemember(terminalRow(grid,y));
        grid->head=(grid->head+(up ? lines : height-lines))%height;
    } else if (up) {
        for (int y=top;y<=bottom-lines;y++) memcpy(terminalRow(grid,y),terminalRow(grid,y+lines),rowBytes);
    } else {
        for (int y=bottom;y>=top+lines;y--) memcpy(terminalRow(grid,y),terminalRow(grid,y-lines),rowBytes);
    }
    int first=up ? bottom-lines+1 : top;
    terminalCell blank=terminalBlank(grid);
    for (int y=first;y<first+lines;y++) terminalClearCells(terminalRow(grid,y),(size_t)terminal.cols,blank);
    terminalDamage(top,bottom+1);
}

static void terminalLineFeed(terminalGrid *grid,int direction) {
    terminalCursor *cursor=&grid->cursor;
    cursor->pendingWrap=0;
    if ((direction>0 && cursor->y==grid->bottom) || (direction<0 && cursor->y==grid->top))
        terminalScroll(grid,grid->top,grid->bottom,direction);
    else cursor->y=terminalClamp(cursor->y+direction,0,terminal.rows-1);
}

static void terminalErase(terminalGrid *grid,int y,int first,int end) {
    if (first>=end) return;
    terminalCell *row=terminalRow(grid,y);
    if (row[first].width==-1 && first>0) first--;
    if (end<terminal.cols && row[end].width==-1) end++;
    terminalClearCells(row+first,(size_t)(end-first),terminalBlank(grid));
    terminalDamage(y,y+1);
}

static void terminalEraseDisplay(terminalGrid *grid,int mode) {
    terminalCursor *c=&grid->cursor;
    if (mode==3) { terminalClearHistory(); return; }
    if (mode==0) {
        terminalErase(grid,c->y,c->x,terminal.cols);
        for (int y=c->y+1;y<terminal.rows;y++) terminalErase(grid,y,0,terminal.cols);
    } else if (mode==1) {
        for (int y=0;y<c->y;y++) terminalErase(grid,y,0,terminal.cols);
        terminalErase(grid,c->y,0,c->x+1);
    } else if (mode==2) {
        terminalClearCells(grid->cells,(size_t)terminal.rows*terminal.cols,terminalBlank(grid));
        terminalDamage(0,terminal.rows);
    }
}

static void terminalShiftCells(terminalGrid *grid,int count) {
    int x=grid->cursor.x, available=terminal.cols-x;
    terminalCell *row=terminalRow(grid,grid->cursor.y);
    if (row[x].width==-1 && x>0) terminalErase(grid,grid->cursor.y,x,x+1);
    if (count>0) {
        if (count>available) count=available;
        if (count<available && row[terminal.cols-count].width==-1)
            terminalErase(grid,grid->cursor.y,terminal.cols-count,terminal.cols-count+1);
        memmove(row+x+count,row+x,(size_t)(available-count)*sizeof(*row));
        terminalClearCells(row+x,(size_t)count,terminalBlank(grid));
    } else if (count<0) {
        count=-count;
        if (count>available) count=available;
        if (count<available && row[x+count].width==-1)
            terminalErase(grid,grid->cursor.y,x+count,x+count+1);
        memmove(row+x,row+x+count,(size_t)(available-count)*sizeof(*row));
        terminalClearCells(row+terminal.cols-count,(size_t)count,terminalBlank(grid));
    }
    terminalDamage(grid->cursor.y,grid->cursor.y+1);
}

static void terminalPrint(int cp) {
    terminalGrid *grid=terminalCurrentGrid();
    terminalCursor *c=&grid->cursor;
    int width=utf8Width(cp);
    if (!width) {
        int x=c->pendingWrap ? c->x : c->x-1;
        if (x<0) return;
        terminalCell *cell=terminalRow(grid,c->y)+x;
        if (cell->width==-1 && x>0) cell--;
        if (cell->cp) for (size_t i=0;i<sizeof(cell->combining)/sizeof(*cell->combining);i++) {
            if (!cell->combining[i]) { cell->combining[i]=cp; terminalDamage(c->y,c->y+1); break; }
        }
        return;
    }
    if (width<0 || width>terminal.cols) { cp=0xfffd; width=1; }
    if (terminal.wrap && (c->pendingWrap || (width==2 && c->x==terminal.cols-1))) {
        c->x=0;
        terminalLineFeed(grid,1);
    }
    if (c->x+width>terminal.cols) return;
    if (terminal.insert) terminalShiftCells(grid,width);
    terminalErase(grid,c->y,c->x,c->x+width);
    terminalCell *cell=terminalRow(grid,c->y)+c->x;
    *cell=(terminalCell){.style=c->style,.cp=cp,.width=(signed char)width};
    if (width==2) cell[1]=(terminalCell){.style=c->style,.width=-1};
    if (c->x+width==terminal.cols) {
        c->x=terminal.cols-1;
        c->pendingWrap=terminal.wrap;
    } else c->x+=width;
}

static uint32_t terminalRGB(int r,int g,int b) {
    return 0x1000000u | (uint32_t)terminalClamp(r,0,255)<<16 |
           (uint32_t)terminalClamp(g,0,255)<<8 | (uint32_t)terminalClamp(b,0,255);
}

static uint32_t terminalPalette(int n) {
    static const uint32_t basics[]={
        0x45475a,0xf38ba8,0xa6e3a1,0xf9e2af,0x89b4fa,0xf5c2e7,0x94e2d5,0xbac2de,
        0x585b70,0xf38ba8,0xa6e3a1,0xf9e2af,0x89b4fa,0xf5c2e7,0x94e2d5,0xffffff
    };
    static const int cube[]={0,95,135,175,215,255};
    n=terminalClamp(n,0,255);
    if (n<16) return 0x1000000u | basics[n];
    if (n>=232) { int gray=8+(n-232)*10; return terminalRGB(gray,gray,gray); }
    n-=16;
    return terminalRGB(cube[n/36],cube[n/6%6],cube[n%6]);
}

static void terminalSGR(terminalStyle *style,const int *params,const char *separators,int count) {
    for (int i=0;i<count;) {
        int end=i+1;
        while (end<count && separators[end]==':') end++;
        int p=params[i]<0 ? 0 : params[i];
        if (p>=30 && p<=37) style->fg=terminalPalette(p-30);
        else if (p>=40 && p<=47) style->bg=terminalPalette(p-40);
        else if (p>=90 && p<=97) style->fg=terminalPalette(p-90+8);
        else if (p>=100 && p<=107) style->bg=terminalPalette(p-100+8);
        else switch (p) {
            case 0: *style=(terminalStyle){0}; break;
            case 1: style->attrs|=TERM_BOLD; break;
            case 2: style->attrs|=TERM_DIM; break;
            case 3: style->attrs|=TERM_ITALIC; break;
            case 4:
                if (end>i+1 && params[i+1]==0) style->attrs&=~TERM_UNDERLINE;
                else style->attrs|=TERM_UNDERLINE;
                break;
            case 7: style->attrs|=TERM_INVERSE; break;
            case 8: style->attrs|=TERM_CONCEAL; break;
            case 9: style->attrs|=TERM_STRIKE; break;
            case 22: style->attrs&=~(TERM_BOLD|TERM_DIM); break;
            case 23: style->attrs&=~TERM_ITALIC; break;
            case 24: style->attrs&=~TERM_UNDERLINE; break;
            case 27: style->attrs&=~TERM_INVERSE; break;
            case 28: style->attrs&=~TERM_CONCEAL; break;
            case 29: style->attrs&=~TERM_STRIKE; break;
            case 39: style->fg=0; break;
            case 49: style->bg=0; break;
            case 38: case 48: case 58: {
                uint32_t color=0;
                int colon=end>i+1, limit=colon ? end : count;
                if (i+1>=limit) break;
                int value=i+2, used=value;
                if (params[i+1]==5 && value<limit) {
                    color=terminalPalette(params[value]);
                    used=value+1;
                } else if (params[i+1]==2) {
                    if (colon && limit-value==4) value++; /* optional color space */
                    if (value+2<limit) {
                        color=terminalRGB(params[value],params[value+1],params[value+2]);
                        used=value+3;
                    }
                }
                if (!colon) end=used;
                if (color && p!=58) *(p==38 ? &style->fg : &style->bg)=color;
                break;
            }
        }
        i=end;
    }
}

static void terminalAltScreen(int enabled,int clear,int save) {
    if (terminal.alt==enabled) return;
    if (enabled) {
        if (save) terminal.normal.saved=terminal.normal.cursor;
        if (clear) {
            terminalGrid *alt=&terminal.alternate;
            alt->cursor=terminal.normal.cursor;
            alt->cursor.x=alt->cursor.y=alt->cursor.pendingWrap=0;
            alt->top=alt->head=0; alt->bottom=terminal.rows-1;
            terminalClearCells(alt->cells,(size_t)terminal.cols*terminal.rows,terminalBlank(alt));
        }
    } else if (save) terminal.normal.cursor=terminal.normal.saved;
    terminal.alt=enabled;
    terminalSetScrollback(0);
    terminalDamage(0,terminal.rows);
}

static void terminalModes(int private,const int *params,int count,int enabled) {
    for (int i=0;i<count;i++) {
        terminalGrid *grid=terminalCurrentGrid();
        if (!private) {
            if (params[i]==4) terminal.insert=enabled;
            continue;
        }
        switch (params[i]) {
            case 1: terminal.appCursor=enabled; break;
            case 6: terminal.origin=enabled; grid->cursor.x=0; grid->cursor.y=enabled?grid->top:0; grid->cursor.pendingWrap=0; break;
            case 7: terminal.wrap=enabled; grid->cursor.pendingWrap=0; break;
            case 25: terminal.showCursor=enabled; break;
            case 47: case 1047: case 1049:
                terminalAltScreen(enabled,params[i]!=47,params[i]==1049); break;
            case 1048:
                if (enabled) grid->saved=grid->cursor; else grid->cursor=grid->saved;
                break;
            case 2004: terminal.bracketedPaste=enabled; break;
        }
    }
}

static void terminalTab(terminalGrid *grid,int count,int step) {
    terminalCursor *cursor=&grid->cursor;
    while (count--) {
        if ((step>0 && cursor->x>=terminal.cols-1) || (step<0 && !cursor->x)) break;
        do cursor->x+=step;
        while (cursor->x>0 && cursor->x<terminal.cols-1 && !terminal.tabs[cursor->x]);
    }
    cursor->pendingWrap=0;
}

static void terminalCSI(int final) {
    int params[32], count=1, private=0;
    char separators[32]={0};
    size_t len=terminal.csiLen;
    int cursorStyle=final=='q' && len && terminal.csi[len-1]==' ';
    if (cursorStyle) len--;
    size_t i=0;
    if (len && (terminal.csi[0]=='?' || terminal.csi[0]=='>')) private=terminal.csi[i++];
    params[0]=-1;
    for (;i<len;i++) {
        int c=terminal.csi[i];
        if (c==';' || c==':') {
            if (count==(int)(sizeof(params)/sizeof(*params))) return;
            if (c==':' && final!='m') return;
            separators[count]=(char)c;
            params[count++]=-1;
        } else if (c>='0' && c<='9') {
            int v=params[count-1];
            params[count-1]=v<0 ? c-'0' : v<10000 ? v*10+c-'0' : 100000;
        } else return;
    }
    terminalGrid *grid=terminalCurrentGrid();
    terminalCursor *c=&grid->cursor;
    int n=params[0]>0 ? params[0] : 1;
    int mode=params[0]<0 ? 0 : params[0];
    if (cursorStyle) {
        if (!private && count==1 && mode<=6) terminal.cursorShape=mode ? mode : 6;
        return;
    }
    if (final=='h' || final=='l') {
        if (!private || private=='?') terminalModes(private,params,count,final=='h');
        return;
    }
    if (final=='c') {
        if (private=='>') terminalQueue("\x1b[>0;1;0c",9);
        else if (!private) terminalQueue("\x1b[?1;2c",7);
        return;
    }
    if (final=='n' && (private==0 || private=='?')) {
        if (mode==5 && !private) terminalQueue("\x1b[0n",4);
        if (mode==6) {
            char reply[48];
            int length=snprintf(reply,sizeof(reply),"\x1b[%s%d;%dR",private?"?":"",
                                c->y-(terminal.origin?grid->top:0)+1,c->x+1);
            terminalQueue(reply,(size_t)length);
        }
        return;
    }
    if (private) return;
    int ylo=terminal.origin ? grid->top : 0;
    int yhi=terminal.origin ? grid->bottom : terminal.rows-1;
    switch (final) {
        case 'm': terminalSGR(&c->style,params,separators,count); return;
        case 'A': c->y=terminalClamp(c->y-n,c->y>=grid->top ? grid->top : 0,yhi); break;
        case 'B': case 'e': c->y=terminalClamp(c->y+n,ylo,c->y<=grid->bottom ? grid->bottom : yhi); break;
        case 'C': case 'a': c->x=terminalClamp(c->x+n,0,terminal.cols-1); break;
        case 'D': c->x=terminalClamp(c->x-n,0,terminal.cols-1); break;
        case 'E': c->y=terminalClamp(c->y+n,ylo,yhi); c->x=0; break;
        case 'F': c->y=terminalClamp(c->y-n,ylo,yhi); c->x=0; break;
        case 'G': case '`': c->x=terminalClamp(n-1,0,terminal.cols-1); break;
        case 'd': c->y=terminalClamp(ylo+n-1,ylo,yhi); break;
        case 'H': case 'f':
            c->y=terminalClamp(ylo+n-1,ylo,yhi);
            c->x=terminalClamp(count>1 && params[1]>0 ? params[1]-1 : 0,0,terminal.cols-1);
            break;
        case 'I': terminalTab(grid,n,1); return;
        case 'Z': terminalTab(grid,n,-1); return;
        case 'g':
            if (mode==0) terminal.tabs[c->x]=0;
            else if (mode==3) memset(terminal.tabs,0,(size_t)terminal.cols);
            return;
        case 'J': terminalEraseDisplay(grid,mode); return;
        case 'K':
            if (mode==0) terminalErase(grid,c->y,c->x,terminal.cols);
            else if (mode==1) terminalErase(grid,c->y,0,c->x+1);
            else if (mode==2) terminalErase(grid,c->y,0,terminal.cols);
            return;
        case 'X': terminalErase(grid,c->y,c->x,terminalClamp(c->x+n,0,terminal.cols)); return;
        case '@': terminalShiftCells(grid,n); return;
        case 'P': terminalShiftCells(grid,-n); return;
        case 'S': terminalScroll(grid,grid->top,grid->bottom,n); return;
        case 'T': terminalScroll(grid,grid->top,grid->bottom,-n); return;
        case 'L': case 'M':
            if (c->y>=grid->top && c->y<=grid->bottom)
                terminalScroll(grid,c->y,grid->bottom,final=='L'?-n:n);
            c->x=0;
            break;
        case 'r': {
            int top=n-1;
            int bottom=count>1 && params[1]>0 ? params[1]-1 : terminal.rows-1;
            if (top<bottom && bottom<terminal.rows) {
                grid->top=top; grid->bottom=bottom;
                c->x=0; c->y=terminal.origin ? top : 0;
            }
            break;
        }
        case 's': grid->saved=*c; return;
        case 'u': *c=grid->saved; return;
        default: return;
    }
    c->pendingWrap=0;
}

static void terminalControl(int ch) {
    terminalGrid *grid=terminalCurrentGrid();
    terminalCursor *cursor=&grid->cursor;
    switch (ch) {
        case '\r': cursor->x=cursor->pendingWrap=0; break;
        case '\n': case '\v': case '\f': terminalLineFeed(grid,1); break;
        case '\b':
            if (cursor->x>0) cursor->x--;
            cursor->pendingWrap=0;
            break;
        case '\t': terminalTab(grid,1,1); break;
        case 0x0e: terminal.charset=1; break;
        case 0x0f: terminal.charset=0; break;
    }
}

static void terminalReceive(unsigned char ch) {
    if (terminal.parser==TERM_STRING || terminal.parser==TERM_STRING_ESC) {
        if ((terminal.parser==TERM_STRING_ESC && ch=='\\') || (terminal.stringBell && ch=='\a') ||
            ch==0x18 || ch==0x1a) terminal.parser=TERM_TEXT;
        else terminal.parser=ch==0x1b ? TERM_STRING_ESC : TERM_STRING;
        return;
    }
    if (terminal.utfLen) {
        if ((ch&0xc0)==0x80) {
            terminal.utf[terminal.utfLen++]=(char)ch;
            if (terminal.utfLen==terminal.utfNeed) {
                int cp;
                utf8Decode(terminal.utf,terminal.utfLen,&cp);
                terminal.utfLen=0;
                terminalPrint(cp>=0?cp:0xfffd);
            }
            return;
        }
        terminal.utfLen=0;
        terminalPrint(0xfffd);
    }
    if (ch==0x1b) { terminal.parser=TERM_ESCAPE; return; }
    if (ch==0x18 || ch==0x1a) { terminal.parser=TERM_TEXT; return; }
    if (ch<0x20) { terminalControl(ch); return; }
    if (ch==0x7f) return;
    if (terminal.parser==TERM_CSI) {
        if (ch>=0x40 && ch<=0x7e) {
            if (!terminal.csiOverflow) terminalCSI(ch);
            terminal.parser=TERM_TEXT;
        } else if (terminal.csiLen<sizeof(terminal.csi)) terminal.csi[terminal.csiLen++]=(char)ch;
        else terminal.csiOverflow=1;
        return;
    }
    if (terminal.parser==TERM_CHARSET) {
        if (terminal.selectCharset>=0) terminal.lineDrawing[terminal.selectCharset]=ch=='0';
        terminal.parser=TERM_TEXT;
        return;
    }
    if (terminal.parser==TERM_ESCAPE) {
        terminalGrid *grid=terminalCurrentGrid();
        terminal.parser=TERM_TEXT;
        switch (ch) {
            case '[': terminal.parser=TERM_CSI; terminal.csiLen=0; terminal.csiOverflow=0; break;
            case ']': case 'P': case '_': case '^': case 'X':
                terminal.parser=TERM_STRING; terminal.stringBell=ch==']'; break;
            case '(': case ')': case '*': case '+': case '#': case '%':
                terminal.selectCharset=ch=='(' ? 0 : ch==')' ? 1 : -1;
                terminal.parser=TERM_CHARSET; break;
            case '7': grid->saved=grid->cursor; break;
            case '8': grid->cursor=grid->saved; break;
            case 'D': terminalLineFeed(grid,1); break;
            case 'E': grid->cursor.x=0; terminalLineFeed(grid,1); break;
            case 'M': terminalLineFeed(grid,-1); break;
            case 'H': terminal.tabs[grid->cursor.x]=1; break;
            case 'c': terminalReset(); break;
        }
        return;
    }
    if (ch<0x80) {
        static const uint16_t decGraphics[]={
            0x25c6,0x2592,0x2409,0x240c,0x240d,0x240a,0x00b0,0x00b1,
            0x2424,0x240b,0x2518,0x2510,0x250c,0x2514,0x253c,0x23ba,
            0x23bb,0x2500,0x23bc,0x23bd,0x251c,0x2524,0x2534,0x252c,
            0x2502,0x2264,0x2265,0x03c0,0x2260,0x00a3,0x00b7
        };
        int cp=ch;
        if (terminal.lineDrawing[terminal.charset] && ch>=0x60 && ch<=0x7e) {
            int glyph=decGraphics[ch-0x60];
            if (utf8Width(glyph)==1) cp=glyph;
        }
        terminalPrint(cp);
    } else if ((terminal.utfNeed=utf8LeadLength(ch))>1) {
        terminal.utf[0]=(char)ch;
        terminal.utfLen=1;
    } else terminalPrint(0xfffd);
}

static int terminalFindShell(const char *name,char path[PATH_MAX]) {
    const char *dirs=getenv("PATH");
    if (!dirs) dirs="/bin:/usr/bin";
    for (;;) {
        size_t n=strcspn(dirs,":");
        if (n<(size_t)PATH_MAX) {
            int length=n ? snprintf(path,PATH_MAX,"%.*s/%s",(int)n,dirs,name) :
                           snprintf(path,PATH_MAX,"./%s",name);
            if (length>0 && length<PATH_MAX && access(path,X_OK)==0) return 1;
        }
        if (!dirs[n]) return 0;
        dirs+=n+1;
    }
}

extern char **environ;
static int terminalStart(const char *requested,int rows) {
    char shellPath[PATH_MAX];
    const char *shell=getenv("SHELL");
    if (requested) {
        if (!terminalFindShell(requested,shellPath)) { errno=ENOENT; return -1; }
        shell=shellPath;
    } else if (!shell || *shell!='/' || access(shell,X_OK)<0) {
        shell=access("/bin/zsh",X_OK)==0 ? "/bin/zsh" :
              access("/bin/bash",X_OK)==0 ? "/bin/bash" : "/bin/sh";
    }

    int master=posix_openpt(O_RDWR|O_NOCTTY);
    if (master<0) return -1;
    int slave=-1;
    if (fcntl(master,F_SETFD,FD_CLOEXEC)<0 || fcntl(master,F_SETFL,O_NONBLOCK)<0 ||
        grantpt(master)<0 || unlockpt(master)<0) goto failed;
    const char *name=ptsname(master);
    if (!name) goto failed;
    slave=open(name,O_RDWR|O_NOCTTY|O_CLOEXEC);
    if (slave<0) goto failed;
    struct termios tty=G.orig_termios;
    tty.c_lflag|=ISIG|ICANON|ECHO;
    tty.c_iflag|=ICRNL;
    tty.c_oflag|=OPOST|ONLCR;
    struct winsize size=terminalWindowSize(rows,editorBodyWidth());
    if (tcsetattr(slave,TCSANOW,&tty)<0 || ioctl(slave,TIOCSWINSZ,&size)<0) goto failed;

    size_t envCount=0;
    while (environ[envCount]) envCount++;
    char **env=xmalloc((envCount+4)*sizeof(*env));
    size_t used=0;
    for (size_t i=0;i<envCount;i++)
        if (strncmp(environ[i],"TERM=",5) && strncmp(environ[i],"TERMCAP=",8) &&
            strncmp(environ[i],"COLORTERM=",10) && strncmp(environ[i],"TERM_PROGRAM=",13) &&
            strncmp(environ[i],"TERM_PROGRAM_VERSION=",21)) env[used++]=environ[i];
    env[used++]="TERM=xterm-256color";
    env[used++]="COLORTERM=truecolor";
    env[used++]="TERM_PROGRAM=SkyVim";
    env[used]=NULL;
    const char *basename=strrchr(shell,'/');
    char *const args[]={(char *)(basename?basename+1:shell),"-i",NULL};
    pid_t pid=fork();
    if (pid==0) {
        close(master);
        if (setsid()<0 || ioctl(slave,TIOCSCTTY,0)<0 ||
            dup2(slave,STDIN_FILENO)<0 || dup2(slave,STDOUT_FILENO)<0 || dup2(slave,STDERR_FILENO)<0)
            _exit(126);
        if (slave>STDERR_FILENO) close(slave);
        signal(SIGPIPE,SIG_DFL);
        execve(shell,args,env);
        static const char msg[]="SkyVim: unable to execute shell\n";
        (void)write(STDERR_FILENO,msg,sizeof(msg)-1);
        _exit(127);
    }
    int error=errno;
    free(env);
    if (pid<0) { errno=error; goto failed; }
    close(slave);
    terminal.fd=master;
    terminal.pid=pid;
    snprintf(terminal.shellName,sizeof(terminal.shellName),"%s",args[0]);
    terminal.size=size;
    terminal.input.len=terminal.inputSent=0;
    terminal.pasting=0;
    editorTerminalResize(rows);
    terminalReset();
    return 0;

failed:
    {
        int error=errno;
        if (slave>=0) close(slave);
        close(master);
        errno=error;
        return -1;
    }
}

static void terminalCloseMaster(void) {
    if (terminal.fd>=0) close(terminal.fd);
    terminal.fd=-1;
    terminal.focused=0;
    terminal.input.len=terminal.inputSent=0;
    terminal.echoUntil=0;
    terminal.dirty=1;
}

static void editorTerminalFree(void) {
    terminalCloseMaster();
    if (terminal.pid>0) {
        pid_t pid=terminal.pid;
        (void)kill(pid,SIGHUP);
        int64_t deadline=editorNowMs()+100;
        int status;
        pid_t reaped;
        do {
            do reaped=waitpid(pid,&status,WNOHANG); while (reaped<0 && errno==EINTR);
            if (reaped!=0) break;
            (void)poll(NULL,0,5);
        } while (editorNowMs()<deadline);
        if (reaped==0) {
            (void)kill(pid,SIGKILL);
            while (waitpid(pid,NULL,0)<0 && errno==EINTR) {}
        }
    }
    free(terminal.input.b);
    free(terminal.normal.cells);
    free(terminal.alternate.cells);
    free(terminal.tabs);
    terminalClearHistory();
}

enum terminalUpdate { TERMINAL_UPDATED=1, TERMINAL_ECHO=2 };

static int terminalPump(short events) {
    int changed=0, output=0;
    if (terminal.fd>=0 && (events&(POLLIN|POLLHUP|POLLERR|POLLNVAL))) {
        size_t budget=TERMINAL_READ_BYTES;
        int64_t deadline=editorNowMs()+TERMINAL_READ_SLICE_MS;
        while (budget && !stopSignal) {
            unsigned char bytes[4096];
            size_t request=budget<sizeof(bytes) ? budget : sizeof(bytes);
            ssize_t n=read(terminal.fd,bytes,request);
            if (n>0) {
                budget-=(size_t)n;
                for (ssize_t i=0;i<n;i++) terminalReceive(bytes[i]);
                output=changed=terminal.dirty=1;
                if (editorNowMs()>=deadline) break;
            } else {
                if (n<0 && errno==EINTR) continue;
                if (n==0 || (errno!=EAGAIN && errno!=EWOULDBLOCK) || (events&(POLLHUP|POLLERR|POLLNVAL))) {
                    terminalCloseMaster();
                    changed=1;
                }
                break;
            }
        }
    }
    if (terminal.fd>=0 && (events&POLLOUT) && terminal.inputSent<terminal.input.len) {
        ssize_t n=write(terminal.fd,terminal.input.b+terminal.inputSent,terminal.input.len-terminal.inputSent);
        if (n>0) {
            terminal.inputSent+=(size_t)n;
            if (terminal.inputSent==terminal.input.len) terminal.input.len=terminal.inputSent=0;
        } else if (n<0 && errno!=EINTR && errno!=EAGAIN && errno!=EWOULDBLOCK) {
            terminalCloseMaster();
            changed=1;
        }
    }
    if (terminal.pid>0) {
        int status;
        pid_t pid=waitpid(terminal.pid,&status,WNOHANG);
        if (pid>0) {
            terminal.pid=0;
            if (terminal.visible) {
                if (WIFEXITED(status)) editorSetStatusMessage(" Terminal exited (%d)",WEXITSTATUS(status));
                else if (WIFSIGNALED(status)) editorSetStatusMessage(" Terminal stopped by signal %d",WTERMSIG(status));
            }
            changed=1;
        }
    }
    int echo=0;
    /* Give an interactive echo one immediate frame. Sustained child output
       still shares the regular frame clock with the editor. */
    if (output && terminal.echoUntil) {
        echo=editorNowMs()<=terminal.echoUntil;
        terminal.echoUntil=0;
    }
    return terminal.paneRows && changed ? TERMINAL_UPDATED | (echo ? TERMINAL_ECHO : 0) : 0;
}

static int editorTerminalAvailable(void) { return terminal.paneRows && terminal.fd>=0; }

static void editorTerminalBlur(void) {
    if (terminal.focused) { terminal.focused=0; terminal.dirty=1; }
}

static void editorTerminalFocus(void) {
    editorKeyReset(activeBuffer);
    editorUndoCommit();
    editorOutlineBlur();
    editorFileImageInfoBlur();
    mouseHeld=0;
    terminal.focused=terminal.dirty=1;
}

static void editorTerminalOpen(const char *requested) {
    int rows=editorTerminalLayout();
    if (!rows || !G.screencols) { editorSetStatusMessage(" Window too small for terminal"); return; }
    if (terminal.fd<0) {
        if (terminal.pid>0) { editorSetStatusMessage(" Waiting for terminal shell to exit"); return; }
        if (terminalStart(requested,rows)<0) {
            editorSetStatusMessage(" Could not start terminal: %s",strerror(errno));
            return;
        }
    } else if (requested && strcmp(requested,terminal.shellName)) {
        editorSetStatusMessage(" Terminal is running %s. Exit it before starting %s",terminal.shellName,requested);
        return;
    }
    terminal.visible=1;
    editorTerminalFocus();
    editorTerminalResize(editorTerminalLayout());
    screenChanged=1;
}

static int editorTerminalFocused(void) {
    return terminal.focused && editorTerminalAvailable();
}

static editorCommand editorGlobalCommandForKey(int key) {
    if (key==31 || key==KEY_TERMINAL_TOGGLE) return CMD_TERMINAL;
    if (key==7) return CMD_FOCUS_NEXT;
    return CMD_NONE;
}

static int editorTerminalKey(int key) {
    /* Resizing can restore terminal focus midway through an editor paste. */
    if (pasteActive) return 0;
    if (!terminal.pasting && editorGlobalCommandForKey(key)==CMD_TERMINAL) {
        editorRunCommand(CMD_TERMINAL,NULL);
        return 1;
    }
    if (!terminal.pasting && editorTerminalFocused() && editorGlobalCommandForKey(key)==CMD_FOCUS_NEXT) {
        editorRunCommand(CMD_FOCUS_NEXT,NULL);
        return 1;
    }
    if (key>=MOUSE_CLICK && key<=MOUSE_RIGHT && !terminal.pasting) {
        int first=editorTerminalFirstRow();
        if (terminal.paneRows && G.mousex>=1 && G.mousex<=editorBodyWidth() &&
            G.mousey>=first && G.mousey<first+terminal.paneRows) {
            if (key==MOUSE_CLICK && terminal.fd>=0) editorTerminalFocus();
            if (!terminal.alt && (key==MOUSE_UP || key==MOUSE_DOWN)) {
                int offset=terminal.scrollback+(key==MOUSE_UP ? 3 : -3);
                terminalSetScrollback(terminalClamp(offset,0,terminal.historyCount));
            }
            return 1;
        }
        if (key==MOUSE_CLICK) editorTerminalBlur();
        return 0;
    }
    /* A paste belongs to the pane that opened it, even if its shell exits
       or the window becomes too small before the ending delimiter arrives. */
    if (!editorTerminalFocused() && !terminal.pasting) return 0;
    terminalSetScrollback(0);
    if (key==PASTE_BEGIN) {
        terminal.pasting=1+terminal.bracketedPaste;
        if (terminal.bracketedPaste) terminalQueue("\x1b[200~",6);
        return 1;
    }
    if (key==PASTE_END) {
        int bracketed=terminal.pasting==2;
        terminal.pasting=0;
        if (bracketed) terminalQueueKey("\x1b[201~",6);
        else if (terminal.fd>=0) terminal.echoUntil=editorNowMs()+TERMINAL_ECHO_WINDOW_MS;
        return 1;
    }
    char bytes[4];
    if (key<=0x10ffff) {
        if (key=='\n' && !terminal.pasting) key='\r';
        int length=utf8Encode(key,bytes);
        terminalQueueKey(bytes,(size_t)length);
        return 1;
    }
    char sequence[4]="\x1b[A";
    const char *send=sequence;
    switch (key) {
        case ARROW_UP: case ARROW_DOWN: case ARROW_RIGHT: case ARROW_LEFT:
        case KEY_HOME: case KEY_END:
            sequence[1]=terminal.appCursor ? 'O' : '[';
            sequence[2]=key==ARROW_UP?'A':key==ARROW_DOWN?'B':key==ARROW_RIGHT?'C':
                        key==ARROW_LEFT?'D':key==KEY_HOME?'H':'F';
            break;
        case DEL_KEY: send="\x1b[3~"; break;
        case KEY_INSERT: send="\x1b[2~"; break;
        case PAGE_UP: send="\x1b[5~"; break;
        case PAGE_DOWN: send="\x1b[6~"; break;
        case KEY_SHIFT_TAB: send="\x1b[Z"; break;
        case KEY_TERMINAL_ESCAPE: send=terminalKeySequence; break;
        default: return 1;
    }
    terminalQueueKey(send,strlen(send));
    return 1;
}

static void terminalDrawStyle(abuf *ab,terminalStyle style) {
    abAppend(ab,MOCHA_EDITOR_STYLE MOCHA_MANTLE_BG,sizeof(MOCHA_EDITOR_STYLE MOCHA_MANTLE_BG)-1);
    if (style.attrs) {
        static const struct {unsigned attr; const char *sgr;} attrs[]={
            {TERM_BOLD,"\x1b[1m"},{TERM_DIM,"\x1b[2m"},{TERM_ITALIC,"\x1b[3m"},
            {TERM_UNDERLINE,"\x1b[4m"},{TERM_INVERSE,"\x1b[7m"},{TERM_CONCEAL,"\x1b[8m"},{TERM_STRIKE,"\x1b[9m"}
        };
        for (size_t i=0;i<sizeof(attrs)/sizeof(*attrs);i++)
            if (style.attrs&attrs[i].attr) abAppend(ab,attrs[i].sgr,4);
    }
    uint32_t colors[]={style.fg,style.bg};
    char command[40];
    for (int i=0;i<2;i++) if (colors[i]) {
        unsigned rgb=colors[i];
        int n=snprintf(command,sizeof(command),"\x1b[%d;2;%u;%u;%um",i?48:38,
                       (rgb>>16)&255,(rgb>>8)&255,rgb&255);
        abAppend(ab,command,(size_t)n);
    }
}

static void editorDrawTerminal(abuf *ab,int force) {
    if (!terminal.paneRows || !terminal.normal.cells || (!terminal.dirty && !force)) return;
    int cols=terminal.cols;
    int first=editorTerminalFirstRow();
    if (force) {
        abuf *divider=&renderScratch;
        divider->len=0;
        abAppend(divider,MOCHA_EDITOR_STYLE MOCHA_MANTLE_BG MOCHA_OUTLINE_EDGE,
                 sizeof(MOCHA_EDITOR_STYLE MOCHA_MANTLE_BG MOCHA_OUTLINE_EDGE)-1);
        const char *glyph=utf8Width(0x2500)==1 ? "─" : "-";
        size_t length=strlen(glyph);
        for (int x=0;x<cols;x++) abAppend(divider,glyph,length);
        abAppend(divider,MOCHA_EDITOR_STYLE,sizeof(MOCHA_EDITOR_STYLE)-1);
        editorRenderRow(ab,first-2,divider);
    }
    char erase[24];
    /* Erase only the body columns when the outline shares these rows. */
    int eraseLen=cols<G.screencols ? snprintf(erase,sizeof(erase),"\x1b[%dX",cols) :
                                    snprintf(erase,sizeof(erase),"\x1b[2K");
    terminalGrid *grid=terminalCurrentGrid();
    int begin=0,endRow=terminal.paneRows;
    if (!force) {
        if (terminal.dirtyFirst==terminal.dirtyEnd) endRow=0;
        else if (!terminal.scrollback) {
            begin=terminal.dirtyFirst;
            if (terminal.dirtyEnd<endRow) endRow=terminal.dirtyEnd;
        }
    }
    for (int y=begin;y<endRow;y++) {
        abuf *row=&renderScratch;
        row->len=0;
        terminalStyle style={0};
        terminalDrawStyle(row,style);
        abAppend(row,erase,(size_t)eraseLen);
        int sourceY=y-terminal.scrollback, sourceCols=cols;
        const terminalCell *cells;
        if (sourceY<0) {
            int at=(terminal.historyHead+sourceY+TERMINAL_HISTORY)%TERMINAL_HISTORY;
            cells=terminal.history[at].cells;
            sourceCols=terminal.history[at].cols;
        } else cells=terminalRow(grid,sourceY);
        int end=cols<sourceCols ? cols : sourceCols;
        while (end && !cells[end-1].cp && !cells[end-1].width && !cells[end-1].style.bg) end--;
        for (int x=0;x<end;x++) {
            terminalCell cell=cells[x];
            if (cell.width==-1) continue;
            if (cell.style.fg!=style.fg || cell.style.bg!=style.bg || cell.style.attrs!=style.attrs) {
                style=cell.style;
                terminalDrawStyle(row,style);
            }
            if (!cell.cp || (cell.width==2 && x==cols-1)) abAppend(row," ",1);
            else {
                char bytes[4];
                int n=utf8Encode(cell.cp,bytes);
                abAppend(row,bytes,(size_t)n);
                for (size_t i=0;i<sizeof(cell.combining)/sizeof(*cell.combining) && cell.combining[i];i++) {
                    n=utf8Encode(cell.combining[i],bytes);
                    abAppend(row,bytes,(size_t)n);
                }
            }
        }
        abAppend(row,MOCHA_EDITOR_STYLE,sizeof(MOCHA_EDITOR_STYLE)-1);
        editorRenderRow(ab,first+y-1,row);
    }
    terminal.dirty=0;
    terminal.dirtyFirst=terminal.dirtyEnd=0;
}

static void editorDrawTerminalCursor(abuf *ab) {
    if (!terminal.showCursor || terminal.scrollback) return;
    terminalCursor c=terminalCurrentGrid()->cursor;
    editorPosition(ab,editorTerminalFirstRow()+c.y,c.x+1);
    char style[]="\x1b[6 q\x1b[?25h";
    style[2]=(char)('0'+terminal.cursorShape);
    abAppend(ab,style,sizeof(style)-1);
}

static int editorLabelWidth(const char *name, int limit);

/* Return the same cell count for measurement and painting, even when a
   wide character straddles the branch truncation boundary. */
static int gitStatus(abuf *ab, int room) {
    if (!gitCurrent() || !*gitView.branch) return 0;
    const char *prefix=NERD_STATUS_ICONS?" \uE0A0 ":" git:";
    int lead=NERD_STATUS_ICONS?NERD_STATUS_ICON_WIDTH+2:5;
    int limit=room-lead-1;
    if (limit<2) return 0;
    if (limit>26) limit=26;
    int name=editorLabelWidth(gitView.branch,limit), clipped=name>limit;
    if (clipped) name=limit;
    int used=lead+name+1;
    if (ab) {
        abAppend(ab,MOCHA_MAUVE,sizeof(MOCHA_MAUVE)-1);
        abAppend(ab,prefix,strlen(prefix));
        int drawn=editorDrawLabel(ab,gitView.branch,name-clipped);
        if (clipped) editorMarkdownGlyph(ab,"…","~");
        editorDrawSpaces(ab,name-clipped-drawn+1);
    }
    int counts[]={gitView.diff.added,gitView.diff.changed,gitView.diff.removed};
    const char *colors[]={MOCHA_GREEN,MOCHA_BLUE,MOCHA_RED};
    char fields[3][24]={{0}};
    int total=0;
    for (int i=0;i<3;i++)
        if (counts[i]) total+=snprintf(fields[i],sizeof(fields[i]),"%c%d ","+~-"[i],counts[i]);
    if (total<=room-used) {
        if (ab) for (int i=0;i<3;i++) if (*fields[i]) {
            abAppend(ab,colors[i],strlen(colors[i]));
            abAppend(ab,fields[i],strlen(fields[i]));
        }
        used+=total;
    }
    return used;
}

static void editorDrawStatusBar(struct abuf *ab) {
    gitView.statusDirty=0;
    char position[80] = "";
    int image = editorFilePreviewActive();
    if (image) snprintf(position, sizeof(position), " %d%% ", editorFileImageZoom());
    else if (E.hexView) snprintf(position, sizeof(position), " 0x%zX/%zX ", E.hexPos, E.hexLen);
    else if (editorHtmlRendered() && E.htmlPreview && E.htmlPreview->count)
        snprintf(position, sizeof(position), " %d/%zu ", E.htmlPreviewTop+1, E.htmlPreview->count);
    char encoding[32], sizeText[32], fileSize[40], battery[24], power[32], clock[24];
    snprintf(encoding, sizeof(encoding), " %s ", image ? editorFileImageFormat() :
             E.hexView ? "HEX" : editorEncodingName());
    editorFormatFileSize(sizeText, sizeof(sizeText), E.hexView ? E.hexLen : E.textBytes);
    snprintf(fileSize, sizeof(fileSize), " %s ", sizeText);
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
        modeLabel = image ? " IMAGE " : E.hexEditing ? " HEX EDIT " : " HEX ";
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
    } else if (editorHtmlRendered()) {
        modeLabel = " HTML PREVIEW "; modeStyle = MOCHA_MAUVE_BG MOCHA_DARK;
    }
    int modeWidth = (int)strlen(modeLabel);
    int room = G.screencols > modeWidth ? G.screencols - modeWidth : 0;
    int used = 0;
    int showPosition = *position && (int)strlen(position) <= room - used;
    if (showPosition) used += (int)strlen(position);
    int gitRoom=room-used;
    used+=gitStatus(NULL,gitRoom);
    int showClock = clockWidth <= room - used;
    if (showClock) used += clockWidth;
    int showEncoding = E.filename && (int)strlen(encoding) <= room - used;
    if (showEncoding) used += (int)strlen(encoding);
    int showSize = E.filename && (int)strlen(fileSize) <= room - used;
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
    gitStatus(ab,gitRoom);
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

static int editorLabelWidth(const char *name, int limit) {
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
    if (!bufferCount) return;
    editorPosition(ab, 1, 1);
    abAppend(ab, MOCHA_EDITOR_STYLE MOCHA_MANTLE_BG "\x1b[K", sizeof(MOCHA_EDITOR_STYLE MOCHA_MANTLE_BG "\x1b[K") - 1);
    if (tabFirst >= bufferCount) tabFirst = bufferCount - 1;
    tabDrawFirst = tabFirst; tabDrawCount = 0;
    tabRightColumn = 2;
    size_t end = editorTabFitEnd(tabFirst);
    if (end > tabFirst) {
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
            if (editorLabelWidth(name, nameLimit) > nameLimit && nameLimit >= 2) {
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
    int reserved = E.markdownLinkPrompt ? 5 : 2;
    int limit = G.screencols > reserved ? G.screencols - reserved : 0;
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

typedef struct prefixBinding {
    int prefix, key, textOnly;
    const char *shortDescription;
    editorCommand command;
    int nextPrefix;
} prefixBinding;

#ifndef WHICH_KEY_DELAY_MS
#define WHICH_KEY_DELAY_MS 500
#endif
static void editorWhichKeyOpen(editorKeyPhase phase) {
    E.keys = (editorKeyState){.phase = phase};
    if (E.hexView) screenChanged = 1;
}
static void editorKeyHelp(void){editorWhichKeyOpen(KEY_HELP_SHORTCUTS);}
static void editorCommandHelp(void){editorWhichKeyOpen(KEY_HELP_COMMANDS);}
static void editorLeaderTask(void){
    if (!editorMarkdownTaskAvailable() || !editorMarkdownToggleTask())
        editorSetStatusMessage(" No Markdown task at cursor");
}

/* The prompt, completion and help draw from the same command names. */
typedef struct helpEntry {const char *key,*description;} helpEntry;
static const helpEntry commandHelp[CMD_COUNT] = {
#define COMMAND_HELP(id, name, description) [CMD_##id]={name,description},
    EDITOR_COMMANDS(COMMAND_HELP)
#undef COMMAND_HELP
};
#undef EDITOR_COMMANDS
/* Key help includes mouse and input actions with an empty command cell. */
typedef struct shortcutHelpEntry {
    const char *key;
    editorCommand command;
    const char *description;
} shortcutHelpEntry;
static const shortcutHelpEntry keyHelp[] = {
    {"h / Left",CMD_LEFT,"Move left or pan an image left"},
    {"j / Down",CMD_DOWN,"Move down or pan an image down"},
    {"k / Up",CMD_UP,"Move up or pan an image up"},
    {"l / Right",CMD_RIGHT,"Move right or pan an image right"},
    {"PgUp",CMD_PAGE_UP,NULL},
    {"PgDn",CMD_PAGE_DOWN,NULL},
    {"i",CMD_INSERT,"Enter Insert or HEX edit"},
    {"+",CMD_IMAGE_ZOOM_IN,"Zoom in (Image)"},
    {"-",CMD_IMAGE_ZOOM_OUT,"Zoom out (Image)"},
    {"i",CMD_IMAGE_INFO,"Toggle file information (Image)"},
    {"a",CMD_APPEND,"Insert after cursor (Normal)"},
    {"o",CMD_OPEN_BELOW,"Open a line below (Normal)"},
    {"x",CMD_DELETE_CHAR,"Delete a character or byte (Normal or HEX)"},
    {"u",CMD_UNDO,NULL},
    {"v",CMD_VISUAL,NULL},
    {"y",CMD_YANK_SELECTION,"Copy selection (Visual)"},
    {"x",CMD_DELETE_SELECTION,"Delete and copy selection (Visual)"},
    {"/",CMD_SEARCH,"Search for text or a HEX byte pattern"},
    {"//",CMD_HEX_SEARCH_TEXT,NULL},
    {"n",CMD_SEARCH_NEXT,NULL},
    {"N",CMD_SEARCH_PREV,NULL},
    {":",CMD_COMMAND,NULL},
    {"s",CMD_SOURCE,NULL},
    {"Enter",CMD_ACCEPT,"Follow a link, jump to a heading or accept input"},
    {"Tab",CMD_FOLD,"Toggle fold or advance to the next table cell"},
    {"Ctrl+g",CMD_FOCUS_NEXT,NULL},
    {"Ctrl+/",CMD_TERMINAL,"Show or hide the terminal"},
    {"Esc",CMD_CANCEL,NULL},
    {"Enter",CMD_NEWLINE,"Insert a newline (Insert)"},
    {"Tab",CMD_INSERT_TAB,"Insert a tab or advance a table cell (Insert)"},
    {"Tab",CMD_COMPLETE,"Complete a command (Command)"},
    {"Backspace",CMD_ERASE_LEFT,"Erase left or clear the pending HEX digit"},
    {"Delete",CMD_ERASE_RIGHT,"Erase right (Insert)"},
    {"Delete",CMD_DELETE_CHAR,"Delete a byte (HEX browse)"},
    {"0-9 a-f",CMD_NONE,"Enter hexadecimal digits (HEX edit)"},
    {"q",CMD_CANCEL,"Close the help panel"},
    {"Space",CMD_PAGE_DOWN,"Go to the next help page"},
    {"Mouse click",CMD_NONE,"Place cursor, open tab or jump to heading"},
    {"Mouse drag",CMD_NONE,"Select text"},
    {"Wheel up/down",CMD_NONE,"Scroll text, outline, tabs or help"},
    {"Wheel left/right",CMD_NONE,"Pan text horizontally"},
    {"Terminal paste",CMD_NONE,"Paste into Insert or a prompt"}
};
static const prefixBinding prefixBindings[] = {
    {' ', 'w', 0, "Save", CMD_WRITE},
    {' ', 'q', 0, "Quit", CMD_QUIT},
    {' ', 'k', 0, "Shortcuts", CMD_KEYS},
    {' ', 'c', 0, "Commands", CMD_COMMANDS},
    {' ', 'e', 0, "Files", CMD_FILES},
    {' ', ' ', 1, "Toggle task", CMD_TASK},
    {'d', 'd', 1, "Delete line", CMD_DELETE_LINE},
    {.prefix=' ', .key='m', .shortDescription="Markdown", .nextPrefix=PREFIX_MARKDOWN},
    {PREFIX_MARKDOWN, 'b', 1, "Bold", CMD_MD_BOLD},
    {PREFIX_MARKDOWN, 'i', 1, "Italic", CMD_MD_ITALIC},
    {PREFIX_MARKDOWN, 's', 1, "Strike", CMD_MD_STRIKE},
    {PREFIX_MARKDOWN, 'h', 1, "Highlight", CMD_MD_HIGHLIGHT},
    {PREFIX_MARKDOWN, 'c', 1, "Code", CMD_MD_CODE},
    {PREFIX_MARKDOWN, 'l', 1, "Link", CMD_MD_LINK},
    {PREFIX_MARKDOWN, 'f', 1, "Footnote", CMD_MD_FOOTNOTE},
    {PREFIX_MARKDOWN, 'e', 1, "Math", CMD_MD_MATH}
};

static int editorPrefixBindingVisible(const prefixBinding *binding) {
    return (binding->command != CMD_TASK && binding->prefix != PREFIX_MARKDOWN && !binding->nextPrefix) ||
           (E.filename && !E.hexView && E.syntaxLanguage == SYNTAX_MARKDOWN);
}
static int editorPrefixBindingAvailable(const prefixBinding *binding, int prefix) {
    if (binding->prefix != prefix || !editorPrefixBindingVisible(binding)) return 0;
    if (binding->prefix == PREFIX_MARKDOWN || binding->nextPrefix) return E.mode == MODE_VISUAL;
    return E.mode == MODE_NORMAL && !E.hexEditing &&
           (!binding->textOnly || (!E.hexView && E.filename)) &&
           (binding->command != CMD_TASK || !E.mdOutlineFocus);
}
static size_t editorHelpPrefixCount(void) {
    size_t count = 0;
    for (size_t i = 0; i < sizeof(prefixBindings) / sizeof(prefixBindings[0]); i++)
        if (editorPrefixBindingVisible(&prefixBindings[i])) count++;
    return count;
}
static const prefixBinding *editorHelpPrefixItem(size_t index) {
    for (size_t i = 0; i < sizeof(prefixBindings) / sizeof(prefixBindings[0]); i++)
        if (editorPrefixBindingVisible(&prefixBindings[i]) && index-- == 0)
            return &prefixBindings[i];
    return NULL;
}

static size_t editorPrefixCount(int prefix) {
    size_t count = 0;
    for (size_t i = 0; i < sizeof(prefixBindings) / sizeof(prefixBindings[0]); i++) {
        if (editorPrefixBindingAvailable(&prefixBindings[i], prefix)) count++;
    }
    return count;
}

static int editorWhichKeyActive(void) {
    if (editorHelpActive()) return 256 + E.keys.phase;
    return E.keys.phase == KEY_PREFIX_HINT && editorPrefixCount(E.keys.prefix) ? E.keys.prefix : 0;
}

static const prefixBinding *editorPrefixItem(size_t index) {
    for (size_t i = 0; i < sizeof(prefixBindings) / sizeof(prefixBindings[0]); i++) {
        if (editorPrefixBindingAvailable(&prefixBindings[i], E.keys.prefix) && index-- == 0)
            return &prefixBindings[i];
    }
    return NULL;
}

static size_t editorWhichKeyCount(void) {
    if(E.keys.phase == KEY_HELP_SHORTCUTS)return sizeof(keyHelp)/sizeof(keyHelp[0])+editorHelpPrefixCount();
    if(E.keys.phase == KEY_HELP_COMMANDS)return CMD_COUNT-1;
    return editorPrefixCount(E.keys.prefix);
}

static int editorWhichKeyHintHeader(int rows,int count) {
    return rows>1 && G.screencols>=20 && (size_t)(rows-1)*(size_t)(G.screencols/10)>=(size_t)count;
}

static int editorWhichKeyHintColumns(int count,int rows) {
    int columns=G.screencols/24;
    int maxColumns=G.screencols/10;
    int needed=(count+rows-1)/rows;
    if (columns<needed) columns=needed<maxColumns ? needed : maxColumns;
    if (columns>count) columns=count;
    return columns>0 ? columns : 1;
}

static int editorWhichKeyRows(void) {
    if (!editorWhichKeyActive() || G.screenrows<2) return 0;
    int rows=G.terminalrows/4;
    int available=G.screenrows-1;
    return rows<available ? rows : available;
}

typedef struct whichKeyLayout {
    int rows, columns, width, header, gap;
    size_t capacity, pages, page;
} whichKeyLayout;

static whichKeyLayout editorWhichKeyLayout(int rows) {
    whichKeyLayout layout = {0};
    if (rows < 1 || G.screencols < 1) return layout;
    size_t count = editorWhichKeyCount();
    int helpTable=editorHelpActive();
    int hintHeader=!helpTable && editorWhichKeyHintHeader(rows,(int)count);
    int columns=helpTable ? (G.screencols>=180 ? 2 : 1) :
                            editorWhichKeyHintColumns((int)count,rows-hintHeader);
    layout.rows = rows;
    layout.columns = columns;
    layout.gap=helpTable && columns>1 ? 2 : 0;
    layout.width=(G.screencols-layout.gap)/columns;
    if (helpTable && layout.width>112) layout.width=112;
    if (!helpTable && layout.width>28) layout.width=28;
    layout.header=helpTable ? rows>1 && layout.width>=18 : hintHeader;
    layout.capacity=(size_t)(rows-layout.header)*(size_t)columns;
    layout.pages = (count + layout.capacity - 1) / layout.capacity;
    layout.page = E.keys.page < layout.pages ? E.keys.page : (layout.pages ? layout.pages - 1 : 0);
    return layout;
}

static editorCommand editorCommandForKeyInMode(int ch,int mode,int hexView,int hexEditing,int hexSearchLen);

static editorCommand editorHelpKeyOverride(int ch) {
    if (ch=='q') return CMD_CANCEL;
    if (ch==MOUSE_UP || ch==MOUSE_LEFT) return CMD_PAGE_UP;
    if (ch==MOUSE_DOWN || ch==MOUSE_RIGHT || ch==' ') return CMD_PAGE_DOWN;
    return CMD_NONE;
}

static void editorPrefixLabel(const prefixBinding *binding,char *label,size_t size) {
    if (binding->prefix==PREFIX_MARKDOWN) snprintf(label,size,"Space+m+%c",binding->key);
    else if (binding->prefix==' ')
        snprintf(label,size,"Space+%s",binding->key==' ' ? "Space" : (char[2]){(char)binding->key,0});
    else snprintf(label,size,"%c%c",binding->prefix,binding->key);
}

static editorCommand editorFileImageKey(int key) {
    switch (key) {
        case '+': return CMD_IMAGE_ZOOM_IN;
        case '-': return CMD_IMAGE_ZOOM_OUT;
        case 'i': return CMD_IMAGE_INFO;
        default: return CMD_NONE;
    }
}

static int editorKeyUsesCommand(int key,editorCommand command) {
    if (editorGlobalCommandForKey(key)==command || editorHelpKeyOverride(key)==command ||
        editorFileImageKey(key)==command) return 1;
    static const struct {int mode,hex,editing;} contexts[]={
        {MODE_NORMAL,0,0},{MODE_INSERT,0,0},{MODE_VISUAL,0,0},{MODE_COMMAND,0,0},
        {MODE_SEARCH,0,0},{MODE_NORMAL,1,0},{MODE_NORMAL,1,1},{MODE_SEARCH,1,0}
    };
    for (size_t i=0;i<sizeof(contexts)/sizeof(*contexts);i++)
        if (editorCommandForKeyInMode(key,contexts[i].mode,contexts[i].hex,contexts[i].editing,0)==command)
            return 1;
    return 0;
}

static size_t editorAppendShortcut(char *out,size_t used,size_t room,const char *label) {
    size_t length=strlen(label), separator=used ? 2 : 0;
    if (separator+length>room-used) return used;
    if (separator) { memcpy(out+used,", ",separator); used+=separator; }
    memcpy(out+used,label,length);
    return used+length;
}

/* Collect the shortcuts for all editor modes, even in the command prompt
   or when the current buffer cannot use a particular binding. */
static int editorCommandShortcutLabel(editorCommand command,char *out,size_t room) {
    static const struct {int key; const char *label;} keys[]={
        {'h',"h"},{'j',"j"},{'k',"k"},{'l',"l"},{'x',"x"},{'y',"y"},{'u',"u"},
        {'i',"i"},{'a',"a"},{'o',"o"},{'v',"v"},{'s',"s"},{'n',"n"},{'N',"N"},{'+',"+"},{'-',"-"},
        {'/',"/"},{':',":"},{'\r',"Enter"},{'\t',"Tab"},{'\x1b',"Esc"},{'q',"q"},
        {BACKSPACE,"Backspace"},{DEL_KEY,"Delete"},
        {ARROW_LEFT,"Left"},{ARROW_RIGHT,"Right"},{ARROW_UP,"Up"},{ARROW_DOWN,"Down"},
        {PAGE_UP,"PgUp"},{PAGE_DOWN,"PgDn"},{' ',"Space"},{7,"Ctrl+g"},{31,"Ctrl+/"}
    };
    size_t used=0;
    for (size_t i=0;i<sizeof(keys)/sizeof(*keys);i++) {
        if (!editorKeyUsesCommand(keys[i].key,command)) continue;
        const char *label=command==CMD_HEX_SEARCH_TEXT && keys[i].key=='/' ? "//" : keys[i].label;
        used=editorAppendShortcut(out,used,room,label);
    }
    for (size_t i=0;i<sizeof(prefixBindings)/sizeof(*prefixBindings);i++) {
        const prefixBinding *binding=&prefixBindings[i];
        if (binding->command!=command) continue;
        char label[24];
        editorPrefixLabel(binding,label,sizeof(label));
        used=editorAppendShortcut(out,used,room,label);
    }
    return (int)used;
}

typedef struct helpTableColumns {
    int margin, gap, first, second, third;
} helpTableColumns;

static helpTableColumns editorHelpTableColumns(int width,int shortcuts) {
    helpTableColumns columns={0};
    columns.margin=width>=48 ? 2 : width>=28 ? 1 : 0;
    columns.gap=width>=48 ? 2 : 1;
    int room=width-2*columns.margin;
    if (shortcuts) {
        columns.first=room>=29 ? 16 : room>=14 ? room/2 : room;
        columns.second=room-columns.first;
        if (columns.second) columns.second-=columns.gap;
        if (columns.second>=19+columns.gap+12) {
            columns.third=columns.second-19-columns.gap;
            columns.second=19;
        }
    } else {
        columns.third=room>=33 ? 15 : room>=24 ? room-17 : room>=15 ? room/3 : 0;
        columns.first=room-columns.third-(columns.third ? columns.gap : 0);
        if (columns.first>=19+columns.gap+12) {
            columns.second=columns.first-19-columns.gap;
            columns.first=19;
        }
    }
    return columns;
}

static void editorDrawHelpCell(abuf *ab,const char *label,int width) {
    if (width<=0) return;
    int clipped=width>1 && strlen(label)>(size_t)width;
    int used=editorDrawLabel(ab,label,width-clipped);
    if (clipped) { editorMarkdownGlyph(ab,"…","."); used++; }
    editorDrawSpaces(ab,width-used);
}

static shortcutHelpEntry editorShortcutHelpItem(size_t index,char *label,size_t size) {
    size_t prefixes=editorHelpPrefixCount();
    if (index>=prefixes) return keyHelp[index-prefixes];
    const prefixBinding *binding=editorHelpPrefixItem(index);
    editorPrefixLabel(binding,label,size);
    return (shortcutHelpEntry){label,binding->command,
        binding->nextPrefix ? "Markdown formatting shortcuts (Visual)" : NULL};
}

static void editorDrawHelpHeader(abuf *ab,helpTableColumns columns,int shortcuts) {
    abAppend(ab,MOCHA_LAVENDER "\x1b[1m",sizeof(MOCHA_LAVENDER "\x1b[1m")-1);
    editorDrawHelpCell(ab,shortcuts ? "KEYS" : "COMMAND",columns.first);
    if (columns.second) {
        editorDrawSpaces(ab,columns.gap);
        editorDrawHelpCell(ab,shortcuts ? "COMMAND" : "DESCRIPTION",columns.second);
    }
    if (columns.third) {
        editorDrawSpaces(ab,columns.gap);
        if (shortcuts) editorDrawHelpCell(ab,"DESCRIPTION",columns.third);
        else {
            editorDrawSpaces(ab,columns.third-4);
            abAppend(ab,"KEYS",4);
        }
    }
    abAppend(ab,"\x1b[22m",5);
}

static void editorDrawHelpCommandName(abuf *ab,editorCommand id,int width) {
    char name[32]="";
    if (id) snprintf(name,sizeof(name),":%s",commandHelp[id].key);
    abAppend(ab,MOCHA_MAUVE,sizeof(MOCHA_MAUVE)-1);
    editorDrawHelpCell(ab,name,width);
}

static void editorDrawHelpCommandRow(abuf *ab,helpTableColumns columns,editorCommand id) {
    editorDrawHelpCommandName(ab,id,columns.first);
    if (columns.second) {
        editorDrawSpaces(ab,columns.gap);
        abAppend(ab,MOCHA_SUBTEXT,sizeof(MOCHA_SUBTEXT)-1);
        editorDrawHelpCell(ab,commandHelp[id].description,columns.second);
    }
    if (columns.third) {
        char shortcuts[16];
        int n=editorCommandShortcutLabel(id,shortcuts,(size_t)(columns.third-2));
        editorDrawSpaces(ab,columns.gap+columns.third-(n ? n+2 : 0));
        if (n) {
            abAppend(ab,MOCHA_TEAL "(",sizeof(MOCHA_TEAL "(")-1);
            abAppend(ab,shortcuts,(size_t)n);
            abAppend(ab,")",1);
        }
    }
}

static void editorDrawHelpShortcutRow(abuf *ab,helpTableColumns columns,size_t index) {
    char label[24];
    shortcutHelpEntry entry=editorShortcutHelpItem(index,label,sizeof(label));
    const char *description=entry.description ? entry.description : commandHelp[entry.command].description;
    abAppend(ab,MOCHA_TEAL,sizeof(MOCHA_TEAL)-1);
    editorDrawHelpCell(ab,entry.key,columns.first);
    if (columns.second) {
        editorDrawSpaces(ab,columns.gap);
        if (entry.command || columns.third) editorDrawHelpCommandName(ab,entry.command,columns.second);
        else {
            abAppend(ab,MOCHA_SUBTEXT,sizeof(MOCHA_SUBTEXT)-1);
            editorDrawHelpCell(ab,description,columns.second);
        }
    }
    if (columns.third) {
        editorDrawSpaces(ab,columns.gap);
        abAppend(ab,MOCHA_SUBTEXT,sizeof(MOCHA_SUBTEXT)-1);
        editorDrawHelpCell(ab,description,columns.third);
    }
}

static void editorDrawHelpTableLine(abuf *ab,whichKeyLayout layout,int row) {
    int shortcuts=E.keys.phase==KEY_HELP_SHORTCUTS;
    helpTableColumns columns=editorHelpTableColumns(layout.width,shortcuts);
    size_t count=editorWhichKeyCount();
    int tableWidth=layout.width*layout.columns+layout.gap;
    int items=layout.rows-layout.header;
    editorDrawSpaces(ab,(G.screencols-tableWidth)/2);
    for (int col=0;col<layout.columns;col++) {
        if (col) editorDrawSpaces(ab,layout.gap);
        size_t index=layout.page*layout.capacity+(size_t)col*items;
        if (layout.header && row==0) {
            editorDrawSpaces(ab,columns.margin);
            editorDrawHelpHeader(ab,columns,shortcuts);
        } else {
            index+=(size_t)(row-layout.header);
            if (index>=count) break;
            editorDrawSpaces(ab,columns.margin);
            if (shortcuts) editorDrawHelpShortcutRow(ab,columns,index);
            else editorDrawHelpCommandRow(ab,columns,(editorCommand)(index+1));
        }
        editorDrawSpaces(ab,columns.margin);
    }
}

static void editorDrawWhichKeyItem(abuf *ab, size_t index, int width) {
    if (width <= 0) return;
    const prefixBinding *binding = editorPrefixItem(index);
    if (!binding) return;
    int margin=width>=22 ? 2 : width>=13 ? 1 : 0;
    int room=width-margin;
    int cap=room>=12 ? 7 : room>=5 ? 3 : 1;
    char key[2]={(char)binding->key,'\0'};
    const char *label=binding->key==' ' ? (cap>=7 ? "Space" : cap>=3 ? "SPC" : "_") : key;
    int length=(int)strlen(label), left=(cap-length)/2;
    editorDrawSpaces(ab,margin);
    abAppend(ab,MOCHA_FILE_INFO_BG MOCHA_LAVENDER,sizeof(MOCHA_FILE_INFO_BG MOCHA_LAVENDER)-1);
    editorDrawSpaces(ab,left);
    abAppend(ab,label,(size_t)length);
    editorDrawSpaces(ab,cap-length-left);
    abAppend(ab,MOCHA_HELP_BG MOCHA_SUBTEXT,sizeof(MOCHA_HELP_BG MOCHA_SUBTEXT)-1);
    int remaining=room-cap;
    if (remaining<=1) { editorDrawSpaces(ab,remaining); return; }
    int gap=remaining>=4 ? 2 : 1;
    editorDrawSpaces(ab,gap);
    remaining-=gap;
    const char *full=binding->command ? commandHelp[binding->command].description : "Markdown formatting";
    const char *description=remaining >= (int)strlen(full) ? full : binding->shortDescription;
    editorDrawHelpCell(ab,description,remaining);
}

static void editorDrawWhichKeyHintHeader(abuf *ab) {
    char key[2]={(char)E.keys.prefix,'\0'};
    const char *prefix=E.keys.prefix==PREFIX_MARKDOWN ? "Space › m" : E.keys.prefix==' ' ? "Space" : key;
    const char *cancel="Esc  Cancel";
    int margin=2, columns=G.screencols-2*margin;
    editorDrawSpaces(ab,margin);
    abAppend(ab,MOCHA_LAVENDER "\x1b[1m",sizeof(MOCHA_LAVENDER "\x1b[1m")-1);
    int used=editorDrawLabel(ab,prefix,columns);
    abAppend(ab,"\x1b[22m",5);
    if (columns-used>(int)strlen(cancel)) {
        editorDrawSpaces(ab,columns-used-(int)strlen(cancel));
        abAppend(ab,MOCHA_SUBTEXT,sizeof(MOCHA_SUBTEXT)-1);
        abAppend(ab,cancel,strlen(cancel));
    }
}

static void editorDrawWhichKeyLine(abuf *ab, whichKeyLayout layout, int row) {
    if (editorHelpActive()) {
        editorDrawHelpTableLine(ab,layout,row);
        return;
    }
    if (layout.header && row==0) {
        editorDrawWhichKeyHintHeader(ab);
        return;
    }
    size_t first=layout.page*layout.capacity+(size_t)(row-layout.header)*(size_t)layout.columns;
    size_t count=editorWhichKeyCount();
    for (int col = 0; col < layout.columns && first + (size_t)col < count; col++) {
        editorDrawWhichKeyItem(ab, first + (size_t)col, layout.width);
    }
}

static void editorDrawWhichKeyCompact(abuf *ab) {
    editorDrawWhichKeyLine(ab, editorWhichKeyLayout(1), 0);
}

static void editorInvalidateWhichKeyRows(void){
    int rows=editorWhichKeyRows();
    for(int i=G.screenrows+1-rows;i<=G.screenrows;i++)if(i>=1&&(size_t)i<renderRowCount)renderRows[i].len=0;
}
static void editorDrawWhichKey(abuf *ab) {
    int rows = editorWhichKeyRows();
    if (!rows) return;
    int first = G.screenrows + 2 - rows;
    whichKeyLayout layout = editorWhichKeyLayout(rows);
    for (int i = 0; i < rows; i++) {
        editorPosition(ab, first + i, 1);
        abAppend(ab,MOCHA_HELP_BG MOCHA_TEXT "\x1b[2K",sizeof(MOCHA_HELP_BG MOCHA_TEXT "\x1b[2K")-1);
        editorDrawWhichKeyLine(ab, layout, i);
    }
    abAppend(ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
}

static void editorDrawMessageBar(struct abuf *ab) {
    const char *style = bufferCount ? MOCHA_MANTLE_BG MOCHA_SUBTEXT : MOCHA_BASE_BG MOCHA_SUBTEXT;
    if (editorWhichKeyActive() && !editorWhichKeyRows()) style = MOCHA_HELP_BG MOCHA_SUBTEXT;
    abAppend(ab,style,strlen(style));
    abAppend(ab, "\x1b[K", 3);
    if (E.mode == MODE_SEARCH) {
        abAppend(ab, MOCHA_YELLOW "/", sizeof(MOCHA_YELLOW "/") - 1);
        if (E.hexView && E.hexSearch[0] == '/' && G.screencols >= 2) abAppend(ab, "/", 1);
        abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
        int columns;
        int offset = editorSearchOffset(&columns);
        editorDrawLabel(ab, (E.hexView ? E.hexSearch : E.search) + offset, columns);
    } else if (E.mode == MODE_COMMAND) {
        const char *prompt = E.markdownLinkPrompt ? MOCHA_MAUVE "URL " MOCHA_TEXT : MOCHA_MAUVE ":" MOCHA_TEXT;
        abAppend(ab, prompt, strlen(prompt));
        int columns;
        int offset = editorCommandOffset(&columns);
        editorDrawLabel(ab, E.command + offset, columns);
    } else if(editorHelpActive() && editorWhichKeyRows()) {
        whichKeyLayout l=editorWhichKeyLayout(editorWhichKeyRows());char msg[128];
        snprintf(msg,sizeof(msg)," %s %zu/%zu | j/k or PgUp/PgDn: page | Esc/q: close",E.keys.phase == KEY_HELP_SHORTCUTS?"KEYS":"COMMANDS",l.page+1,l.pages);
        editorDrawLabel(ab,msg,G.screencols);
    } else if (editorWhichKeyActive() && !editorWhichKeyRows()) {
        editorDrawWhichKeyCompact(ab);
    } else if (time(NULL) - E.statusmsg_time < 5) {
        editorDrawLabel(ab, E.statusmsg, G.screencols);
    } else if (editorFilePreviewActive()) {
        const char *hint = E.fileImageInfoFocus ? " Arrows / PgUp / PgDn Scroll   Ctrl+g Focus   i Details   s HEX" :
            !E.fileImageInfoHidden && !editorFileImageInfoWidth() ? " + / - Zoom   Widen window for details" :
            " + / - Zoom   Arrows Pan   i Details   s HEX   Ctrl+g Focus";
        editorDrawLabel(ab, hint, G.screencols);
    } else if (editorHtmlRendered()) {
        editorDrawLabel(ab,E.mode==MODE_INSERT ? " Editing HTML source on the current line" :
            " i Edit line   s Source   PgUp/PgDn Scroll",G.screencols);
    } else if (E.mode==MODE_NORMAL && E.syntaxLanguage==SYNTAX_MARKDOWN) {
        editorDrawLabel(ab,E.mdSourceView?" s Markdown preview":" s Markdown source",G.screencols);
    } else if (E.mode==MODE_NORMAL && E.hexView && E.fileImage && !E.fileImage->failed && !E.dirty && !E.hexEditing) {
        editorDrawLabel(ab," s Image preview",G.screencols);
    }
    abAppend(ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
}

static int editorHexMatches(size_t pos) {
    unsigned char data[sizeof(E.hexPattern)];
    return E.hexPatternLen && pos <= E.hexLen && E.hexPatternLen <= E.hexLen - pos &&
           editorHexRead(pos,data,E.hexPatternLen)==0 && memcmp(data,E.hexPattern,E.hexPatternLen)==0;
}

/* Share one logical read between the hex digits, preview and search coloring.
   The extra bytes cover patterns and UTF-8 sequences spanning row boundaries. */
typedef struct hexRenderBytes {
    size_t first, end;
    int valid;
    unsigned char data[16 + 2 * sizeof(E.hexPattern)];
} hexRenderBytes;

static void editorHexRenderRead(hexRenderBytes *bytes, size_t base, int cols, int utf8) {
    size_t extra = E.hexPatternLen ? E.hexPatternLen - 1 : 0;
    if (utf8 && extra < 3) extra = 3;
    size_t count = E.hexLen - base < (size_t)cols ? E.hexLen - base : (size_t)cols;
    size_t after = E.hexLen - base - count;
    if (after > extra) after = extra;
    bytes->first = base > extra ? base - extra : 0;
    bytes->end = base + count + after;
    bytes->valid = !count || editorHexRead(bytes->first, bytes->data, bytes->end - bytes->first) == 0;
}

static void editorHexMatchStyles(const hexRenderBytes *bytes, size_t base, int cols, unsigned char styles[16]) {
    if (!E.hexPatternLen || base >= E.hexLen || !bytes->valid) return;
    size_t count = E.hexLen - base < (size_t)cols ? E.hexLen - base : (size_t)cols;
    size_t back = E.hexPatternLen - 1;
    size_t first = base > back ? base - back : 0;
    for (size_t pos = first; pos < base + count; pos++) {
        if (E.hexPatternLen > bytes->end - pos ||
            memcmp(bytes->data + (pos - bytes->first), E.hexPattern, E.hexPatternLen)) continue;
        size_t lo = pos > base ? pos : base;
        size_t end = pos + E.hexPatternLen;
        size_t hi = end < base + count ? end : base + count;
        unsigned char style = pos == E.hexPos ? 2 : 1;
        for (size_t i = lo; i < hi; i++) if (styles[i - base] < style) styles[i - base] = style;
    }
}

static int editorHexDecodeAt(const hexRenderBytes *bytes, size_t pos, int *cp) {
    if (!bytes->valid || pos >= bytes->end) { *cp = -1; return 0; }
    size_t remain = bytes->end - pos;
    return utf8Decode((const char *)bytes->data + (pos - bytes->first), remain > 4 ? 4 : (int)remain, cp);
}

static int editorHexContinuation(const hexRenderBytes *bytes, size_t pos) {
    if (!bytes->valid || (bytes->data[pos - bytes->first] & 0xc0) != 0x80) return 0;
    for (size_t back = 1; back <= 3 && back <= pos - bytes->first; back++) {
        int c = bytes->data[pos - back - bytes->first];
        if ((c & 0xc0) == 0x80) continue;
        int cp;
        int n = editorHexDecodeAt(bytes, pos - back, &cp);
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

static void editorDrawHexAscii(abuf *ab, const hexRenderBytes *bytes, size_t base, int cols,
                               const unsigned char styles[16], const char *bg) {
    const char *lastColor = NULL;
    for (int j = 0; j < cols; j++) {
        size_t pos = base + (size_t)j;
        int c = pos < E.hexLen && bytes->valid ? bytes->data[pos - bytes->first] : -1;
        char display = pos >= E.hexLen ? ' ' : c<0?'?':c >= 32 && c <= 126 ? (char)c : '.';
        editorHexPreviewStyle(ab, base, j, 1, styles, MOCHA_SUBTEXT, bg, &lastColor);
        abAppend(ab, &display, 1);
    }
    abAppend(ab, bg, strlen(bg));
}

static void editorDrawHexPreview(abuf *ab, const hexRenderBytes *bytes, size_t base, int cols,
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
        int n = editorHexDecodeAt(bytes, pos, &cp);
        int width = cp < 0 ? -1 : utf8Width(cp);
        if (cp == 0x2028 || cp == 0x2029) width = -1;
        if (cp >= 0 && width > 0 && width <= n && n <= cols - j) {
            editorHexPreviewStyle(ab, base, j, n, styles, n == 1 ? MOCHA_SUBTEXT : MOCHA_PEACH, bg, &lastColor);
            abAppend(ab, (const char *)bytes->data + (pos - bytes->first), (size_t)n);
            for (int k = width; k < n; k++) {
                editorHexPreviewStyle(ab, base, j + k, 1, styles, MOCHA_SUBTEXT, bg, &lastColor);
                abAppend(ab, " ", 1);
            }
            j += n;
        } else {
            const char *fg = cp < 0 && !editorHexContinuation(bytes, pos) ? MOCHA_RED : MOCHA_OVERLAY;
            editorHexPreviewStyle(ab, base, j, 1, styles, fg, bg, &lastColor);
            abAppend(ab, E.hexPaged&&E.hexPaged->failed?"?":".", 1);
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

/* --- HEX rendering: consumes the storage interface. --- */
static void editorDrawHexRows(abuf *ab) {
    (void)editorHexStorageValidate();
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
        hexRenderBytes bytes;
        editorHexRenderRead(&bytes, base, cols, preview && E.hexUtf8Preview);
        editorHexMatchStyles(&bytes, base, cols, styles);
        int active=E.hexPos/(size_t)cols==E.hexTop+(size_t)y;
        const char *bg=active ? MOCHA_SURFACE_BG : MOCHA_BASE_BG;
        abAppend(row, bg, strlen(bg));
        abAppend(row, "\x1b[K", 3);
        if (prefix) {
            char addr[32];
            snprintf(addr, sizeof(addr), "%0*zX  ", editorHexAddressWidth(), base);
            editorDrawPositionLabelColor(row,active);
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
                int c = bytes.valid ? bytes.data[base + (size_t)j - bytes.first] : -1;
                if(c<0)memcpy(value,"??",2);
                else {value[0]="0123456789ABCDEF"[c>>4];value[1]="0123456789ABCDEF"[c&15];}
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
            if (E.hexUtf8Preview) editorDrawHexPreview(row, &bytes, base, cols, styles, bg);
            else editorDrawHexAscii(row, &bytes, base, cols, styles, bg);
            abAppend(row, MOCHA_OVERLAY "|", sizeof(MOCHA_OVERLAY "|") - 1);
        }
        editorRenderRow(ab, y + 2, row);
    }
}

typedef struct fileImageField {
    const char *label, *value; /* a NULL value renders a section heading */
} fileImageField;

static void editorImageInfoRow(abuf *ab, int row, int width) {
    editorPosition(ab, row, G.screencols - width + 1);
    const char *bg = row == 2 ? MOCHA_OUTLINE_HEAD_BG : MOCHA_MANTLE_BG;
    abAppend(ab, bg, strlen(bg));
    abAppend(ab, MOCHA_OUTLINE_EDGE, sizeof(MOCHA_OUTLINE_EDGE) - 1);
    int divider = row == editorTerminalDividerRow();
    editorMarkdownGlyph(ab, divider ? "┤" : "│", divider ? "+" : "|");
    abAppend(ab, " ", 1);
}

/* Measure and draw with the same UTF-8 cell boundaries so scroll positions
   stay correct when the pane is resized or a path contains wide characters. */
static int editorImageInfoFields(abuf *ab, const fileImageField *fields, size_t count,
                                 int width, int first, int rows) {
    int y = 0, labelColumns = width >= 32 ? 12 : 10;
    for (size_t i = 0; i < count; i++) {
        const char *label = fields[i].label;
        const char *value = fields[i].value;
        if (!value) {
            if (ab && y >= first && y - first < rows) {
                editorImageInfoRow(ab, y - first + 3, width);
                abAppend(ab, MOCHA_LAVENDER, sizeof(MOCHA_LAVENDER) - 1);
                editorDrawHelpCell(ab, label, width - 2);
            }
            y++;
            continue;
        }
        int length = (int)strlen(value), valueWidth = width - 2 - (label ? labelColumns + 1 : 0);
        for (int start = 0; start < length; y++) {
            int end = start, used = 0;
            while (end < length && used < valueWidth) {
                int cells, cp;
                int bytes = utf8Unit(value + end, length - end, used, &cells, &cp);
                if (used + cells > valueWidth) break;
                used += cells;
                end += bytes;
            }
            if (label && end < length) {
                int space = end;
                while (space > start && value[space] != ' ') space--;
                if (space > start) end = space;
            }
            if (ab && y >= first && y - first < rows) {
                editorImageInfoRow(ab, y - first + 3, width);
                if (label) {
                    abAppend(ab, MOCHA_SUBTEXT, sizeof(MOCHA_SUBTEXT) - 1);
                    editorDrawHelpCell(ab, start ? "" : label, labelColumns);
                    abAppend(ab, " ", 1);
                }
                abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
                int drawn = editorDrawLabelBytes(ab, value + start, end - start, valueWidth);
                editorDrawSpaces(ab, valueWidth - drawn);
            }
            start = end;
            if (label) while (start < length && value[start] == ' ') start++;
        }
    }
    return y;
}

static unsigned editorImageGcd(unsigned a, unsigned b) {
    while (b) {
        unsigned remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

static void editorDrawFileImageInfo(abuf *ab, int width) {
    int rows = editorOutlineRows() - 1;
    if (rows < 0) return;
    const markdownImage *image = E.fileImage;
    const imageMetadata *metadata = &image->metadata;
    const imageFileDetails *details = &E.fileImageDetails;
    char format[48], dimensions[42], aspect[32], megapixels[24], color[48], density[42] = "";
    char preview[42] = "", size[64], modified[32] = "", camera[114], iso[16] = "";
    char aperture[24] = "", exposure[32] = "", focalLength[24] = "";
    unsigned divisor = editorImageGcd(metadata->width, metadata->height);
    snprintf(format, sizeof(format), "%s%s%s", editorFileImageFormat(),
             details->scan ? " / " : "", details->scan ? details->scan : "");
    snprintf(dimensions, sizeof(dimensions), "%u x %u px", metadata->width, metadata->height);
    snprintf(aspect, sizeof(aspect), "%u:%u", metadata->width / divisor, metadata->height / divisor);
    snprintf(megapixels, sizeof(megapixels), "%.2f MP", metadata->width * (double)metadata->height / 1000000);
    snprintf(color, sizeof(color), "%s, %u-bit", metadata->colorModel ? metadata->colorModel : "Unknown", metadata->depth);
    if (details->dpiX && details->dpiY) {
        if (details->dpiX == details->dpiY) snprintf(density, sizeof(density), "%u dpi", details->dpiX);
        else snprintf(density, sizeof(density), "%u x %u dpi", details->dpiX, details->dpiY);
    }
    if (metadata->width != image->width || metadata->height != image->height)
        snprintf(preview, sizeof(preview), "%u x %u px", image->width, image->height);
    snprintf(size, sizeof(size), "%ju bytes", (uintmax_t)image->file.st_size);
    time_t seconds = image->file.st_mtime;
    struct tm local;
    if (localtime_r(&seconds, &local) && !strftime(modified, sizeof(modified), "%Y-%m-%d %H:%M:%S", &local))
        modified[0] = '\0';

    const char *make = details->make;
    if (*make && !strncasecmp(details->model, make, strlen(make))) make = "";
    snprintf(camera, sizeof(camera), "%s%s%s", make, *make && *details->model ? " " : "", details->model);
    static const char *const orientation[] = {
        "", "Normal", "Mirror horizontally", "Rotate 180°", "Mirror vertically",
        "Transpose", "Rotate 90° CW", "Transverse", "Rotate 90° CCW"
    };
    const char *rotation = orientation[details->orientation];
    if (details->iso) snprintf(iso, sizeof(iso), "%u", details->iso);
    if (details->aperture) snprintf(aperture, sizeof(aperture), "f/%.3g", details->aperture);
    if (details->shutterNumerator && details->shutterDenominator) {
        unsigned n = details->shutterNumerator, d = details->shutterDenominator;
        if (n < d) {
            unsigned ratio = editorImageGcd(n, d);
            snprintf(exposure, sizeof(exposure), "%u/%u s", n / ratio, d / ratio);
        } else snprintf(exposure, sizeof(exposure), "%.6g s", (double)n / d);
    }
    if (details->focalLength) snprintf(focalLength, sizeof(focalLength), "%.4g mm", details->focalLength);
    int capture = *camera || *details->captured || *rotation || *exposure || *aperture || *iso || *focalLength;
    const fileImageField fields[] = {
        {"Pixels", dimensions}, {"Aspect", aspect}, {"Megapixels", megapixels},
        {"Format", format}, {"Color", color}, {"DPI", density},
        {"Alpha", details->transparency ? details->transparency : ""}, {"Preview", preview},
        {"CAMERA", capture ? NULL : ""}, {"Camera", camera}, {"Captured", details->captured},
        {"EXIF orient.", rotation}, {"Shutter", exposure}, {"Aperture", aperture},
        {"ISO", iso}, {"Focal length", focalLength},
        {"FILE", NULL}, {"Size", size}, {"Modified", modified}, {"Path", NULL}, {NULL, image->path}
    };
    size_t count = sizeof(fields) / sizeof(*fields);
    int total = editorImageInfoFields(NULL, fields, count, width, 0, 0);
    E.fileImageInfoMaxTop = total > rows ? total - rows : 0;
    if (E.fileImageInfoTop > E.fileImageInfoMaxTop) E.fileImageInfoTop = E.fileImageInfoMaxTop;
    int top = E.fileImageInfoTop;
    editorImageInfoRow(ab, 2, width);
    const char *title = E.fileImageInfoFocus ? MOCHA_SKY : MOCHA_LAVENDER;
    abAppend(ab, title, strlen(title));
    char heading[48];
    snprintf(heading, sizeof(heading), "%s%s%s", E.fileImageInfoFocus ? "DETAILS [KEY]" : "IMAGE DETAILS",
             top ? " ↑" : "", top < E.fileImageInfoMaxTop ? " ↓" : "");
    editorDrawHelpCell(ab, heading, width - 2);
    editorImageInfoFields(ab, fields, count, width, top, rows);
    for (int y = total - top; y < rows; y++) {
        editorImageInfoRow(ab, y + 3, width);
        editorDrawSpaces(ab, width - 2);
    }
    abAppend(ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
    E.fileImageInfoDirty = 0;
}

static void editorRefreshHex(abuf *ab) {
    static char clock[16], battery[16], power[24];
    static unsigned resourceRevision;
    static int direction, messageVisible, oldWhichKey;
    static int oldPreview;
    int preview = editorFilePreviewActive();
    if (oldPreview != preview) screenChanged = 1;
    int whichKey = editorWhichKeyActive();
    static size_t oldPage;
    int whichChanged = whichKey != oldWhichKey || (whichKey && oldPage!=E.keys.page);
    int visible = time(NULL) - E.statusmsg_time < 5;
    if (!screenChanged && !gitView.statusDirty && !E.hexChanged && !(preview && E.fileImageInfoDirty) && !whichChanged && !editorTabNeedsDraw() && !imageDrawPending &&
        !(terminal.paneRows && terminal.dirty) && resourceRevision == G.resourceRevision &&
        visible == messageVisible && direction == G.powerDirection && !strcmp(clock, G.clockText) &&
        !strcmp(battery, G.batteryText) && !strcmp(power, G.powerText)) return;
    if (!preview) { editorClearImages(); editorHexScroll(); }
    abAppend(ab, "\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE, sizeof("\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE) - 1);
    if (screenChanged && !preview) abAppend(ab, "\x1b[2J", 4);
    if (screenChanged || editorTabNeedsDraw()) editorDrawTabline(ab);
    if (screenChanged) editorRenderInvalidate();
    int overlayRows = editorWhichKeyRows();
    if (preview) {
        if (screenChanged || (whichChanged && !whichKey)) {
            const char blank[] = MOCHA_EDITOR_STYLE "\x1b[2K";
            for (int y = 0; y < G.screenrows; y++) {
                editorPosition(ab, y + 2, 1);
                abAppend(ab, blank, sizeof(blank) - 1);
            }
        }
        int width = editorFileImageInfoWidth();
        if (width && (screenChanged || whichChanged || E.fileImageInfoDirty)) editorDrawFileImageInfo(ab, width);
        else if (!width) E.fileImageInfoDirty = 0;
    } else if (screenChanged || E.hexChanged || (whichChanged && !whichKey)) editorDrawHexRows(ab);
    if (whichKey && (whichChanged || screenChanged || E.hexChanged)) { editorDrawWhichKey(ab); editorRenderInvalidate(); }
    editorPosition(ab, editorStatusScreenRow(), 1);
    editorDrawStatusBar(ab);
    editorPosition(ab, editorMessageScreenRow(), 1);
    editorDrawMessageBar(ab);
    if (preview) editorDrawImages(ab, overlayRows, screenChanged);
    editorDrawTerminal(ab,screenChanged);
    if (editorTerminalFocused()) {
        editorDrawTerminalCursor(ab);
    } else if (E.mode == MODE_SEARCH) {
        int columns;
        editorSearchOffset(&columns);
        int col = 2 + columns + (E.hexSearch[0] == '/');
        editorPosition(ab, editorMessageScreenRow(), col > G.screencols ? G.screencols : col);
    } else if (E.mode == MODE_COMMAND) {
        int columns;
        editorCommandOffset(&columns);
        int col = (E.markdownLinkPrompt ? 5 : 2) + columns;
        editorPosition(ab, editorMessageScreenRow(), col > G.screencols ? G.screencols : col);
    } else if (!preview) {
        size_t cols = (size_t)editorHexColumns();
        int col = editorHexPrefix() + (int)(E.hexPos % cols) * 3 + 1 + (E.hexNibble >= 0);
        editorPosition(ab, (int)(E.hexPos / cols - E.hexTop) + 3, col > G.screencols ? G.screencols : col);
    }
    if (!editorTerminalFocused() && (E.hexEditing || E.mode == MODE_COMMAND || E.mode == MODE_SEARCH)) {
        abAppend(ab, "\x1b[6 q\x1b[?25h", sizeof("\x1b[6 q\x1b[?25h") - 1);
    }
    abAppend(ab, "\x1b[?2026l", sizeof("\x1b[?2026l") - 1);
    writeAll(ab->b, ab->len);
    screenChanged = E.hexChanged = 0;
    oldPreview = preview;
    snprintf(clock, sizeof(clock), "%s", G.clockText);
    snprintf(battery, sizeof(battery), "%s", G.batteryText);
    snprintf(power, sizeof(power), "%s", G.powerText);
    resourceRevision = G.resourceRevision;
    direction = G.powerDirection; messageVisible = visible; oldWhichKey = whichKey;oldPage=E.keys.page;
}

typedef struct htmlEditView {
    int first, after, raw, count;
    size_t prefixEnd, suffixStart;
    int prefix, suffix;
} htmlEditView;

typedef struct htmlViewLine {
    const htmlPreviewLine *line;
    size_t first, end;
} htmlViewLine;

static int editorHtmlRevealedRow(void) {
    return E.mode==MODE_INSERT || E.mode==MODE_SEARCH ? E.cy : -1;
}

static htmlEditView editorHtmlEditView(const htmlPreview *page, int source) {
    int count=page?(int)page->count:0;
    htmlEditView view={.first=count,.after=count,.raw=-1,.count=count};
    if (source<0) return view;
    int low=0, high=count;
    while (low<high) {
        int mid=low+(high-low)/2;
        if (page->lines[mid].lastSource<source) low=mid+1;
        else high=mid;
    }
    view.first=view.after=low;
    while (view.after<count && page->lines[view.after].firstSource<=source) view.after++;
    if (view.first<view.after) {
        const htmlPreviewLine *first=&page->lines[view.first];
        const htmlPreviewLine *last=&page->lines[view.after-1];
        view.prefixEnd=first->first;
        while (view.prefixEnd<first->end && (int)page->cells[view.prefixEnd].source.row<source)
            view.prefixEnd++;
        view.suffixStart=last->end;
        while (view.suffixStart>last->first && (int)page->cells[view.suffixStart-1].source.row>source)
            view.suffixStart--;
        view.prefix=view.prefixEnd>first->first;
        view.suffix=view.suffixStart<last->end;
    }
    view.raw=view.first+view.prefix;
    view.count=count-(view.after-view.first)+view.prefix+1+view.suffix;
    return view;
}

static htmlViewLine editorHtmlViewLine(const htmlPreview *page, htmlEditView view, int row) {
    if (!page || row<0 || row>=view.count || row==view.raw) return (htmlViewLine){0};
    if (view.raw>=0 && row>=view.first) {
        if (row<view.raw) {
            const htmlPreviewLine *first=&page->lines[view.first];
            return (htmlViewLine){first,first->first,view.prefixEnd};
        }
        if (view.suffix && row==view.raw+1) {
            const htmlPreviewLine *last=&page->lines[view.after-1];
            return (htmlViewLine){last,view.suffixStart,last->end};
        }
        row=view.after+row-view.raw-1-view.suffix;
    }
    const htmlPreviewLine *line=&page->lines[row];
    return (htmlViewLine){line,line->first,line->end};
}

static size_t editorHtmlCaretCell(const htmlPreview *page, TSPoint source) {
    size_t low=0, high=page?page->cellCount:0;
    while (low<high) {
        size_t mid=low+(high-low)/2;
        if (editorMarkdownPointBefore(page->cells[mid].source,source)) low=mid+1;
        else high=mid;
    }
    if (low && (low==page->cellCount || (page->cells[low].source.row!=source.row ||
        page->cells[low].source.column!=source.column)) && page->cells[low-1].source.row==source.row)
        low--;
    if (page && low && low==page->cellCount) low--;
    return low;
}

static int editorHtmlCellRow(const htmlPreview *page, size_t cell) {
    int low=0, high=page?(int)page->count:0;
    while (low<high) {
        int mid=low+(high-low)/2;
        if (page->lines[mid].end<=cell) low=mid+1;
        else high=mid;
    }
    return low;
}

static void editorHtmlSelectCell(const htmlPreview *page, size_t index) {
    if (!page || index>=page->cellCount || !E.numrows) return;
    TSPoint point=page->cells[index].source;
    int y=terminalClamp((int)point.row,0,E.numrows-1);
    erow *row=&E.row[y];
    E.cy=y;
    E.cx=editorRowBoundary(row,terminalClamp((int)point.column,0,row->size));
}

static int editorHtmlSelectLine(const htmlPreview *page, htmlViewLine line, int column) {
    if (!line.line || line.first==line.end) return 0;
    int offset=line.line->leading-page->cells[line.first].column;
    size_t cell=line.first;
    while (cell+1<line.end && offset+page->cells[cell+1].column<=column) cell++;
    editorHtmlSelectCell(page,cell);
    return 1;
}

static void editorHtmlPaintLine(abuf *row, const htmlPreview *page, htmlViewLine line) {
    if (!line.line) return;
    const htmlPreviewLine *source=line.line;
    size_t from=0, to=source->paint.len;
    if (line.first!=source->first) {
        editorDrawSpaces(row,source->leading);
        from=source->prefix+page->cells[line.first].byte;
    }
    if (line.end!=source->end) to=source->prefix+page->cells[line.end].byte;
    abAppend(row,source->paint.b ? source->paint.b+from : NULL,to-from);
    if (line.end!=source->end) abAppend(row,MOCHA_EDITOR_STYLE,sizeof(MOCHA_EDITOR_STYLE)-1);
}

static void editorRefreshHtml(abuf *ab) {
    static int oldTop=-1, oldOverlay=-1, oldMode=-1, oldFocus=-1, oldRaw=-1, oldCaret=-1, oldColumn=-1, oldColoff=-1;
    static int oldWhich, oldNew, oldPowerDirection;
    static size_t oldPage, oldSize, oldLineCount;
    static uint64_t oldRevision;
    static unsigned oldResource;
    static char oldClock[sizeof(G.clockText)];
    static char oldBattery[sizeof(G.batteryText)], oldPower[sizeof(G.powerText)];
    static char oldMessage[sizeof(E.command)];
    static const char *oldEncoding = "";
    editorScroll();
    int raw=editorHtmlRevealedRow();
    if (raw>=0) editorUpdateSyntax();
    else editorSyntaxParse();
    int which=editorWhichKeyActive(), overlay=editorWhichKeyRows(), rows=G.screenrows-overlay, focus=editorTerminalFocused();
    int rebuilt=0;
    if (E.syntaxTree && !E.syntaxLimited) {
        htmlPreview *cached=E.htmlPreview;
        if (!cached || cached->width!=G.screencols || cached->sourceRows!=E.numrows ||
            (cached->revision!=E.mdRevision && (E.mode!=MODE_INSERT || editorNowMs()>=E.htmlRenderAt))) {
            editorBuildHtmlPreview(G.screencols);
            rebuilt=1;
        }
    }
    htmlPreview *page=E.htmlPreview;
    if (page && page->cellCount && !E.htmlPositioned) {
        E.htmlPositioned=1;
        if (E.mode==MODE_NORMAL) {
            size_t cell=editorHtmlCaretCell(page,(TSPoint){(uint32_t)E.cy,(uint32_t)E.cx});
            editorHtmlSelectCell(page,cell);
        }
    }
    htmlEditView view=editorHtmlEditView(page,raw);
    int caret=view.raw, column=0;
    if (raw>=0 && raw<E.numrows)
        column=editorRowCxToRx(&E.row[raw],E.cx)-E.coloff;
    else if (raw<0 && page && page->cellCount) {
        size_t cell=editorHtmlCaretCell(page,(TSPoint){(uint32_t)E.cy,(uint32_t)E.cx});
        caret=editorHtmlCellRow(page,cell);
        if (caret<(int)page->count) column=page->lines[caret].leading+page->cells[cell].column;
    }
    int top=view.count>rows?view.count-rows:0;
    if (page && rows > 0) {
        if (E.searchCenterPending && E.cy == E.matchY && caret >= 0)
            E.htmlPreviewTop = caret - rows / 2;
        E.searchCenterPending = 0;
    }
    if (caret>=0) {
        if (caret<E.htmlPreviewTop) E.htmlPreviewTop=caret;
        if (caret>=E.htmlPreviewTop+rows) E.htmlPreviewTop=caret-rows+1;
    }
    E.htmlPreviewTop=terminalClamp(E.htmlPreviewTop,0,top);
    int repaint=screenChanged || rebuilt || oldTop!=E.htmlPreviewTop || oldOverlay!=overlay || oldRaw!=raw;
    int modeChanged=oldMode!=(int)E.mode;
    int helpChanged=which!=oldWhich || overlay!=oldOverlay || E.keys.page!=oldPage;
    const char *message=E.mode==MODE_SEARCH ? E.search : E.mode==MODE_COMMAND ? E.command :
        (time(NULL)-E.statusmsg_time<5 ? E.statusmsg : "");
    int messageChanged=screenChanged || modeChanged || helpChanged || strcmp(oldMessage,message);
    const char *encoding=editorEncodingName();
    size_t lineCount=page ? page->count : 0;
    int statusChanged=screenChanged || gitView.statusDirty || modeChanged || oldTop!=E.htmlPreviewTop || oldLineCount!=lineCount ||
        oldSize!=E.textBytes || oldNew!=E.newfile || strcmp(oldEncoding,encoding) ||
        oldResource!=G.resourceRevision || strcmp(oldClock,G.clockText) || strcmp(oldBattery,G.batteryText) ||
        strcmp(oldPower,G.powerText) || oldPowerDirection!=G.powerDirection;
    int rawChanged=raw>=0 && (oldRevision!=E.mdRevision || oldColoff!=E.coloff ||
        (E.mode==MODE_SEARCH && (messageChanged || E.searchChanged)) ||
        (E.paintDirtyValid && raw>=E.paintDirtyFrom && raw<E.paintDirtyTo));
    if (!repaint && !rawChanged && !messageChanged && !statusChanged && !editorTabNeedsDraw() &&
        !(terminal.paneRows && terminal.dirty) && oldCaret==caret && oldColumn==column && oldFocus==focus) return;
    abAppend(ab,"\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE,sizeof("\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE)-1);
    if (screenChanged) { editorClearImages(); abAppend(ab,"\x1b[2J",4); editorRenderInvalidate(); }
    if (screenChanged || editorTabNeedsDraw()) editorDrawTabline(ab);
    if (repaint || rawChanged) {
        int start=repaint?0:view.raw-E.htmlPreviewTop;
        int end=repaint?rows:start+1;
        for (int y=start;y<end && y>=0 && y<rows;y++) {
            abuf *row=&renderScratch;
            row->len=0;
            int index=E.htmlPreviewTop+y;
            abAppend(row,MOCHA_EDITOR_STYLE,sizeof(MOCHA_EDITOR_STYLE)-1);
            if (index==view.raw) abAppend(row,MOCHA_SURFACE_BG,sizeof(MOCHA_SURFACE_BG)-1);
            abAppend(row,"\x1b[2K",4);
            if (index==view.raw) {
                if (raw<E.numrows) {
                    mdDrawColumns=G.screencols;
                    editorDrawRow(row,&E.row[raw],1);
                    mdDrawColumns=0;
                }
            } else if (page && index<view.count) {
                editorHtmlPaintLine(row,page,editorHtmlViewLine(page,view,index));
            } else if (!y) {
                const char *notice=!page?" Rendering HTML..." : page->limited?" HTML preview truncated":" No visible content";
                editorDrawLabel(row,notice,G.screencols);
            } else if (page && page->limited && index==view.count) {
                editorDrawLabel(row," Preview truncated",G.screencols);
            }
            editorRenderRow(ab,y+1,row);
        }
    }
    if (overlay && (repaint || helpChanged)) { editorDrawWhichKey(ab); editorInvalidateWhichKeyRows(); }
    if (statusChanged) {
        editorPosition(ab,editorStatusScreenRow(),1);
        editorDrawStatusBar(ab);
    }
    if (messageChanged) {
        editorPosition(ab,editorMessageScreenRow(),1);
        editorDrawMessageBar(ab);
    }
    editorDrawTerminal(ab,screenChanged);
    if (focus) editorDrawTerminalCursor(ab);
    else if (E.mode==MODE_COMMAND || E.mode==MODE_SEARCH) {
        int columns;
        if (E.mode==MODE_COMMAND) editorCommandOffset(&columns);
        else editorSearchOffset(&columns);
        editorPosition(ab,editorMessageScreenRow(),terminalClamp(columns+2,1,G.screencols));
        abAppend(ab,"\x1b[6 q\x1b[?25h",sizeof("\x1b[6 q\x1b[?25h")-1);
    } else if (caret>=E.htmlPreviewTop && caret-E.htmlPreviewTop<rows) {
        editorPosition(ab,caret-E.htmlPreviewTop+2,terminalClamp(column+1,1,G.screencols));
        if (E.mode==MODE_INSERT) abAppend(ab,"\x1b[6 q\x1b[?25h",sizeof("\x1b[6 q\x1b[?25h")-1);
        else abAppend(ab,"\x1b[2 q\x1b[?25h",sizeof("\x1b[2 q\x1b[?25h")-1);
    }
    abAppend(ab,"\x1b[?2026l",8);
    writeAll(ab->b,ab->len);
    screenChanged=0;
    E.paintDirtyValid=E.searchChanged=0;
    oldTop=E.htmlPreviewTop; oldOverlay=overlay; oldPage=E.keys.page; oldWhich=which;
    oldRaw=raw; oldMode=E.mode; oldFocus=focus; oldResource=G.resourceRevision;
    oldCaret=caret; oldColumn=column; oldRevision=E.mdRevision; oldColoff=E.coloff;
    oldSize=E.textBytes; oldNew=E.newfile; oldLineCount=lineCount; oldEncoding=encoding;
    oldPowerDirection=G.powerDirection;
    snprintf(oldMessage,sizeof(oldMessage),"%s",message);
    memcpy(oldClock,G.clockText,sizeof(oldClock));
    memcpy(oldBattery,G.batteryText,sizeof(oldBattery));
    memcpy(oldPower,G.powerText,sizeof(oldPower));
}

static const struct {
    const char *label, *compact, *icon;
    char key;
    editorCommand command;
} dashboardActions[] = {
    {"Browse files", "Files", "\uF07C", 'f', CMD_FILES},
    {"Open or create file", "Open", "\uF044", 'e', CMD_EDIT},
    {"Terminal", "Shell", "\uF120", 't', CMD_TERMINAL},
    {"Keymaps", "Help", "\uF11C", '?', CMD_KEYS},
    {"Quit", "Quit", "\uF011", 'q', CMD_QUIT}
};

static const char *const dashboardLogo[] = {
    "███████╗██╗  ██╗██╗   ██╗██╗   ██╗██╗███╗   ███╗",
    "██╔════╝██║ ██╔╝╚██╗ ██╔╝██║   ██║██║████╗ ████║",
    "███████╗█████╔╝  ╚████╔╝ ██║   ██║██║██╔████╔██║",
    "╚════██║██╔═██╗   ╚██╔╝  ╚██╗ ██╔╝██║██║╚██╔╝██║",
    "███████║██║  ██╗   ██║    ╚████╔╝ ██║██║ ╚═╝ ██║",
    "╚══════╝╚═╝  ╚═╝   ╚═╝     ╚═══╝  ╚═╝╚═╝     ╚═╝"
};

enum {
    DASHBOARD_ACTIONS = sizeof(dashboardActions) / sizeof(*dashboardActions),
    DASHBOARD_LOGO_ROWS = sizeof(dashboardLogo) / sizeof(*dashboardLogo),
    DASHBOARD_LOGO_WIDTH = 48
};

typedef struct dashboardLayout {
    int top, logoRows, firstAction, actions, step, left, width, directoryRow;
} dashboardLayout;

static dashboardLayout dashboardDrawn;
static int dashboardSelected;

static dashboardLayout editorDashboardLayout(int rows) {
    int wide = G.screencols >= DASHBOARD_LOGO_WIDTH + 4 && rows >= 15 &&
               utf8Width(0x2588) == 1 && utf8Width(0x2550) == 1;
    int logoRows = wide ? DASHBOARD_LOGO_ROWS : 1;
    int width = terminalClamp(G.screencols - 4, 0, 38);
    int actions = width >= 9 ? terminalClamp(rows - logoRows, 0, DASHBOARD_ACTIONS) : 0;
    /* Shrink the whitespace first. Keep the actions accessible on small screens. */
    int step = rows >= logoRows + 2 * DASHBOARD_ACTIONS + 3 ? 2 : 1;
    int listRows = actions ? (actions - 1) * step + 1 : 0;
    int spare = rows - logoRows - listRows;
    int margin = spare >= 2;
    int directory = actions && width >= 14 && spare >= 4;
    int gap = actions ? terminalClamp(spare - margin - 2 * directory, 0, 2) : 0;
    int footer = directory ? terminalClamp(spare - margin - gap, 2, 3) : 0;
    int top = 1 + (spare - gap - footer + 1) / 2;
    int first = top + logoRows + gap;
    return (dashboardLayout){.top=top, .logoRows=logoRows, .firstAction=first,
        .actions=actions, .step=step, .left=(G.screencols-width)/2+1, .width=width,
        .directoryRow=directory ? first + listRows + footer - 1 : 0};
}

static void editorDashboardLogo(abuf *ab, dashboardLayout view) {
    if (view.logoRows == 1) {
        const char *title = G.screencols >= 15 ? "S K Y V I M" : "SkyVim";
        int width = terminalClamp((int)strlen(title), 0, G.screencols);
        editorPosition(ab, view.top, (G.screencols - width) / 2 + 1);
        abAppend(ab, MOCHA_LAVENDER "\x1b[1m", sizeof(MOCHA_LAVENDER "\x1b[1m") - 1);
        editorDrawLabel(ab, title, width);
        abAppend(ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
        return;
    }
    /* A muted copy of the gradient gives the thin strokes a shadow. */
    static const int ink[][3] = {{128, 219, 237}, {196, 164, 250}};
    static const int shadow[][3] = {{80, 116, 151}, {121, 98, 172}};
    for (int y = 0; y < view.logoRows; y++) {
        editorPosition(ab, view.top + y, (G.screencols - DASHBOARD_LOGO_WIDTH) / 2 + 1);
        const char *line = dashboardLogo[y];
        int len = (int)strlen(line);
        for (int at = 0, x = 0; at < len; x++) {
            int cp, bytes = utf8Decode(line + at, len - at, &cp);
            if (cp != ' ') {
                const int (*colors)[3] = cp == 0x2588 ? ink : shadow;
                int rgb[3];
                for (int i = 0; i < 3; i++)
                    rgb[i] = colors[0][i] + (colors[1][i] - colors[0][i]) * x / (DASHBOARD_LOGO_WIDTH - 1);
                char color[32];
                int n = snprintf(color, sizeof(color), "\x1b[38;2;%d;%d;%dm", rgb[0], rgb[1], rgb[2]);
                if (n > 0 && (size_t)n < sizeof(color)) abAppend(ab, color, (size_t)n);
            }
            abAppend(ab, line + at, (size_t)bytes);
            at += bytes;
        }
    }
}

static void editorAbbreviateHome(char *path) {
    char resolvedHome[PATH_MAX];
    const char *home = getenv("HOME");
    if (home && *home) {
        if (realpath(home, resolvedHome)) home = resolvedHome;
        size_t length = strlen(home);
        while (length > 1 && home[length - 1] == '/') length--;
        if (length > 1 && !strncmp(path, home, length) && (!path[length] || path[length] == '/')) {
            memmove(path + 1, path + length, strlen(path + length) + 1);
            path[0] = '~';
        }
    }
}

/* Preserve the last path component when the available columns run out. */
static void editorDrawPath(abuf *ab, const char *label, int width, int centerRow) {
    if (width < 1) return;
    int columns = editorLabelWidth(label, INT_MAX);
    int clipped = columns > width;
    if (clipped) {
        int remaining = (int)strlen(label), skipped = 0;
        while (columns - skipped > width - 1) {
            int cells, cp;
            int bytes = utf8Unit(label, remaining, skipped, &cells, &cp);
            label += bytes;
            remaining -= bytes;
            skipped += cells;
        }
        columns = editorLabelWidth(label, width - 1) + 1;
        if (columns > width) columns = width;
    }
    if (centerRow) editorPosition(ab, centerRow, (G.screencols - columns) / 2 + 1);
    if (clipped) editorMarkdownGlyph(ab, "…", "~");
    editorDrawLabel(ab, label, width - clipped);
}

static void editorDashboardDirectory(abuf *ab, int row, int width) {
    char path[PATH_MAX];
    if (!getcwd(path, sizeof(path))) return;
    editorAbbreviateHome(path);
    abAppend(ab, MOCHA_OVERLAY, sizeof(MOCHA_OVERLAY) - 1);
    editorDrawPath(ab, path, width, row);
}

static void editorDashboardAction(abuf *ab, dashboardLayout view, int i) {
    int row = view.firstAction + i * view.step;
    int selected = i == dashboardSelected;
    int icons = NERD_FILE_ICONS && view.width >= 17;
    int labelColumn = view.left + 2 + (icons ? 3 : 0);
    int keyColumn = view.left + view.width - 1;
    int room = keyColumn - labelColumn - 1;
    const char *label = dashboardActions[i].label;
    if ((int)strlen(label) > room) label = dashboardActions[i].compact;

    editorPosition(ab, row, view.left);
    abAppend(ab, MOCHA_SKY, sizeof(MOCHA_SKY) - 1);
    if (selected) editorMarkdownGlyph(ab, "❯", ">");
    else abAppend(ab, " ", 1);
    if (icons) {
        editorPosition(ab, row, view.left + 2);
        abAppend(ab, dashboardActions[i].icon, strlen(dashboardActions[i].icon));
    }
    editorPosition(ab, row, labelColumn);
    if (selected) abAppend(ab, MOCHA_SKY "\x1b[1m", sizeof(MOCHA_SKY "\x1b[1m") - 1);
    else abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
    editorDrawLabel(ab, label, room);
    editorPosition(ab, row, keyColumn);
    abAppend(ab, "\x1b[22m" MOCHA_MAUVE, sizeof("\x1b[22m" MOCHA_MAUVE) - 1);
    abAppend(ab, &dashboardActions[i].key, 1);
}

static void editorDrawDashboard(abuf *ab, int available) {
    dashboardLayout view = editorDashboardLayout(available);
    dashboardDrawn = view;
    if (dashboardSelected >= view.actions) dashboardSelected = 0;
    editorDashboardLogo(ab, view);
    for (int i = 0; i < view.actions; i++) editorDashboardAction(ab, view, i);
    if (view.directoryRow)
        editorDashboardDirectory(ab, view.directoryRow, terminalClamp(G.screencols - 4, 0, DASHBOARD_LOGO_WIDTH));
}

static void editorDashboardActivate(int action) {
    editorCommand command = dashboardActions[action].command;
    editorRunCommand(command == CMD_EDIT ? CMD_COMMAND : command, NULL);
    if (command == CMD_EDIT)
        E.commandLen = snprintf(E.command, sizeof(E.command), "%s ", commandHelp[CMD_EDIT].key);
}

static int editorDashboardKey(int ch) {
    dashboardLayout view = dashboardDrawn;
    if (E.mode != MODE_NORMAL) return 0;
    if (ch == MOUSE_CLICK) {
        int offset = G.mousey - view.firstAction;
        if (!screenChanged && G.screenrows && view.actions && offset >= 0 && offset % view.step == 0 &&
            offset / view.step < view.actions && G.mousex >= view.left && G.mousex < view.left + view.width)
            editorDashboardActivate(offset / view.step);
        return 1;
    }
    if (ch == 'j' || ch == ARROW_DOWN || ch == 'k' || ch == ARROW_UP) {
        int delta = ch == 'j' || ch == ARROW_DOWN ? 1 : -1;
        if (view.actions) dashboardSelected = terminalClamp(dashboardSelected + delta, 0, view.actions - 1);
        return 1;
    }
    if (ch == '\r' || ch == '\n') {
        if (G.screenrows && view.actions) editorDashboardActivate(dashboardSelected);
        return 1;
    }
    for (int i = 0; i < DASHBOARD_ACTIONS; i++) {
        if (ch == dashboardActions[i].key) {
            editorDashboardActivate(i);
            return 1;
        }
    }
    return 0;
}

static void editorRefreshDashboard(abuf *ab) {
    static int oldOverlay, oldWhich, oldFocus, oldCaret, oldSelected;
    static size_t oldPage;
    int which = editorWhichKeyActive(), overlay = editorWhichKeyRows();
    int repaint = screenChanged || overlay != oldOverlay;
    int focus = editorTerminalFocused(), terminalChanged = terminal.paneRows && terminal.dirty;
    int caret = 0;
    if (E.mode == MODE_COMMAND) {
        int columns;
        editorCommandOffset(&columns);
        caret = terminalClamp(columns + 2, 1, G.screencols);
    }

    abAppend(ab, "\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE,
             sizeof("\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE) - 1);
    size_t start = ab->len;
    if (repaint) {
        editorClearImages();
        abAppend(ab, "\x1b[2J", 4);
        editorRenderInvalidate();
        tabDrawCount = 0;
        /* With no panes, the usual status row is part of the welcome page. */
        int rows = G.screenrows + 1 - overlay;
        if (!overlay && !terminal.paneRows) rows++;
        if (!editorFilesActive()) editorDrawDashboard(ab, rows);
    } else if (dashboardSelected != oldSelected) {
        editorDashboardAction(ab, dashboardDrawn, oldSelected);
        editorDashboardAction(ab, dashboardDrawn, dashboardSelected);
    }
    oldSelected = dashboardSelected;
    if (overlay && (repaint || which != oldWhich || E.keys.page != oldPage)) editorDrawWhichKey(ab);

    renderScratch.len = 0;
    editorDrawMessageBar(&renderScratch);
    editorRenderRow(ab, editorMessageScreenRow() - 1, &renderScratch);
    editorDrawTerminal(ab, repaint);
    if (ab->len != start || focus != oldFocus || caret != oldCaret || terminalChanged) {
        if (focus) editorDrawTerminalCursor(ab);
        else if (caret) {
            editorPosition(ab, editorMessageScreenRow(), caret);
            abAppend(ab, "\x1b[6 q\x1b[?25h", sizeof("\x1b[6 q\x1b[?25h") - 1);
        }
        abAppend(ab, "\x1b[?2026l", 8);
        writeAll(ab->b, ab->len);
    }
    oldOverlay = overlay;
    oldWhich = which;
    oldPage = E.keys.page;
    oldFocus = focus;
    oldCaret = caret;
    screenChanged = 0;
}

static void editorRefreshEditor(void) {
    static abuf ab = {NULL, 0, 0};
    static int oldRowoff = -1, oldColoff = -1;
    static int oldCy = -1, oldRx = -1, oldLast = -1, oldGutter = -1, oldCx = -1;
    static int oldDirty = -1, oldNew = -1, oldSyntax = -1;
    static int oldMode = -1, oldWhichKey, oldWrapTop=-1,oldOutline=-1,oldCursorScreen=-1,oldCursorCol=-1;
    static size_t oldOutlineFirst=SIZE_MAX,oldOutlineSelected=SIZE_MAX;
    static int oldOutlineFocus,oldWhichRows;
    static int oldTerminalFocus;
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
    if (E.hexView) editorLoadFilePreview();
    if (!editorFileImageInfoWidth()) editorFileImageInfoBlur();
    static int oldHtmlRendered;
    int htmlRendered=editorHtmlRendered();
    if (htmlRendered!=oldHtmlRendered) screenChanged=1;
    oldHtmlRendered=htmlRendered;
    editorTerminalResize(editorTerminalLayout());
    ab.len = 0;
    if (G.screenrows == 0 || (E.hexView && !editorFilePreviewActive() && editorHexHeight() == 0)) {
        if (!screenChanged) return;
        editorClearImages();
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
    if(!editorOutlineWidth()&&E.mdOutlineFocus){E.mdOutlineFocus=0;screenChanged=1;}
    if (!bufferCount) { editorRefreshDashboard(&ab); return; }
    if (E.hexView) { editorRefreshHex(&ab); return; }
    if (htmlRendered) { editorRefreshHtml(&ab); return; }
    const char *encoding = editorEncodingName();
    int textChanged = E.syntaxDirty;
    static size_t previousBytes;
    int center=E.searchCenterPending&&E.cy==E.matchY;
    E.searchCenterPending=0;
    if(center)editorPlaceCaret(1);
    editorScroll();
    indentScope oldGuide = E.guide;
    editorUpdateSyntax();
    if (E.syntaxLanguage == SYNTAX_MARKDOWN) {
        /* Revealing a match or switching out of Search can change its wrap. */
        if(center){
            int top=E.rowoff;
            editorPlaceCaret(1);
            if(E.rowoff!=top)editorUpdateSyntax();
        }
        editorScroll();
    }
    editorGuideUpdate(textChanged || screenChanged, editorNowMs());
    int scopeChanged = oldGuide.first != E.guide.first || oldGuide.end != E.guide.end || oldGuide.column != E.guide.column;
    int guideChanged = scopeChanged || oldGuide.elapsed != E.guide.elapsed;
    if (textChanged && E.mode != MODE_SEARCH) {
        /* The search itself persists. Only its old current match loses the
           special background, even if the edit happened on another row. */
        if (E.matchY >= 0 && E.matchY < E.numrows) editorMarkDisplay(E.matchY, 0);
        E.matchY = E.matchX = -1;
    }
    int whichKey = editorWhichKeyActive();
    static size_t oldPage;
    int whichRows=editorWhichKeyRows();
    int whichChanged = whichKey != oldWhichKey || (whichKey && oldPage!=E.keys.page)||oldWhichRows!=whichRows;
    int gutter = editorGutterWidth(), last = editorLastRow();
    int codeSyntax = E.parser && E.syntaxLanguage != SYNTAX_MARKDOWN;
    int localText = E.paintDirtyValid && (codeSyntax ||
        (E.rowoff == oldRowoff && (!E.parser || (E.syntaxTree && !E.syntaxLimited && !E.syntaxPaintDirty))));
    int wrap=editorVisualLayoutActive(), horizontalChanged=oldColoff!=E.coloff;
    int full = screenChanged || oldGutter != gutter || oldLast != last || (textChanged && !localText) || E.searchChanged || (horizontalChanged&&!wrap) || oldRowoff < 0;
    int outlineWidth=editorOutlineWidth(),layout=wrap||outlineWidth;
    size_t outlineFirst=outlineWidth?editorOutlineFirst():0,outlineSelected=outlineWidth?(E.mdOutlineFocus?editorOutlineSelection():editorOutlineCurrent()):SIZE_MAX;
    int outlineRevisionChanged=outlineWidth&&mdDrawnOutlineRevision!=E.mdRevision;
    int outlineChanged=outlineWidth&&(outlineRevisionChanged||outlineFirst!=oldOutlineFirst||outlineSelected!=oldOutlineSelected||oldOutlineFocus!=E.mdOutlineFocus);
    static int oldWrapImage;
    if(layout&&(oldRowoff!=E.rowoff||oldWrapTop!=E.mdWrapTop||oldWrapImage!=E.mdWrapImage||
       ((textChanged||E.paintDirtyValid)&&!localText)||oldOutline!=outlineWidth))full=1;
    if(!full&&wrap&&(imageDrawPending||localText||oldCy!=E.cy||oldCx!=E.cx||oldMode!=(int)E.mode)&&!editorWrapFrameMatches())full=1;
    /* Never scroll stale popup pixels into the surviving body rows. */
    if(oldWhichRows&&oldRowoff!=E.rowoff)full=1;
    int delta = full || layout ? 0 : editorFoldFileToView(E.rowoff) - editorFoldFileToView(oldRowoff);
    if (delta >= G.screenrows || delta <= -G.screenrows) full = 1;
    int syntax = E.parser != NULL && !E.syntaxLimited;
    visualRange visual = editorVisualRange();
    int visualChanged = editorVisualChanged(oldVisual, visual);
    int modeChanged = oldMode != (int)E.mode;
    int statusChanged = screenChanged || gitView.statusDirty || oldResourceRevision != G.resourceRevision || previousBytes != E.textBytes || modeChanged || oldDirty != E.dirty || oldNew != E.newfile || oldSyntax != syntax ||
        strcmp(oldClock, G.clockText) != 0 || strcmp(oldBattery, G.batteryText) != 0 || strcmp(oldPower, G.powerText) != 0 || oldPowerDirection != G.powerDirection || strcmp(oldEncoding, encoding) != 0;
    const char *message = E.mode == MODE_SEARCH ? E.search : E.mode == MODE_COMMAND ? E.command : (time(NULL) - E.statusmsg_time < 5 ? E.statusmsg : "");
    int messageChanged = screenChanged || modeChanged || whichChanged || strcmp(oldMessage, message) != 0;
    int cursorScreenY=editorFoldFileToView(E.cy)-editorFoldFileToView(E.rowoff),cursorCol=E.rx-E.coloff;
    if(wrap)cursorScreenY=editorWrapScreenCursor(editorWrapTopLine(),&cursorCol);
    int cursorVisible = E.mode == MODE_SEARCH || E.mode == MODE_COMMAND || (!E.mdOutlineFocus && cursorScreenY >= 0 && cursorScreenY < G.screenrows && cursorCol>=0 && cursorCol < editorTextColumns());
    int cellChanged=oldCx!=E.cx && E.cy<E.numrows && E.row[E.cy].mdPaint && E.row[E.cy].mdPaint->tableStyle;
    int cursorChanged = oldCy != E.cy || oldRx != E.rx || oldRowoff != E.rowoff || oldColoff != E.coloff || cellChanged || cursorScreenY!=oldCursorScreen || cursorCol!=oldCursorCol;
    int terminalFocus=editorTerminalFocused();
    if (!full && !localText && !delta && !statusChanged && !messageChanged && !cursorChanged && !guideChanged && !visualChanged && !whichChanged && !outlineChanged && !imageDrawPending && !editorTabNeedsDraw() &&
        !(terminal.paneRows && terminal.dirty) && terminalFocus==oldTerminalFocus) { E.paintDirtyValid = 0; return; }
    abAppend(&ab, "\x1b[?2026h", 8);
    abAppend(&ab, "\x1b[?25l", 6);
    abAppend(&ab, MOCHA_EDITOR_STYLE, sizeof(MOCHA_EDITOR_STYLE) - 1);
    /* Text rows erase themselves. A display erase can also discard the
       terminal's stored images, which editorDrawImages still references. */
    if (screenChanged && !editorImagesActive()) abAppend(&ab, "\x1b[2J", 4);
    if (screenChanged || editorTabNeedsDraw()) editorDrawTabline(&ab);
    if (screenChanged) editorRenderInvalidate();
    if (full) editorDrawRows(&ab, 0, G.screenrows);
    else {
        if (delta) editorDrawScroll(&ab, delta);
        if (localText || horizontalChanged || oldCy != E.cy || cellChanged || guideChanged || visualChanged || (modeChanged && E.syntaxLanguage == SYNTAX_MARKDOWN)) {
            int first = delta < 0 ? -delta : 0;
            int end = delta > 0 ? G.screenrows - delta : G.screenrows;
            int fadeOnly = guideChanged && !scopeChanged && !delta && !layout && !whichKey && !whichChanged &&
                !cursorChanged && !textChanged && !localText && !visual.active && !visualChanged && !E.searchLen && !modeChanged;
            for (int y = first; y < end; y++) {
                int fileY = layout&&y<mdDrawnCount?mdDrawnLines[y].y:editorFoldScreenFile(E.rowoff,y);
                int changed = editorGuideRowChanged(&oldGuide, &E.guide, fileY);
                if (fadeOnly) {
                    if (changed) editorDrawGuideCell(&ab, y, fileY, gutter);
                } else if ((horizontalChanged && y<mdDrawnCount && !mdDrawnLines[y].wrapped) ||
                    (cellChanged && fileY==E.cy) || (localText && fileY >= E.paintDirtyFrom && fileY < E.paintDirtyTo) ||
                    ((oldCy != E.cy || (modeChanged && E.syntaxLanguage == SYNTAX_MARKDOWN)) && (fileY == oldCy || fileY == E.cy)) ||
                    changed || (visualChanged && editorVisualRowChanged(oldVisual, visual, fileY))) editorDrawRows(&ab, y, y + 1);
            }
        }
    }
    if(!full&&oldWhichRows>whichRows){
        int from=G.screenrows-oldWhichRows;if(from<0)from=0;
        int to=G.screenrows-whichRows;if(to>from)editorDrawRows(&ab,from,to);
    }
    if(!full&&outlineChanged){
        for(int y=0;y<G.screenrows;y++)if(outlineRevisionChanged||outlineFirst!=oldOutlineFirst||!y||(oldOutlineSelected!=SIZE_MAX&&oldOutlineSelected==outlineFirst+(size_t)y-1)||(outlineSelected!=SIZE_MAX&&outlineSelected==outlineFirst+(size_t)y-1))editorOutlineRefreshRow(&ab,y,outlineWidth,outlineFirst,outlineSelected);
        mdDrawnOutlineFirst=outlineFirst;mdDrawnOutlineRevision=E.mdRevision;
    }
    if (outlineWidth && (screenChanged || outlineChanged))
        editorDrawOutlineTail(&ab,outlineWidth,outlineFirst,outlineSelected);
    E.paintDirtyValid = 0;
    if (whichKey && (whichChanged || full || localText || delta || cursorChanged || guideChanged || visualChanged || outlineChanged)) { editorDrawWhichKey(&ab); editorInvalidateWhichKeyRows(); }
    if (statusChanged) {
        editorPosition(&ab, editorStatusScreenRow(), 1);
        editorDrawStatusBar(&ab);
    }
    if (messageChanged) {
        editorPosition(&ab, editorMessageScreenRow(), 1);
        editorDrawMessageBar(&ab);
    }
    if (kittyGraphics) editorDrawImages(&ab, whichRows, screenChanged);
    editorDrawTerminal(&ab,screenChanged);
    if (terminalFocus) {
        editorDrawTerminalCursor(&ab);
    } else if (E.mode == MODE_SEARCH) {
        int columns;
        editorSearchOffset(&columns);
        int col = columns + 2;
        editorPosition(&ab, editorMessageScreenRow(), col > G.screencols ? G.screencols : col);
    } else if (E.mode == MODE_COMMAND) {
        int columns;
        editorCommandOffset(&columns);
        int col = 2 + columns;
        if (col > G.screencols) col = G.screencols;
        editorPosition(&ab, editorMessageScreenRow(), col);
    } else if (cursorVisible) editorPosition(&ab, cursorScreenY + 2, gutter + cursorCol + 1);
    if (!terminalFocus && (modeChanged || screenChanged || terminalFocus!=oldTerminalFocus)) {
        const char *style = E.mode == MODE_NORMAL || E.mode == MODE_VISUAL ? "\x1b[2 q" : "\x1b[6 q";
        abAppend(&ab, style, strlen(style));
    }
    if (!terminalFocus && cursorVisible && !whichKey) abAppend(&ab, "\x1b[?25h", 6);
    abAppend(&ab, "\x1b[?2026l", 8);
    writeAll(ab.b, ab.len);
    screenChanged = 0;
    oldTerminalFocus=terminalFocus;
    E.searchChanged = 0;
    oldRowoff = E.rowoff; oldWrapTop=E.mdWrapTop;oldOutline=outlineWidth;oldOutlineFirst=outlineFirst;oldOutlineSelected=outlineSelected;oldOutlineFocus=E.mdOutlineFocus;oldCursorScreen=cursorScreenY;oldCursorCol=cursorCol;
    oldWrapImage = E.mdWrapImage;
    oldColoff = E.coloff;
    oldCy = E.cy; oldCx=E.cx;
    oldRx = E.rx;
    markdownDrawnBuffer = activeBuffer; markdownDrawnMode = E.mode; markdownDrawnFocus = E.cy;
    markdownDrawnRowoff = E.rowoff; markdownDrawnColoff = E.coloff;
    oldLast = last;
    oldGutter = drawnGutterWidth = gutter;
    previousBytes = E.textBytes;
    oldDirty = E.dirty;
    oldNew = E.newfile;
    oldSyntax = syntax;
    oldMode = (int)E.mode;
    oldWhichKey = whichKey;oldPage=E.keys.page;oldWhichRows=whichRows;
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

static void editorMoveCursorRaw(int key) {
    if(key!=ARROW_UP&&key!=ARROW_DOWN)E.preferredColumnValid=0;
    if (editorWrapMoveVertical(key) || editorMarkdownStep(key)) return;
    if (!E.row || !E.numrows) { E.cx = E.cy = 0; return; }
    erow *row = E.cy < E.numrows ? &E.row[E.cy] : NULL;
    if ((key == ARROW_UP || key == ARROW_DOWN) && !E.preferredColumnValid) {
        E.preferredColumn = E.mode == MODE_NORMAL || E.mode == MODE_VISUAL ? editorViewCxToRx(E.cy, E.cx) :
                            row ? editorRowCxToRx(row, E.cx) : 0;
        E.preferredColumnValid = 1;
    }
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
                int target = editorRowCxToRx(row, E.cx);
                E.cx += utf8Unit(row->chars + E.cx, row->size - E.cx, target, &width, &cp);
            } else if (row && row->eol != EOL_NONE) {
                E.cy++;
                E.cx = 0;
            }
            break;
        case ARROW_UP:
            if (E.cy > 0) {
                if(E.mode==MODE_NORMAL && editorMarkdownFoldActive()) E.cy=editorFoldViewToFile(editorFoldFileToView(E.cy)-1);
                else E.cy--;
            }
            E.cx = E.mode == MODE_NORMAL || E.mode == MODE_VISUAL ? editorViewRxToCx(E.cy, E.preferredColumn, E.mode, E.cy) : E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], E.preferredColumn) : 0;
            break;
        case ARROW_DOWN:
            if (E.cy < editorLastRow()) {
                int next=E.mode==MODE_NORMAL && editorMarkdownFoldActive()?editorFoldViewToFile(editorFoldFileToView(E.cy)+1):E.cy+1;
                if(next<=editorLastRow())E.cy=next;
            }
            E.cx = E.mode == MODE_NORMAL || E.mode == MODE_VISUAL ? editorViewRxToCx(E.cy, E.preferredColumn, E.mode, E.cy) : E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], E.preferredColumn) : 0;
            break;
    }
}

static void editorMoveCursor(int key) {
    int oldY=E.cy, oldX=E.cx;
    editorMoveCursorRaw(key);
    markdownHiddenRange *f=editorMarkdownHiddenAt(E.cy);
    if(!f)return;
    if(E.mode!=MODE_NORMAL){editorMarkdownFoldReveal(E.cy);return;}
    if(key==ARROW_LEFT || key==ARROW_UP){E.cy=f->start-1;E.cx=E.row[E.cy].size;}
    else if(f->end<=editorLastRow()){E.cy=f->end;E.cx=0;}
    else {E.cy=oldY;E.cx=oldX;}
}

static void editorMouseClick(void) {
    if (G.mousey < 2 || G.mousey > G.screenrows + 1 || G.mousex < 1 || G.mousex > G.screencols) return;
    int last = editorLastRow();
    int focus = E.cy, mode = E.mode, top = E.rowoff, left = E.coloff;
    if (markdownDrawnBuffer == activeBuffer && (E.syntaxLanguage != SYNTAX_MARKDOWN || !E.syntaxPaintDirty)) {
        focus = markdownDrawnFocus; mode = markdownDrawnMode;
        top = markdownDrawnRowoff; left = markdownDrawnColoff;
        if (top > last) top = last;
    }
    int y = G.mousey - 2;
    mdScreenLine line = {.y=editorFoldScreenFile(top,y),.left=left};
    if(markdownDrawnBuffer==activeBuffer&&y<mdDrawnCount&&(editorVisualLayoutActive()||editorOutlineWidth())){
        line = mdDrawnLines[y];
    }
    if(line.y>last) line=(mdScreenLine){.y=editorFoldViewToFile(editorFoldFileToView(last)),.left=left};
    int x=G.mousex-1-drawnGutterWidth;
    /* Clicking the number selects the beginning of the visible source line,
       independent of the horizontal scroll offset. */
    int target = editorScreenLineCx(line,x,mode,focus);
    E.cy=line.y;
    E.cx=target;
}

/* Measure only as far as needed for the next wheel step, not the whole
   document. Include Markdown virtual glyphs and table padding. */
static int editorPanRowWidth(int y, int limit) {
    erow *row = &E.row[y];
    if (editorMarkdownRendered(row, y, E.mode, E.cy) && row->mdPaint->layoutCount) {
        if (row->simpleAscii) {
            int x = 0;
            int64_t width = 0;
            for (size_t i = 0; i < row->mdPaint->layoutCount; i++) {
                markdownRun run = row->mdPaint->layout[i];
                if (run.from < (uint32_t)x) continue;
                if (run.to > (uint32_t)row->size) break;
                width += (int)run.from - x + (int64_t)editorMarkdownOpWidth(run);
                if (width >= limit) return limit;
                x = (int)run.to;
            }
            width += row->size - x;
            return width < limit ? (int)width : limit;
        }
        markdownIterator it = editorMarkdownSeek(row,limit,1); markdownDisplayUnit u;
        while (it.rx < limit && editorMarkdownNext(row, &it, &u)) {}
        return it.rx < limit ? it.rx : limit;
    }
    if (row->simpleAscii) return row->size < limit ? row->size : limit;
    int cx = editorRowRxToCx(row, limit);
    return cx < row->size ? limit : editorRowCxToRx(row, cx);
}

static void editorMousePanSteps(int key,int steps) {
    if (!E.filename || E.hexView || G.screenrows <= 0 || G.screencols <= 0 ||
        G.mousey < 2 || G.mousey > G.screenrows + 1 || G.mousex < 1 || G.mousex > G.screencols ||
        (E.mode != MODE_NORMAL && E.mode != MODE_INSERT && E.mode != MODE_VISUAL) ||
        editorWhichKeyActive()) return;
    if(editorOutlineWidth()&&G.mousex>G.screencols-editorOutlineWidth())return;
    int delta=steps>INT_MAX/MOUSE_SCROLL_COLUMNS?INT_MAX:steps*MOUSE_SCROLL_COLUMNS;
    int next = E.coloff;
    if (key == MOUSE_LEFT) next = next > delta ? next - delta : 0;
    else {
        int columns = editorTextColumns();
        /* Keep the right clipping boundary representable as int. */
        int cap = INT_MAX - columns;
        int wanted = delta>cap || next > cap-delta ? cap : next + delta;
        int widest = editorVisiblePanWidth(wanted + columns);
        int maxoff = widest > columns ? widest - columns : 0;
        if (maxoff > next) next = wanted < maxoff ? wanted : maxoff;
    }
    if (next != E.coloff) { E.coloff = next; E.mousePanX = 1; }
}

static void editorMousePan(int key){editorMousePanSteps(key,1);}

static void editorMouseScrollSteps(int key, int steps) {
    if (G.screenrows <= 0 || G.screencols <= 0) return;
    int64_t lines = (int64_t)steps * MOUSE_SCROLL_LINES;
    if(editorVisualLayoutActive()){
        mdScreenLine top=editorWrapTopLine(), after=top;
        int last = editorLastRow();
        if (key == MOUSE_DOWN) {
            for (int i = 0; i < G.screenrows; i++) after = editorWrapNextLine(after);
        }
        for (int64_t i = 0; i < lines; i++) {
            if (key == MOUSE_DOWN && after.y > last) break;
            mdScreenLine next = key == MOUSE_UP ? editorWrapPreviousLine(top) : editorWrapNextLine(top);
            if (next.y > last || editorSameScreenLine(next, top)) break;
            top = next;
            if (key == MOUSE_DOWN) after = editorWrapNextLine(after);
        }
        editorWrapTopSet(top);E.rx=editorViewCxToRx(E.cy,E.cx);int col;E.mdWrapManualY=0;
        if (editorWrapScreenCursor(top,&col)<0) {
            mdScreenLine dest=top;
            if (key==MOUSE_UP) {
                for(int i=1;i<G.screenrows;i++){mdScreenLine next=editorWrapNextLine(dest);if(next.y>last)break;dest=next;}
            }
            int target=editorScreenLineCx(dest,0,E.mode,E.cy);
            E.cy=dest.y;E.cx=target;
            editorClampNormalCursor();E.rx=editorViewCxToRx(E.cy,E.cx);
            /* A continuation containing only virtual annotation has no caret
               position. Keep the wheel viewport until keyboard navigation. */
            if(editorWrapScreenCursor(top,&col)<0)E.mdWrapManualY=1;
        }
        return;
    }
    int last=editorFoldFileToView(editorLastRow());
    int top=editorFoldFileToView(E.rowoff), cursor=editorFoldFileToView(E.cy);
    int maxoff=last>=G.screenrows-1?last-(G.screenrows-1):0;
    int64_t wanted = key==MOUSE_UP ? top-lines : top+lines;
    top = wanted < 0 ? 0 : wanted > maxoff ? maxoff : (int)wanted;
    E.rowoff=editorFoldViewToFile(top);
    int bottom=top+(last-top<G.screenrows-1?last-top:G.screenrows-1);
    int target=cursor<top?top:cursor>bottom?bottom:cursor;
    if(target!=cursor){
        int column=E.cy<E.numrows?editorRowCxToRx(&E.row[E.cy],E.cx):0;
        E.cy=editorFoldViewToFile(target);
        E.cx=E.cy<E.numrows?editorRowRxToCx(&E.row[E.cy],column):0;
    }
}
static void editorMouseScroll(int key){editorMouseScrollSteps(key,1);}

static int editorCanBatchVertical(void) {
    return E.filename && !editorHtmlRendered() && !E.textSearchJob.active && !E.mdOutlineFocus &&
        G.mousex <= G.screencols - editorOutlineWidth() && !E.hexView &&
        E.mode == MODE_NORMAL && !E.mousePanX && !mouseHeld &&
        G.screenrows > 0 && G.screencols > 0 && G.mousey >= 2 && G.mousey <= G.screenrows + 1;
}
static void editorFlushWheel(int key,int steps){
    if(key==MOUSE_UP||key==MOUSE_DOWN){
        editorUndoCommit();
        E.preferredColumnValid=0;
        editorMouseScrollSteps(key,steps);
    }else editorMousePanSteps(key,steps);
    editorScroll();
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
    if ((E.mode != MODE_NORMAL && E.mode != MODE_VISUAL) || E.hexEditing) {
        if (editorPrefixPending()) editorKeyReset(activeBuffer);
        return 0;
    }
    if (editorPrefixPending()) {
        int prefix = E.keys.prefix;
        editorKeyReset(activeBuffer);
        for (size_t i = 0; i < sizeof(prefixBindings) / sizeof(prefixBindings[0]); i++) {
            const prefixBinding *binding = &prefixBindings[i];
            if (binding->key == ch && editorPrefixBindingAvailable(binding, prefix)) {
                if (binding->command) editorRunCommand(binding->command,NULL);
                else E.keys = (editorKeyState){.phase=KEY_PREFIX_WAIT, .prefix=binding->nextPrefix,
                                               .hintAt=editorNowMs()+WHICH_KEY_DELAY_MS};
                return 1;
            }
        }
        return 1;
    }
    if (!editorPrefixCount(ch)) return 0;
    E.keys = (editorKeyState){
        .phase = KEY_PREFIX_WAIT, .prefix = ch,
        .hintAt = editorNowMs() + WHICH_KEY_DELAY_MS
    };
    return 1;
}

static void editorResetCommand(void) {
    E.commandCompleteIndex = -1;
    E.commandLen = 0;
    E.command[0] = '\0';
}

static void editorOpenCommandPrompt(void) {
    E.commandReturnMode=E.mode==MODE_VISUAL ? MODE_VISUAL : MODE_NORMAL;
    E.hexEditing=0;
    E.hexNibble=-1;
    editorKeyReset(activeBuffer);
    editorResetCommand();
    E.mode=MODE_COMMAND;
    if (E.hexView) E.hexChanged=1;
}

static int editorMarkdownDelimiter(erow *row,markdownTableCell *cells,int count) {
    if(count<=0)return 0;
    for(int i=0;i<count;i++){int a=cells[i].from,b=cells[i].to;if(a<b&&row->chars[a]==':')a++;if(a<b&&row->chars[b-1]==':')b--;if(a>=b)return 0;for(int x=a;x<b;x++)if(row->chars[x]!='-')return 0;}
    return 1;
}
static int editorMarkdownTableAt(int y,int *first,int *end) {
    if(!editorMarkdownProseRow(y))return 0;
    if(E.parser && E.syntaxTree) {
        TSPoint a={(uint32_t)y,(uint32_t)strspn(E.row[y].chars," \t")},b=a;
        if(b.column<(uint32_t)E.row[y].size)b.column++;
        for(TSNode n=ts_node_descendant_for_point_range(ts_tree_root_node(E.syntaxTree),a,b);!ts_node_is_null(n);n=ts_node_parent(n))if(!strcmp(ts_node_type(n),"pipe_table")){
            TSPoint start=ts_node_start_point(n),stop=ts_node_end_point(n);*first=(int)start.row;*end=(int)stop.row+(stop.column!=0);
            return *first>=0&&*end<=E.numrows&&*end-*first>=2&&*end-*first<=MD_TABLE_ROWS && start.column<=(uint32_t)E.row[*first].size && strspn(E.row[*first].chars," \t")>=start.column;
        }
        return 0;
    }
    /* Only for parser-less operation: locate a header/separator pair in a contiguous pipe run. */
    markdownTableCell c[MD_TABLE_COLS];int begin;
    int top=y;while(top>0&&y-top<MD_TABLE_ROWS&&strchr(E.row[top-1].chars,'|'))top--;
    for(int i=top;i<=y&&i+1<E.numrows;i++){
        int h=editorMarkdownTableCells(&E.row[i],c,&begin),d=editorMarkdownTableCells(&E.row[i+1],c,&begin);
        if(h<=0||h!=d||!strchr(E.row[i].chars,'|')||!editorMarkdownDelimiter(&E.row[i+1],c,d))continue;
        int stop=i+2;while(stop<E.numrows&&stop-i<MD_TABLE_ROWS&&strchr(E.row[stop].chars,'|'))stop++;
        if(y<stop){*first=i;*end=stop;return 1;}
    }return 0;
}
static int editorMarkdownTableTab(void) {
    int first,end,begin;if(!editorMarkdownTableAt(E.cy,&first,&end))return 0;
    markdownTableCell c[MD_TABLE_COLS];int n=editorMarkdownTableCells(&E.row[E.cy],c,&begin);
    if(E.cy!=first+1)for(int i=0;i<n;i++)if(c[i].from>E.cx){E.cx=c[i].from;return 1;}
    for(int y=E.cy+1;y<end;y++){if(y==first+1)continue;n=editorMarkdownTableCells(&E.row[y],c,&begin);if(n){E.cy=y;E.cx=c[0].from;return 1;}}
    editorSetStatusMessage(" End of table");return 1;
}
static int editorMarkdownTableFormat(void) {
    int first,end,begin;if(!editorMarkdownTableAt(E.cy,&first,&end)){editorSetStatusMessage(" No Markdown table at cursor");return 0;}
    markdownTableCell c[MD_TABLE_COLS];int width[MD_TABLE_COLS]={0},align[MD_TABLE_COLS]={0};
    int cols=editorMarkdownTableCells(&E.row[first],c,&begin);size_t bytes=0;
    if(!cols)return 0;
    for(int y=first;y<end;y++){
        erow *row=&E.row[y];bytes+=(size_t)row->size;int n=editorMarkdownTableCells(row,c,&begin);
        /* Formatting must not discard surplus cells or alter literal tabs. */
        if(!n||n>cols||bytes>128u*1024u||memchr(row->chars,'\t',(size_t)row->size)||(y==first+1&&(n!=cols||!editorMarkdownDelimiter(row,c,n)))){editorSetStatusMessage(" Table format refused: overflow, tabs or invalid delimiter");return 0;}
        for(int i=0;i<n;i++){if(y==first+1){int a=c[i].from,b=c[i].to;align[i]=(row->chars[a]==':')|((row->chars[b-1]==':')<<1);}else{int w=editorMarkdownTableWidth(row,c[i],0);if(w>240){editorSetStatusMessage(" Table cell too wide");return 0;}if(w>width[i])width[i]=w;}}
    }
    for(int i=0;i<cols;i++)if(width[i]<3+!!(align[i]&1)+!!(align[i]&2))width[i]=3+!!(align[i]&1)+!!(align[i]&2);
    size_t maxWidth=1;for(int i=0;i<cols;i++)maxWidth+=(size_t)width[i]+3;
    if(maxWidth>4096){editorSetStatusMessage(" Table format refused: rendered width exceeds limit");return 0;}
    for(int y=first;y<end;y++){
        erow *row=&E.row[y];int n=editorMarkdownTableCells(row,c,&begin);size_t output=maxWidth+(size_t)begin;
        if(y!=first+1)for(int i=0;i<n;i++){int w=editorMarkdownTableWidth(row,c[i],0);int extra=c[i].to-c[i].from-w;if(extra>0)output+=(size_t)extra;}
        if(output>4096){editorSetStatusMessage(" Table format refused: row exceeds byte limit");return 0;}
    }
    /* All validation precedes edits. Source spacing changes form a single undo transaction. */
    editorUndoCommit();E.undoStartX=E.cx;E.undoStartY=E.cy;E.undoStartHex=E.hexPos;undoRecording=activeBuffer;
    int oldCx=E.cx;int oldCell=-1;int oldN=editorMarkdownTableCells(&E.row[E.cy],c,&begin);
    for(int i=0;i<oldN;i++)if(c[i].from<=oldCx)oldCell=i;
    for(int y=first;y<end;y++){
        erow *row=&E.row[y];int n=editorMarkdownTableCells(row,c,&begin);abuf out={0};abAppend(&out,row->chars,(size_t)begin);abAppend(&out,"|",1);
        for(int i=0;i<cols;i++){
            abAppend(&out," ",1);
            if(y==first+1){if(align[i]&1)abAppend(&out,":",1);for(int k=0;k<width[i]-!!(align[i]&1)-!!(align[i]&2);k++)abAppend(&out,"-",1);if(align[i]&2)abAppend(&out,":",1);}
            else{int w=i<n?editorMarkdownTableWidth(row,c[i],0):0;int pad=width[i]-w;int l=(align[i]&2)?((align[i]&1)?pad/2:pad):0;for(int k=0;k<l;k++)abAppend(&out," ",1);if(i<n)abAppend(&out,row->chars+c[i].from,(size_t)(c[i].to-c[i].from));for(int k=l;k<pad;k++)abAppend(&out," ",1);}
            abAppend(&out," |",2);
        }
        editorMarkdownReplaceRow(y,out.b,out.len);free(out.b);
    }
    undoRecording=NULL;editorUndoCommit();int n=editorMarkdownTableCells(&E.row[E.cy],c,&begin);E.cx=oldCell>=0&&oldCell<n?c[oldCell].from:0;
    editorSetStatusMessage(" Markdown table formatted");return 1;
}
static int editorMarkdownCJK(int cp){return (cp>=0x3400&&cp<=0x9fff)||(cp>=0x20000&&cp<=0x323af)||(cp>=0x3040&&cp<=0x30ff)||(cp>=0xac00&&cp<=0xd7a3);}
static void editorMarkdownStats(void) {
    if(E.syntaxLanguage!=SYNTAX_MARKDOWN||E.hexView){editorSetStatusMessage(" Markdown only");return;}
    size_t words=0,cjk=0,chars=0;
    for(int y=0;y<E.numrows;y++){erow *row=&E.row[y];int in=0;for(int x=0;x<row->size;){int cp;int n=utf8Decode(row->chars+x,row->size-x,&cp);if(n<=0)break;x+=n;chars++;if(editorMarkdownCJK(cp)){cjk++;in=0;}else if(cp>=0 && (iswalnum((wint_t)cp)||cp=='_')){if(!in)words++;in=1;}else if(cp>=0&&utf8Width(cp)!=0)in=0;}}
    double minutes=(double)words/200.0+(double)cjk/400.0;size_t sec=(size_t)(minutes*60+0.5);
    editorSetStatusMessage(" Words %zu | CJK %zu | Chars %zu | Read ~%zum%02zus",words,cjk,chars,sec/60,sec%60);
}
/* Compute same-line literal interiors in O(n) time. Right-to-left next-run
 * index matches equal-length backtick delimiters, then left-to-right consumes
 * nonoverlapping spans. Scratch is bounded for indexed navigation rows. */
static void markdownLiteralMask(const erow *row,unsigned char *mask){
    size_t n=(size_t)row->size;memset(mask,0,n);
    if(!memchr(row->chars,'`',n))return;
    int *next=xmalloc((n+1)*sizeof(*next)),*close=xmalloc((n+1)*sizeof(*close));
    for(size_t i=0;i<=n;i++)next[i]=close[i]=-1;
    for(int end=row->size;end>0;){
        if(row->chars[end-1]!='`'){end--;continue;}
        int start=end-1;while(start>0&&row->chars[start-1]=='`')start--;
        int len=end-start;close[start]=next[len];next[len]=start;end=start;
    }
    for(int x=0;x<row->size;){
        if(row->chars[x]!='`'){x++;continue;}
        int start=x;while(x<row->size&&row->chars[x]=='`')x++;
        int b=close[start];if(b>=0&&!editorMarkdownEscaped(row,start)){
            memset(mask+x,1,(size_t)(b-x));x=b+(x-start);
        }
    }
    free(next);free(close);
}
static int editorMarkdownLiteralAt(erow *row,int at){
    if(at<0||at>=row->size||!memchr(row->chars,'`',(size_t)at))return 0;
    unsigned char *mask=xmalloc((size_t)row->size);markdownLiteralMask(row,mask);
    int result=mask[at];free(mask);return result;
}
static int editorMarkdownFootLabelMasked(erow *row,int cursor,int *from,int *to,int *definition,const unsigned char *mask){
    if(cursor<0||cursor>=row->size)return 0;
    int x=cursor;while(x>0&&cursor-x<=130&&row->chars[x]!='['&&row->chars[x]!=' '&&row->chars[x]!='\t')x--;
    if(x+3>=row->size||row->chars[x]!='['||row->chars[x+1]!='^'||editorMarkdownEscaped(row,x)||(mask?mask[x]:editorMarkdownLiteralAt(row,x)))return 0;
    int b=x+2;while(b<row->size&&b-x<=130&&row->chars[b]!=']'&&row->chars[b]!='['&&row->chars[b]!=' '&&row->chars[b]!='\t')b++;
    if(b<=x+2||b>=row->size||cursor>b||row->chars[b]!=']'||editorMarkdownEscaped(row,b))return 0;
    if(b+1<row->size&&(row->chars[b+1]=='('||row->chars[b+1]=='['))return 0;
    *from=x+2;*to=b;*definition=b+1<row->size&&row->chars[b+1]==':'&&strspn(row->chars," \t")== (size_t)x;return 1;
}
static int editorMarkdownFootLabel(erow *row,int cursor,int *from,int *to,int *definition){return editorMarkdownFootLabelMasked(row,cursor,from,to,definition,NULL);}
static int markdownFootInlineProse(int y,int x){
    if(!E.parser || !E.syntaxTree)return 1;
    TSPoint a={(uint32_t)y,(uint32_t)x},b=a;
    if(b.column<(uint32_t)E.row[y].size)b.column++;
    for(TSNode n=ts_node_descendant_for_point_range(ts_tree_root_node(E.syntaxTree),a,b);!ts_node_is_null(n);n=ts_node_parent(n)){
        const char *t=ts_node_type(n);
        if(!strcmp(t,"inline")||!strcmp(t,"pipe_table_cell"))return !editorProcessMarkdownInline(n,&a);
    }
    return 1;
}
static int editorMarkdownFootProse(int y,int x){return editorMarkdownProseRow(y)&&markdownFootInlineProse(y,x);}
static int markdownFootIndexedProse(int y,int x,TSNode *last,unsigned char *mask){
    if(!E.parser||!E.syntaxTree)return 1;
    TSPoint a={(uint32_t)y,(uint32_t)x},b=a;b.column++;
    for(TSNode n=ts_node_descendant_for_point_range(ts_tree_root_node(E.syntaxTree),a,b);!ts_node_is_null(n);n=ts_node_parent(n)){
        const char *t=ts_node_type(n);
        if(!strcmp(t,"inline")||!strcmp(t,"pipe_table_cell")){
            if(!ts_node_eq(*last,n)){*last=n;if(editorProcessMarkdownInlineProbe(n,&a,mask,(size_t)E.row[y].size))return 0;}
            return !mask[x];
        }
    }
    return 1;
}
/* Markdown navigation is demand-driven, independent of paint/layout and undo.
   Bounds keep malformed input from causing unbounded scans or allocations. */
#define MD_LINK_MAX 8192
#define MD_LINK_ROW_MAX 16384
#define MD_OPEN_MAX 16
static uint64_t mdNextBufferId;
static pid_t mdOpenJobs[MD_OPEN_MAX];
static size_t mdOpenCount;
extern char **environ;

static mdJump editorJumpPosition(void) {
    if(editorVisualLayoutActive())(void)editorWrapTopLine();
    return (mdJump){E.navigationId,E.mdRevision,E.cy,E.cx,E.rowoff,E.coloff,E.hexPos,E.hexTop,E.hexView,E.mdWrapTop,E.mdWrapWidth,E.mdWrapRendered,E.mdWrapImage};
}
static void editorJumpPush(mdJump j) {
    if(!j.id)return;
    if(mdJumpCount==MD_JUMP_MAX){memmove(mdJumps,mdJumps+1,(MD_JUMP_MAX-1)*sizeof(*mdJumps));mdJumpCount--;}
    mdJumps[mdJumpCount++]=j;
}
static int editorJumpBuffer(uint64_t id) {
    if(id && activeBuffer->navigationId==id)return 1;
    for(size_t i=0;i<bufferCount;i++)if(buffers[i]->navigationId==id){editorActivateBuffer(i);return 1;}
    return 0;
}
static void editorJumpBack(void) {
    while(mdJumpCount){
        mdJump j=mdJumps[--mdJumpCount];
        editorConfig *target=NULL;
        if(E.navigationId==j.id)target=activeBuffer;
        else for(size_t i=0;i<bufferCount;i++)if(buffers[i]->navigationId==j.id){target=buffers[i];break;}
        if(!target || target->mdRevision!=j.revision || target->hexView!=j.hex)continue;
        if(!editorJumpBuffer(j.id))continue;
        E.mode=MODE_NORMAL;editorKeyReset(activeBuffer);E.hexEditing=0;E.hexNibble=-1;
        if(E.hexView){E.hexPos=j.hexPos>E.hexLen?E.hexLen:j.hexPos;E.hexTop=j.hexTop;}
        else {E.cy=j.y;E.cx=j.x;E.rowoff=j.top;E.coloff=j.left;
            if(E.mdFootBackValid&&E.mdFootBackRevision==j.revision&&E.mdFootBackY==j.y&&E.mdFootBackX==j.x)E.mdFootBackValid=0;
            editorMarkdownFoldReveal(E.cy);editorClampNormalCursor();
            E.mdWrapManualY=0;E.mdWrapRow=-1;E.mdWrapTop=0;
            if(editorVisualLayoutActive()&&j.wrapWidth==editorTextColumns()&&j.wrapRendered==editorWrapRenderedAt(E.rowoff)) {
                int height = j.wrapImage ? editorImageSize(E.rowoff, NULL) : 0;
                if (height) editorWrapTopSet(editorImageSegment(E.rowoff, j.wrapTop < height ? j.wrapTop : height - 1, height));
                else editorWrapTopSet(j.wrapRendered==2?editorWrapSegment(E.rowoff,j.wrapTop):editorWrapAt(E.rowoff,j.wrapImage?0:j.wrapTop));
            }}
        screenChanged=1;editorSetStatusMessage(" Returned to previous location");return;
    }
    editorSetStatusMessage(" No valid jump history");
}

/* ASCII punctuation escapes, whitespace and balanced delimiters. */
static int mdNavSpace(unsigned char c){return c==' '||c=='\t';}
static int mdNavPunct(unsigned char c){return c>=33&&c<=126&&ispunct(c);}
static int mdNavWork=-1;
static int mdNavCharge(void){if(mdNavWork<0)return 1;if(!mdNavWork)return 0;mdNavWork--;return 1;}
static int mdNavBracket(const char *s,int n,int x){
    int depth=1;
    for(int i=x+1;i<n;i++){
        if(!mdNavCharge())return -1;
        if(s[i]=='\\' && i+1<n && mdNavPunct((unsigned char)s[i+1])){i++;continue;}
        if(s[i]=='['){if(++depth>32)return -1;}
        else if(s[i]==']' && !--depth)return i;
    }return -1;
}
static int mdNavCopy(const char *s,int a,int b,char *out,size_t cap){
    size_t j=0;
    for(int i=a;i<b;i++){
        if(s[i]=='\\'&&i+1<b&&mdNavPunct((unsigned char)s[i+1]))i++;
        unsigned char c=(unsigned char)s[i];if(c<32||c==127||j+1>=cap)return 0;out[j++]=(char)c;
    }out[j]=0;return 1;
}
/* Destination and optional quoted title. Supports angle paths and balanced
   parentheses. Multi-line destinations/titles intentionally unsupported. */
static int mdNavDestination(const char *s,int n,int at,int inlineLink,char *dest){
    int x=at;while(x<n&&mdNavSpace((unsigned char)s[x])){if(!mdNavCharge())return -1;x++;}
    int a=x,b;
    if(x<n&&s[x]=='<'){
        a=++x;while(x<n&&s[x]!='>'){if(!mdNavCharge())return -1;if(s[x]=='<'||s[x]=='\n')return -1;if(s[x]=='\\'&&x+1<n&&mdNavPunct((unsigned char)s[x+1]))x++;x++;}
        if(x>=n)return -1;
        b=x++;
    }else{
        int depth=0;
        while(x<n){if(!mdNavCharge())return -1;unsigned char c=(unsigned char)s[x];
            if(c=='\\'&&x+1<n&&mdNavPunct((unsigned char)s[x+1])){x+=2;continue;}
            if(mdNavSpace(c))break;
            if(c=='('){if(++depth>32)return -1;}
            else if(c==')'){if(!depth)break;depth--;}
            else if(c=='<'||c=='>')return -1;
            x++;
        }if(depth)return -1;b=x;
    }
    if(!mdNavCopy(s,a,b,dest,MD_LINK_MAX))return -1;
    int spaced=0;while(x<n&&mdNavSpace((unsigned char)s[x])){if(!mdNavCharge())return -1;x++;spaced=1;}
    if(spaced&&x<n&&(s[x]=='"'||s[x]=='\''||s[x]=='(')){
        char end=s[x++]=='('?')':s[x-1];
        while(x<n&&s[x]!=end){if(!mdNavCharge())return -1;if(s[x]=='\\'&&x+1<n)x++;x++;}
        if(x>=n)return -1;
        x++;while(x<n&&mdNavSpace((unsigned char)s[x])){if(!mdNavCharge())return -1;x++;}
    }
    return inlineLink ? (x<n&&s[x]==')'?x+1:-1) : (x==n&&*dest?x:-1);
}
static int mdNavLabel(const char *s,int a,int b,char *out,size_t cap){
    size_t j=0;int space=0;
    for(int i=a;i<b;){
        if(mdNavSpace((unsigned char)s[i])){if(j)space=1;i++;continue;}
        if(s[i]=='\\'&&i+1<b&&mdNavPunct((unsigned char)s[i+1]))i++;
        int cp,n=utf8Decode(s+i,b-i,&cp);if(cp<0||n<=0)return 0;i+=n;
        char bytes[4];int k=utf8Encode((int)towlower((wint_t)cp),bytes);
        if(!k||j+(size_t)k+(size_t)space>=cap)return 0;
        if(space)out[j++]=' ';
        space=0;memcpy(out+j,bytes,(size_t)k);j+=(size_t)k;
    }out[j]=0;return j>0;
}
static int mdNavDefinitionRow(int y,int x){
    if(!editorMarkdownProseRow(y))return 0;
    if(!E.parser||!E.syntaxTree)return 1;
    TSPoint a={(uint32_t)y,(uint32_t)x},b={a.row,a.column+1};
    for(TSNode node=ts_node_descendant_for_point_range(ts_tree_root_node(E.syntaxTree),a,b);!ts_node_is_null(node);node=ts_node_parent(node))
        if(!strcmp(ts_node_type(node),"link_reference_definition"))return 1;
    return 0;
}
static int mdNavReferenceScan(const char *label,char *dest){
    if(E.textBytes>SYNTAX_MAX_BYTES)return 0;
    for(int y=0;y<E.numrows;y++){
        erow *r=&E.row[y];if(r->size>MD_LINK_ROW_MAX)continue;
        int a=(int)strspn(r->chars," ");if(a>3||a>=r->size||r->chars[a]!='['||r->chars[a+1]=='^')continue;
        int b=mdNavBracket(r->chars,r->size,a);if(b<0||b+1>=r->size||r->chars[b+1]!=':')continue;
        char key[MD_LINK_MAX];if(!mdNavLabel(r->chars,a+1,b,key,sizeof(key))||strcmp(label,key))continue;
        if(!mdNavDefinitionRow(y,a))continue;
        if(mdNavDestination(r->chars,r->size,b+2,0,dest)>=0)return 1;
    }return 0;
}
static unsigned long mdNavHash(const char *s);
static void mdNavIndexClear(mdNavIndex *idx){
    for(size_t i=0;i<idx->capacity;i++){free(idx->slots[i].key);free(idx->slots[i].dest);}
    free(idx->slots);*idx=(mdNavIndex){0};
}
static mdNavEntry *mdNavIndexSlot(mdNavIndex *idx,const char *key){
    if(!idx->capacity)return NULL;
    size_t i=(size_t)mdNavHash(key)&(idx->capacity-1);
    while(idx->slots[i].key&&strcmp(idx->slots[i].key,key))i=(i+1)&(idx->capacity-1);
    return &idx->slots[i];
}
static int mdNavIndexPut(mdNavIndex *idx,const char *key,const char *dest,int y,int x){
    mdNavEntry *slot=mdNavIndexSlot(idx,key);if(slot&&slot->key)return 1;
    if(idx->count>=65536)return 0;
    if(!idx->capacity||idx->count*2>=idx->capacity){
        size_t cap=idx->capacity?idx->capacity*2:32;
        mdNavEntry *old=idx->slots,*fresh=calloc(cap,sizeof(*fresh));if(!fresh)return 0;
        size_t n=idx->capacity;idx->slots=fresh;idx->capacity=cap;
        for(size_t i=0;i<n;i++)if(old[i].key)*mdNavIndexSlot(idx,old[i].key)=old[i];free(old);
    }
    slot=mdNavIndexSlot(idx,key);char *k=strdup(key),*d=dest?strdup(dest):NULL;
    if(!k||(dest&&!d)){free(k);free(d);return 0;}
    *slot=(mdNavEntry){k,d,y,x};idx->count++;return 1;
}
static int mdNavReference(const char *label,char *dest){
    if(E.textBytes>SYNTAX_MAX_BYTES)return 0;
    mdNavIndex *idx=&E.mdReferences;
    if(!idx->ready||idx->revision!=E.mdRevision){
        mdNavIndexClear(idx);int ok=1;
        for(int y=0;y<E.numrows;y++){
            erow *r=&E.row[y];if(r->size>MD_LINK_ROW_MAX)continue;
            int a=(int)strspn(r->chars," ");if(a>3||a>=r->size||r->chars[a]!='['||r->chars[a+1]=='^')continue;
            int b=mdNavBracket(r->chars,r->size,a);if(b<0||b+1>=r->size||r->chars[b+1]!=':')continue;
            char k[MD_LINK_MAX],d[MD_LINK_MAX];
            if(!mdNavLabel(r->chars,a+1,b,k,sizeof(k))||!mdNavDefinitionRow(y,a)||mdNavDestination(r->chars,r->size,b+2,0,d)<0)continue;
            if(!mdNavIndexPut(idx,k,d,y,a)){ok=0;break;}
        }
        if(!ok){mdNavIndexClear(idx);return mdNavReferenceScan(label,dest);}
        idx->ready=1;idx->revision=E.mdRevision;
    }
    mdNavEntry *slot=mdNavIndexSlot(idx,label);if(!slot||!slot->key)return 0;
    memcpy(dest,slot->dest,strlen(slot->dest)+1);return 1;
}
/* Returns 1 valid link, 0 no link, -1 unresolved/malformed reference. */
static int editorMarkdownLinkAtImpl(char dest[static MD_LINK_MAX]){
    if(E.syntaxLanguage!=SYNTAX_MARKDOWN||E.hexView||E.cy<0||E.cy>=E.numrows||E.textBytes>SYNTAX_MAX_BYTES)return 0;
    erow *r=&E.row[E.cy];const char *s=r->chars;int n=r->size,cur=E.cx;
    if(n>MD_LINK_ROW_MAX||cur<0||cur>=n||!editorMarkdownProseRow(E.cy))return 0;
    for(int x=0;x<=cur+1&&x<n;x++){
        if(!mdNavCharge())return -1;
        if(x>cur&&(s[x]!='['||cur<0||s[cur]!='!'))break;
        if((s[x]!='['&&s[x]!='<')||editorMarkdownEscaped(r,x))continue;
        if(s[x]=='<'){
            int b=x+1;while(b<n&&s[b]!='>'&&s[b]!='<'&&!mdNavSpace((unsigned char)s[b]))b++;
            if(b<n&&s[b]=='>'&&cur<=b&&b>x+1){
                if(editorMarkdownLiteralAt(r,x)||!editorMarkdownFootProse(E.cy,x))return 0;
                if(!mdNavCopy(s,x+1,b,dest,MD_LINK_MAX))return -1;
                if(!strncasecmp(dest,"https://",8)||!strncasecmp(dest,"http://",7)||!strncasecmp(dest,"mailto:",7))return 1;
                size_t len=strlen(dest);
                if(strchr(dest,'@')&&!strchr(dest,':')&&!strchr(dest,'/')&&len<MD_LINK_MAX-7){memmove(dest+7,dest,len+1);memcpy(dest,"mailto:",7);return 1;}
            }continue;
        }
        if(x+1<n&&s[x+1]=='^')continue;
        int b=mdNavBracket(s,n,x);if(b<0)continue;
        int start=x>0&&s[x-1]=='!'&&!editorMarkdownEscaped(r,x-1)?x-1:x;
        int end=b+1,refA=x+1,refB=b,explicitRef=0,inlineLink=0;
        if(end<n&&s[end]=='('){int k=mdNavDestination(s,n,end+1,1,dest);if(k<0){if(cur>=start&&cur<=b)return -1;continue;}end=k;inlineLink=1;}
        else if(end<n&&s[end]=='['){int k=mdNavBracket(s,n,end);if(k<0)continue;explicitRef=1;if(k>end+1){refA=end+1;refB=k;}end=k+1;}
        else if(end<n&&s[end]==':'&&mdNavDefinitionRow(E.cy,x))continue;
        if(cur>=start&&cur<end){
            if(editorMarkdownLiteralAt(r,x)||!editorMarkdownFootProse(E.cy,x))return 0;
            if(inlineLink)return *dest?1:-1;
            char label[MD_LINK_MAX];if(!mdNavLabel(s,refA,refB,label,sizeof(label)))return 0;
            mdNavWork=-1;
            if(mdNavReference(label,dest))return 1;
            return explicitRef?-1:0;
        }
        x=end-1;
    }return 0;
}
static int editorMarkdownLinkAt(char dest[static MD_LINK_MAX]){
    mdNavWork=MD_LINK_ROW_MAX*40;
    int result=editorMarkdownLinkAtImpl(dest);mdNavWork=-1;return result;
}
static int mdNavHex(unsigned char c){if(c>='0'&&c<='9')return c-'0';if(c>='a'&&c<='f')return c-'a'+10;if(c>='A'&&c<='F')return c-'A'+10;return -1;}
static int mdNavDecode(const char *s,char *out,size_t cap){
    size_t n=0;for(size_t i=0;s[i];i++){
        unsigned char c=(unsigned char)s[i];if(c=='%'){if(!s[i+1]||!s[i+2])return 0;int a=mdNavHex(s[i+1]),b=mdNavHex(s[i+2]);if(a<0||b<0)return 0;c=(unsigned char)(a*16+b);i+=2;}
        if(c<32||c==127||n+1>=cap)return 0;
        out[n++]=(char)c;
    }out[n]=0;return 1;
}
/* GitHub-style basic slugs: Unicode case folding via locale, spaces become
   hyphens, punctuation removed; inline link labels retain their visible text. */
static int mdNavSlug(const char *s,int a,int b,char *out,size_t cap,int target){
    size_t j=0;
    while(a<b&&mdNavSpace((unsigned char)s[a]))a++;
    while(b>a&&mdNavSpace((unsigned char)s[b-1]))b--;
    for(int x=a;x<b;){
        if(!target&&s[x]==']'&&x+1<b&&s[x+1]=='('){char unused[MD_LINK_MAX];int end=mdNavDestination(s,b,x+2,1,unused);if(end>0){x=end;continue;}}
        int cp,k=utf8Decode(s+x,b-x,&cp);if(k<=0||cp<0)return 0;x+=k;
        if(cp==' '||cp=='\t')cp='-';
        else if(!target && cp!='-'&&cp!='_'&&!iswalnum((wint_t)cp)&&!(cp>=0x300&&cp<=0x36f))continue;
        char bytes[4];int n=utf8Encode((int)towlower((wint_t)cp),bytes);if(!n||j+(size_t)n>=cap)return 0;memcpy(out+j,bytes,(size_t)n);j+=(size_t)n;
    }out[j]=0;return j>0;
}
static unsigned long mdNavHash(const char *s){unsigned long h=2166136261u;while(*s){h^=(unsigned char)*s++;h*=16777619u;}return h;}
static size_t mdNavSlot(char **set,size_t mask,const char *s){size_t i=(size_t)mdNavHash(s)&mask;while(set[i]&&strcmp(set[i],s))i=(i+1)&mask;return i;}
static void editorMarkdownAnchorClear(void){
    for(size_t i=0;i<E.mdAnchorCapacity;i++)free(E.mdAnchors[i]);
    free(E.mdAnchors);free(E.mdAnchorRows);E.mdAnchors=NULL;E.mdAnchorRows=NULL;E.mdAnchorCapacity=0;
}
static int editorMarkdownAnchorFind(const char *anchor){
    if(E.hexView||E.syntaxLanguage!=SYNTAX_MARKDOWN||E.textBytes>SYNTAX_MAX_BYTES)return -1;
    if(!E.mdHeadingValid||E.mdHeadingRevision!=E.mdRevision){editorSyntaxParse();if(!E.syntaxTree||E.syntaxLimited||!editorMarkdownFoldIndex(ts_tree_root_node(E.syntaxTree)))return -1;}
    if(E.mdHeadingCount>65536)return -1;
    char wanted[MD_LINK_MAX];if(!mdNavSlug(anchor,0,(int)strlen(anchor),wanted,sizeof(wanted),1))return -1;
    if(E.mdAnchorCapacity && E.mdAnchorRevision==E.mdRevision){
        size_t slot=mdNavSlot(E.mdAnchors,E.mdAnchorCapacity-1,wanted);
        return E.mdAnchors[slot]?E.mdAnchorRows[slot]:-1;
    }
    editorMarkdownAnchorClear();
    size_t cap=2;while(cap<E.mdHeadingCount*2+1)cap*=2;
    char **set=calloc(cap,sizeof(*set));size_t *next=calloc(cap,sizeof(*next));if(!set||!next){free(set);free(next);return -1;}
    int *rows=calloc(cap,sizeof(*rows));if(!rows){free(set);free(next);return -1;}
    int complete=1;
    for(size_t i=0;i<E.mdHeadingCount;i++){
        markdownHeadingFold *h=&E.mdHeadings[i];if(!h->level)continue;
        erow *r=&E.row[h->row];int a=0,b=r->size;
        while(a<b&&mdNavSpace((unsigned char)r->chars[a]))a++;
        if(a<b&&r->chars[a]=='#'){while(a<b&&r->chars[a]=='#')a++;while(b>a&&mdNavSpace((unsigned char)r->chars[b-1]))b--;int end=b;while(b>a&&r->chars[b-1]=='#')b--;if(b==end||b==a||!mdNavSpace((unsigned char)r->chars[b-1]))b=end;}
        char base[MD_LINK_MAX],slug[MD_LINK_MAX];if(!mdNavSlug(r->chars,a,b,base,sizeof(base),0))continue;
        memcpy(slug,base,strlen(base)+1);size_t slot=mdNavSlot(set,cap-1,slug);
        /* Duplicate headings share a base; suffix collisions are also skipped. */
        size_t baseSlot=slot; size_t suffix=next[baseSlot]?next[baseSlot]:1;
        for(;set[slot];suffix++){int n=snprintf(slug,sizeof(slug),"%s-%zu",base,suffix);if(n<0||(size_t)n>=sizeof(slug)){slot=cap;break;}slot=mdNavSlot(set,cap-1,slug);}
        if(slot==cap)continue;
        next[baseSlot]=suffix;
        set[slot]=strdup(slug);if(!set[slot]){complete=0;break;}
        rows[slot]=h->row;
    }
    free(next);
    if(!complete){for(size_t i=0;i<cap;i++)free(set[i]);free(set);free(rows);return -1;}
    E.mdAnchors=set;E.mdAnchorRows=rows;E.mdAnchorCapacity=cap;E.mdAnchorRevision=E.mdRevision;
    size_t slot=mdNavSlot(set,cap-1,wanted);return set[slot]?rows[slot]:-1;
}
static int mdNavExternal(const char *s){
    const char *p=NULL;int mail=0;
    if(!strncasecmp(s,"https://",8))p=s+8;else if(!strncasecmp(s,"http://",7))p=s+7;else if(!strncasecmp(s,"mailto:",7)){p=s+7;mail=1;}
    else {if(s[0]=='/'&&s[1]=='/')return -1;const char *q=strchr(s,':'),*slash=strchr(s,'/'),*hash=strchr(s,'#');return q&&(!slash||q<slash)&&(!hash||q<hash)?-1:0;}
    if(!*p||(!mail&&(*p=='/'||*p=='?'||*p=='#')))return -1;
    if(mail){
        const char *q=strchr(p,'?'),*end=q?q:p+strlen(p),*at=memchr(p,'@',(size_t)(end-p));
        if(!at||at==p||at+1==end)return -1;
    }else{
        const char *end=p+strcspn(p,"/?#"),*host=p;
        const char *at=memchr(p,'@',(size_t)(end-p));if(at)host=at+1;
        if(host==end||*host==':'||*host=='.')return -1;
    }
    for(size_t i=0;s[i];i++){
        unsigned char c=(unsigned char)s[i];if(c<=32||c==127||c=='\\')return -1;
        if(c=='%'){if(!s[i+1]||!s[i+2])return -1;int a=mdNavHex(s[i+1]),b=mdNavHex(s[i+2]);if(a<0||b<0||a*16+b<32||a*16+b==127)return -1;i+=2;}
    }return 1;
}
static void editorReapLinkOpen(void){
    for(size_t i=0;i<mdOpenCount;){int status=0;pid_t p=waitpid(mdOpenJobs[i],&status,WNOHANG);if(p>0||(p<0&&errno==ECHILD)){
        if(p>0&&(!WIFEXITED(status)||WEXITSTATUS(status))){editorSetStatusMessage(" External opener failed");screenChanged=1;}
        mdOpenJobs[i]=mdOpenJobs[--mdOpenCount];
    }else i++;}
}
static int editorMarkdownOpenExternal(char *url){
    editorReapLinkOpen();if(mdOpenCount==MD_OPEN_MAX){editorSetStatusMessage(" Too many external open requests");return 0;}
#if defined(__APPLE__)
    char *argv[]={"/usr/bin/open",url,NULL};
#else
    char *argv[]={"xdg-open",url,NULL};
#endif
    posix_spawn_file_actions_t actions;int err=posix_spawn_file_actions_init(&actions);if(err){editorSetStatusMessage(" Open failed: %s",strerror(err));return 0;}
    for(int fd=0;fd<3&&!err;fd++)err=posix_spawn_file_actions_addopen(&actions,fd,"/dev/null",fd==0?O_RDONLY:O_WRONLY,0);
    pid_t pid=0;if(!err)err=posix_spawnp(&pid,argv[0],&actions,NULL,argv,environ);posix_spawn_file_actions_destroy(&actions);
    if(err){editorSetStatusMessage(" Open failed: %s",strerror(err));return 0;}
    mdOpenJobs[mdOpenCount++]=pid;editorSetStatusMessage(" External opener started");return 1;
}
/* Resolve relative to the current file's canonical directory, never cwd. */
static char *mdNavPath(const char *path){
    if(!*path)return NULL;
    if(path[0]=='/')return realpath(path,NULL);
    const char *base=E.canonicalPath?E.canonicalPath:E.filename;if(!base)return NULL;
    char *resolved=NULL;if(base[0]!='/'){resolved=realpath(base,NULL);if(!resolved)return NULL;base=resolved;}
    const char *slash=strrchr(base,'/');if(!slash){free(resolved);return NULL;}
    size_t n=(size_t)(slash-base)+1,m=strlen(path);if(n+m>=PATH_MAX){free(resolved);errno=ENAMETOOLONG;return NULL;}
    char joined[PATH_MAX];memcpy(joined,base,n);memcpy(joined+n,path,m+1);free(resolved);return realpath(joined,NULL);
}
/* HTML preview uses the source buffer's HTML tree and a bounded CSS cascade.
   A preview owns only the terminal rows, so scrolling does not reparse it. */
#define HTML_PREVIEW_OUTPUT_BYTES (4u * 1024u * 1024u)
#define HTML_PREVIEW_LINES 12000
#define HTML_PREVIEW_RULES 512
#define HTML_PREVIEW_CELLS 300000

typedef struct htmlSpan { const char *text; size_t length; } htmlSpan;
typedef struct htmlElement {
    htmlSpan tag, id, classes;
    const struct htmlElement *parent;
    int listIndex;
} htmlElement;

enum htmlProperty {
    HTML_FG, HTML_BG, HTML_BOLD, HTML_ITALIC, HTML_UNDERLINE, HTML_STRIKE,
    HTML_ALIGN, HTML_DISPLAY, HTML_PRE, HTML_MARGIN_TOP, HTML_MARGIN_BOTTOM,
    HTML_PADDING_LEFT, HTML_PROPERTIES
};
enum { HTML_INLINE, HTML_BLOCK, HTML_HIDDEN };
enum { HTML_LEFT, HTML_CENTER, HTML_RIGHT };

typedef struct htmlDeclarations {
    unsigned present, important;
    int value[HTML_PROPERTIES];
} htmlDeclarations;
typedef struct htmlRule {
    char selector[160];
    htmlDeclarations declarations;
} htmlRule;
typedef struct htmlRenderer {
    htmlPreview *preview;
    const char *source;
    size_t length, cssBytes, outputBytes;
    TSParser *css;
    htmlRule *rules;
    size_t rulesUsed;
    int64_t deadline;
    abuf line;
    int columns, indent, lineIndent, align, background, blockBackground, gap, space;
    int lastFg, lastBg, lastAttrs;
    int cssFiles;
    int maxLines;
    TSPoint point;
    size_t lineFirst;
    int synthetic;
} htmlRenderer;

static htmlSpan htmlTrim(htmlSpan value) {
    while (value.length && isspace((unsigned char)*value.text)) { value.text++; value.length--; }
    while (value.length && isspace((unsigned char)value.text[value.length-1])) value.length--;
    return value;
}

static int htmlEqual(htmlSpan value, const char *word) {
    return value.length == strlen(word) && !strncasecmp(value.text, word, value.length);
}

static htmlSpan htmlNodeSpan(TSNode node, const char *source, size_t length) {
    if (ts_node_is_null(node)) return (htmlSpan){"",0};
    uint32_t first = ts_node_start_byte(node), end = ts_node_end_byte(node);
    return first <= end && end <= length ? (htmlSpan){source+first,end-first} : (htmlSpan){"",0};
}

static TSNode htmlChild(TSNode node, const char *type) {
    uint32_t count = ts_node_named_child_count(node);
    for (uint32_t i = 0; i < count; i++) {
        TSNode child = ts_node_named_child(node, i);
        if (!strcmp(ts_node_type(child), type)) return child;
    }
    return (TSNode){0};
}

static TSNode htmlAttributeNode(const htmlRenderer *doc, TSNode start, const char *name) {
    uint32_t count = ts_node_named_child_count(start);
    for (uint32_t i = 1; i < count; i++) {
        TSNode attr = ts_node_named_child(start, i);
        if (strcmp(ts_node_type(attr), "attribute") ||
            !htmlEqual(htmlNodeSpan(ts_node_named_child(attr,0),doc->source,doc->length),name)) continue;
        TSNode value = ts_node_named_child(attr, 1);
        if (!ts_node_is_null(value) && !strcmp(ts_node_type(value), "quoted_attribute_value"))
            value = ts_node_named_child(value, 0);
        return value;
    }
    return (TSNode){0};
}

static htmlSpan htmlAttribute(const htmlRenderer *doc, TSNode start, const char *name) {
    return htmlNodeSpan(htmlAttributeNode(doc,start,name),doc->source,doc->length);
}

static int htmlHexValue(unsigned char c) {
    if (c >= '0' && c <= '9') return c-'0';
    c = (unsigned char)tolower(c);
    return c >= 'a' && c <= 'f' ? c-'a'+10 : -1;
}

static int htmlColor(htmlSpan value) {
    static const struct { const char *name; int rgb; } colors[] = {
        {"black",0x000000},{"white",0xffffff},{"red",0xff0000},{"green",0x008000},
        {"blue",0x0000ff},{"yellow",0xffff00},{"orange",0xffa500},{"purple",0x800080},
        {"gray",0x808080},{"grey",0x808080},{"silver",0xc0c0c0},{"teal",0x008080},
        {"cyan",0x00ffff},{"aqua",0x00ffff},{"magenta",0xff00ff},{"fuchsia",0xff00ff},
        {"rebeccapurple",0x663399},{"lime",0x00ff00},{"navy",0x000080},{"pink",0xffc0cb},
        {"maroon",0x800000},{"olive",0x808000},{"tomato",0xff6347},{"coral",0xff7f50},
        {"steelblue",0x4682b4},{"gold",0xffd700},{"whitesmoke",0xf5f5f5}
    };
    if (value.length && *value.text == '#' && (value.length == 4 || value.length == 7)) {
        int rgb = 0;
        for (size_t i = 1; i < value.length; i++) {
            int digit = htmlHexValue((unsigned char)value.text[i]);
            if (digit < 0) return -2;
            rgb = value.length == 4 ? (rgb << 8) | digit*17 : (rgb << 4) | digit;
        }
        return rgb;
    }
    if (value.length > 5 && value.length < 48 && !strncasecmp(value.text,"rgb(",4)) {
        char text[48];
        memcpy(text,value.text,value.length); text[value.length]='\0';
        unsigned red, green, blue;
        int used = 0;
        if (sscanf(text+4," %3u , %3u , %3u )%n",&red,&green,&blue,&used) == 3 &&
            used && (size_t)used+4 == value.length && red <= 255 && green <= 255 && blue <= 255)
            return (int)(red<<16 | green<<8 | blue);
    }
    for (size_t i=0;i<sizeof(colors)/sizeof(*colors);i++)
        if (htmlEqual(value,colors[i].name)) return colors[i].rgb;
    return htmlEqual(value,"transparent") || htmlEqual(value,"initial") ? -1 : -2;
}

static void htmlSetDeclaration(htmlDeclarations *decl, int property, int value, int important) {
    unsigned bit = 1u << property;
    if (!important && (decl->important & bit)) return;
    decl->present |= bit;
    if (important) decl->important |= bit;
    decl->value[property] = value;
}

static void htmlAddDeclaration(htmlDeclarations *decl, htmlSpan name, htmlSpan value, int important) {
    static const char *const names[] = {
        "color","background-color","font-weight","font-style","text-decoration-line",NULL,
        "text-align","display","white-space","margin-top","margin-bottom","padding-left"
    };
    name=htmlTrim(name); value=htmlTrim(value);
    if (!value.length) return;
    int property=0, n=0;
    while (property < HTML_PROPERTIES && (!names[property] || !htmlEqual(name,names[property]))) property++;
    if (htmlEqual(name,"background")) property=HTML_BG;
    if (htmlEqual(name,"text-decoration")) property=HTML_UNDERLINE;
    switch (property) {
        case HTML_FG: case HTML_BG:
            n=htmlColor(value);
            if (n < -1) return;
            break;
        case HTML_BOLD:
            if (htmlEqual(value,"bold") || htmlEqual(value,"bolder")) n=1;
            else if (value.length==3 && value.text[0]>='1' && value.text[0]<='9' &&
                     value.text[1]=='0' && value.text[2]=='0') n=value.text[0]>='6';
            else if (!htmlEqual(value,"normal") && !htmlEqual(value,"lighter")) return;
            break;
        case HTML_ITALIC:
            n=htmlEqual(value,"italic") || htmlEqual(value,"oblique");
            if (!n && !htmlEqual(value,"normal")) return;
            break;
        case HTML_UNDERLINE: {
            int strike=0;
            htmlSpan rest=value;
            while (rest.length) {
                size_t end=0;
                while (end<rest.length && !isspace((unsigned char)rest.text[end])) end++;
                htmlSpan token={rest.text,end};
                if (htmlEqual(token,"underline")) n=1;
                else if (htmlEqual(token,"line-through")) strike=1;
                else if (!htmlEqual(token,"none")) return;
                rest=htmlTrim((htmlSpan){rest.text+end,rest.length-end});
            }
            htmlSetDeclaration(decl,HTML_STRIKE,strike,important);
            break;
        }
        case HTML_ALIGN:
            if (htmlEqual(value,"center")) n=HTML_CENTER;
            else if (htmlEqual(value,"right") || htmlEqual(value,"end")) n=HTML_RIGHT;
            else if (!htmlEqual(value,"left") && !htmlEqual(value,"start")) return;
            break;
        case HTML_DISPLAY:
            if (htmlEqual(value,"none")) n=HTML_HIDDEN;
            else if (htmlEqual(value,"block") || htmlEqual(value,"list-item")) n=HTML_BLOCK;
            else if (!htmlEqual(value,"inline") && !htmlEqual(value,"inline-block")) return;
            break;
        case HTML_PRE:
            n=htmlEqual(value,"pre") || htmlEqual(value,"pre-wrap");
            if (!n && !htmlEqual(value,"normal")) return;
            break;
        case HTML_MARGIN_TOP: case HTML_MARGIN_BOTTOM: case HTML_PADDING_LEFT: {
            size_t end=0;
            while (end<value.length && end<5 && isdigit((unsigned char)value.text[end]))
                n=n*10+(value.text[end++]-'0');
            if (!end) return;
            if (htmlEqual((htmlSpan){value.text+end,value.length-end},"px"))
                n=(n+(property==HTML_PADDING_LEFT?4:8))/(property==HTML_PADDING_LEFT?8:16);
            else if (end!=value.length || n) return;
            n=n>8?8:n;
            break;
        }
        default: return;
    }
    htmlSetDeclaration(decl,property,n,important);
}

static htmlDeclarations htmlInlineCss(htmlSpan text) {
    htmlDeclarations decl={0};
    while (text.length) {
        size_t end=0, colon=SIZE_MAX;
        while (end<text.length && text.text[end]!=';') {
            if (text.text[end]==':' && colon==SIZE_MAX) colon=end;
            end++;
        }
        if (colon!=SIZE_MAX) {
            htmlSpan value=htmlTrim((htmlSpan){text.text+colon+1,end-colon-1});
            const char *bang=memchr(value.text,'!',value.length);
            int important=0;
            if (bang) {
                size_t offset=(size_t)(bang-value.text);
                important=htmlEqual(htmlTrim((htmlSpan){bang+1,value.length-offset-1}),"important");
                if (important) value.length=offset;
            }
            htmlAddDeclaration(&decl,(htmlSpan){text.text,colon},value,important);
        }
        size_t consumed=end+(end<text.length);
        text.text+=consumed; text.length-=consumed;
    }
    return decl;
}

static const char *htmlCssRead(void *payload, uint32_t offset, TSPoint point, uint32_t *length) {
    (void)point;
    const htmlSpan *style=payload;
    *length=offset<style->length?(uint32_t)(style->length-offset):0;
    return *length?style->text+offset:"";
}

static void htmlLoadCss(htmlRenderer *doc, htmlSpan text) {
    if (!text.length || text.length > HTML_PREVIEW_BYTES-doc->cssBytes || editorNowMs()>=doc->deadline) return;
    if (!doc->css) {
        doc->css=ts_parser_new();
        if (!doc->css || !ts_parser_set_language(doc->css,tree_sitter_css())) {
            if (doc->css) ts_parser_delete(doc->css);
            doc->css=NULL;
            return;
        }
    }
    doc->cssBytes+=text.length;
    int64_t remaining=doc->deadline-editorNowMs();
    if (remaining<=0) return;
    TSInput input={.payload=&text,.read=htmlCssRead,.encoding=TSInputEncodingUTF8};
    TSTree *tree=editorParseWithBudget(doc->css,NULL,input,(int)remaining,0);
    if (!tree) return;
    TSNode root=ts_tree_root_node(tree);
    uint32_t count=ts_node_named_child_count(root);
    for (uint32_t i=0;i<count && doc->rulesUsed<HTML_PREVIEW_RULES;i++) {
        TSNode rule=ts_node_named_child(root,i);
        if (strcmp(ts_node_type(rule),"rule_set")) continue;
        TSNode selectors=htmlChild(rule,"selectors"), block=htmlChild(rule,"block");
        if (ts_node_is_null(selectors)||ts_node_is_null(block)) continue;
        htmlDeclarations decl={0};
        uint32_t declarations=ts_node_named_child_count(block);
        for (uint32_t j=0;j<declarations;j++) {
            TSNode node=ts_node_named_child(block,j);
            if (strcmp(ts_node_type(node),"declaration")) continue;
            TSNode prop=htmlChild(node,"property_name");
            if (ts_node_is_null(prop)) continue;
            htmlSpan name=htmlNodeSpan(prop,text.text,text.length), raw=htmlNodeSpan(node,text.text,text.length);
            size_t offset=(size_t)(name.text-raw.text)+name.length;
            if (offset>=raw.length) continue;
            const char *colon=memchr(raw.text+offset,':',raw.length-offset);
            if (!colon) continue;
            TSNode flag=htmlChild(node,"important");
            int important=!ts_node_is_null(flag);
            size_t end=important?(size_t)(ts_node_start_byte(flag)-ts_node_start_byte(node)):raw.length;
            const char *value=colon+1;
            size_t start=(size_t)(value-raw.text);
            if (end<=start) continue;
            if (raw.text[end-1]==';') end--;
            htmlAddDeclaration(&decl,name,(htmlSpan){value,end-start},important);
        }
        if (!decl.present) continue;
        uint32_t n=ts_node_named_child_count(selectors);
        for (uint32_t j=0;j<n && doc->rulesUsed<HTML_PREVIEW_RULES;j++) {
            TSNode node=ts_node_named_child(selectors,j);
            if (!strcmp(ts_node_type(node),"comment")) continue;
            htmlSpan selector=htmlTrim(htmlNodeSpan(node,text.text,text.length));
            if (!selector.length || selector.length>=sizeof(doc->rules[0].selector)) continue;
            htmlRule *out=&doc->rules[doc->rulesUsed++];
            memcpy(out->selector,selector.text,selector.length);
            out->selector[selector.length]='\0';
            out->declarations=decl;
        }
    }
    ts_tree_delete(tree);
}

static void htmlLinkedCss(htmlRenderer *doc, TSNode tag) {
    htmlSpan rel=htmlTrim(htmlAttribute(doc,tag,"rel")), href=htmlTrim(htmlAttribute(doc,tag,"href"));
    if (!htmlEqual(rel,"stylesheet") || !href.length || href.length>=PATH_MAX || doc->cssFiles>=8 ||
        doc->cssBytes>=HTML_PREVIEW_BYTES) return;
    char ref[PATH_MAX], decoded[PATH_MAX];
    memcpy(ref,href.text,href.length); ref[href.length]='\0';
    if (ref[0]=='/' || mdNavExternal(ref)!=0 || strchr(ref,'?') || strchr(ref,'#') ||
        !mdNavDecode(ref,decoded,sizeof(decoded)) || decoded[0]=='/') return;
    char *path=mdNavPath(decoded);
    if (!path) return;
    int fd=open(path,O_RDONLY|O_CLOEXEC|O_NONBLOCK|O_NOFOLLOW);
    free(path);
    if (fd<0) return;
    struct stat info;
    if (!fstat(fd,&info) && S_ISREG(info.st_mode) && info.st_size>0 &&
        (uintmax_t)info.st_size<=HTML_PREVIEW_BYTES-doc->cssBytes) {
        doc->cssFiles++;
        size_t length=(size_t)info.st_size, used=0;
        char *data=xmalloc(length);
        while (used<length) {
            ssize_t n=read(fd,data+used,length-used);
            if (n<0 && errno==EINTR) continue;
            if (n<=0) break;
            used+=(size_t)n;
        }
        if (used==length) htmlLoadCss(doc,(htmlSpan){data,length});
        free(data);
    }
    close(fd);
}

static void htmlCollectCss(htmlRenderer *doc, TSNode node, int depth) {
    if (depth>=80 || editorNowMs()>=doc->deadline || doc->cssBytes>=HTML_PREVIEW_BYTES) return;
    const char *type=ts_node_type(node);
    if (!strcmp(type,"style_element")) {
        htmlLoadCss(doc,htmlNodeSpan(htmlChild(node,"raw_text"),doc->source,doc->length));
        return;
    }
    if (!strcmp(type,"script_element")) return;
    if (!strcmp(type,"start_tag") || !strcmp(type,"self_closing_tag")) {
        if (htmlEqual(htmlNodeSpan(ts_node_named_child(node,0),doc->source,doc->length),"link"))
            htmlLinkedCss(doc,node);
        return;
    }
    if (strcmp(type,"document") && strcmp(type,"element") && strcmp(type,"ERROR")) return;
    uint32_t count=ts_node_named_child_count(node);
    for (uint32_t i=0;i<count;i++) htmlCollectCss(doc,ts_node_named_child(node,i),depth+1);
}

static int htmlHasClass(htmlSpan list, htmlSpan name) {
    while ((list=htmlTrim(list)).length) {
        size_t n=0;
        while (n<list.length && !isspace((unsigned char)list.text[n])) n++;
        if (n==name.length && !memcmp(list.text,name.text,n)) return 1;
        list.text+=n; list.length-=n;
    }
    return 0;
}

static int htmlMatchCompound(htmlSpan selector, const htmlElement *element) {
    size_t i=0;
    int rank=0;
    char prefix=0;
    while (i<selector.length) {
        if (selector.text[i]=='.' || selector.text[i]=='#') prefix=selector.text[i++];
        else if (selector.text[i]=='*' && i==0) { i++; continue; }
        else if (i) return -1;
        size_t first=i;
        while (i<selector.length && (isalnum((unsigned char)selector.text[i]) ||
              selector.text[i]=='-' || selector.text[i]=='_')) i++;
        size_t n=i-first;
        if (!n) return -1;
        htmlSpan value={selector.text+first,n};
        if (prefix=='#') {
            if (element->id.length!=n || memcmp(element->id.text,value.text,n)) return -1;
            rank+=65536;
        } else if (prefix=='.') {
            if (!htmlHasClass(element->classes,value)) return -1;
            rank+=256;
        } else {
            if (element->tag.length!=n || strncasecmp(element->tag.text,value.text,n)) return -1;
            rank++;
        }
    }
    return rank;
}

static int htmlMatchSelector(htmlSpan selector, const htmlElement *element, int budget, int *probes) {
    if (!element || !budget || --*probes<0) return -1;
    selector=htmlTrim(selector);
    size_t split=selector.length;
    while (split && selector.text[split-1]!='>' && !isspace((unsigned char)selector.text[split-1])) split--;
    if (split==selector.length) return -1;
    int rank=htmlMatchCompound((htmlSpan){selector.text+split,selector.length-split},element);
    if (rank<0 || !split) return rank;
    htmlSpan left=htmlTrim((htmlSpan){selector.text,split});
    if (!left.length) return -1;
    int child=left.text[left.length-1]=='>';
    if (child) left.length--;
    for (element=element->parent;element && *probes>0;element=element->parent) {
        int rest=htmlMatchSelector(left,element,budget-1,probes);
        if (rest>=0) return rank+rest;
        if (child) break;
    }
    return -1;
}

static void htmlCascade(int style[HTML_PROPERTIES], int rank[HTML_PROPERTIES],
                        htmlDeclarations decl, int specificity) {
    for (int i=0;i<HTML_PROPERTIES;i++) {
        unsigned bit=1u<<i;
        if (!(decl.present&bit)) continue;
        int priority=specificity+((decl.important&bit)?1<<28:0);
        if (priority<rank[i]) continue;
        rank[i]=priority; style[i]=decl.value[i];
    }
}

static void htmlColorSequence(abuf *line, int color, int background) {
    char seq[32];
    int n= color<0 ? snprintf(seq,sizeof(seq),"\x1b[%dm",background?49:39) :
        snprintf(seq,sizeof(seq),"\x1b[%d;2;%d;%d;%dm",background?48:38,
                 (color>>16)&255,(color>>8)&255,color&255);
    abAppend(line,seq,(size_t)n);
}

static int htmlStyleAttrs(const int style[HTML_PROPERTIES]) {
    return (style[HTML_BOLD]?MD_BOLD:0) | (style[HTML_ITALIC]?MD_ITALIC:0) |
        (style[HTML_UNDERLINE]?MD_UNDERLINE:0) | (style[HTML_STRIKE]?MD_STRIKE:0);
}

static void htmlCellStyle(htmlRenderer *doc, const int style[HTML_PROPERTIES]) {
    int attrs=htmlStyleAttrs(style);
    if (doc->lastFg!=style[HTML_FG]) {
        if (style[HTML_FG]<0) abAppend(&doc->line,MOCHA_TEXT,sizeof(MOCHA_TEXT)-1);
        else htmlColorSequence(&doc->line,style[HTML_FG],0);
        doc->lastFg=style[HTML_FG];
    }
    if (doc->lastBg!=style[HTML_BG]) {
        if (style[HTML_BG]<0) abAppend(&doc->line,MOCHA_BASE_BG,sizeof(MOCHA_BASE_BG)-1);
        else htmlColorSequence(&doc->line,style[HTML_BG],1);
        doc->lastBg=style[HTML_BG];
    }
    if (doc->lastAttrs!=attrs) {
        abAppend(&doc->line,"\x1b[22;23;24;29m",sizeof("\x1b[22;23;24;29m")-1);
        if (attrs&MD_BOLD) abAppend(&doc->line,"\x1b[1m",4);
        if (attrs&MD_ITALIC) abAppend(&doc->line,"\x1b[3m",4);
        if (attrs&MD_UNDERLINE) abAppend(&doc->line,"\x1b[4m",4);
        if (attrs&MD_STRIKE) abAppend(&doc->line,"\x1b[9m",4);
        doc->lastAttrs=attrs;
    }
}

static htmlPreviewLine *htmlAddLine(htmlRenderer *doc) {
    htmlPreview *preview=doc->preview;
    if (preview->count>=(size_t)doc->maxLines) {
        preview->limited=1;
        return NULL;
    }
    if (preview->count==preview->capacity) {
        preview->capacity=editorGrowCapacity(preview->capacity,preview->count+1);
        preview->lines=xrealloc(preview->lines,preview->capacity*sizeof(*preview->lines));
    }
    htmlPreviewLine *line=&preview->lines[preview->count++];
    *line=(htmlPreviewLine){.first=preview->cellCount,.end=preview->cellCount,
        .firstSource=(int)doc->point.row,.lastSource=(int)doc->point.row};
    return line;
}

static void htmlFinishLine(htmlRenderer *doc, int allowEmpty) {
    doc->space=0;
    if (!doc->columns && !allowEmpty) return;
    htmlPreviewLine *line=htmlAddLine(doc);
    if (line && doc->columns) {
        abuf *row=&line->paint;
        line->first=doc->lineFirst; line->end=doc->preview->cellCount;
        line->firstSource=(int)doc->preview->cells[line->first].source.row;
        line->lastSource=(int)doc->preview->cells[line->end-1].source.row;
        row->cap=64;
        row->b=xmalloc(row->cap);
        int rest=doc->preview->width-doc->lineIndent-doc->columns;
        int leading=doc->align==HTML_CENTER ? rest/2 : doc->align==HTML_RIGHT ? rest : 0;
        if (doc->background>=0) htmlColorSequence(row,doc->background,1);
        editorDrawSpaces(row,doc->lineIndent+leading);
        line->prefix=row->len;
        line->leading=doc->lineIndent+leading;
        abAppend(row,doc->line.b,doc->line.len);
        if (doc->background>=0) {
            htmlColorSequence(row,doc->background,1);
            editorDrawSpaces(row,rest-leading);
        }
        abAppend(row,MOCHA_EDITOR_STYLE,sizeof(MOCHA_EDITOR_STYLE)-1);
        if (row->len>HTML_PREVIEW_OUTPUT_BYTES-doc->outputBytes) {
            free(row->b);
            doc->preview->count--;
            doc->preview->cellCount=doc->lineFirst;
            doc->preview->limited=1;
        } else doc->outputBytes+=row->len;
    } else if (!line && doc->columns) doc->preview->cellCount=doc->lineFirst;
    doc->columns=0; doc->line.len=0;
    doc->lastFg=doc->lastBg=-2; doc->lastAttrs=0;
}

static void htmlPutCell(htmlRenderer *doc, const int style[HTML_PROPERTIES], const char *s, int n, int columns) {
    htmlPreview *page=doc->preview;
    if (page->limited || page->cellCount>=HTML_PREVIEW_CELLS) { page->limited=1; return; }
    int width=doc->preview->width;
    if (columns>width) { s="?"; n=columns=1; }
    if (doc->columns && doc->lineIndent+doc->columns+columns>width) htmlFinishLine(doc,0);
    if (!doc->columns) {
        while (doc->gap>0) { if (!htmlAddLine(doc)) return; doc->gap--; }
        doc->lineFirst=page->cellCount;
        doc->lineIndent=doc->indent<width-columns?doc->indent:width-columns;
        doc->align=style[HTML_ALIGN];
        doc->background=doc->blockBackground;
        doc->lastBg=doc->background;
    }
    /* A line can contain text from multiple source rows. Give each run a
       complete style so the editor can draw either side of a revealed row. */
    if (doc->columns && page->cellCount && page->cells[page->cellCount-1].source.row!=doc->point.row) {
        doc->lastFg=doc->lastBg=-2;
        doc->lastAttrs=-1;
    }
    if (page->cellCount==page->cellCapacity) {
        page->cellCapacity=editorGrowCapacity(page->cellCapacity,page->cellCount+1);
        page->cells=xrealloc(page->cells,page->cellCapacity*sizeof(*page->cells));
    }
    page->cells[page->cellCount++]=(htmlPreviewCell){doc->point,doc->columns,doc->line.len};
    htmlCellStyle(doc,style);
    abAppend(&doc->line,s,(size_t)n);
    doc->columns+=columns;
}

static int htmlWordWidth(const char *s, int length, int limit) {
    int width=0;
    while (length && width<=limit && !isspace((unsigned char)*s)) {
        int cells, cp;
        int n=utf8Unit(s,length,width,&cells,&cp);
        s+=n; length-=n; width+=cells;
    }
    return width;
}

static void htmlText(htmlRenderer *doc, htmlSpan span, const int style[HTML_PROPERTIES]) {
    int length=(int)span.length;
    for (int i=0;i<length && !doc->preview->limited;) {
        int cp, columns;
        int bytes=utf8Unit(span.text+i,length-i,doc->columns,&columns,&cp);
        if (cp>=0 && cp<128 && isspace((unsigned char)cp)) {
            if (style[HTML_PRE]) {
                if (cp=='\n') htmlFinishLine(doc,1);
                else if (cp!='\r') {
                    for (int k=0;k<columns;k++) htmlPutCell(doc,style," ",1,1);
                }
            } else if (doc->columns) doc->space=1;
            if (!doc->synthetic) {
                if (cp=='\n') { doc->point.row++; doc->point.column=0; }
                else doc->point.column+=(uint32_t)bytes;
            }
            i+=bytes;
            continue;
        }
        if (doc->space && doc->columns) {
            int room=doc->preview->width-doc->lineIndent;
            int word=htmlWordWidth(span.text+i,length-i,room);
            if (doc->columns+1+word>room) htmlFinishLine(doc,0);
            else {
                TSPoint point=doc->point;
                /* Collapsed whitespace has no independent source caret. */
                doc->point=doc->preview->cells[doc->preview->cellCount-1].source;
                htmlPutCell(doc,style," ",1,1);
                doc->point=point;
            }
        }
        doc->space=0;
        if (utf8Width(cp)<1) htmlPutCell(doc,style,"?",1,1);
        else htmlPutCell(doc,style,span.text+i,bytes,columns);
        if (!doc->synthetic) doc->point.column+=(uint32_t)bytes;
        i+=bytes;
    }
}

static void htmlSyntheticText(htmlRenderer *doc, htmlSpan span, const int style[HTML_PROPERTIES]) {
    doc->synthetic=1;
    htmlText(doc,span,style);
    doc->synthetic=0;
}

static void htmlEntity(htmlRenderer *doc, htmlSpan span, const int style[HTML_PROPERTIES]) {
    static const struct { const char *name; int cp; } entities[] = {
        {"&amp;",'&'},{"&lt;",'<'},{"&gt;",'>'},{"&quot;",'"'},{"&apos;",'\''},
        {"&nbsp;",0xa0},{"&copy;",0xa9},{"&reg;",0xae},{"&ndash;",0x2013},
        {"&mdash;",0x2014},{"&hellip;",0x2026},{"&bull;",0x2022}
    };
    int cp=-1;
    if (span.length>3 && span.text[1]=='#' && span.text[span.length-1]==';') {
        size_t i=2;
        int hex=span.text[i]=='x' || span.text[i]=='X';
        if (hex) i++;
        cp=i<span.length-1?0:-1;
        for (;cp>=0 && i<span.length-1;i++) {
            int digit=htmlHexValue((unsigned char)span.text[i]);
            if (digit<0 || digit>=(hex?16:10) || cp>0x10ffff/(hex?16:10)) cp=-1;
            else cp=cp*(hex?16:10)+digit;
        }
    } else {
        for (size_t i=0;i<sizeof(entities)/sizeof(*entities);i++) {
            size_t n=strlen(entities[i].name);
            if (n==span.length && !memcmp(span.text,entities[i].name,n)) { cp=entities[i].cp; break; }
        }
    }
    char utf8[4];
    int bytes= cp>=0 && utf8Width(cp)>0 ? utf8Encode(cp,utf8) : 0;
    if (bytes) htmlSyntheticText(doc,(htmlSpan){utf8,(size_t)bytes},style);
    else htmlText(doc,span,style);
}

static void htmlChildren(htmlRenderer *doc, TSNode node, htmlElement *parent,
                         const int style[HTML_PROPERTIES], int depth);

static void htmlRenderNode(htmlRenderer *doc, TSNode node, htmlElement *parent,
                           const int inherited[HTML_PROPERTIES], int depth) {
    if (doc->preview->limited) return;
    if (depth>80 || editorNowMs()>=doc->deadline) { doc->preview->limited=1; return; }
    doc->point=ts_node_start_point(node);
    const char *kind=ts_node_type(node);
    if (!strcmp(kind,"text")) { htmlText(doc,htmlNodeSpan(node,doc->source,doc->length),inherited); return; }
    if (!strcmp(kind,"entity")) { htmlEntity(doc,htmlNodeSpan(node,doc->source,doc->length),inherited); return; }
    if (!strcmp(kind,"document") || !strcmp(kind,"ERROR")) {
        htmlChildren(doc,node,parent,inherited,depth);
        return;
    }
    int element=!strcmp(kind,"element");
    if (!element && strcmp(kind,"start_tag") && strcmp(kind,"self_closing_tag")) return;
    TSNode start=element?ts_node_named_child(node,0):node;
    if (ts_node_is_null(start)) return;
    htmlSpan tag=htmlNodeSpan(htmlChild(start,"tag_name"),doc->source,doc->length);
    if (!tag.length) { if (element) htmlChildren(doc,node,parent,inherited,depth); return; }
    if (htmlEqual(tag,"head") || htmlEqual(tag,"title") || htmlEqual(tag,"template") || htmlEqual(tag,"meta") ||
        htmlEqual(tag,"link") || htmlEqual(tag,"script") || htmlEqual(tag,"style")) return;
    htmlElement current={.tag=tag,.id=htmlAttribute(doc,start,"id"),
                         .classes=htmlAttribute(doc,start,"class"),.parent=parent};
    int style[HTML_PROPERTIES], ranks[HTML_PROPERTIES]={0};
    memcpy(style,inherited,sizeof(style));
    style[HTML_DISPLAY]=HTML_INLINE;
    style[HTML_MARGIN_TOP]=style[HTML_MARGIN_BOTTOM]=style[HTML_PADDING_LEFT]=0;
    int heading=tag.length==2 && tolower((unsigned char)tag.text[0])=='h' && tag.text[1]>='1' && tag.text[1]<='6';
    static const char *const blocks[]={"html","body","p","div","section","article","main","header","footer",
        "nav","aside","blockquote","pre","ul","ol","li","dl","dt","dd","table","caption","thead","tbody","tfoot","tr","hr"};
    for (size_t i=0;i<sizeof(blocks)/sizeof(*blocks);i++)
        if (htmlEqual(tag,blocks[i])) { style[HTML_DISPLAY]=HTML_BLOCK; break; }
    if (heading || htmlEqual(tag,"p") || htmlEqual(tag,"pre") || htmlEqual(tag,"blockquote"))
        style[HTML_MARGIN_TOP]=style[HTML_MARGIN_BOTTOM]=1;
    if (heading) { style[HTML_DISPLAY]=HTML_BLOCK; style[HTML_BOLD]=1; style[HTML_FG]=0xcba6f7; }
    if (htmlEqual(tag,"strong") || htmlEqual(tag,"b") || htmlEqual(tag,"th")) style[HTML_BOLD]=1;
    if (htmlEqual(tag,"em") || htmlEqual(tag,"i")) style[HTML_ITALIC]=1;
    if (htmlEqual(tag,"s") || htmlEqual(tag,"del")) style[HTML_STRIKE]=1;
    if (htmlEqual(tag,"u") || htmlEqual(tag,"a")) style[HTML_UNDERLINE]=1;
    if (htmlEqual(tag,"a")) style[HTML_FG]=0x89b4fa;
    if (htmlEqual(tag,"pre")) style[HTML_PRE]=1;
    if (htmlEqual(tag,"code") || htmlEqual(tag,"kbd")) style[HTML_FG]=0xa6e3a1;
    int list=htmlEqual(tag,"ul") || htmlEqual(tag,"ol") || htmlEqual(tag,"blockquote");
    if (list) style[HTML_PADDING_LEFT]=2;
    for (size_t i=0;i<doc->rulesUsed;i++) {
        const htmlRule *rule=&doc->rules[i];
        int probes=96;
        int rank=htmlMatchSelector((htmlSpan){rule->selector,strlen(rule->selector)},&current,12,&probes);
        if (rank>=0) htmlCascade(style,ranks,rule->declarations,rank);
    }
    htmlSpan inlineStyle=htmlAttribute(doc,start,"style");
    if (inlineStyle.length) htmlCascade(style,ranks,htmlInlineCss(inlineStyle),1<<24);
    if (style[HTML_DISPLAY]==HTML_HIDDEN) return;
    if (htmlEqual(tag,"br")) htmlFinishLine(doc,1);

    int block=style[HTML_DISPLAY]==HTML_BLOCK, indent=doc->indent, background=doc->blockBackground;
    if (block) {
        htmlFinishLine(doc,0);
        if (doc->preview->count && style[HTML_MARGIN_TOP]>doc->gap) doc->gap=style[HTML_MARGIN_TOP];
        doc->indent+=style[HTML_PADDING_LEFT];
        doc->blockBackground=style[HTML_BG];
    }
    if (htmlEqual(tag,"li")) {
        char marker[32]="• ";
        if (parent && htmlEqual(parent->tag,"ol"))
            snprintf(marker,sizeof(marker),"%d. ",++parent->listIndex);
        htmlSyntheticText(doc,(htmlSpan){marker,strlen(marker)},style);
    }
    if (htmlEqual(tag,"img")) {
        TSNode alt=htmlAttributeNode(doc,start,"alt");
        if (!ts_node_is_null(alt)) {
            doc->point=ts_node_start_point(alt);
            htmlText(doc,htmlNodeSpan(alt,doc->source,doc->length),style);
        }
    }
    if (htmlEqual(tag,"hr")) {
        int cols=doc->preview->width-doc->indent;
        for (int i=0;i<cols;i++) htmlPutCell(doc,style,"─",3,1);
    }
    if (element) htmlChildren(doc,node,&current,style,depth);
    if (htmlEqual(tag,"td") || htmlEqual(tag,"th")) {
        doc->point=ts_node_end_point(node);
        htmlSyntheticText(doc,(htmlSpan){"  │  ",strlen("  │  ")},style);
    }
    if (block) {
        htmlFinishLine(doc,0);
        if (doc->preview->count && style[HTML_MARGIN_BOTTOM]>doc->gap) doc->gap=style[HTML_MARGIN_BOTTOM];
        doc->indent=indent;
        doc->blockBackground=background;
    }
}

static void htmlChildren(htmlRenderer *doc, TSNode node, htmlElement *parent,
                         const int style[HTML_PROPERTIES], int depth) {
    uint32_t end=ts_node_start_byte(node), count=ts_node_named_child_count(node);
    TSPoint point=ts_node_start_point(node);
    int element=!strcmp(ts_node_type(node),"element");
    for (uint32_t i=0;i<count && !doc->preview->limited;i++) {
        TSNode child=ts_node_named_child(node,i);
        uint32_t start=ts_node_start_byte(child);
        if (end<start && start<=doc->length) {
            const char *gap=doc->source+end;
            size_t length=start-end;
            if (!htmlTrim((htmlSpan){gap,length}).length) {
                doc->point=point;
                htmlText(doc,(htmlSpan){gap,length},style);
            }
        }
        const char *kind=ts_node_type(child);
        if (!element || (strcmp(kind,"end_tag") && (i || (strcmp(kind,"start_tag") && strcmp(kind,"self_closing_tag")))))
            htmlRenderNode(doc,child,parent,style,depth+1);
        end=ts_node_end_byte(child);
        point=ts_node_end_point(child);
    }
    uint32_t finish=ts_node_end_byte(node);
    if (end<finish && finish<=doc->length) {
        htmlSpan tail={doc->source+end,finish-end};
        if (!htmlTrim(tail).length) { doc->point=point; htmlText(doc,tail,style); }
    }
}

static void editorFreeHtmlPreview(void) {
    if (!E.htmlPreview) return;
    for (size_t i=0;i<E.htmlPreview->count;i++) free(E.htmlPreview->lines[i].paint.b);
    free(E.htmlPreview->lines);
    free(E.htmlPreview->cells);
    free(E.htmlPreview);
    E.htmlPreview=NULL;
}

static void editorBuildHtmlLayout(int width, int maxLines, int budget) {
    editorFreeHtmlPreview();
    E.htmlPreview=xmalloc(sizeof(*E.htmlPreview));
    *E.htmlPreview=(htmlPreview){.width=width,.sourceRows=E.numrows,.revision=E.mdRevision};
    E.htmlRenderAt=0;
    if (E.syntaxBytes>HTML_PREVIEW_BYTES) {
        E.htmlPreview->limited=1;
        return;
    }
    char *text=xmalloc(E.syntaxBytes+1);
    size_t length=0;
    for (int y=0;y<E.numrows;y++) {
        erow *r=&E.row[y];
        memcpy(text+length,r->chars,(size_t)r->size);
        length+=(size_t)r->size;
        text[length++]='\n';
    }
    text[length]='\0';
    htmlRenderer doc={.preview=E.htmlPreview,.source=text,.length=length,
        .rules=xmalloc(HTML_PREVIEW_RULES*sizeof(htmlRule)),.deadline=editorNowMs()+budget,.maxLines=maxLines,
        .blockBackground=-1,.lastFg=-2,.lastBg=-2};
    TSNode root=ts_tree_root_node(E.syntaxTree);
    htmlCollectCss(&doc,root,0);
    int style[HTML_PROPERTIES]={[HTML_FG]=-1,[HTML_BG]=-1};
    htmlRenderNode(&doc,root,NULL,style,0);
    htmlFinishLine(&doc,0);
    if (doc.css) ts_parser_delete(doc.css);
    free(doc.line.b);
    free(doc.rules);
    free(text);
}

static void editorBuildHtmlPreview(int width) {
    editorBuildHtmlLayout(width,HTML_PREVIEW_LINES,90);
}

/* Only local, bounded regular files are read automatically. Image bytes travel
   in-band to the terminal, which also works when SkyVim is running over SSH. */
#define MD_IMAGE_BYTES (4u * 1024u * 1024u)
#define MD_IMAGE_PIXELS (16u * 1024u * 1024u)

static FILE *editorOpenImage(const char *path, struct stat *file) {
    int fd = open(path, O_RDONLY | O_NONBLOCK | O_NOFOLLOW | O_CLOEXEC);
    if (fd < 0) return NULL;
    if (fstat(fd, file) == 0 && S_ISREG(file->st_mode) &&
        file->st_size > 0 && (uintmax_t)file->st_size <= MD_IMAGE_BYTES) {
        FILE *stream = fdopen(fd, "rb");
        if (stream) return stream;
    }
    close(fd);
    return NULL;
}

static uint32_t editorImageBigEndian(const unsigned char *bytes) {
    return (uint32_t)bytes[0] << 24 | (uint32_t)bytes[1] << 16 | (uint32_t)bytes[2] << 8 | bytes[3];
}

static unsigned editorExifShort(const unsigned char *p, int little) {
    return little ? p[0] | (unsigned)p[1] << 8 : (unsigned)p[0] << 8 | p[1];
}

static uint32_t editorExifLong(const unsigned char *p, int little) {
    return little ? p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24 :
                    editorImageBigEndian(p);
}

static void editorExifText(char *out, size_t capacity, const unsigned char *value, size_t length) {
    size_t n = 0;
    while (n < length && n + 1 < capacity && value[n]) {
        out[n] = value[n] >= 32 && value[n] <= 126 ? (char)value[n] : '?';
        n++;
    }
    while (n && out[n - 1] == ' ') n--;
    out[n] = '\0';
}

/* EXIF values larger than four bytes use offsets relative to the TIFF header. */
static uint32_t editorExifDirectory(const unsigned char *data, size_t length, uint32_t offset,
                                    int little, int capture, imageFileDetails *details) {
    if (offset < 8 || offset > length || length - offset < 2) return 0;
    unsigned entries = editorExifShort(data + offset, little);
    if (entries > (length - offset - 2) / 12) return 0;
    uint32_t captureOffset = 0;
    const unsigned char *entry = data + offset + 2;
    for (unsigned i = 0; i < entries; i++, entry += 12) {
        unsigned tag = editorExifShort(entry, little), type = editorExifShort(entry + 2, little);
        uint32_t count = editorExifLong(entry + 4, little);
        static const unsigned units[] = {0, 0, 1, 2, 4, 8}; /* ASCII, SHORT, LONG, RATIONAL */
        if (type >= sizeof(units) / sizeof(*units) || !units[type] || !count ||
            count > length / units[type]) continue;
        size_t bytes = (size_t)count * units[type];
        size_t location = bytes <= 4 ? (size_t)(entry + 8 - data) : editorExifLong(entry + 8, little);
        if (location > length || bytes > length - location) continue;
        const unsigned char *value = data + location;
        if (!capture) {
            if (tag == 0x010f && type == 2) editorExifText(details->make, sizeof(details->make), value, bytes);
            if (tag == 0x0110 && type == 2) editorExifText(details->model, sizeof(details->model), value, bytes);
            if (tag == 0x0112 && type == 3 && count == 1) {
                unsigned orientation = editorExifShort(value, little);
                if (orientation <= 8) details->orientation = orientation;
            }
            if (tag == 0x8769 && type == 4 && count == 1) captureOffset = editorExifLong(value, little);
        } else if (tag == 0x9003 && type == 2) {
            editorExifText(details->captured, sizeof(details->captured), value, bytes);
            if (details->captured[4] == ':' && details->captured[7] == ':')
                details->captured[4] = details->captured[7] = '-';
        } else if (tag == 0x8827 && type == 3 && count == 1) {
            details->iso = editorExifShort(value, little);
        } else if (type == 5 && count == 1 && (tag == 0x829a || tag == 0x829d || tag == 0x920a)) {
            uint32_t denominator = editorExifLong(value + 4, little);
            if (!denominator) continue;
            uint32_t numerator = editorExifLong(value, little);
            if (tag == 0x829a) {
                details->shutterNumerator = numerator;
                details->shutterDenominator = denominator;
            } else if (tag == 0x829d) details->aperture = (double)numerator / denominator;
            else details->focalLength = (double)numerator / denominator;
        }
    }
    return captureOffset;
}

static void editorReadExif(const unsigned char *data, size_t length, imageFileDetails *details) {
    if (length < 8) return;
    int little = !memcmp(data, "II", 2);
    if ((!little && memcmp(data, "MM", 2)) || editorExifShort(data + 2, little) != 42) return;
    uint32_t first = editorExifLong(data + 4, little);
    uint32_t capture = editorExifDirectory(data, length, first, little, 0, details);
    if (capture && capture != first) editorExifDirectory(data, length, capture, little, 1, details);
}

static void editorReadPngDetails(FILE *stream, off_t size, imageFileDetails *details) {
    /* Start after IHDR and skip compressed chunks by seeking over their data. */
    off_t offset = 33;
    for (int chunks = 0; chunks < 256 && offset <= size - 12; chunks++) {
        unsigned char header[8];
        if (fseeko(stream, offset, SEEK_SET) || fread(header, 1, sizeof(header), stream) != sizeof(header)) break;
        uint32_t length = editorImageBigEndian(header);
        const unsigned char *type = header + 4;
        if ((uintmax_t)length > (uintmax_t)(size - offset - 12) || !memcmp(type, "IEND", 4)) break;
        if (!memcmp(type, "pHYs", 4) && length == 9) {
            unsigned char physical[9];
            if (fread(physical, 1, sizeof(physical), stream) == sizeof(physical) && physical[8] == 1) {
                details->dpiX = (unsigned)(((uint64_t)editorImageBigEndian(physical) * 254 + 5000) / 10000);
                details->dpiY = (unsigned)(((uint64_t)editorImageBigEndian(physical + 4) * 254 + 5000) / 10000);
            }
        } else if (!memcmp(type, "tRNS", 4) && length && !details->transparency) {
            details->transparency = "Transparent colors";
        } else if (!memcmp(type, "eXIf", 4) && length >= 8 && length <= UINT16_MAX) {
            unsigned char *data = malloc(length);
            if (data && fread(data, 1, length, stream) == length) editorReadExif(data, length, details);
            free(data);
        }
        offset += (off_t)length + 12;
    }
}

#ifdef SKYVIM_IMAGE_JPEG
typedef struct jpegPreview {
    struct jpeg_decompress_struct decoder;
    struct jpeg_error_mgr errors;
    jmp_buf onError;
    unsigned char *pixels;
} jpegPreview;

static void editorJpegError(j_common_ptr decoder) {
    jpegPreview *job = decoder->client_data;
    longjmp(job->onError, 1);
}
static void editorJpegMessage(j_common_ptr decoder) { (void)decoder; }

static const char *editorJpegColorModel(J_COLOR_SPACE color) {
    switch (color) {
        case JCS_GRAYSCALE: return "Grayscale";
        case JCS_RGB: return "RGB";
        case JCS_YCbCr: return "YCbCr";
        case JCS_CMYK: return "CMYK";
        case JCS_YCCK: return "YCCK";
        default: return NULL;
    }
}

static void editorReadJpegDetails(const struct jpeg_decompress_struct *decoder, imageFileDetails *details) {
    details->scan = decoder->progressive_mode ? "Progressive" : "Sequential";
    if (decoder->saw_JFIF_marker && decoder->density_unit == 1) {
        details->dpiX = decoder->X_density;
        details->dpiY = decoder->Y_density;
    } else if (decoder->saw_JFIF_marker && decoder->density_unit == 2) {
        details->dpiX = (decoder->X_density * 254u + 50) / 100;
        details->dpiY = (decoder->Y_density * 254u + 50) / 100;
    }
    for (jpeg_saved_marker_ptr marker = decoder->marker_list; marker; marker = marker->next) {
        if (marker->data_length >= 14 && !memcmp(marker->data, "Exif\0\0", 6)) {
            editorReadExif(marker->data + 6, marker->data_length - 6, details);
            break;
        }
    }
}

static int editorReadJpeg(FILE *stream, unsigned *width, unsigned *height,
                         unsigned char **rgb, imageMetadata *metadata, imageFileDetails *details) {
    jpegPreview *job = calloc(1, sizeof(*job));
    if (!job) return 0;
    job->decoder.err = jpeg_std_error(&job->errors);
    job->decoder.client_data = job;
    job->errors.error_exit = editorJpegError;
    job->errors.output_message = editorJpegMessage;
    int ok = 0;
    if (setjmp(job->onError) == 0) {
        jpeg_create_decompress(&job->decoder);
        jpeg_stdio_src(&job->decoder, stream);
        if (details) jpeg_save_markers(&job->decoder, JPEG_APP0 + 1, UINT16_MAX);
        if (jpeg_read_header(&job->decoder, TRUE) == JPEG_HEADER_OK &&
            (uint64_t)job->decoder.image_width * job->decoder.image_height <= MD_IMAGE_PIXELS) {
            if (metadata) {
                *metadata = (imageMetadata){job->decoder.image_width, job->decoder.image_height,
                    (unsigned)job->decoder.data_precision, editorJpegColorModel(job->decoder.jpeg_color_space)};
            }
            if (details) editorReadJpegDetails(&job->decoder, details);
            job->decoder.out_color_space = JCS_RGB;
            for (unsigned scale = 1; scale <= 8; scale *= 2) {
                job->decoder.scale_denom = scale;
                jpeg_calc_output_dimensions(&job->decoder);
                *width = job->decoder.output_width;
                *height = job->decoder.output_height;
                if ((uint64_t)*width * *height <= 1024u * 1024u) break;
            }
            if (!rgb) ok = 1;
            else {
                job->pixels = malloc((size_t)*width * *height * 3);
                if (job->pixels && jpeg_start_decompress(&job->decoder)) {
                    size_t stride = (size_t)*width * 3;
                    while (job->decoder.output_scanline < *height) {
                        JSAMPROW row = job->pixels + stride * job->decoder.output_scanline;
                        if (jpeg_read_scanlines(&job->decoder, &row, 1) != 1) break;
                    }
                    if (job->decoder.output_scanline == *height && jpeg_finish_decompress(&job->decoder)) {
                        *rgb = job->pixels;
                        job->pixels = NULL;
                        ok = 1;
                    }
                }
            }
        }
    }
    jpeg_destroy_decompress(&job->decoder);
    free(job->pixels);
    free(job);
    return ok;
}
#endif

static int editorReadImageHeader(FILE *stream, markdownImage *image, imageFileDetails *details) {
    unsigned char header[29];
    size_t n = fread(header, 1, sizeof(header), stream);
    static const unsigned char png[] = {137, 'P', 'N', 'G', 13, 10, 26, 10, 0, 0, 0, 13, 'I', 'H', 'D', 'R'};
    if (n == sizeof(header) && !memcmp(header, png, sizeof(png))) {
        static const char *const models[] = {
            "Grayscale", NULL, "RGB", "Indexed", "Grayscale + alpha", NULL, "RGBA"
        };
        image->width = editorImageBigEndian(header + 16);
        image->height = editorImageBigEndian(header + 20);
        if (!image->width || !image->height || (uint64_t)image->width * image->height > MD_IMAGE_PIXELS)
            return 0;
        unsigned type = header[25];
        image->metadata = (imageMetadata){image->width, image->height, header[24],
            type < sizeof(models) / sizeof(models[0]) ? models[type] : NULL};
        if (details) {
            if (header[28] <= 1) details->scan = header[28] ? "Adam7" : "Non-interlaced";
            if (type == 4 || type == 6) details->transparency = "Alpha channel";
            editorReadPngDetails(stream, image->file.st_size, details);
        }
        return 100;
    }
#ifdef SKYVIM_IMAGE_JPEG
    if (n >= 2 && header[0] == 0xff && header[1] == 0xd8 &&
        fseek(stream, 0, SEEK_SET) == 0 &&
        editorReadJpeg(stream, &image->width, &image->height, NULL, &image->metadata, details))
        return 24;
#endif
    return 0;
}

static unsigned char *editorImagePayload(const markdownImage *image, size_t *length) {
    *length = 0;
    struct stat file;
    FILE *stream = editorOpenImage(image->path, &file);
    if (!stream) return NULL;
    unsigned char *data = NULL;
    if (editorSameFile(&file, &image->file)) {
        if (image->format == 100) {
            *length = (size_t)file.st_size;
            /* Check the end marker before sending a truncated PNG to the terminal. */
            static const unsigned char end[] = {0, 0, 0, 0, 'I', 'E', 'N', 'D', 174, 66, 96, 130};
            if (*length >= 45) data = malloc(*length);
            if (data && (fread(data, 1, *length, stream) != *length ||
                         memcmp(data + *length - sizeof(end), end, sizeof(end)))) {
                free(data);
                data = NULL;
            }
        }
#ifdef SKYVIM_IMAGE_JPEG
        else {
            unsigned width, height;
            if (editorReadJpeg(stream, &width, &height, &data, NULL, NULL)) {
                *length = (size_t)width * height * 3;
                if (width != image->width || height != image->height) { free(data); data = NULL; }
            }
        }
#endif
    }
    fclose(stream);
    return data;
}

static int editorImageDestination(const erow *row, const markdownRowPaint *paint, char *dest) {
    int a = paint->imageFrom + 1, end = paint->imageTo;
    const char *text = row->chars;
    if (end > row->size || a >= end || text[a] != '[' || end - a > MD_LINK_ROW_MAX) return 0;
    int close = mdNavBracket(text, end, a);
    if (close < 0) return 0;
    if (close + 1 < end && text[close + 1] == '(')
        return mdNavDestination(text, end, close + 2, 1, dest) == end && *dest;

    int first = a + 1, last = close;
    if (close + 1 < end && text[close + 1] == '[') {
        int ref = mdNavBracket(text, end, close + 1);
        if (ref < 0 || ref + 1 != end) return 0;
        if (ref > close + 2) { first = close + 2; last = ref; }
    } else if (close + 1 != end) return 0;
    char label[MD_LINK_MAX];
    return mdNavLabel(text, first, last, label, sizeof(label)) && mdNavReference(label, dest);
}

static markdownImage *editorLoadImagePath(const char *path, imageFileDetails *details) {
    struct stat file;
    FILE *stream = editorOpenImage(path, &file);
    markdownImage *image = NULL;
    if (stream) {
        markdownImage header = {.file=file};
        header.format = editorReadImageHeader(stream, &header, details);
        if (header.format) {
            size_t n = strlen(path) + 1;
            image = xmalloc(sizeof(*image) + n);
            *image = header;
            memcpy(image->path, path, n);
        }
        fclose(stream);
    }
    return image;
}

static void editorLoadFilePreview(void) {
    if (!kittyGraphics || !E.canonicalPath || !E.snapshotValid || E.fileImageChecked ||
        E.fileImageHidden || E.dirty || E.hexEditing) return;
    E.fileImageChecked = 1;
    E.fileImageDetails = (imageFileDetails){0};
    markdownImage *image = editorLoadImagePath(E.canonicalPath, &E.fileImageDetails);
    if (image && !editorSameFile(&image->file, &E.fileSnapshot)) { free(image); return; }
    E.fileImage = image;
}

static markdownImage *editorMarkdownImageAt(int y) {
    if (!editorImagesActive() || y < 0 || y >= E.numrows) return NULL;
    erow *row = &E.row[y];
    markdownRowPaint *paint = row->mdPaint;
    if (!paint || !paint->imageTo || paint->imageTo > row->size || paint->tableStyle || paint->codeBlock ||
        !editorMarkdownRendered(row, y, E.mode, E.cy)) return NULL;
    /* A different line may have changed a reference definition. Another
       lookup may already have rebuilt the shared reference index. */
    if (paint->imageChecked && paint->imageRevision != E.mdRevision && row->chars[paint->imageTo-1] == ']')
        editorMarkdownResetImage(paint);
    if (!paint->imageChecked) {
        paint->imageChecked = 1;
        paint->imageRevision = E.mdRevision;
        char dest[MD_LINK_MAX], decoded[PATH_MAX];
        if (editorImageDestination(row, paint, dest) && mdNavExternal(dest) == 0 &&
            !strchr(dest, '?') && !strchr(dest, '#') && mdNavDecode(dest, decoded, sizeof(decoded))) {
            char *path = mdNavPath(decoded);
            if (path) { paint->image = editorLoadImagePath(path, NULL); free(path); }
        }
    }
    return paint->image && !paint->image->failed ? paint->image : NULL;
}

static int editorMarkdownCheckFileAnchor(const char *path,const char *anchor,const struct stat *st){
    editorConfig *saved=activeBuffer;int screen=screenChanged,tab=tabDirty;int result=-1;
    for(size_t i=0;i<bufferCount;i++)if(buffers[i]->canonicalPath&&!strcmp(buffers[i]->canonicalPath,path)){
        activeBuffer=buffers[i];result=editorMarkdownAnchorFind(anchor);activeBuffer=saved;
        screenChanged=screen;tabDirty=tab;return result;
    }
    if(st->st_size<0||(uintmax_t)st->st_size>SYNTAX_MAX_BYTES)return -2;
    editorConfig temporary={0};activeBuffer=&temporary;initEditor();E.temporaryLoadLimit=SYNTAX_MAX_BYTES;
    if(editorOpenFile(path,1,-1)==0){editorInitTreeSitter();result=editorMarkdownAnchorFind(anchor);}
    editorFreeBuffer();activeBuffer=saved;screenChanged=screen;tabDirty=tab;return result;
}
static int editorMarkdownFollow(int check){
    char dest[MD_LINK_MAX];int found=editorMarkdownLinkAt(dest);
    if(found<=0){if(found<0||check)editorSetStatusMessage(found<0?" Invalid or unresolved Markdown link":" Place cursor on a Markdown link");return found!=0;}
    int external=mdNavExternal(dest);
    if(external<0){editorSetStatusMessage(" Unsupported or invalid URL");return 1;}
    if(external){if(check)editorSetStatusMessage(" URL syntax OK (network not checked)");else editorMarkdownOpenExternal(dest);return 1;}
    char path[MD_LINK_MAX],anchor[MD_LINK_MAX];char *hash=strchr(dest,'#');if(hash)*hash++=0;
    if(strchr(dest,'?')||!mdNavDecode(dest,path,sizeof(path))||(hash&&!mdNavDecode(hash,anchor,sizeof(anchor)))){editorSetStatusMessage(" Invalid local link encoding");return 1;}
    if(!hash)anchor[0]=0;
    mdJump before=editorJumpPosition();size_t oldCount=bufferCount;char *canonical=NULL;
    if(*path){
        canonical=mdNavPath(path);struct stat st;
        if(!canonical||stat(canonical,&st)<0||!S_ISREG(st.st_mode)||access(canonical,R_OK)<0){free(canonical);editorSetStatusMessage(" Local link target is not a readable regular file");return 1;}
        if(check){
            int result=*anchor?editorMarkdownCheckFileAnchor(canonical,anchor,&st):0;free(canonical);
            editorSetStatusMessage(result==-2?" Anchor check exceeds parser size limit":result<0?" Heading anchor not found (or parser unavailable)":*anchor?" Link target exists":" Local file exists");return 1;
        }
        if(editorEditExistingPath(canonical)<0){free(canonical);return 1;}free(canonical);
    }
    int changed=E.navigationId!=before.id, target=*anchor?editorMarkdownAnchorFind(anchor):(hash&&E.hexView?-1:0);
    if(target<0||check){
        if(changed){if(bufferCount>oldCount)editorCloseBuffer(activeIndex,0);editorJumpBuffer(before.id);}
        editorSetStatusMessage(target<0?" Heading anchor not found (or parser unavailable)":" Link target exists");return 1;
    }
    E.mode=MODE_NORMAL;editorKeyReset(activeBuffer);E.hexEditing=0;E.hexNibble=-1;
    if(hash){E.cy=target;E.cx=0;E.coloff=0;E.rowoff=target;editorMarkdownFoldReveal(target);editorClampNormalCursor();screenChanged=1;}
    if(changed||E.cy!=before.y||E.cx!=before.x)editorJumpPush(before);
    editorSetStatusMessage(hash?" Jumped to line %d":" Opened linked file",target+1);return 1;
}

static int mdFootIndexFind(const char *label,int definition,int *y,int *x){
    mdNavIndex *defs=&E.mdFootDefinitions,*refs=&E.mdFootReferences;
    if(!defs->ready||defs->revision!=E.mdRevision){
        mdNavIndexClear(defs);mdNavIndexClear(refs);int ok=1;
        char fence=0;int fenceLen=0;
        for(int r=0;r<E.numrows&&ok;r++){
            erow *row=&E.row[r];int prose=1;
            if(!E.parser){
                const char *p=row->chars;size_t lead=strspn(p," ");p+=lead;
                if(lead<=3&&(*p=='`'||*p=='~')){
                    int n=0;while(p[n]==*p)n++;
                    if(n>=3){if(!fence){fence=*p;fenceLen=n;}else if(fence==*p&&n>=fenceLen&&!p[n+strspn(p+n," \t")]){fence=0;prose=0;}}
                }
                if(fence||lead>=4)prose=0;
            }else if(row->size<=MD_LINK_ROW_MAX&&strstr(row->chars,"[^"))prose=editorMarkdownProseRow(r);
            if(!prose||row->size>MD_LINK_ROW_MAX||!strstr(row->chars,"[^"))continue;
            unsigned char mask[MD_LINK_ROW_MAX];markdownLiteralMask(row,mask);TSNode lastInline={0};
            for(int i=0;i+3<row->size;i++)if(row->chars[i]=='['&&row->chars[i+1]=='^'){
                int a,b,def;char k[MD_LINK_MAX];
                if(!editorMarkdownFootLabelMasked(row,i,&a,&b,&def,mask)||!markdownFootIndexedProse(r,a,&lastInline,mask)||!mdNavLabel(row->chars,a,b,k,sizeof(k)))continue;
                if(!mdNavIndexPut(def?defs:refs,k,NULL,r,a)){ok=0;break;}i=b;
            }
        }
        if(!ok){mdNavIndexClear(defs);mdNavIndexClear(refs);return -1;}
        defs->revision=refs->revision=E.mdRevision;defs->ready=refs->ready=1;
    }
    mdNavEntry *slot=mdNavIndexSlot(definition?refs:defs,label);
    if(!slot||!slot->key)return 0;
    if(slot->row==E.cy)return -1; /* preserve fallback semantics for same-row first match */
    *y=slot->row;*x=slot->col;return 1;
}
static void editorMarkdownFootJump(void){
    if(!editorMarkdownProseRow(E.cy)||E.textBytes>SYNTAX_MAX_BYTES){editorSetStatusMessage(" Footnote unavailable");return;}
    erow *row=&E.row[E.cy];int a,b,def;
    if(!editorMarkdownFootLabel(row,E.cx,&a,&b,&def)||!editorMarkdownFootProse(E.cy,a)){editorSetStatusMessage(" Place cursor on [^label]");return;}
    char label[MD_LINK_MAX];int ty,tx;
    int indexed=mdNavLabel(row->chars,a,b,label,sizeof(label))?mdFootIndexFind(label,def,&ty,&tx):-1;
    if(indexed>0){editorJumpPush(editorJumpPosition());E.mdFootBackY=E.cy;E.mdFootBackX=E.cx;E.mdFootBackRevision=E.mdRevision;E.mdFootBackValid=1;E.cy=ty;E.cx=tx;E.coloff=0;editorMarkdownFoldReveal(ty);return;}
    /* Jump from a reference to its definition; from a definition to first reference. */
    if(indexed==0){editorSetStatusMessage(" Footnote target not found");return;}
    for(int y=0;y<E.numrows;y++){
        erow *target=&E.row[y];if(y==E.cy||!strstr(target->chars,"[^"))continue;
        for(int x=0;x+3<target->size;x++)if(target->chars[x]=='['&&target->chars[x+1]=='^'){
            int c,d,isdef;if(!editorMarkdownFootLabel(target,x,&c,&d,&isdef)||isdef==def||d-c!=b-a||strncasecmp(row->chars+a,target->chars+c,(size_t)(b-a)))continue;
            if(!editorMarkdownFootProse(y,c))continue;
            editorJumpPush(editorJumpPosition());E.mdFootBackY=E.cy;E.mdFootBackX=E.cx;E.mdFootBackRevision=E.mdRevision;E.mdFootBackValid=1;E.cy=y;E.cx=c;E.coloff=0;return;
        }
    }editorSetStatusMessage(" Footnote target not found");
}
static void editorMarkdownFootBack(void){
    if(!E.mdFootBackValid||E.mdFootBackRevision!=E.mdRevision||E.mdFootBackY>=E.numrows){editorSetStatusMessage(" No valid footnote return position");return;}
    E.cy=E.mdFootBackY;E.cx=E.mdFootBackX;E.mdFootBackValid=0;E.coloff=0;
    if(mdJumpCount && mdJumps[mdJumpCount-1].id==E.navigationId && mdJumps[mdJumpCount-1].revision==E.mdRevision && mdJumps[mdJumpCount-1].y==E.cy && mdJumps[mdJumpCount-1].x==E.cx)mdJumpCount--;
    editorMarkdownFoldReveal(E.cy);
}

/* Visual formatting operates on source bytes and retains the inner selection
   so a second use of the same chord can remove the delimiters. */
static void editorMarkdownSelectBytes(int y, int first, int last) {
    E.mode = MODE_VISUAL;
    E.visualY = E.cy = y;
    E.visualX = first;
    E.cx = last > first ? editorRowPrevCx(&E.row[y], last) : first;
}

static void editorMarkdownSplice(int y, int first, int last, const abuf *replacement) {
    erow *row = &E.row[y];
    abuf line = {0};
    abAppend(&line, row->chars, (size_t)first);
    if (replacement->len) abAppend(&line, replacement->b, replacement->len);
    abAppend(&line, row->chars + last, (size_t)(row->size - last));
    editorMarkdownReplaceRow(y, line.b ? line.b : "", line.len);
    free(line.b);
}

static int editorMarkdownVisualSpan(visualRange range, int y, int *first, int *last) {
    int newline;
    if (!editorVisualRow(range, y, first, last, &newline)) return 0;
    erow *row = &E.row[y];
    while (*first < *last && (row->chars[*first] == ' ' || row->chars[*first] == '\t')) (*first)++;
    while (*last > *first && (row->chars[*last - 1] == ' ' || row->chars[*last - 1] == '\t')) (*last)--;
    return *first < *last;
}

static int editorMarkdownRunLength(const erow *row, int x, char c, int step) {
    int n = 0;
    for (; x >= 0 && x < row->size && row->chars[x] == c; x += step) n++;
    return n;
}

static int editorMarkdownUnwrap(const erow *row, int start, int end, char c, int count,
                                int *left, int *right, int *inner, int *innerEnd) {
    for (int padding = 0; padding <= (c == '`'); padding++) {
        int a = start - padding, b = end + padding;
        if (padding && (a < 0 || b > row->size || row->chars[a] != ' ' || row->chars[b - 1] != ' ')) continue;
        int n = editorMarkdownRunLength(row, a - 1, c, -1);
        if (n && (!count || n == count || (c=='*' && n==3)) && editorMarkdownRunLength(row, b, c, 1) == n &&
            !editorMarkdownEscaped(row, a - n)) {
            *left = a - n; *right = b + n; *inner = start; *innerEnd = end;
            return 1;
        }
    }
    int open = editorMarkdownRunLength(row, start, c, 1);
    if (!open || (count && open != count && !(c=='*' && open==3)) || end - start <= 2 * open ||
        editorMarkdownRunLength(row, end - 1, c, -1) != open ||
        editorMarkdownEscaped(row, start) || (start > 0 && row->chars[start - 1] == c) ||
        (end < row->size && row->chars[end] == c)) return 0;
    *left = start; *right = end; *inner = start + open; *innerEnd = end - open;
    if (c == '`' && *innerEnd - *inner > 2 && row->chars[*inner] == ' ' && row->chars[*innerEnd - 1] == ' ') {
        (*inner)++; (*innerEnd)--;
    }
    return 1;
}

static int editorMarkdownInlineFormat(int y, int *first, int *last, char c, int count) {
    erow *row = &E.row[y];
    int left, right, inner, innerEnd;
    abuf text = {0};
    if (editorMarkdownUnwrap(row, *first, *last, c, count, &left, &right, &inner, &innerEnd)) {
        int keep = c=='*' ? inner-left-count : 0;
        if (keep) abAppend(&text, row->chars+left, (size_t)keep);
        abAppend(&text, row->chars + inner, (size_t)(innerEnd - inner));
        if (keep) abAppend(&text, row->chars+right-keep, (size_t)keep);
        editorMarkdownSplice(y, left, right, &text);
        *first = left+keep; *last = *first+innerEnd-inner;
    } else {
        int n = count ? count : 1, padding = 0;
        if (c == '`') {
            for (int x = *first; x < *last;) {
                int run = editorMarkdownRunLength(row, x, c, 1);
                if (run >= n) n = run + 1;
                x += run ? run : 1;
            }
            padding = row->chars[*first] == c || row->chars[*last - 1] == c;
        }
        if ((size_t)row->size + 2u * ((size_t)n + (unsigned)padding) > (INT_MAX - 1) / TAB_STOP)
            return 0;
        for (int i = 0; i < n; i++) abAppend(&text, &c, 1);
        if (padding) abAppend(&text, " ", 1);
        abAppend(&text, row->chars + *first, (size_t)(*last - *first));
        if (padding) abAppend(&text, " ", 1);
        for (int i = 0; i < n; i++) abAppend(&text, &c, 1);
        editorMarkdownSplice(y, *first, *last, &text);
        *first += n + padding; *last += n + padding;
    }
    free(text.b);
    return 1;
}

/* Find a link or footnote surrounding the selection, including a selection
   of the complete Markdown span in source view. */
static int editorMarkdownSelectedLink(const erow *row, int first, int last, int foot,
                                      int *left, int *right, int *labelEnd) {
    int found=0;
    mdNavWork=MD_LINK_ROW_MAX*40;
    for (int a = first; a >= 0 && first - a <= MD_LINK_ROW_MAX && mdNavCharge(); a--) {
        if (row->chars[a] != '[' || editorMarkdownEscaped(row, a) ||
            (a > 0 && row->chars[a - 1] == '!')) continue;
        if (a + 1 >= row->size || (row->chars[a + 1] == '^') != foot) continue;
        int b = mdNavBracket(row->chars, row->size, a);
        if (b <= a + foot) continue;
        int end = b + 1;
        if (!foot) {
            if (end >= row->size || row->chars[end] != '(') continue;
            char dest[MD_LINK_MAX];
            end = mdNavDestination(row->chars, row->size, end + 1, 1, dest);
            if (end < 0) continue;
        }
        if (!(first == a && last == end) &&
            !(first >= a + 1 + foot && last <= b)) continue;
        *left = a; *right = end; *labelEnd = b;
        found=1;
        break;
    }
    mdNavWork=-1;
    return found;
}

static void editorMarkdownFinishLink(void) {
    editorConfig *recording = undoRecording;
    E.markdownLinkPrompt = 0;
    E.mode = MODE_VISUAL;
    visualRange range = editorVisualRange();
    int a, b;
    const char *url = E.command + strspn(E.command, " ");
    size_t length = strlen(url);
    while (length && url[length - 1] == ' ') length--;
    if (!length || !editorMarkdownVisualSpan(range, range.firstY, &a, &b)) {
        editorResetCommand();
        editorSetStatusMessage(" Link cancelled: URL required");
        return;
    }
    int y = range.firstY;
    erow *row = &E.row[y];
    abuf link = {0};
    abAppend(&link, "[", 1);
    for (int i = a; i < b; i++) {
        if ((row->chars[i] == '[' || row->chars[i] == ']') && !editorMarkdownEscaped(row, i))
            abAppend(&link, "\\", 1);
        abAppend(&link, row->chars + i, 1);
    }
    int labelEnd = (int)link.len;
    abAppend(&link, "](", 2);
    for (size_t i = 0; i < length; i++) {
        unsigned char c = (unsigned char)url[i];
        if (strchr(" ()<>\\", c)) {
            static const char hex[] = "0123456789ABCDEF";
            char encoded[] = {'%', hex[c >> 4], hex[c & 15]};
            abAppend(&link, encoded, sizeof(encoded));
        } else abAppend(&link, url + i, 1);
    }
    abAppend(&link, ")", 1);
    editorResetCommand();
    if ((size_t)(row->size - (b - a)) + link.len <= (INT_MAX - 1) / TAB_STOP) {
        if (!E.undoCurrent) { E.undoStartX = E.cx; E.undoStartY = E.cy; }
        undoRecording = activeBuffer;
        editorMarkdownSplice(y, a, b, &link);
        editorMarkdownSelectBytes(y, a + 1, a + labelEnd);
        editorUndoCommit();
        undoRecording = recording;
    } else editorSetStatusMessage(" Link would make the line too long");
    free(link.b);
}

static void editorMarkdownFootnoteFormat(int y, int first, int last) {
    erow *row = &E.row[y];
    int left, right, labelEnd;
    abuf text = {0};
    if (editorMarkdownSelectedLink(row, first, last, 1, &left, &right, &labelEnd)) {
        int defY, defX;
        char label[MD_LINK_MAX];
        if (!mdNavLabel(row->chars, left + 2, labelEnd, label, sizeof(label)) ||
            mdFootIndexFind(label, 0, &defY, &defX) <= 0) {
            editorSetStatusMessage(" Footnote definition not found"); return;
        }
        erow *def = &E.row[defY];
        const char *body = strstr(def->chars + defX, "]:");
        if (!body) return;
        body += 2;
        body += strspn(body, " \t");
        size_t length = strlen(body);
        if ((size_t)(row->size - right + left) + length > (INT_MAX - 1) / TAB_STOP) return;
        abAppend(&text, body, length);
        editorMarkdownSplice(y, left, right, &text);
        editorMarkdownSelectBytes(y, left, left + (int)length);
        free(text.b);
        return;
    }
    unsigned number = 1;
    for (int line = 0; line < E.numrows; line++) {
        const char *s = E.row[line].chars;
        while ((s = strstr(s, "[^")) != NULL) {
            s += 2;
            const char *p = s;
            unsigned value = 0;
            while (p - s < 9 && *p >= '0' && *p <= '9') value = value * 10 + (unsigned)(*p++ - '0');
            if (p != s && *p == ']' && value >= number) number = value + 1;
        }
    }
    char ref[24];
    int n = snprintf(ref, sizeof(ref), "[^%u]", number);
    if (row->size - (last - first) > (INT_MAX - 1) / TAB_STOP - n ||
        last - first > (INT_MAX - 1) / TAB_STOP - n - 2 || E.numrows > INT_MAX - 3) {
        editorSetStatusMessage(" Footnote would exceed the document limits"); return;
    }
    abAppend(&text, ref, (size_t)n);
    abAppend(&text, ": ", 2);
    abAppend(&text, row->chars + first, (size_t)(last - first));
    abuf replacement = {.b=ref, .len=(size_t)n};
    editorMarkdownSplice(y, first, last, &replacement);
    int finalEol = E.row[E.numrows - 1].eol;
    if (finalEol == EOL_NONE) editorSetRowEol(&E.row[E.numrows - 1], E.eol);
    if (E.row[E.numrows - 1].size) {
        editorInsertRow(E.numrows, "", 0);
        editorSetRowEol(&E.row[E.numrows - 1], E.eol);
    }
    editorInsertRow(E.numrows, text.b, text.len);
    editorSetRowEol(&E.row[E.numrows - 1], finalEol);
    editorMarkdownSelectBytes(y, first, first + n);
    free(text.b);
}

static void editorMarkdownFormatSelection(int format) {
    visualRange range = editorVisualRange();
    if (!range.active || range.firstY >= E.numrows || range.lastY >= E.numrows) return;
    int a, b;
    if (format == 'l' || format == 'f') {
        if (range.firstY != range.lastY || !editorMarkdownVisualSpan(range, range.firstY, &a, &b) ||
            !editorMarkdownProseRow(range.firstY)) {
            editorSetStatusMessage(" Select text on one Markdown line"); return;
        }
        int y = range.firstY;
        if (format == 'f') { editorMarkdownFootnoteFormat(y, a, b); return; }
        int left, right, labelEnd;
        erow *row = &E.row[y];
        if (editorMarkdownSelectedLink(row, a, b, 0, &left, &right, &labelEnd)) {
            abuf label = {0};
            abAppend(&label, row->chars + left + 1, (size_t)(labelEnd - left - 1));
            editorMarkdownSplice(y, left, right, &label);
            editorMarkdownSelectBytes(y, left, left + (int)label.len);
            free(label.b);
        } else {
            editorResetCommand();
            E.markdownLinkPrompt = 1;
            E.mode = MODE_COMMAND;
        }
        return;
    }
    char c = format == 'b' || format == 'i' ? '*' :
             format == 's' ? '~' : format == 'h' ? '=' : format == 'c' ? '`' : '$';
    int count = format == 'b' || format == 's' || format == 'h' ? 2 : format == 'c' ? 0 : 1;
    for (int y = range.firstY; y <= range.lastY; y++) {
        if (editorMarkdownVisualSpan(range,y,&a,&b) && !editorMarkdownProseRow(y)) {
            editorSetStatusMessage(" Inline formatting requires Markdown prose"); return;
        }
    }
    int firstY = -1, firstX = 0, lastY = -1, lastX = 0;
    for (int y = range.firstY; y <= range.lastY; y++) {
        if (!editorMarkdownVisualSpan(range, y, &a, &b) || !editorMarkdownInlineFormat(y,&a,&b,c,count)) continue;
        if (firstY < 0) { firstY = y; firstX = a; }
        lastY = y; lastX = b > a ? editorRowPrevCx(&E.row[y], b) : a;
    }
    if (firstY >= 0) { E.visualY=firstY; E.visualX=firstX; E.cy=lastY; E.cx=lastX; }
}

static void editorExecuteCommand(void) {
    if (E.markdownLinkPrompt) { editorMarkdownFinishLink(); return; }
    char line[sizeof(E.command)];
    memcpy(line,E.command,(size_t)E.commandLen+1);
    E.mode=E.commandReturnMode;
    editorResetCommand();
    char *name=line+strspn(line," \t");
    char *args=name+strcspn(name," \t");
    if (*args) { *args++='\0'; args+=strspn(args," \t"); }
    if (!*name) return;

    for (int i=1;i<CMD_COUNT;i++) {
        if (strcmp(name,commandHelp[i].key)) continue;
        editorConfig *before=activeBuffer, *recording=undoRecording;
        if (!E.undoCurrent && !E.undoBlocked) {
            E.undoStartX=E.cx; E.undoStartY=E.cy; E.undoStartHex=E.hexPos;
        }
        undoRecording=E.filename ? activeBuffer : NULL;
        editorRunCommand((editorCommand)i,*args ? args : NULL);
        undoRecording=recording;
        if (activeBuffer==before && E.mode!=MODE_INSERT && !E.hexEditing) editorUndoCommit();
        return;
    }
    editorSetStatusMessage(" Unknown command: %s",name);
}

static void editorCompleteCommand(void) {
    const int count=CMD_QUIT_FORCE-1; /* forced variants are listed in help */
    int match=-1;
    if (!E.commandLen || E.commandCompleteIndex>=0) match=(E.commandCompleteIndex+1)%count;
    else {
        for (int i=0;i<count;i++) {
            if (strncmp(commandHelp[i+1].key,E.command,(size_t)E.commandLen)) continue;
            if (match>=0) return;
            match=i;
        }
    }
    if (match<0) return;
    const char *name=commandHelp[match+1].key;
    int length=snprintf(E.command,sizeof(E.command),"%s%s",name,match+1==CMD_EDIT ? " " : "");
    E.commandCompleteIndex=match;
    E.commandLen=length;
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
            E.mode = E.markdownLinkPrompt ? MODE_VISUAL : E.commandReturnMode;
            E.markdownLinkPrompt = 0;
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
            if (!E.markdownLinkPrompt) editorCompleteCommand();
            break;
        default:
            editorCommandAppend(ch);
            break;
    }
}

static int editorIsTextKey(int ch) {
    return ch == '\t' || (ch >= 32 && ch <= 0x10ffff && !(ch >= 0x7f && ch <= 0x9f));
}

static void editorTextSearchMatch(int y,int x) {
    erow *row=&E.row[y];
    E.matchY=E.cy=y;
    E.matchX=x;
    editorMarkdownFoldReveal(y);
    E.cx=editorRowRxToCx(row,editorRowCxToRx(row,x));
    E.mdWrapManualY=E.mousePanX=0;
    E.searchChanged=E.searchCenterPending=1;
}

static void editorRestoreSearchPosition(void) {
    E.cy = E.searchStartY; E.cx = E.searchStartX;
    E.rowoff = E.searchStartRowoff; E.coloff = E.searchStartColoff;
    E.htmlPreviewTop = E.searchStartHtmlTop;
    E.mdWrapRow=E.rowoff; E.mdWrapTop=E.searchStartWrapTop;
    E.mdWrapWidth=E.searchStartWrapWidth; E.mdWrapRendered=E.searchStartWrapRendered;
    E.mdWrapRevision=E.searchStartWrapRevision; E.mdWrapImage=E.searchStartWrapImage;
    E.searchCenterPending=0;
}

static const char textSearchProgress[] = " Searching text (Esc cancels)";
static const char hexSearchProgress[] = " Searching binary file (Esc cancels)";

static void editorTextSearchCancel(void) {
    if (E.textSearchJob.active && !strcmp(E.statusmsg, textSearchProgress)) E.statusmsg[0] = '\0';
    E.textSearchJob.active = 0;
}

/* Search the starting row in two disjoint ranges around the caret. A pattern
   with a proper prefix equal to its suffix must still be matched left to
   right from byte zero, even for N, to agree with the painted matches. */
static void editorTextSearchScan(int64_t deadline) {
    textSearchJob *job = &E.textSearchJob;
    int reverse = job->direction < 0 && !job->overlap;
    do {
        int y = job->row;
        erow *row = &E.row[y];
        int first = 0, last = row->size - E.searchLen;
        if (y == job->y) {
            int split = job->x + (job->direction > 0 ? !job->inclusive : job->inclusive);
            if ((job->direction > 0) == (job->step == 0)) first = split;
            else if (last >= split) last = split - 1;
        }
        if (first <= last && reverse) {
            int offset = job->offset < 0 ? last : job->offset;
            int low = offset - first >= 16384 ? offset - 16383 : first;
            job->hit = editorFindInRowBackward(row, low, offset);
            if (job->hit < 0 && low > first) {
                job->offset = low - 1;
                continue;
            }
        } else if (first <= last) {
            int offset = job->offset < 0 ? (job->overlap ? 0 : first) : job->offset;
            int limit = last - offset >= 16384 ? offset + 16383 : last;
            while (offset <= limit) {
                int hit = editorFindInRowThrough(row, offset, limit);
                if (hit < 0) { offset = limit + 1; break; }
                offset = hit + E.searchLen;
                if (hit < first) continue;
                job->hit = hit;
                if (job->direction > 0) break;
            }
            if (offset <= last && (job->hit < 0 || job->direction < 0)) {
                job->offset = offset;
                continue;
            }
        }
        if (job->hit >= 0) {
            editorTextSearchMatch(y, job->hit);
            editorTextSearchCancel();
            return;
        }
        if (++job->step > E.numrows || (job->step == E.numrows && job->y >= E.numrows)) {
            editorTextSearchCancel();
            return;
        }
        job->offset = -1;
        y += job->direction;
        job->row = y < 0 ? E.numrows - 1 : y >= E.numrows ? 0 : y;
    } while (!stopSignal && (!deadline || editorNowMs() < deadline));
}

static int editorTextSearchStart(int y, int x, int direction, int inclusive) {
    editorTextSearchCancel();
    E.matchY = E.matchX = -1;
    E.searchChanged = 1;
    E.textSearchJob = (textSearchJob){
        .active = E.searchLen && E.numrows, .y = y, .x = x,
        .row = y < E.numrows ? y : (direction > 0 ? 0 : E.numrows - 1),
        .direction = direction, .inclusive = inclusive, .overlap = editorSearchOverlaps(),
        .offset = -1, .hit = -1, .revision = E.mdRevision
    };
    if (!E.textSearchJob.active) return 0;
    if (E.textBytes <= 256u * 1024u && E.numrows <= 4096) {
        editorTextSearchScan(0);
        return E.matchY >= 0;
    }
    editorSetStatusMessage("%s", textSearchProgress);
    return 1;
}

static int editorTextSearchPump(void) {
    if (!E.textSearchJob.active) return 0;
    if (E.hexView || E.textSearchJob.revision != E.mdRevision || !E.searchLen || !E.numrows) {
        editorTextSearchCancel();
        return 0;
    }
    editorTextSearchScan(editorNowMs() + SEARCH_SLICE_MS);
    if (E.textSearchJob.active) return 0;
    editorSetStatusMessage(E.matchY >= 0 ? " Pattern found" : " Pattern not found");
    return 1;
}

static void editorSearchUpdate(void) {
    editorRestoreSearchPosition();
    if (!editorTextSearchStart(E.searchStartY, E.searchStartX, 1, 1)) editorRestoreSearchPosition();
}

static void editorBeginSearch(void) {
    editorTextSearchCancel();
    memcpy(E.previousSearch, E.search, (size_t)E.searchLen + 1);
    E.previousSearchLen = E.searchLen;
    E.previousMatchY = E.matchY; E.previousMatchX = E.matchX;
    E.searchStartY = E.cy; E.searchStartX = E.cx;
    if(editorVisualLayoutActive())(void)editorWrapTopLine();
    E.searchStartRowoff = E.rowoff; E.searchStartColoff = E.coloff;
    E.searchStartHtmlTop = E.htmlPreviewTop;
    E.searchStartWrapTop=E.mdWrapTop; E.searchStartWrapWidth=E.mdWrapWidth;
    E.searchStartWrapRendered=E.mdWrapRendered; E.searchStartWrapRevision=E.mdWrapRevision;
    E.searchStartWrapImage=E.mdWrapImage;
    E.searchCenterPending=0;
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
            editorTextSearchCancel();
            memcpy(E.search, E.previousSearch, (size_t)E.previousSearchLen + 1);
            E.searchLen = E.previousSearchLen;
            E.matchY = E.previousMatchY; E.matchX = E.previousMatchX;
            editorRestoreSearchPosition();
            E.searchChanged = 1;
            E.mode = MODE_NORMAL;
            break;
        case '\r': case '\n':
            E.mode = MODE_NORMAL;
            if(E.matchY==E.cy&&(editorVisualLayoutActive()||editorHtmlRendered()))E.searchCenterPending=1;
            if (E.searchLen && E.matchY < 0 && !E.textSearchJob.active) editorSetStatusMessage(" Pattern not found");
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

/* Scan candidate start positions in bounded chunks, including overlap.
 * KMP avoids repeated comparisons on highly repetitive binary input. */
static int editorHexSearchRange(size_t lo, size_t hi, int forward) {
    size_t m=E.hexPatternLen;
    if(!m||m>E.hexLen||lo>hi||hi>E.hexLen-m)return 0;
    if(editorHexStorageValidate()<0)return 0;
    static size_t failure[sizeof(E.hexPattern)], cachedLen;
    static unsigned char cached[sizeof(E.hexPattern)];
    if(cachedLen!=m||memcmp(cached,E.hexPattern,m)){
        cachedLen=m;memcpy(cached,E.hexPattern,m);failure[0]=0;
        for(size_t i=1,k=0;i<m;i++){while(k&&E.hexPattern[i]!=E.hexPattern[k])k=failure[k-1];if(E.hexPattern[i]==E.hexPattern[k])k++;failure[i]=k;}
    }
    unsigned char data[65536+sizeof(E.hexPattern)];
    for(;;){size_t count=hi-lo+1;if(count>65536)count=65536;
        size_t start=forward?lo:hi-count+1,n=count+m-1,last=SIZE_MAX;
        if(editorHexRead(start,data,n)<0)return 0;
        for(size_t i=0,k=0;i<n;i++){
            while(k&&data[i]!=E.hexPattern[k])k=failure[k-1];
            if(data[i]==E.hexPattern[k])k++;
            if(k==m){last=start+i+1-m;if(forward){E.hexPos=last;return 1;}k=failure[k-1];}
        }
        if(last!=SIZE_MAX){E.hexPos=last;return 1;}
        if(count==hi-lo+1)break;if(forward)lo+=count;else hi-=count;
    }return 0;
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

static void editorHexSearchCancel(void) {
    if (E.hexSearchJob.active && !strcmp(E.statusmsg, hexSearchProgress)) E.statusmsg[0] = '\0';
    E.hexSearchJob.active = 0;
}
static void editorHexCenterSearchResult(void) {
    size_t cols=(size_t)editorHexColumns();
    size_t height=editorHexHeight()>0?(size_t)editorHexHeight():1;
    E.hexTop=editorViewportTop(E.hexPos/cols,E.hexLen/cols,height,height/2);
}

static void editorHexSearchAddRange(size_t lo,size_t hi){
    if(lo>hi)return;int n=E.hexSearchJob.count++;E.hexSearchJob.lo[n]=lo;E.hexSearchJob.hi[n]=hi;
}
static int editorHexSearchStartJob(size_t start,int forward,int inclusive){
    editorHexSearchCancel();
    if(!E.hexPatternLen||E.hexPatternLen>E.hexLen)return 0;
    if(E.hexLen<=65536){
        if(!editorHexSearchJump(start,forward,inclusive))return 0;
        editorHexCenterSearchResult();E.hexChanged=1;return 1;
    }
    size_t last=E.hexLen-E.hexPatternLen;E.hexSearchJob.count=E.hexSearchJob.range=0;E.hexSearchJob.forward=forward;
    if(forward){
        if(start<=last&&(inclusive||start<last))editorHexSearchAddRange(start+!inclusive,last);
        if(start>last)editorHexSearchAddRange(0,last);
        else if(!inclusive||start>0)editorHexSearchAddRange(0,inclusive?start-1:start);
    }else{
        if(start>0)editorHexSearchAddRange(0,start-1<last?start-1:last);
        if(start<=last)editorHexSearchAddRange(start,last);
    }
    E.hexSearchJob.scanned=E.hexSearchJob.matched=0;
    size_t m=E.hexPatternLen;
    for(size_t i=0;i<m;i++)E.hexSearchJob.pattern[i]=E.hexPattern[forward?i:m-i-1];
    E.hexSearchJob.failure[0]=0;
    for(size_t i=1,k=0;i<m;i++){
        while(k&&E.hexSearchJob.pattern[i]!=E.hexSearchJob.pattern[k])k=E.hexSearchJob.failure[k-1];
        if(E.hexSearchJob.pattern[i]==E.hexSearchJob.pattern[k])k++;
        E.hexSearchJob.failure[i]=k;
    }
    E.hexSearchJob.active=E.hexSearchJob.count!=0;
    if(E.hexSearchJob.active)editorSetStatusMessage("%s", hexSearchProgress);
    return E.hexSearchJob.active;
}
static int editorHexSearchPump(void){
    if(!E.hexSearchJob.active)return 0;
    if(editorHexStorageValidate()<0){editorHexSearchCancel();return 1;}
    int64_t deadline=editorNowMs()+SEARCH_SLICE_MS;
    unsigned char data[65536];
    do{
        int i=E.hexSearchJob.range,forward=E.hexSearchJob.forward;
        size_t lo=E.hexSearchJob.lo[i],hi=E.hexSearchJob.hi[i],m=E.hexPatternLen;
        size_t total=hi-lo+m,scanned=E.hexSearchJob.scanned,k=E.hexSearchJob.matched;
        size_t n=total-scanned;if(n>sizeof(data))n=sizeof(data);
        size_t start=forward?lo+scanned:hi+m-scanned-n;
        if(editorHexRead(start,data,n)<0){editorHexSearchCancel();editorSetStatusMessage(" Search read failed");return 1;}
        for(size_t j=0;j<n;j++){
            unsigned char c=data[forward?j:n-1-j];
            while(k&&c!=E.hexSearchJob.pattern[k])k=E.hexSearchJob.failure[k-1];
            if(c==E.hexSearchJob.pattern[k])k++;
            if(k==m){E.hexPos=forward?start+j+1-m:start+n-1-j;editorHexCenterSearchResult();editorHexSearchCancel();E.hexChanged=1;
                editorSetStatusMessage(" Pattern found at 0x%zx",E.hexPos);return 1;}
        }
        E.hexSearchJob.scanned+=n;E.hexSearchJob.matched=k;
        if(E.hexSearchJob.scanned==total){
            if(++E.hexSearchJob.range>=E.hexSearchJob.count){editorHexSearchCancel();editorSetStatusMessage(" Pattern not found");return 1;}
            E.hexSearchJob.scanned=E.hexSearchJob.matched=0;
        }
    }while(editorNowMs()<deadline&&!stopSignal);
    return 0;
}
static void editorHexSearchUpdate(void) {
    editorHexParseSearch();
    E.hexPos = E.hexSearchStart; E.hexTop = E.hexSearchTop;
    editorHexSearchStartJob(E.hexSearchStart, 1, 1);
    E.hexChanged = 1;
}

static void editorHexBeginSearch(void) {
    memcpy(E.hexPreviousSearch, E.hexSearch, (size_t)E.hexSearchLen + 1);
    E.hexPreviousSearchLen = E.hexSearchLen;
    E.hexSearchStart = E.hexPos; E.hexSearchTop = E.hexTop;
    E.hexSearchLen = 0; E.hexSearch[0] = '\0';
    E.hexEditing = 0; E.hexNibble = -1; editorKeyReset(activeBuffer);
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
        editorHexSearchCancel();
        memcpy(E.hexSearch, E.hexPreviousSearch, (size_t)E.hexPreviousSearchLen + 1);
        E.hexSearchLen = E.hexPreviousSearchLen;
        E.hexPos = E.hexSearchStart; E.hexTop = E.hexSearchTop;
        editorHexParseSearch();
        E.mode = MODE_NORMAL; E.hexChanged = 1;
    } else if (ch == '\r' || ch == '\n') {
        E.mode = MODE_NORMAL; E.hexChanged = 1;
        if (E.hexPatternInvalid) editorSetStatusMessage(" Invalid hex pattern");
        else if (!E.hexSearchJob.active && E.hexPatternLen && !editorHexMatches(E.hexPos)) editorSetStatusMessage(" Pattern not found");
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
    size_t cols = (size_t)editorHexColumns();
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
        int digit = editorHexDigit(ch);
        if (digit < 0) return;
        if (E.hexNibble < 0) { E.hexNibble = digit; return; }
        unsigned char value = (unsigned char)((E.hexNibble << 4) | digit);
        if(editorHexStorageValidate()<0){E.hexNibble=-1;return;}
        if (E.hexPos == E.hexLen) {
            if (E.hexLen >= SIZE_MAX - 1 || (uintmax_t)E.hexLen >= INT64_MAX) { E.hexNibble = -1; editorSetStatusMessage(" File too large"); return; }
            editorUndoRecord(UNDO_HEX_REMOVE, E.hexPos, NULL, 0, 0);
            editorHexInsertByte(E.hexPos,value);E.dirty=1;
        } else {
            int old=editorHexByte(E.hexPos);if(old<0){E.hexNibble=-1;return;}
            if(old!=value){unsigned char byte=(unsigned char)old;
                editorUndoRecord(UNDO_HEX_RESTORE,E.hexPos,(const char *)&byte,1,0);
                editorHexReplace(E.hexPos,value);E.dirty=1;}
        }
        E.hexPos++; E.hexNibble = -1;
        return;
    }
}

static void editorDeleteHexByte(void) {
    if (E.hexPos>=E.hexLen || editorHexStorageValidate()<0) return;
    int old=editorHexByte(E.hexPos);
    if (old<0) return;
    unsigned char byte=(unsigned char)old;
    editorUndoRecord(UNDO_HEX_INSERT,E.hexPos,(const char *)&byte,1,0);
    editorHexRemoveByte(E.hexPos);
    E.dirty=1;
}

static void editorActivateBuffer(size_t index) {
    if (index >= bufferCount) return;
    if (activeIndex != index) {
        editorHexSearchCancel();editorTextSearchCancel();editorUndoCommit();
        editorKeyReset(activeBuffer);
        E.mdOutlineFocus=0;
        editorFileImageInfoBlur();
        activeIndex = index; activeBuffer = buffers[index];
        E.mdOutlineFocus=0;
        editorFileImageInfoBlur();
        E.mousePanX = 0;E.mdWrapManualY=0;
        syntaxReclaimInactivePaint();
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

static void editorClipboardStop(void) {
    if (clipJob.fd >= 0) { close(clipJob.fd); clipJob.fd = -1; }
    if (clipJob.pid > 0) {
        (void)kill(-clipJob.pid, SIGKILL); (void)kill(clipJob.pid, SIGKILL);
        if (clipboardReapCount < sizeof(clipboardReap) / sizeof(clipboardReap[0])) clipboardReap[clipboardReapCount++] = clipJob.pid;
        clipJob.pid = 0;
    }
}
static void editorClipboardFinish(void) {
    editorClipboardStop(); free(clipJob.data); clipJob = (clipboardJob){.fd = -1};
}
static int editorClipboardSpawn(char *const argv[]) {
    editorReapClipboard();
    if (clipboardReapCount >= sizeof(clipboardReap) / sizeof(clipboardReap[0])) return -1;
    int fd[2];
    if (pipe(fd) < 0) return -1;
    if (fcntl(fd[1], F_SETFL, O_NONBLOCK) < 0 || fcntl(fd[0], F_SETFD, FD_CLOEXEC) < 0 || fcntl(fd[1], F_SETFD, FD_CLOEXEC) < 0) { close(fd[0]); close(fd[1]); return -1; }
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
    posix_spawnattr_destroy(&attr); posix_spawn_file_actions_destroy(&actions); close(fd[0]);
    if (err) { close(fd[1]); return -1; }
    clipJob.pid = pid; clipJob.fd = fd[1]; clipJob.sent = 0;
    return 0;
}
static int editorClipboardNext(void) {
    while (editorNowMs() < clipJob.deadline) {
        int provider = clipJob.provider++;
#if defined(__APPLE__)
        if (provider != 0) return -1;
        char *argv[] = {"/usr/bin/pbcopy", NULL};
        if (!editorClipboardSpawn(argv)) return 0;
#elif defined(__linux__)
        const char *wayland = getenv("WAYLAND_DISPLAY"), *display = getenv("DISPLAY");
        if (provider == 0) {
            char *argv[] = {"wl-copy", "--type", "text/plain;charset=utf-8", NULL};
            if (wayland && *wayland && !editorClipboardSpawn(argv)) return 0;
        } else if (provider == 1) {
            char *argv[] = {"xclip", "-selection", "clipboard", "-in", NULL};
            if (display && *display && !editorClipboardSpawn(argv)) return 0;
        } else if (provider == 2) {
            char *argv[] = {"xsel", "--clipboard", "--input", NULL};
            if (display && *display && !editorClipboardSpawn(argv)) return 0;
        } else return -1;
#else
        (void)provider; return -1;
#endif
    }
    return -1;
}
/* Process at most 64 KiB per iteration; never wait for a clipboard provider
   in the keyboard path. Return 1 when status has changed. */
static int editorClipboardPump(void) {
    if (!clipJob.pid) return 0;
    if (clipJob.fd >= 0 && clipJob.sent < clipJob.len) {
        size_t left = clipJob.len - clipJob.sent;
        ssize_t n = write(clipJob.fd, clipJob.data + clipJob.sent, left > 65536 ? 65536 : left);
        if (n > 0) clipJob.sent += (size_t)n;
        else if (n < 0 && errno != EINTR && errno != EAGAIN && errno != EWOULDBLOCK) { close(clipJob.fd); clipJob.fd = -1; }
    }
    if (clipJob.fd >= 0 && clipJob.sent == clipJob.len) { close(clipJob.fd); clipJob.fd = -1; }
    int status = 0;
    pid_t waited = waitpid(clipJob.pid, &status, WNOHANG);
    if (waited == clipJob.pid || (waited < 0 && errno == ECHILD)) {
        int success = waited > 0 && WIFEXITED(status) && WEXITSTATUS(status) == 0 && clipJob.sent == clipJob.len;
        clipJob.pid = 0;
        if (clipJob.fd >= 0) { close(clipJob.fd); clipJob.fd = -1; }
        if (success) {
            editorClipboardFinish();
            if (!strcmp(E.statusmsg, " Clipboard copy queued")) { editorSetStatusMessage(" Copied to system clipboard"); return 1; }
            return 0;
        }
        if (!editorClipboardNext()) return 0;
    } else if (editorNowMs() < clipJob.deadline) return 0;
    editorClipboardFinish(); editorSetStatusMessage(" System clipboard copy failed or timed out"); return 1;
}
static int editorClipboardWrite(clipboardSource source) {
    abuf copy = {0};
    if (source.range.active) {
        visualRange range = source.range;
        for (int y = range.firstY; y < E.numrows && y <= range.lastY; y++) {
            int first, end, newline;
            if (!editorVisualRow(range, y, &first, &end, &newline)) continue;
            size_t n = (size_t)(end - first) + (size_t)newline;
            if (n > CLIPBOARD_MAX_BYTES || copy.len > CLIPBOARD_MAX_BYTES - n) { free(copy.b); return -1; }
            abAppend(&copy, E.row[y].chars + first, (size_t)(end - first));
            if (newline) abAppend(&copy, "\n", 1);
        }
    } else {
        if (source.len > CLIPBOARD_MAX_BYTES || (source.newline && source.len == CLIPBOARD_MAX_BYTES)) return -1;
        abAppend(&copy, source.bytes, source.len);
        if (source.newline) abAppend(&copy, "\n", 1);
    }
    editorClipboardFinish();
    clipJob.data = copy.b; clipJob.len = copy.len;
    clipJob.deadline = editorNowMs() + CLIPBOARD_TIMEOUT_MS;
    if (editorClipboardNext() < 0) { editorClipboardFinish(); return -1; }
    return 0;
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
    editorSetStatusMessage(" Clipboard copy queued");
}

/* Multi-row edit boundary: clipboard and selection handling stay in the UI.
 * Caller validates coordinates and maximum resulting row length. */
static void bufferDeleteRange(int startY,int startX,int endY,int endX,int eol){
    erow *head=&E.row[startY],*tail=&E.row[endY];
    size_t suffix=(size_t)(tail->size-endX);
    if (E.parser) {
        if (startY == endY) editorCodeColorsEdit(head, startX, endX - startX, 0);
        else editorCodeColorsEdit(head, startX, head->size - startX, (int)suffix);
        uint64_t removed = (uint64_t)endX;
        for (int y = startY; y < endY; y++) removed += (uint64_t)E.row[y].size + 1;
        removed -= (uint64_t)startX;
        if (removed > UINT32_MAX) editorSyntaxResetTree();
        else if (removed) editorSyntaxBeforeEdit(startY, startX, (uint32_t)removed, 0,
            (TSPoint){(uint32_t)endY, (uint32_t)endX},
            (TSPoint){(uint32_t)startY, (uint32_t)startX});
    }
    if(endY==startY)navigationInlineChanged(activeBuffer,startY,startX,endX-startX,0);
    else {
        navigationInlineChanged(activeBuffer,startY,startX,head->size-startX,(int)suffix);
        navigationRelocate(activeBuffer,endY,endX,startY,startX);
        documentRowsChanged(activeBuffer,startY+1,endY-startY,0);
    }
    /* Reverse operations are recorded in reverse execution order. Keep the
       surviving prefix/suffix out of the undo payload. */
    if(startY==endY){
        if(head->eol!=eol)editorUndoRecord(UNDO_EOL,(size_t)startY,NULL,0,head->eol);
        if(endX>startX)editorUndoRecord(UNDO_TEXT_INSERT,(size_t)startY,head->chars+startX,(size_t)(endX-startX),startX);
    }else{
        if(head->size>startX)editorUndoRecord(UNDO_TEXT_INSERT,(size_t)startY,head->chars+startX,(size_t)(head->size-startX),startX);
        for(int y=endY-1;y>startY;y--)editorUndoRow(&E.row[y],UNDO_ROW_INSERT);
        if(endX)editorUndoRecord(UNDO_TEXT_INSERT,(size_t)startY+1,tail->chars,(size_t)endX,0);
        if(tail->eol!=eol)editorUndoRecord(UNDO_EOL,(size_t)startY+1,NULL,0,tail->eol);
        editorUndoRecord(UNDO_SPLIT_MERGE,(size_t)startY,NULL,(size_t)startX,head->eol);
    }
    documentInvalidate(activeBuffer,startY,endY>startY,endY>startY?0:startX);
    editorReserveChars(head, (size_t)startX + suffix + 1);
    memmove(head->chars + startX, tail->chars + endX, suffix);
    head->size = startX + (int)suffix;
    head->chars[head->size] = '\0';
    head->eol = eol;
    bufferUpdateRow(activeBuffer,head);
    if (endY > startY) bufferRemoveRows(startY + 1, endY - startY);
    E.dirty=1;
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
    bufferDeleteRange(startY,startX,endY,endX,eol);
    E.cy = startY;
    E.cx = editorRowBoundary(head, startX);
    E.dirty = 1;
    E.mode = MODE_NORMAL;
}

static void editorOpenBelow(void) {
    if (E.cy<E.numrows && editorMarkdownProseRow(E.cy)) {
        markdownListPrefix m;erow *row=&E.row[E.cy];
        if(editorMarkdownListPrefix(row,&m)&&m.after<row->size){int old=E.cx;E.cx=row->size;if(editorMarkdownContinueList()){E.mode=MODE_INSERT;return;}E.cx=old;}
    }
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

static struct {
    int selecting;
    int pressX, pressY;
    int anchorX, anchorY;
} mouseSelection;

static void editorProcessTextNavigation(int ch) {
    switch (ch) {
    case MOUSE_CLICK:
        if (!screenChanged && G.mousey >= 2 && G.mousey <= G.screenrows + 1 &&
            G.mousex >= 1 && G.mousex <= G.screencols) {
            if (E.mode == MODE_VISUAL) E.mode = MODE_NORMAL;
            editorMouseClick();
            mouseHeld = 1;
            mouseSelection.pressX = G.mousex;
            mouseSelection.pressY = G.mousey;
            mouseSelection.anchorX = E.cx;
            mouseSelection.anchorY = E.cy;
        }
        break;
    case MOUSE_UP:
    case MOUSE_DOWN:
        editorMouseScroll(ch);
        break;
    case PAGE_UP:
    case PAGE_DOWN: {
        if (G.screenrows <= 0 || G.screencols <= 0) break;
        if (editorWrapActive()) {
            for (int i = 0; i < G.screenrows; i++)
                editorWrapMoveVertical(ch == PAGE_UP ? ARROW_UP : ARROW_DOWN);
            break;
        }
        int target = E.cy < E.numrows ? editorRowCxToRx(&E.row[E.cy], E.cx) : 0;
        int last = editorFoldFileToView(editorLastRow());
        int top = editorFoldFileToView(E.rowoff), dest;
        if (ch == PAGE_UP) dest = top > G.screenrows ? top - G.screenrows : 0;
        else {
            int distance = G.screenrows - 1;
            dest = distance > last - top ? last : top + distance;
            dest += G.screenrows > last - dest ? last - dest : G.screenrows;
        }
        E.cy = editorFoldViewToFile(dest);
        E.cx = E.cy < E.numrows ? editorRowRxToCx(&E.row[E.cy], target) : 0;
        break;
    }
    case ARROW_UP:
    case ARROW_DOWN:
    case ARROW_LEFT:
    case ARROW_RIGHT:
        editorMoveCursor(ch);
        break;
    }
}

static void editorProcessPastedKey(int ch) {
    if (E.mode == MODE_COMMAND) { editorCommandAppend(ch); return; }
    if (E.mode == MODE_SEARCH) {
        if (E.hexView) editorHexSearchAppend(ch);
        else editorSearchAppend(ch);
        return;
    }
    if (E.mode != MODE_INSERT || E.hexView) return;
    if (ch == '\r' || ch == '\n') {
        if (ch != '\n' || !pasteCR) editorInsertNewline();
        pasteCR = ch == '\r';
    } else {
        pasteCR = 0;
        if (editorIsTextKey(ch)) editorInsertChar(ch, 0);
    }
}

static editorCommand editorCommandForKeyInMode(int ch,int mode,int hexView,int hexEditing,int hexSearchLen) {
    if (ch=='\x1b') return CMD_CANCEL;
    if (mode==MODE_COMMAND || mode==MODE_SEARCH) {
        switch (ch) {
            case '\r': case '\n': return CMD_ACCEPT;
            case BACKSPACE: return CMD_ERASE_LEFT;
            case '\t': return mode==MODE_COMMAND ? CMD_COMPLETE : CMD_NONE;
            case '/':
                return mode==MODE_SEARCH && hexView && !hexSearchLen ? CMD_HEX_SEARCH_TEXT : CMD_NONE;
            default: return CMD_NONE;
        }
    }
    if ((mode==MODE_NORMAL || mode==MODE_VISUAL) && !hexEditing) {
        switch (ch) {
            case 'h': ch=ARROW_LEFT; break;
            case 'j': ch=ARROW_DOWN; break;
            case 'k': ch=ARROW_UP; break;
            case 'l': ch=ARROW_RIGHT; break;
        }
    }
    switch (ch) {
        case ARROW_LEFT: return CMD_LEFT;
        case ARROW_RIGHT: return CMD_RIGHT;
        case ARROW_UP: return CMD_UP;
        case ARROW_DOWN: return CMD_DOWN;
        case PAGE_UP: return CMD_PAGE_UP;
        case PAGE_DOWN: return CMD_PAGE_DOWN;
    }
    if (hexView && hexEditing) {
        if (ch==':') return CMD_COMMAND;
        if (ch==BACKSPACE) return CMD_ERASE_LEFT;
        return CMD_NONE;
    }
    if (mode==MODE_INSERT && !hexView) {
        switch (ch) {
            case '\r': case '\n': return CMD_NEWLINE;
            case '\t': return CMD_INSERT_TAB;
            case BACKSPACE: return CMD_ERASE_LEFT;
            case DEL_KEY: return CMD_ERASE_RIGHT;
            default: return CMD_NONE;
        }
    }
    if (ch==':') return CMD_COMMAND;
    if (mode==MODE_VISUAL) {
        if (ch=='y') return CMD_YANK_SELECTION;
        if (ch=='x') return CMD_DELETE_SELECTION;
        return CMD_NONE;
    }
    switch (ch) {
        case '/': return CMD_SEARCH;
        case 'n': return CMD_SEARCH_NEXT;
        case 'N': return CMD_SEARCH_PREV;
        case 's': return CMD_SOURCE;
        case 'v': return hexView ? CMD_NONE : CMD_VISUAL;
        case 'x': return CMD_DELETE_CHAR;
        case DEL_KEY: return hexView ? CMD_DELETE_CHAR : CMD_NONE;
        case 'o': return hexView ? CMD_NONE : CMD_OPEN_BELOW;
        case 'i': return CMD_INSERT;
        case 'a': return hexView ? CMD_NONE : CMD_APPEND;
        case '\r': case '\n': return hexView ? CMD_NONE : CMD_ACCEPT;
        case '\t': return hexView ? CMD_NONE : CMD_FOLD;
        case 'u': return CMD_UNDO;
        default: return CMD_NONE;
    }
}

static editorCommand editorCommandForKey(int ch) {
    if (E.mode == MODE_NORMAL && editorFilePreviewActive()) {
        editorCommand command = editorFileImageKey(ch);
        if (command != CMD_NONE) return command;
    }
    return editorCommandForKeyInMode(ch,E.mode,E.hexView,E.hexEditing,E.hexSearchLen);
}

static void editorDispatchModeKey(int ch) {
    if (E.hexView) E.hexChanged=1;
    if (pasteActive) { editorProcessPastedKey(ch); return; }
    editorCommand command=editorCommandForKey(ch);
    if (command!=CMD_NONE) {
        /* The empty workspace still accepts the command prompt and cancel. */
        if (!E.filename && E.mode!=MODE_COMMAND && E.mode!=MODE_SEARCH &&
            command!=CMD_COMMAND && command!=CMD_CANCEL) {
            if (command==CMD_INSERT || command==CMD_APPEND || command==CMD_OPEN_BELOW || command==CMD_SEARCH)
                editorSetStatusMessage(" No file: :edit <file>");
            return;
        }
        editorRunCommand(command,NULL);
        return;
    }
    if (E.mode==MODE_COMMAND) { editorCommandAppend(ch); return; }
    if (E.mode==MODE_SEARCH) {
        if (E.hexView) editorHexSearchAppend(ch); else editorSearchAppend(ch);
        return;
    }
    if (!E.filename) return;
    if (E.hexView) { if (!editorFilePreviewActive()) editorProcessHexKey(ch); return; }
    if (E.mode==MODE_INSERT && editorIsTextKey(ch)) editorInsertChar(ch,1);
    else editorProcessTextNavigation(ch);
}

/* Dispatch inside an edit transaction. Mouse events and prefix keys are
   handled before mode commands so that a pending chord cannot leak into them. */
static void editorRouteKey(int ch) {
    if (ch == MOUSE_DRAG || ch == MOUSE_RELEASE) {
        if (!pasteActive && mouseHeld && !E.hexView && E.filename &&
            (E.mode == MODE_NORMAL || E.mode == MODE_INSERT || E.mode == MODE_VISUAL) &&
            !screenChanged && G.mousey >= 2 && G.mousey <= G.screenrows + 1 &&
            G.mousex >= 1 && G.mousex <= G.screencols &&
            (mouseSelection.selecting || G.mousex != mouseSelection.pressX || G.mousey != mouseSelection.pressY)) {
            E.visualX = mouseSelection.anchorX; E.visualY = mouseSelection.anchorY;
            E.mode = MODE_VISUAL;
            editorKeyReset(activeBuffer);
            mouseSelection.selecting = 1;
            editorMouseClick();
            editorMarkdownFoldInvalidate();
        }
        if (ch == MOUSE_RELEASE) mouseHeld = mouseSelection.selecting = 0;
        return;
    }
    mouseHeld = mouseSelection.selecting = 0;
    if (ch == PASTE_BEGIN) { editorKeyReset(activeBuffer); pasteActive = 1; pasteCR = 0; return; }
    if (ch == PASTE_END) {
        if (pasteActive && E.mode == MODE_INSERT && !E.hexView && E.cy < E.numrows)
            E.cx = editorRowBoundary(&E.row[E.cy], E.cx);
        pasteActive = 0; pasteCR = 0; return;
    }
    if (!pasteActive) {
        int mouse = ch == MOUSE_CLICK || ch == MOUSE_UP || ch == MOUSE_DOWN;
        if (mouse && editorWhichKeyActive()) {
            int rows = editorWhichKeyRows();
            int hit = rows ? G.mousey >= G.screenrows + 2 - rows && G.mousey <= G.screenrows + 1 : G.mousey == editorMessageScreenRow();
            if (hit && (ch == MOUSE_UP || ch == MOUSE_DOWN)) {
                whichKeyLayout layout = editorWhichKeyLayout(rows ? rows : 1);
                if (layout.pages > 1) {
                    size_t page = layout.page;
                    if (ch == MOUSE_UP && page) page--;
                    if (ch == MOUSE_DOWN && page + 1 < layout.pages) page++;
                    if (page != layout.page) { E.keys.page = page; }
                    return;
                }
            }
            editorKeyReset(activeBuffer);
            if (hit) return;
        }
        if(mouse&&editorPrefixPending())editorKeyReset(activeBuffer);
        if (!mouse && editorProcessPrefixKey(ch)) return;
        if (!bufferCount && editorDashboardKey(ch)) return;
        if (G.mousey == 1 && mouse) { editorTabMouse(ch); return; }
    }
    editorDispatchModeKey(ch);
}

static void editorUndo(void) {
    editorUndoCommit();
    if(E.hexView&&editorHexStorageValidate()<0)return;
    undoTransaction *t = E.undoHistory;
    if (!t) { editorSetStatusMessage(" Nothing to undo"); return; }
    E.undoHistory = t->next; E.undoCount--; E.undoBytes -= t->cost;
    undoRecording = NULL;
    if (!E.hexView && E.syntaxLanguage == SYNTAX_MARKDOWN) editorSyntaxResetTree();
    for (undoChange *c = t->changes; c; c = c->next) {
        switch (c->kind) {
        case UNDO_ROW_RESTORE:
            editorDelRow((int)c->pos);
            /* fall through */
        case UNDO_ROW_INSERT:
            editorInsertRow((int)c->pos, c->data, c->len);
            editorSetRowEol(&E.row[c->pos], c->eol);
            break;
        case UNDO_ROW_REMOVE: {
            int at = (int)c->pos, count = (int)c->len, bytes = 0;
            for (int i = 0; i < count; i++) bytes += E.row[at+i].size;
            editorChangeBegin(&(editorChange){.kind=CHANGE_DELETE_ROW,.row=at,.rows=count,
                .removedLen=bytes,.undoKind=-1});
            bufferRemoveRows(at, count);
            break;
        }
        case UNDO_TEXT_REMOVE: {
            erow *r=&E.row[c->pos];size_t at=(size_t)c->eol;
            editorChangeBegin(&(editorChange){.kind=CHANGE_INLINE,.row=(int)c->pos,.column=(int)at,
                .removed=r->chars+at,.removedLen=(int)c->len,.undoKind=-1});
            memmove(r->chars+at,r->chars+at+c->len,(size_t)r->size-at-c->len+1);
            r->size-=(int)c->len;bufferUpdateRow(activeBuffer,r);break;
        }
        case UNDO_BYTE_RESTORE: bufferReplaceAsciiByte((int)c->pos,c->eol,c->data[0]);break;
        case UNDO_TEXT_INSERT: editorRowInsertChar(&E.row[c->pos],c->eol,c->data,(int)c->len);break;
        case UNDO_EOL: editorSetRowEol(&E.row[c->pos],c->eol);break;
        case UNDO_JOIN_SPLIT:
            E.cy=(int)c->pos+1;E.cx=0;editorDelChar();editorSetRowEol(&E.row[c->pos],c->eol);break;
        case UNDO_SPLIT_MERGE:
            E.cy=(int)c->pos;E.cx=(int)c->len;editorInsertNewline();editorSetRowEol(&E.row[c->pos],c->eol);break;
        case UNDO_HEX_RESTORE: editorHexReplace(c->pos,(unsigned char)c->data[0]);break;
        case UNDO_HEX_REMOVE: editorHexRemoveByte(c->pos);break;
        case UNDO_HEX_INSERT: editorHexInsertByte(c->pos,(unsigned char)c->data[0]);break;
        }
    }
    E.cx = t->cx; E.cy = t->cy; E.hexPos = t->hexPos;
    E.undoRevision = t->revision;
    E.dirty = E.undoRevision != E.undoSavedRevision;
    editorUndoFreeTransaction(t);
    E.syntaxDirty = E.searchChanged = E.hexChanged = screenChanged = tabDirty = 1;
    E.hexNibble = -1; E.mode = MODE_NORMAL;
    E.matchX = E.matchY = -1;
    editorSetStatusMessage(" Undone (%zu remaining)", E.undoCount);
}

/* --- Outline keyboard focus: selection and body caret are independent. --- */
static void editorOutlineBlur(void){
    if(!E.mdOutlineFocus)return;
    E.mdOutlineFocus=0;E.mdOutlineManual=0;
}
static void editorOutlineFocus(void){
    size_t i=editorOutlineCurrent();
    markdownHeadingFold *h=editorOutlineHeading(i==SIZE_MAX?0:i);
    editorTextSearchCancel();editorUndoCommit();editorKeyReset(activeBuffer);
    E.mdOutlineSelectedRow=h?h->row:0;
    E.mdOutlineFocus=1;E.mdOutlineManual=0;
    editorSetStatusMessage(" Outline: hjkl / arrows, Enter jump, Tab fold, Ctrl+g focus");
}
static void editorOutlineJump(int row){
    editorTextSearchCancel();editorUndoCommit();editorJumpPush(editorJumpPosition());
    editorOutlineBlur();E.cy=row;E.cx=0;E.coloff=0;E.mousePanX=0;
    E.mdWrapManualY=0;E.mdOutlineManual=0;
    editorMarkdownFoldReveal(E.cy);editorPlaceCaret(0);screenChanged=1;
}
static void editorOutlineSelect(size_t i){
    markdownHeadingFold *h=editorOutlineHeading(i);
    if(!h)return;
    E.mdOutlineSelectedRow=h->row;E.mdOutlineManual=1;
    E.mdOutlineTop=editorOutlineFirst();
}
static void editorOutlineFold(markdownHeadingFold *h,int closed){
    if(!h||E.mdSourceView||h->end<=h->row+1||h->closed==closed)return;
    h->closed=closed;
    /* A collapse may contain the body caret. Move it to the collapsed heading
       rather than allowing editorScroll() to immediately reveal the section. */
    if(closed&&E.cy>h->row&&E.cy<h->end){E.cy=h->row;E.cx=0;E.mdWrapTop=0;E.mdWrapManualY=0;E.mousePanX=0;E.coloff=0;}
    editorMarkdownFoldRebuild();
}
static int editorOutlineCommand(editorCommand command) {
    if (command==CMD_CANCEL) { editorOutlineBlur(); return 1; }
    if ((command<CMD_LEFT || command>CMD_PAGE_DOWN) && command!=CMD_ACCEPT && command!=CMD_FOLD)
        return 0;
    size_t i=editorOutlineSelection(),count=editorOutlineCount();
    if(i==SIZE_MAX||!count)return 1;
    markdownHeadingFold *h=editorOutlineHeading(i);
    int rows=editorOutlineRows();
    size_t page=rows>1?(size_t)rows-1:1;
    switch(command){
    case CMD_DOWN: if(i+1<count)editorOutlineSelect(i+1);break;
    case CMD_UP: if(i)editorOutlineSelect(i-1);break;
    case CMD_PAGE_UP: editorOutlineSelect(i>page?i-page:0);break;
    case CMD_PAGE_DOWN: editorOutlineSelect(page<count-i?i+page:count-1);break;
    case CMD_ACCEPT: editorOutlineJump(h->row);break;
    case CMD_FOLD: editorOutlineFold(h,!h->closed);break;
    case CMD_LEFT:
        if(!h->closed&&h->end>h->row+1){editorOutlineFold(h,1);break;}
        for(size_t j=i;j>0;){markdownHeadingFold *parent=editorOutlineHeading(--j);if(parent->level<h->level&&parent->end>h->row){editorOutlineSelect(j);break;}}
        break;
    case CMD_RIGHT:
        if(h->closed){editorOutlineFold(h,0);break;}
        if(i+1<count&&editorOutlineHeading(i+1)->row<h->end)editorOutlineSelect(i+1);
        break;
    default: break;
    }
    return 1;
}

static int editorOutlineKey(int ch) {
    if (ch>=MOUSE_CLICK && ch<=MOUSE_RIGHT) return 0;
    editorCommand command=editorCommandForKey(ch);
    if ((command>=CMD_LEFT && command<=CMD_PAGE_DOWN) || command==CMD_CANCEL ||
        command==CMD_FOLD || command==CMD_ACCEPT || command==CMD_COMMAND)
        editorRunCommand(command,NULL);
    return 1;
}

/* --- Window focus registry. Only independently interactive, visible panes
   participate. Tabs, status and temporary command hints are not windows.
   New panes register visibility, ownership and focus callbacks here. --- */
typedef struct editorFocusWindow {
    int (*visible)(void);
    int (*focused)(void);
    void (*activate)(void);
} editorFocusWindow;
static int editorBodyVisible(void){return G.screenrows>0&&G.screencols>0&&(!E.hexView||editorFilePreviewActive()||editorHexHeight()>0);}
static int editorBodyFocused(void){return !E.mdOutlineFocus&&!E.fileImageInfoFocus&&!editorTerminalFocused();}
static int editorOutlineVisible(void){return editorBodyVisible()&&editorOutlineWidth()>0;}
static int editorOutlineFocused(void){return E.mdOutlineFocus;}
static void editorFileImageInfoBlur(void) {
    if (!E.fileImageInfoFocus) return;
    E.fileImageInfoFocus = 0;
    E.fileImageInfoDirty = 1;
}
static int editorFileImageInfoVisible(void) { return editorBodyVisible() && editorFileImageInfoWidth() > 0; }
static int editorFileImageInfoFocused(void) { return E.fileImageInfoFocus; }
static void editorFileImageInfoFocus(void) {
    editorTerminalBlur();
    E.fileImageInfoFocus = E.fileImageInfoDirty = 1;
}
static void editorBodyFocus(void){editorTerminalBlur();editorOutlineBlur();editorFileImageInfoBlur();}
static void editorCycleWindowFocus(void){
    static const editorFocusWindow windows[]={
        {editorBodyVisible,editorBodyFocused,editorBodyFocus},
        {editorOutlineVisible,editorOutlineFocused,editorOutlineFocus},
        {editorFileImageInfoVisible,editorFileImageInfoFocused,editorFileImageInfoFocus},
        {editorTerminalAvailable,editorTerminalFocused,editorTerminalFocus}
    };
    const size_t count=sizeof(windows)/sizeof(windows[0]);
    size_t current=count;
    for(size_t i=0;i<count;i++)if(windows[i].focused()){current=i;break;}
    for(size_t step=1;step<=count;step++){
        size_t i=(current==count?step-1:(current+step)%count);
        if(!windows[i].visible())continue;
        if(i!=current){mouseHeld=0;windows[i].activate();}
        return;
    }
    editorBodyFocus();
}

static void editorCommandEdit(const char *args) {
    if (!args) { editorSetStatusMessage(" Usage: :edit <file>"); return; }
    char name[sizeof(E.command)];
    size_t len=strlen(args);
    if (len>=sizeof(name)) return;
    if (len>=2 && ((args[0]=='"' && args[len-1]=='"') || (args[0]=='\'' && args[len-1]=='\''))) {
        args++; len-=2;
    }
    memcpy(name,args,len);
    name[len]='\0';
    if (*name) editorEditBuffer(name);
    else editorSetStatusMessage(" Usage: :edit <file>");
}

static void editorCommandTerminal(const char *args) {
    if (args) {
        if (!strcmp(args,"bash") || !strcmp(args,"zsh")) editorTerminalOpen(args);
        else editorSetStatusMessage(" Usage: :terminal [bash|zsh]");
        return;
    }
    if (!terminal.visible) editorTerminalOpen(NULL);
    else {
        terminal.visible=terminal.focused=0;
        editorTerminalLayout();
        screenChanged=1;
    }
}

static void editorCommandMarkdownView(editorCommand command) {
    if (E.syntaxLanguage!=SYNTAX_MARKDOWN || E.hexView) {
        editorSetStatusMessage(" Markdown document required");
        return;
    }
    if (command==CMD_MD_EXT) {
        E.mdExtensionsOff=!E.mdExtensionsOff;
        memset(E.mdTables, 0, sizeof(E.mdTables));
        E.mdHeadingValid=0;
        E.mdOutlineIndexValid=0;
        E.mdHiddenCount=0;
        editorSetStatusMessage(E.mdExtensionsOff ? " Extra Markdown rendering off" : " Extra Markdown rendering on");
    } else {
        if (command==CMD_OUTLINE) { E.mdOutline=!E.mdOutline; E.mdOutlineFocus=0; }
        else E.mdWrap=command==CMD_WRAP;
        E.mdWrapTop=0; E.mdWrapRow=-1; E.mdWrapManualY=0;
        E.mdOutlineManual=0; E.coloff=0; E.mousePanX=0;
    }
    E.syntaxPaintDirty=screenChanged=1;
}

static void editorCommandSearchRepeat(int forward) {
    if (E.hexView) {
        if (E.hexPatternLen && !editorHexSearchStartJob(E.hexPos,forward,0))
            editorSetStatusMessage(" Pattern not found");
        return;
    }
    if (!E.searchLen) return;
    int y=E.cy, x=E.cx;
    if (!E.syntaxDirty && E.matchY==y && y<E.numrows && E.matchX>=0 &&
        E.cx==editorRowRxToCx(&E.row[y],editorRowCxToRx(&E.row[y],E.matchX))) x=E.matchX;
    if (!editorTextSearchStart(y,x,forward ? 1 : -1,0)) editorSetStatusMessage(" Pattern not found");
}

static void editorCommandNavigate(editorCommand command) {
    static const int textKeys[]={ARROW_LEFT,ARROW_RIGHT,ARROW_UP,ARROW_DOWN,PAGE_UP,PAGE_DOWN};
    if (!E.hexView) {
        if (E.filename) editorProcessTextNavigation(textKeys[command-CMD_LEFT]);
        return;
    }
    size_t distance=1;
    if (command>=CMD_UP) distance=(size_t)editorHexColumns();
    if (command>=CMD_PAGE_UP) distance*=(size_t)(editorHexHeight()>0 ? editorHexHeight() : 1);
    editorHexMove(distance,command==CMD_RIGHT || command==CMD_DOWN || command==CMD_PAGE_DOWN);
}

static void editorCommandPromptKey(int key) {
    if (E.mode==MODE_COMMAND) editorProcessCommandKey(key);
    else if (E.hexView) editorProcessHexSearchKey(key);
    else editorProcessSearchKey(key);
}

static void editorHelpPage(int forward) {
    int rows=editorWhichKeyRows();
    whichKeyLayout layout=editorWhichKeyLayout(rows?rows:1);
    size_t page=layout.page;
    if (forward && page+1<layout.pages) page++;
    if (!forward && page) page--;
    E.keys.page=page;
}

static void editorScrollFileImageInfo(int lines) {
    int y = terminalClamp(E.fileImageInfoTop + lines, 0, E.fileImageInfoMaxTop);
    if (y == E.fileImageInfoTop) return;
    E.fileImageInfoTop = y;
    E.fileImageInfoDirty = 1;
}

static void editorPanFileImage(editorCommand command) {
    fileImageLayout view = editorFileImageLayout(G.screenrows - editorWhichKeyRows());
    int dx = view.columns / 8 + 1, dy = view.rows / 8 + 1;
    switch (command) {
        case CMD_LEFT: E.fileImagePanX -= dx; break;
        case CMD_RIGHT: E.fileImagePanX += dx; break;
        case CMD_UP: E.fileImagePanY -= dy; break;
        case CMD_DOWN: E.fileImagePanY += dy; break;
        case CMD_PAGE_UP: E.fileImagePanY -= view.rows; break;
        case CMD_PAGE_DOWN: E.fileImagePanY += view.rows; break;
        default: return;
    }
    E.fileImagePanX = editorClampImagePan(E.fileImagePanX, view.fullColumns - view.columns);
    E.fileImagePanY = editorClampImagePan(E.fileImagePanY, view.fullRows - view.rows);
}

static void editorZoomFileImage(int direction) {
    int previous = editorFileImageZoom();
    int index = FILE_IMAGE_FIT + E.fileImageZoom + direction;
    if (index < 0 || index >= (int)(sizeof(fileImageZoomLevels) / sizeof(*fileImageZoomLevels))) return;
    E.fileImageZoom += direction;
    int zoom = editorFileImageZoom();
    E.fileImagePanX = E.fileImagePanX * zoom / previous;
    E.fileImagePanY = E.fileImagePanY * zoom / previous;
}

static void editorToggleHtmlPreview(void) {
    if (E.syntaxLanguage!=SYNTAX_HTML || E.hexView) {
        editorSetStatusMessage(" HTML buffer required");
        return;
    }
    if (E.syntaxBytes>HTML_PREVIEW_BYTES) {
        editorSetStatusMessage(" HTML preview supports up to %u KiB",(unsigned)(HTML_PREVIEW_BYTES/1024));
        return;
    }
    editorFreeHtmlPreview();
    E.htmlSourceView=!E.htmlSourceView;
    E.htmlPositioned=0;
    E.htmlRenderAt=0;
    E.htmlPreviewTop=0;
    E.mode=MODE_NORMAL;
    editorKeyReset(activeBuffer);
    editorTextSearchCancel();
    screenChanged=1;
}

static void editorMoveHtmlCursor(int horizontal, int vertical) {
    const htmlPreview *page=E.htmlPreview;
    if (!page || !page->cellCount) {
        editorMoveCursor(horizontal>0?ARROW_RIGHT:horizontal<0?ARROW_LEFT:vertical>0?ARROW_DOWN:ARROW_UP);
        return;
    }
    TSPoint source={(uint32_t)E.cy,(uint32_t)E.cx};
    size_t cell=editorHtmlCaretCell(page,source);
    if (horizontal) {
        while (horizontal>0 ? cell+1<page->cellCount : cell>0) {
            cell=horizontal>0?cell+1:cell-1;
            TSPoint next=page->cells[cell].source;
            if (next.row!=source.row || next.column!=source.column) break;
        }
        editorHtmlSelectCell(page,cell);
        return;
    }
    int first=editorHtmlCellRow(page,cell), last=(int)page->count-1;
    if (first>last) return;
    int column=page->lines[first].leading+page->cells[cell].column;
    int target=terminalClamp(first+vertical,0,last);
    int step=vertical>0?1:-1;
    htmlEditView view=editorHtmlEditView(page,-1);
    if (target==first) return;
    for (int row=target;row>=0 && row<=last;row+=step)
        if (editorHtmlSelectLine(page,editorHtmlViewLine(page,view,row),column)) return;
    for (int row=target-step;row!=first;row-=step)
        if (editorHtmlSelectLine(page,editorHtmlViewLine(page,view,row),column)) return;
}

static void editorHtmlClick(void) {
    const htmlPreview *page=E.htmlPreview;
    htmlEditView view=editorHtmlEditView(page,editorHtmlRevealedRow());
    int y=E.htmlPreviewTop+G.mousey-2;
    if (y==view.raw && E.cy<E.numrows) {
        erow *row=&E.row[E.cy];
        E.cx=editorRowRxToCx(row,E.coloff+G.mousex-1);
    } else editorHtmlSelectLine(page,editorHtmlViewLine(page,view,y),G.mousex-1);
}

static void editorToggleRendering(void) {
    if (E.hexView) {
        if (kittyGraphics && E.fileImage && !E.fileImage->failed && !E.dirty && !E.hexEditing) {
            E.fileImageHidden=!E.fileImageHidden;
            editorFileImageInfoBlur();
            screenChanged=1;
        } else E.hexUtf8Preview=!E.hexUtf8Preview;
    } else if (E.syntaxLanguage==SYNTAX_HTML) editorToggleHtmlPreview();
    else if (E.syntaxLanguage==SYNTAX_MARKDOWN) {
        editorMarkdownFoldInvalidate();
        E.mdSourceView=!E.mdSourceView;
        E.coloff=0;
        screenChanged=1;
        editorSetStatusMessage(E.mdSourceView ? " Markdown: SOURCE" : " Markdown: RENDER");
    }
}

static void editorRunCommand(editorCommand command,const char *args) {
    if (args && command!=CMD_EDIT && command!=CMD_TERMINAL) {
        editorSetStatusMessage(" :%s takes no arguments",commandHelp[command].key);
        return;
    }
    if (E.hexView) E.hexChanged=1;
    if (editorHelpActive() && command>=CMD_LEFT && command<=CMD_PAGE_DOWN) {
        editorHelpPage(command==CMD_RIGHT || command==CMD_DOWN || command==CMD_PAGE_DOWN);
        return;
    }
    if (command==CMD_CANCEL && editorHelpActive()) {
        editorKeyReset(activeBuffer);
        if (E.hexView) screenChanged=1;
        return;
    }
    if (E.mode!=MODE_COMMAND && E.mode!=MODE_SEARCH && E.mdOutlineFocus &&
        editorOutlineCommand(command)) return;

    if (editorHtmlRendered() && E.mode==MODE_NORMAL) {
        int page=G.screenrows>1?G.screenrows-1:1;
        switch (command) {
            case CMD_UP: case CMD_DOWN: case CMD_PAGE_UP: case CMD_PAGE_DOWN:
                editorMoveHtmlCursor(0,command==CMD_UP?-1:command==CMD_DOWN?1:command==CMD_PAGE_UP?-page:page);
                return;
            case CMD_LEFT: case CMD_RIGHT:
                editorMoveHtmlCursor(command==CMD_LEFT?-1:1,0);
                return;
            default: break;
        }
    }

    if (editorFilePreviewActive()) {
        switch (command) {
            case CMD_LEFT: case CMD_RIGHT: case CMD_UP: case CMD_DOWN: case CMD_PAGE_UP: case CMD_PAGE_DOWN:
                if (E.fileImageInfoFocus && editorFileImageInfoVisible()) {
                    int page = editorOutlineRows() - 1;
                    if (command == CMD_UP) editorScrollFileImageInfo(-1);
                    if (command == CMD_DOWN) editorScrollFileImageInfo(1);
                    if (command == CMD_PAGE_UP) editorScrollFileImageInfo(-page);
                    if (command == CMD_PAGE_DOWN) editorScrollFileImageInfo(page);
                } else editorPanFileImage(command);
                return;
            case CMD_CANCEL:
                if (E.mode == MODE_NORMAL && editorFileImageInfoWidth()) {
                    E.fileImageInfoHidden = 1;
                    editorFileImageInfoBlur();
                    screenChanged = 1;
                    return;
                }
                break;
            case CMD_WRITE: case CMD_TEXT: case CMD_DELETE_CHAR: case CMD_ERASE_RIGHT: case CMD_INSERT: case CMD_UNDO:
            case CMD_SEARCH: case CMD_HEX_SEARCH_TEXT: case CMD_SEARCH_NEXT: case CMD_SEARCH_PREV:
                editorSetStatusMessage(" Image preview: use :hex to work with file bytes");
                return;
            default: break;
        }
    }

    switch (command) {
        case CMD_WRITE: editorSave(); break;
        case CMD_QUIT: case CMD_QUIT_FORCE: editorQuit(command==CMD_QUIT_FORCE); break;
        case CMD_CLOSE: case CMD_CLOSE_FORCE: editorCloseBuffer(activeIndex,command==CMD_CLOSE_FORCE); break;
        case CMD_EDIT: editorCommandEdit(args); break;
        case CMD_FILES: editorOpenFiles(); break;
        case CMD_TERMINAL: editorCommandTerminal(args); break;
        case CMD_HEX: case CMD_TEXT:
            if (!E.filename) editorSetStatusMessage(" No file: :edit <file>");
            else if (command==CMD_HEX) {
                E.fileImageHidden = 1;
                editorEnterHex();
            }
            else editorLeaveHex();
            break;
        case CMD_IMAGE:
            if (!kittyGraphics) editorSetStatusMessage(" Terminal image support unavailable");
            else if (!E.hexView || E.dirty) editorSetStatusMessage(" Image preview requires an unmodified image file");
            else if (!editorFilePreviewActive()) {
                E.hexEditing = 0; E.hexNibble = -1;
                E.fileImageHidden = E.fileImageChecked = 0;
                free(E.fileImage); E.fileImage = NULL;
                editorLoadFilePreview();
                if (!editorFilePreviewActive()) editorSetStatusMessage(" Image preview unavailable for this file");
            }
            break;
        case CMD_IMAGE_ZOOM_IN: case CMD_IMAGE_ZOOM_OUT: case CMD_IMAGE_INFO:
            if (!editorFilePreviewActive()) editorSetStatusMessage(" Open an image preview first");
            else if (command == CMD_IMAGE_INFO) {
                E.fileImageInfoHidden = !E.fileImageInfoHidden;
                editorFileImageInfoBlur();
                screenChanged = 1;
            } else editorZoomFileImage(command == CMD_IMAGE_ZOOM_IN ? 1 : -1);
            break;
        case CMD_OUTLINE: case CMD_WRAP: case CMD_NOWRAP: case CMD_MD_EXT:
            editorCommandMarkdownView(command); break;
        case CMD_TABLE_FORMAT: editorMarkdownTableFormat(); break;
        case CMD_MD_STATS: editorMarkdownStats(); break;
        case CMD_FOOTNOTE: editorMarkdownFootJump(); break;
        case CMD_FOOTBACK: editorMarkdownFootBack(); break;
        case CMD_FOLLOW:
            if (!editorMarkdownFollow(0)) editorSetStatusMessage(" Place cursor on a Markdown link");
            break;
        case CMD_BACK: editorJumpBack(); break;
        case CMD_LINK_CHECK: editorMarkdownFollow(1); break;
        case CMD_DELETE_LINE:
            if (E.filename && !E.hexView) editorDeleteCurrentLine();
            else editorSetStatusMessage(" Text buffer required");
            break;
        case CMD_DELETE_CHAR:
            if (E.hexView) editorDeleteHexByte();
            else if (E.filename) editorDeleteCurrentChar();
            break;
        case CMD_DELETE_SELECTION: case CMD_YANK_SELECTION:
            if (E.mode!=MODE_VISUAL || E.hexView || !E.filename)
                editorSetStatusMessage(" Visual selection required");
            else if (command==CMD_DELETE_SELECTION) editorVisualDelete();
            else editorVisualYank();
            break;
        case CMD_UNDO: editorUndo(); break;
        case CMD_INSERT: case CMD_APPEND: case CMD_OPEN_BELOW:
            if (!E.filename) editorSetStatusMessage(" No file: :edit <file>");
            else if (E.hexView) {
                if (command==CMD_INSERT) E.hexEditing=1;
                else editorSetStatusMessage(" Text buffer required");
            } else if (command==CMD_OPEN_BELOW) editorOpenBelow();
            else {
                E.mode=MODE_INSERT;
                if (command==CMD_APPEND && E.cy<E.numrows && E.cx<E.row[E.cy].size)
                    editorMoveCursor(ARROW_RIGHT);
            }
            break;
        case CMD_VISUAL:
            if (E.filename && !E.hexView) {
                editorMarkdownFoldInvalidate();
                E.visualY=E.cy; E.visualX=E.cx; E.mode=MODE_VISUAL;
            }
            break;
        case CMD_LEFT: case CMD_RIGHT: case CMD_UP: case CMD_DOWN: case CMD_PAGE_UP: case CMD_PAGE_DOWN:
            editorCommandNavigate(command); break;
        case CMD_SEARCH:
            if (E.filename) {
                if (E.hexView) editorHexBeginSearch();
                else editorBeginSearch();
            } else editorSetStatusMessage(" No file: :edit <file>");
            break;
        case CMD_HEX_SEARCH_TEXT:
            if (!E.hexView) { editorSetStatusMessage(" HEX buffer required"); break; }
            if (E.mode!=MODE_SEARCH) editorHexBeginSearch();
            if (!E.hexSearchLen) editorHexSearchAppend('/');
            break;
        case CMD_SEARCH_NEXT: case CMD_SEARCH_PREV: editorCommandSearchRepeat(command==CMD_SEARCH_NEXT); break;
        case CMD_SOURCE: editorToggleRendering(); break;
        case CMD_HTML_PREVIEW: editorToggleHtmlPreview(); break;
        case CMD_FOLD:
            if (!editorMarkdownToggleFold()) editorMarkdownTableTab();
            break;
        case CMD_ACCEPT:
            if (E.mode==MODE_COMMAND || E.mode==MODE_SEARCH) editorCommandPromptKey('\r');
            else if (E.syntaxLanguage==SYNTAX_MARKDOWN && !E.hexView && !editorMarkdownFollow(0) && E.cy<E.numrows) {
                int a,b,definition;
                if (editorMarkdownFootLabel(&E.row[E.cy],E.cx,&a,&b,&definition)) editorMarkdownFootJump();
            }
            break;
        case CMD_NEWLINE:
            if (E.filename && !E.hexView) editorSmartNewline();
            break;
        case CMD_CANCEL:
            if (E.mode==MODE_COMMAND || E.mode==MODE_SEARCH) editorCommandPromptKey('\x1b');
            else if (E.hexView) { E.hexEditing=0; E.hexNibble=-1; editorKeyReset(activeBuffer); }
            else E.mode=MODE_NORMAL;
            break;
        case CMD_ERASE_LEFT:
            if (E.mode==MODE_COMMAND || E.mode==MODE_SEARCH) editorCommandPromptKey(BACKSPACE);
            else if (E.hexView) E.hexNibble=-1;
            else if (E.filename) editorDelChar();
            break;
        case CMD_ERASE_RIGHT:
            if (E.hexView) editorDeleteHexByte();
            else if (E.cy<E.numrows && (E.cx<E.row[E.cy].size || E.row[E.cy].eol!=EOL_NONE)) {
                int mode=E.mode;
                editorMoveCursor(ARROW_RIGHT);
                E.mode=MODE_NORMAL;
                editorDelChar();
                E.mode=mode;
            }
            break;
        case CMD_INSERT_TAB:
            if (E.filename && !E.hexView && !editorMarkdownTableTab()) editorInsertChar('\t',1);
            break;
        case CMD_COMPLETE:
            if (E.mode==MODE_COMMAND && !E.markdownLinkPrompt) editorCompleteCommand();
            break;
        case CMD_COMMAND: editorOpenCommandPrompt(); break;
        case CMD_FOCUS_NEXT: editorCycleWindowFocus(); break;
        case CMD_KEYS: editorKeyHelp(); break;
        case CMD_COMMANDS: editorCommandHelp(); break;
        case CMD_TASK: editorLeaderTask(); break;
        case CMD_MD_BOLD: case CMD_MD_ITALIC: case CMD_MD_STRIKE: case CMD_MD_HIGHLIGHT:
        case CMD_MD_CODE: case CMD_MD_LINK: case CMD_MD_FOOTNOTE: case CMD_MD_MATH:
            if (E.mode==MODE_VISUAL && E.syntaxLanguage==SYNTAX_MARKDOWN && !E.hexView)
                editorMarkdownFormatSelection("bishclfe"[command-CMD_MD_BOLD]);
            else editorSetStatusMessage(" Markdown visual selection required");
            break;
        case CMD_NONE: case CMD_COUNT: break;
    }
}

/* Help is a modal, read-only overlay. It cannot leak keys into the body. */
static int editorWhichKeyHelpInput(int ch){
    if(editorGlobalCommandForKey(ch)==CMD_FOCUS_NEXT){editorKeyReset(activeBuffer);if(E.hexView)screenChanged=1;return 0;} /* global focus */
    editorCommand command=editorHelpKeyOverride(ch);
    if (!command) command=editorCommandForKey(ch);
    if ((command>=CMD_LEFT && command<=CMD_PAGE_DOWN) || command==CMD_CANCEL || command==CMD_COMMAND)
        editorRunCommand(command,NULL);
    return 1;
}
/* --- Input transaction boundary: owns grouping and undo recording. --- */
static void editorProcessKeypress(int ch) {
    /* Removed shortcuts must not even cancel a search or change focus. */
    if(!pasteActive&&(ch==15||ch==23))return;
    if(ch!=ARROW_UP&&ch!=ARROW_DOWN&&ch!=PAGE_UP&&ch!=PAGE_DOWN&&!(E.mode!=MODE_INSERT&&(ch=='j'||ch=='k')))E.preferredColumnValid=0;
    if(editorHelpActive()){
        if(ch==PASTE_BEGIN){pasteActive=1;pasteCR=0;return;}
        if(ch==PASTE_END){pasteActive=0;pasteCR=0;return;}
        if(pasteActive||editorWhichKeyHelpInput(ch))return;
    }
    if(E.mdOutlineFocus&&(!editorOutlineVisible()||(E.mode!=MODE_NORMAL&&E.mode!=MODE_COMMAND)))editorOutlineBlur();
    if(!pasteActive&&E.mode==MODE_NORMAL&&!E.hexEditing&&editorGlobalCommandForKey(ch)==CMD_FOCUS_NEXT){
        if(editorPrefixPending()){editorKeyReset(activeBuffer);if(E.hexView)screenChanged=1;}
        editorRunCommand(CMD_FOCUS_NEXT,NULL);return;
    }
    if(!pasteActive&&E.mode==MODE_NORMAL&&!editorPrefixPending()&&editorOutlineVisible()){
        if(E.mdOutlineFocus&&ch!=' '&&editorOutlineKey(ch))return;
    }
    int outlineRows=editorOutlineRows();
    if (editorHtmlRendered() && !pasteActive && !editorWhichKeyActive() &&
        (E.mode==MODE_NORMAL || E.mode==MODE_INSERT) && G.mousey>=2 && G.mousey<=G.screenrows+1) {
        if (ch==MOUSE_CLICK) { editorHtmlClick(); return; }
        if (ch==MOUSE_UP || ch==MOUSE_DOWN) {
            if (E.mode==MODE_NORMAL) editorMoveHtmlCursor(0,ch==MOUSE_UP?-MOUSE_SCROLL_LINES:MOUSE_SCROLL_LINES);
            else editorMoveCursor(ch==MOUSE_UP?ARROW_UP:ARROW_DOWN);
            return;
        }
    }
    if (!pasteActive && (ch == MOUSE_CLICK || ch == MOUSE_UP || ch == MOUSE_DOWN)) {
        if (E.mode == MODE_NORMAL && !editorPrefixPending() && editorFileImageInfoWidth() &&
            G.mousex > editorBodyWidth() && G.mousey >= 2 && G.mousey <= outlineRows + 1) {
            if (ch == MOUSE_CLICK) editorFileImageInfoFocus();
            else editorScrollFileImageInfo(ch == MOUSE_UP ? -MOUSE_SCROLL_LINES : MOUSE_SCROLL_LINES);
            return;
        }
        if (ch == MOUSE_CLICK) editorFileImageInfoBlur();
    }
    if(!pasteActive&&!editorPrefixPending()&&!editorWhichKeyActive()&&(ch==MOUSE_CLICK||ch==MOUSE_UP||ch==MOUSE_DOWN)&&editorOutlineWidth()&&G.mousex>editorBodyWidth()&&G.mousex<=G.screencols&&G.mousey>=2&&G.mousey<=outlineRows+1&&(E.mode==MODE_NORMAL||E.mode==MODE_INSERT)){
        mouseHeld=0;
        if(screenChanged||markdownDrawnBuffer!=activeBuffer||mdDrawnOutlineWidth!=editorOutlineWidth()||mdDrawnOutlineRevision!=E.mdRevision)return;
        if(ch!=MOUSE_CLICK&&E.mdOutlineFocus){size_t i=editorOutlineSelection(),count=editorOutlineCount();if(i!=SIZE_MAX&&count){size_t step=MOUSE_SCROLL_LINES;editorOutlineSelect(ch==MOUSE_UP?(i>step?i-step:0):(step<count-i?i+step:count-1));}return;}
        if(ch!=MOUSE_CLICK){size_t room=outlineRows>1?(size_t)outlineRows-1:0,count=editorOutlineCount(),cap=count>room?count-room:0,top=editorOutlineFirst();
            if(ch==MOUSE_UP)top=top>MOUSE_SCROLL_LINES?top-MOUSE_SCROLL_LINES:0;else top=cap-top>MOUSE_SCROLL_LINES?top+MOUSE_SCROLL_LINES:cap;
            E.mdOutlineTop=top;E.mdOutlineManual=1;return;}
        if(G.mousey==2&&G.mousex>G.screencols-mdDrawnOutlineWidth+1&&E.mode==MODE_NORMAL){editorOutlineFocus();return;}
        if(G.mousey>2&&G.mousex>G.screencols-mdDrawnOutlineWidth+1){markdownHeadingFold *h=editorOutlineHeading(mdDrawnOutlineFirst+(size_t)(G.mousey-3));if(h)editorOutlineJump(h->row);}
        return;
    }
    if(ch==MOUSE_CLICK)editorOutlineBlur();
    if(E.mdOutlineManual&&!E.mdOutlineFocus&&ch!=MOUSE_RELEASE&&ch!=MOUSE_UP&&ch!=MOUSE_DOWN&&ch!=MOUSE_LEFT&&ch!=MOUSE_RIGHT){E.mdOutlineManual=0;}
    if(E.textSearchJob.active&&E.mode!=MODE_SEARCH){editorTextSearchCancel();if(ch==27)editorSetStatusMessage(" Search cancelled");}
    if(E.hexSearchJob.active&&E.mode!=MODE_SEARCH){editorHexSearchCancel();if(ch==27)editorSetStatusMessage(" Search cancelled");}
    if (ch == MOUSE_LEFT || ch == MOUSE_RIGHT) {
        if(editorPrefixPending())editorKeyReset(activeBuffer);
        if (!pasteActive) editorMousePan(ch);
        return;
    }
    /* Keep the manually panned viewport through vertical wheel events and
       release packets. A keyboard action or click resumes caret following. */
    if (ch != MOUSE_UP && ch != MOUSE_DOWN && ch != MOUSE_RELEASE) {E.mousePanX = 0;E.mdWrapManualY=0;}
    editorConfig *before = activeBuffer;
    int grouped = E.mode == MODE_INSERT || (E.hexView && E.hexEditing);
    if (!grouped || ch == PASTE_BEGIN || ch == PASTE_END) editorUndoCommit();
    if (!pasteActive && E.mode == MODE_NORMAL && !E.hexEditing && !editorPrefixPending() && ch == 'u') {
        editorRunCommand(CMD_UNDO,NULL); return;
    }
    if (!E.undoCurrent && !E.undoBlocked) {
        E.undoStartX = E.cx; E.undoStartY = E.cy; E.undoStartHex = E.hexPos;
    }
    if (E.mode != MODE_COMMAND && E.mode != MODE_SEARCH && E.filename) undoRecording = activeBuffer;
    editorRouteKey(ch);
    if(!E.hexView)editorMarkdownFoldReveal(E.cy);
    undoRecording = NULL;
    if (activeBuffer == before && E.mode != MODE_INSERT && !(E.hexView && E.hexEditing)) editorUndoCommit();
}

/* A CRLF can straddle two input batches. Normalize it as keys arrive. */
static size_t editorPasteEncode(char *dest, int key) {
    if (key == '\r' || key == '\n') {
        int skip = key == '\n' && pasteCR;
        pasteCR = key == '\r';
        if (skip) return 0;
        *dest = '\n';
        return 1;
    }
    pasteCR = 0;
    return (size_t)utf8Encode(key, dest);
}

/* Insert complete lines in one gap, leaving the untouched suffix in place.
   Only the first and last fragments can require editing an existing row. */
static void editorPasteBatch(const char *data, size_t len) {
    if (!len || !pasteActive || E.mode != MODE_INSERT || E.hexView || !E.filename) return;
    E.mousePanX = E.mdWrapManualY = 0;
    if (!E.undoCurrent && !E.undoBlocked) {
        E.undoStartX = E.cx; E.undoStartY = E.cy; E.undoStartHex = E.hexPos;
    }
    undoRecording = activeBuffer;
    if (E.cy == E.numrows) {
        if (E.numrows && E.row[E.numrows - 1].eol == EOL_NONE) editorSetRowEol(&E.row[E.numrows - 1], E.eol);
        size_t i = 0;
        while (i < len && data[i] == '\n') i++;
        if (i < len) editorInsertRow(E.numrows, "", 0);
    }
    const char *end = data + len;
    const char *newline = memchr(data, '\n', len);
    if (newline && E.cx) {
        if (newline > data) {
            editorRowInsertChar(&E.row[E.cy], E.cx, data, (int)(newline - data));
            E.cx += (int)(newline - data);
        }
        editorInsertNewline();
        data = newline + 1;
        newline = memchr(data, '\n', (size_t)(end - data));
    }
    if (newline) {
        int count = 1;
        const char *after = newline + 1;
        for (const char *p = after; p < end; p++) {
            if (*p == '\n') { count++; after = p + 1; }
        }
        editorMakeRowGap(E.cy, count, (size_t)(after - data) - (size_t)count);
        for (const char *p = data; p < after; p++) {
            if (*p != '\n') continue;
            editorInitRow(E.cy++, data, (size_t)(p - data), E.eol, NULL);
            data = p + 1;
        }
    }
    if (data < end) {
        editorRowInsertChar(&E.row[E.cy], E.cx, data, (int)(end - data));
        /* A combining mark in the original suffix must stay after all batches. */
        E.cx += (int)(end - data);
    }
    E.dirty = 1;
    undoRecording = NULL;
}

static void editorFreeBuffer(void) {
    editorWrapCacheRelease(E.navigationId);
    editorUndoClear();
    if (markdownDrawnBuffer == activeBuffer) markdownDrawnBuffer = NULL;
    editorFreeHtmlPreview();
    editorFreeSyntax();
    for (int i = 0; i < E.numrows; i++) editorFreeRow(&E.row[i]);
    editorHexStorageFree();
    free(E.row); free(E.hexData); free(E.filename); free(E.canonicalPath); free(E.fileImage);
    editorMarkdownAnchorClear();
    mdNavIndexClear(&E.mdReferences);mdNavIndexClear(&E.mdFootDefinitions);mdNavIndexClear(&E.mdFootReferences);
    free(E.mdHeadings); free(E.mdHidden);free(E.mdPaintRows); free(E.mdMathBlocks);free(E.mdOutlineVisible);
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
    E.htmlSourceView = target->htmlSourceView;
    E.htmlPositioned = target->htmlPositioned;
    E.htmlPreviewTop = target->htmlPreviewTop;
    E.fileImageHidden = target->fileImageHidden;
    E.fileImageZoom = target->fileImageZoom;
    E.fileImagePanX = target->fileImagePanX;
    E.fileImagePanY = target->fileImagePanY;
    E.fileImageInfoHidden = target->fileImageInfoHidden;
    E.fileImageInfoTop = target->fileImageInfoTop;
    E.mdSourceView = target->mdSourceView;
    E.mdViewInitialized=target->mdViewInitialized; E.mdWrap=target->mdWrap; E.mdOutline=target->mdOutline; E.mdExtensionsOff=target->mdExtensionsOff; E.mdWrapRow=-1;
    E.mode = target->mode == MODE_INSERT && !E.hexView ? MODE_INSERT : MODE_NORMAL;
    editorKeyReset(activeBuffer);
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
#if defined(__APPLE__)
    dev_t device;
    ino_t inode;
#else
    char *name;
#endif
} fileWatchEntry;

static fileWatchEntry *fileWatches;
static size_t fileWatchCount, fileWatchCapacity;

static void editorWatchFree(void) {
#if defined(__APPLE__)
    for (size_t i = 0; i < fileWatchCount; i++) close(fileWatches[i].descriptor);
#else
    for (size_t i = 0; i < fileWatchCount; i++) free(fileWatches[i].name);
#endif
    free(fileWatches); fileWatches = NULL;
    fileWatchCount = fileWatchCapacity = 0;
    if (fileWatchFd >= 0) close(fileWatchFd);
    fileWatchFd = -1; fileWatchComplete = 0;
}

static void editorWatchRecord(fileWatchEntry entry) {
    if (fileWatchCount == fileWatchCapacity) {
        fileWatchCapacity = editorGrowCapacity(fileWatchCapacity, fileWatchCount + 1);
        fileWatches = xrealloc(fileWatches, fileWatchCapacity * sizeof(*fileWatches));
    }
    fileWatches[fileWatchCount++] = entry;
}

static int editorWatchAdd(const char *path, const char *name) {
#if defined(__linux__)
    uint32_t mask = IN_ATTRIB | IN_MODIFY | IN_CLOSE_WRITE | IN_DELETE_SELF | IN_MOVE_SELF;
    if (name) mask |= IN_CREATE | IN_DELETE | IN_MOVED_FROM | IN_MOVED_TO | IN_ONLYDIR;
    int wd = inotify_add_watch(fileWatchFd, path, mask | IN_MASK_ADD);
    if (wd < 0) return 0;
    char *filter = name ? strdup(name) : NULL;
    if (name && !filter) die("file watch name");
    editorWatchRecord((fileWatchEntry){.descriptor=wd, .name=filter});
    return 1;
#elif defined(__APPLE__)
    int fd = open(path, O_EVTONLY | O_CLOEXEC);
    if (fd < 0) return 0;
    struct stat info;
    if (fstat(fd, &info) < 0) { close(fd); return 0; }
    /* A vnode reports changes for every path referring to it. Share the
       watch across sibling tabs, symlink targets and relative paths. */
    for (size_t i = 0; i < fileWatchCount; i++) {
        if (fileWatches[i].device == info.st_dev && fileWatches[i].inode == info.st_ino) {
            close(fd);
            return 1;
        }
    }
    struct kevent event;
    EV_SET(&event, (uintptr_t)fd, EVFILT_VNODE, EV_ADD | EV_CLEAR,
        NOTE_WRITE | NOTE_EXTEND | NOTE_ATTRIB | NOTE_DELETE | NOTE_RENAME | NOTE_REVOKE, 0, NULL);
    if (kevent(fileWatchFd, &event, 1, NULL, 0, NULL) < 0) { close(fd); return 0; }
    editorWatchRecord((fileWatchEntry){.descriptor=fd, .device=info.st_dev, .inode=info.st_ino});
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

/* Git only reads repository metadata and the committed blob. Drain stdout
   through the editor poll loop, including during rapid buffer switches. */
static void gitStopJob(void) {
    if (gitView.fd>=0) close(gitView.fd);
    if (gitView.pid>0) {
        kill(gitView.pid,SIGKILL);
        while (waitpid(gitView.pid,NULL,0)<0 && errno==EINTR) {}
    }
    gitView.pid=0;
    gitView.fd=-1;
    gitView.task=GIT_IDLE;
    free(gitView.output.b);
    gitView.output=(abuf){0};
}

static void gitReset(void) {
    gitStopJob();
    free(gitView.base.b);
    free(gitView.lines);
    free(gitView.diff.signs);
    memset(&gitView,0,sizeof(gitView));
    gitView.fd=-1;
}

static int gitStart(enum gitTask task) {
    char object[PATH_MAX+8];
    snprintf(object,sizeof(object),"HEAD:./%s",strrchr(gitView.path,'/')+1);
    char *commands[][5]={
        [GIT_DISCOVER]={"rev-parse","--is-inside-work-tree","--absolute-git-dir","--git-common-dir"},
        [GIT_BLOB]={"cat-file","blob",object},
        [GIT_IGNORE]={"check-ignore","-q","--",object+strlen("HEAD:")}
    };
    char *args[]={"git","--no-pager","-c","core.fsmonitor=false","-C",gitView.directory,
        commands[task][0],commands[task][1],commands[task][2],commands[task][3],NULL};
    int fd[2];
    if (pipe(fd)<0) return 0;
    int err=fcntl(fd[0],F_SETFL,O_NONBLOCK)<0 || fcntl(fd[0],F_SETFD,FD_CLOEXEC)<0;
    posix_spawn_file_actions_t actions;
    if (!err && !(err=posix_spawn_file_actions_init(&actions))) {
        err=posix_spawn_file_actions_adddup2(&actions,fd[1],STDOUT_FILENO);
        if (!err) err=posix_spawn_file_actions_addclose(&actions,fd[1]);
        if (!err) err=posix_spawn_file_actions_addopen(&actions,STDIN_FILENO,"/dev/null",O_RDONLY,0);
        if (!err) err=posix_spawn_file_actions_addopen(&actions,STDERR_FILENO,"/dev/null",O_WRONLY,0);
        pid_t pid;
        /* A partial checkout must not prompt for credentials or fetch
           missing objects just because a buffer became visible. */
        size_t count=0;
        while (environ[count]) count++;
        char **env=xmalloc((count+3)*sizeof(*env));
        size_t used=0;
        for (size_t i=0;i<count;i++)
            if (strncmp(environ[i],"GIT_NO_LAZY_FETCH=",18) && strncmp(environ[i],"GIT_TERMINAL_PROMPT=",20))
                env[used++]=environ[i];
        env[used++]="GIT_NO_LAZY_FETCH=1";
        env[used++]="GIT_TERMINAL_PROMPT=0";
        env[used]=NULL;
        if (!err) err=posix_spawnp(&pid,"git",&actions,NULL,args,env);
        free(env);
        posix_spawn_file_actions_destroy(&actions);
        if (!err) gitView.pid=pid;
    }
    close(fd[1]);
    if (err) { close(fd[0]); return 0; }
    gitView.fd=fd[0];
    gitView.task=task;
    gitView.deadline=editorNowMs()+2500;
    return 1;
}

static int gitPath(char *out, const char *dir, const char *name) {
    int n=snprintf(out,PATH_MAX,"%s/%s",dir,name);
    return n>0 && n<PATH_MAX;
}

/* Both loose and packed branch refs may change without touching the file.
   A linked worktree owns HEAD but shares refs with the main checkout. */
static int gitRefsChanged(void) {
    const char *paths[]={gitView.head,gitView.ref,gitView.packed};
    int changed=0;
    for (int i=0;i<3;i++) {
        struct stat now={0};
        if (*paths[i] && stat(paths[i],&now)<0) memset(&now,0,sizeof(now));
        if (!editorSameFile(&now,&gitView.stamps[i])) changed=1;
        gitView.stamps[i]=now;
    }
    return changed;
}

static int gitReadBranch(char *metadata) {
    if (strncmp(metadata,"true\n",5)) return 0;
    char *dir=metadata+5, *common=strchr(dir,'\n');
    if (!common) return 0;
    *common++='\0';
    char *end=strchr(common,'\n');
    if (!end || end[1]) return 0;
    *end='\0';
    if (!gitPath(gitView.head,dir,"HEAD")) return 0;
    if (*common=='/') snprintf(gitView.common,sizeof(gitView.common),"%s",common);
    else if (!gitPath(gitView.common,gitView.directory,common)) return 0;
    if (!gitPath(gitView.packed,gitView.common,"packed-refs")) return 0;
    int fd=open(gitView.head,O_RDONLY|O_CLOEXEC|O_NONBLOCK);
    if (fd<0) return 0;
    char head[PATH_MAX];
    ssize_t n=read(fd,head,sizeof(head)-1);
    close(fd);
    if (n<=0 || n==(ssize_t)sizeof(head)-1) return 0;
    head[n]='\0';
    head[strcspn(head,"\r\n")]='\0';
    if (!strncmp(head,"ref: refs/heads/",16)) {
        if (!gitPath(gitView.ref,gitView.common,head+5)) return 0;
        snprintf(gitView.branch,sizeof(gitView.branch),"%s",head+16);
    } else if (strspn(head,"0123456789abcdefABCDEF")>=40) {
        snprintf(gitView.branch,sizeof(gitView.branch),"@%.8s",head);
    } else return 0;
    gitRefsChanged();
    return 1;
}

static int gitIndexBlob(void) {
    const char *data=gitView.base.b;
    int length=(int)gitView.base.len;
    if (length && memchr(data,0,(size_t)length)) return 0;
    int count=0;
    for (int i=0;i<length;i++) if (data[i]=='\n' || i==length-1) count++;
    if (count>GIT_MAX_ROWS) return 0;
    if (count) gitView.lines=xmalloc((size_t)count*sizeof(*gitView.lines));
    for (int i=0;i<length;) {
        const char *lf=memchr(data+i,'\n',(size_t)(length-i));
        int end=lf?(int)(lf-data):length;
        int cr=lf && end>i && data[end-1]=='\r';
        gitView.lines[gitView.count++]=(gitLine){i,end-i-cr,lf!=NULL};
        i=end+(lf!=NULL);
    }
    return 1;
}

static void gitFinishJob(int exitCode) {
    enum gitTask task=gitView.task;
    abuf output=gitView.output;
    gitView.output=(abuf){0};
    gitStopJob();
    if (task==GIT_DISCOVER) {
        abAppend(&output,"",1);
        if (!exitCode && gitReadBranch(output.b)) {
            gitView.statusDirty=1;
            if (!E.hexView && E.textBytes<=GIT_MAX_BYTES && E.numrows<=GIT_MAX_ROWS) gitStart(GIT_BLOB);
        } else gitView.checkAt=editorNowMs()+10000;
    } else if (task==GIT_BLOB && !exitCode) {
        gitView.base=output;
        output=(abuf){0};
        gitView.ready=gitIndexBlob();
        if (gitView.ready) gitUpdateDiff();
    } else if (task==GIT_BLOB && exitCode==128) {
        gitStart(GIT_IGNORE);
    } else if (task==GIT_IGNORE && exitCode==1) {
        gitView.ready=1;
        gitUpdateDiff();
    }
    free(output.b);
}

static void gitReadJob(int64_t now) {
    if (now>=gitView.deadline) { gitStopJob(); return; }
    char block[16384];
    for (int i=0;gitView.fd>=0 && i<16;i++) {
        ssize_t n=read(gitView.fd,block,sizeof(block));
        if (!n) { close(gitView.fd); gitView.fd=-1; break; }
        if (n<0 && (errno==EAGAIN || errno==EINTR)) return;
        if (n<0 || gitView.output.len+(size_t)n>GIT_MAX_BYTES) { gitStopJob(); return; }
        abAppend(&gitView.output,block,(size_t)n);
    }
    if (gitView.fd>=0) return;
    int status;
    pid_t done=waitpid(gitView.pid,&status,WNOHANG);
    if (done>0) {
        gitView.pid=0;
        gitFinishJob(WIFEXITED(status)?WEXITSTATUS(status):-1);
    } else if (done<0 && errno!=EINTR) {
        gitView.pid=0;
        gitStopJob();
    }
}

static int gitPump(int64_t now) {
    if (!bufferCount || !E.canonicalPath || E.canonicalPath[0]!='/' || strlen(E.canonicalPath)>=PATH_MAX) {
        if (gitView.owner) gitReset();
        return 0;
    }
    int start=!gitCurrent();
    if (!start && now>=gitView.checkAt && !gitView.pid) {
        gitView.checkAt=now+1200;
        start=!*gitView.branch || gitRefsChanged();
    }
    if (start) {
        if (gitCurrent() && gitView.diff.rows) editorMarkDisplay(0,1);
        gitReset();
        gitView.owner=E.navigationId;
        gitView.revision=E.mdRevision;
        gitView.bytes=E.textBytes;
        gitView.checkAt=now+1200;
        gitView.statusDirty=1;
        const char *slash=strrchr(E.canonicalPath,'/');
        strcpy(gitView.path,E.canonicalPath);
        size_t n=slash==E.canonicalPath?1:(size_t)(slash-E.canonicalPath);
        memcpy(gitView.directory,E.canonicalPath,n);
        if (!gitStart(GIT_DISCOVER)) gitView.checkAt=now+10000;
    }
    if (gitView.pid) gitReadJob(now);
    if (gitView.revision!=E.mdRevision || gitView.bytes!=E.textBytes) {
        gitView.revision=E.mdRevision;
        gitView.bytes=E.textBytes;
        if (gitView.ready) gitView.diffAt=now+100;
    }
    if (gitView.diffAt && now>=gitView.diffAt) gitUpdateDiff();
    return gitView.statusDirty;
}

static void editorFreeAllBuffers(void) {
    gitReset();
    if (editorFilesActive()) editorCloseFiles();
    filesFreeHistory();
    editorTerminalFree();
#if defined(__APPLE__)
    editorBatteryRelease();
#endif
    editorWatchFree();
    /* Allow the final copy to finish on normal exit, within its deadline. */
    while (clipJob.pid && !stopSignal && editorNowMs() < clipJob.deadline) {
        (void)editorClipboardPump();
        if (clipJob.pid) (void)poll(NULL, 0, 2);
    }
    editorClipboardFinish();
    editorReapClipboard();
    editorReapLinkOpen();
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
    if (sharedHtmlQuery) ts_query_delete(sharedHtmlQuery);
    if (sharedCssQuery) ts_query_delete(sharedCssQuery);
    if (sharedMakeQuery) ts_query_delete(sharedMakeQuery);
    if (sharedHtmlCssParser) ts_parser_delete(sharedHtmlCssParser);
    if (sharedHtmlCssCursor) ts_query_cursor_delete(sharedHtmlCssCursor);
    sharedHtmlQuery = sharedCssQuery = sharedMakeQuery = NULL;
    sharedHtmlCssParser=NULL;
    sharedHtmlCssCursor=NULL;
    sharedMarkdownInlineCursor = NULL; sharedMarkdownInlineParser = NULL;
    sharedMarkdownQuery = sharedMarkdownInlineQuery = NULL;
    sharedNasmBracketQuery = sharedNasmQuery = NULL;
    sharedQueryCursor = NULL; sharedBracketQuery = sharedCQuery = NULL;
}

static void initEditor(void) {
    E.navigationId=++mdNextBufferId;
    E.mode = MODE_NORMAL;
    E.hexNibble = -1;
    E.matchY = E.matchX = -1;
    editorResetCommand();
    E.eol = EOL_LF;
    E.syntaxDirty = 1;
}

static size_t editorBufferAtPath(const char *path) {
    for (size_t i = 0; i < bufferCount; i++)
        if (!strcmp(buffers[i]->canonicalPath, path)) return i;
    return bufferCount;
}

static int editorEditPathMode(const char *name,int existing) {
    char *canonical = realpath(name, NULL);
    if (!canonical && errno == ENOENT && !existing) canonical = editorNewFilePath(name);
    if (!canonical) { editorSetStatusMessage(" Open failed: %s", strerror(errno)); return -1; }
    size_t opened = editorBufferAtPath(canonical);
    if (opened < bufferCount) { free(canonical); editorActivateBuffer(opened); return 0; }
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
    if (editorOpenFile(name, existing, -1) < 0) {
        int error = errno;
        editorFreeBuffer(); free(candidate); activeBuffer = previous;
        editorSetStatusMessage(" Open failed: %s", strerror(error));
        return -1;
    }
    editorKeyReset(previous);
    if (!bufferCount) {
        nextStatusSample = 0;
        dashboardSelected = 0;
    }
    buffers[bufferCount] = candidate;
    activeIndex = bufferCount++;
    fileWatchDirty = 1;
    editorInitTreeSitter();
    screenChanged = tabDirty = 1;
    editorEnsureTabVisible();
    return 0;
}

static int editorEditPath(const char *name){return editorEditPathMode(name,0);}
static int editorEditExistingPath(const char *name){return editorEditPathMode(name,1);}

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
        E.mode = MODE_NORMAL; E.hexEditing = 0; E.hexNibble = -1; editorKeyReset(activeBuffer);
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

#define FILES_MAX_HEIGHT 38
#define FILES_MAX_ENTRIES 20000
#define FILES_PREVIEW_BYTES (32u * 1024u)
#define FILES_PAGE_ROWS 512
#define FILES_PREVIEW_DELAY 80
#define FILES_REFRESH_INTERVAL 300

typedef struct filesEntry {
    char *name;
    unsigned char directory;
    struct stat *marked;
#if NERD_FILE_ICONS
    const struct fileIcon *icon;
#endif
} filesEntry;

typedef struct filesList {
    filesEntry *entries;
    size_t count, capacity, marked, total;
    int limited;
} filesList;

typedef struct filesLayout {
    int x, y, width, height;
    int parent, current, preview, rows;
} filesLayout;

enum filesPrompt { FILES_BROWSE, FILES_RENAME, FILES_CREATE };
enum filesUndoKind { FILES_UNDO_RENAME, FILES_UNDO_CREATE, FILES_UNDO_DELETE };

typedef struct filesUndoEntry {
    char *original, *current;
    struct stat snapshot;
    int pending;
} filesUndoEntry;

typedef struct filesUndoAction {
    struct filesUndoAction *previous;
    enum filesUndoKind kind;
    size_t count;
    char *trash;
    filesUndoEntry entries[];
} filesUndoAction;

static filesUndoAction *filesHistory;

/* Keep the byte offsets for backtracking, but retain painted rows only
   around the viewport. A page ends on a line boundary when possible. */
typedef struct filesPage {
    struct filesPage *prev, *next;
    off_t offset, end;
    abuf *lines;
    int count, capacity;
} filesPage;

typedef struct filesStamp {
    struct stat info;
    int error;
} filesStamp;

static struct {
    int active, dirty, hidden, source, previewTop, previewWidth, previewHeight, graphics, pasting;
    int64_t previewAt, refreshAt;
    size_t selected, currentTop, parentSelected;
    char directory[PATH_MAX], displayPath[PATH_MAX], parent[PATH_MAX], message[160];
    enum filesPrompt prompt;
    char name[NAME_MAX + 1], renameName[NAME_MAX + 1];
    struct stat renameSource;
    int nameLen, nameCursor;
    filesList current, siblings, previewList;
    filesStamp currentStamp, parentStamp, previewEntry, previewStamp;
    int currentError, previewTracked;
    time_t created;
    int hasCreated;
    char contents[24];
    abuf frame;
    filesPage firstPage, *topPage;
    int expandable, binary, previewDirty;
    char previewPath[PATH_MAX];
    markdownImage *image;
    unsigned imageId;
} files;

static int editorFilesActive(void) { return files.active; }

static int filesSameIdentity(const struct stat *left, const struct stat *right) {
    return left->st_dev == right->st_dev && left->st_ino == right->st_ino &&
        (left->st_mode & S_IFMT) == (right->st_mode & S_IFMT);
}

static void filesNoteSavedFile(const struct stat *before, const struct stat *after) {
    for (filesUndoAction *action = filesHistory; action; action = action->previous) {
        if (action->kind == FILES_UNDO_RENAME && filesSameIdentity(before, &action->entries[0].snapshot))
            action->entries[0].snapshot = *after;
    }
}

static void filesFreeUndo(filesUndoAction *action) {
    for (size_t i = 0; i < action->count; i++) {
        free(action->entries[i].original);
        free(action->entries[i].current);
    }
    if (action->trash) {
        /* Only empty recovery directories are removed, including on exit. */
        (void)rmdir(action->trash);
        free(action->trash);
    }
    free(action);
}

static void filesFreeHistory(void) {
    while (filesHistory) {
        filesUndoAction *action = filesHistory;
        filesHistory = action->previous;
        filesFreeUndo(action);
    }
}

static filesUndoAction *filesNewUndo(enum filesUndoKind kind, size_t count) {
    size_t size = sizeof(filesUndoAction) + count * sizeof(filesUndoEntry);
    filesUndoAction *action = xmalloc(size);
    memset(action, 0, size);
    action->kind = kind;
    action->count = count;
    return action;
}

static void filesPushUndo(filesUndoAction *action) {
    action->previous = filesHistory;
    filesHistory = action;
}

static char *filesCopyPath(const char *path) {
    size_t length = strlen(path) + 1;
    char *copy = xmalloc(length);
    memcpy(copy, path, length);
    return copy;
}

static void filesFreeList(filesList *list) {
    for (size_t i=0;i<list->count;i++) {
        free(list->entries[i].name);
        free(list->entries[i].marked);
    }
    free(list->entries);
    *list=(filesList){0};
}

static int filesCompare(const void *a, const void *b) {
    const filesEntry *left=a, *right=b;
    if (left->directory!=right->directory) return (int)right->directory-left->directory;
    int order=strcasecmp(left->name,right->name);
    return order?order:strcmp(left->name,right->name);
}

static void filesTransferMarks(filesList *before, filesList *after) {
    if (!before->marked) return;
    size_t i = 0, j = 0;
    while (i < before->count && j < after->count) {
        filesEntry *old = &before->entries[i], *next = &after->entries[j];
        int order = filesCompare(old, next);
        if (order == 0 && old->marked) {
            next->marked = old->marked;
            old->marked = NULL;
            after->marked++;
        }
        if (order <= 0) i++;
        if (order >= 0) j++;
    }
}

/* Until the first scroll, keep just the first screen of a directory
   preview in display order, still counting all entries for the footer. */
static int filesReadList(const char *path, filesList *result, size_t previewRows) {
    DIR *directory=opendir(path);
    if (!directory) return -1;
    filesList list={0};
    int error=0;
    for (;;) {
        errno=0;
        struct dirent *item=readdir(directory);
        if (!item) { error=errno; break; }
        char *name=item->d_name;
        if (!strcmp(name,".") || !strcmp(name,"..") || (!files.hidden && *name=='.')) continue;
        if (list.total==FILES_MAX_ENTRIES) { list.limited=1; break; }
        list.total++;
        int isDirectory=item->d_type==DT_DIR;
        if (item->d_type==DT_UNKNOWN || item->d_type==DT_LNK) {
            struct stat statbuf;
            isDirectory=fstatat(dirfd(directory),name,&statbuf,0)==0 && S_ISDIR(statbuf.st_mode);
        }
        filesEntry entry={.name=name,.directory=(unsigned char)isDirectory};
        if (previewRows && list.count==previewRows) {
            filesEntry *last=&list.entries[list.count-1];
            if (filesCompare(&entry,last)>=0) continue;
            free(last->name);
            list.count--;
        }
        if (list.count==list.capacity) {
            list.capacity=editorGrowCapacity(list.capacity,list.count+1);
            list.entries=xrealloc(list.entries,list.capacity*sizeof(*list.entries));
        }
        size_t at=list.count;
        if (previewRows) {
            size_t lo=0;
            while (lo<at) {
                size_t mid=lo+(at-lo)/2;
                if (filesCompare(&list.entries[mid],&entry)<0) lo=mid+1;
                else at=mid;
            }
            if (at<list.count) memmove(list.entries+at+1,list.entries+at,(list.count-at)*sizeof(entry));
        }
        entry.name=filesCopyPath(name);
        list.entries[at]=entry;
        list.count++;
    }
    closedir(directory);
    if (error) { filesFreeList(&list); errno=error; return -1; }
    if (!previewRows && list.count>1) qsort(list.entries,list.count,sizeof(*list.entries),filesCompare);
    *result=list;
    return 0;
}

static const char *filesBasename(const char *path) {
    const char *slash=strrchr(path,'/');
    return slash && slash[1]?slash+1:path;
}

static void filesParent(char out[static PATH_MAX], const char *path) {
    const char *slash=strrchr(path,'/');
    size_t length=slash && slash>path?(size_t)(slash-path):1;
    memcpy(out,path,length);
    out[length]='\0';
}

static int filesJoin(char out[static PATH_MAX], const char *parent, const char *name) {
    int n=snprintf(out,PATH_MAX,"%s%s%s",parent,strcmp(parent,"/")?"/":"",name);
    return n>0 && n<PATH_MAX;
}

static size_t filesFind(const filesList *list, const char *name, size_t missing) {
    if (name)
        for (size_t i=0;i<list->count;i++) if (!strcmp(list->entries[i].name,name)) return i;
    return missing;
}

static filesStamp filesStat(const char *path) {
    filesStamp stamp = {0};
    if (stat(path, &stamp.info) < 0) stamp.error = errno;
    return stamp;
}

/* A preview follows a symlink, but rename and delete act on the link itself.
   Remember both identities without a second syscall for regular files. */
static filesStamp filesPreviewStat(const char *path, filesStamp *entry) {
    *entry = (filesStamp){0};
    if (lstat(path, &entry->info) < 0) entry->error = errno;
    return !entry->error && S_ISLNK(entry->info.st_mode) ? filesStat(path) : *entry;
}

/* ctime records metadata changes. Never substitute it for a missing birth time. */
static int filesBirthTime(const char *path, const struct stat *entry, time_t *created) {
#if defined(__APPLE__)
    (void)path;
    *created = entry->st_birthtimespec.tv_sec;
    return *created != (time_t)-1 && (*created || entry->st_birthtimespec.tv_nsec);
#elif defined(__linux__) && defined(SYS_statx) && defined(STATX_BTIME)
    struct statx sx;
    if (syscall(SYS_statx, AT_FDCWD, path, AT_SYMLINK_NOFOLLOW, STATX_INO | STATX_BTIME, &sx) < 0 ||
        !(sx.stx_mask & STATX_BTIME) || sx.stx_ino != entry->st_ino ||
        makedev(sx.stx_dev_major, sx.stx_dev_minor) != entry->st_dev) return 0;
    *created = (time_t)sx.stx_btime.tv_sec;
    return *created == sx.stx_btime.tv_sec;
#else
    (void)path; (void)entry; (void)created;
    return 0;
#endif
}

/* Snapshot just the displayed entry. Its attributes are ready while the
   more expensive preview is still waiting for the selection to settle. */
static int filesTrackSelection(char path[static PATH_MAX]) {
    if (!files.current.count || !filesJoin(path, files.directory, files.current.entries[files.selected].name))
        return 0;
    if (!files.previewTracked) {
        files.previewStamp = filesPreviewStat(path, &files.previewEntry);
        files.hasCreated = !files.previewEntry.error && filesBirthTime(path, &files.previewEntry.info, &files.created);
        files.previewTracked = 1;
    }
    return 1;
}

static int filesSelectionChanged(const struct stat *entry) {
    return files.previewTracked && (files.previewEntry.error || !editorSameFile(&files.previewEntry.info, entry));
}

static int filesStampChanged(const filesStamp *old, const filesStamp *current) {
    return old->error != current->error || (!current->error &&
        (old->info.st_mode != current->info.st_mode || !editorSameFile(&old->info, &current->info)));
}

static void filesDropImage(void) {
    if (!files.imageId) return;
    char command[64];
    size_t length=editorDeleteImage(command,files.imageId);
    (void)writeFull(STDOUT_FILENO,command,length);
    files.imageId=0;
}

static void filesFreePage(filesPage *page) {
    for (int i=0;i<page->count;i++) free(page->lines[i].b);
    free(page->lines);
    page->lines=NULL;
    page->count=page->capacity=0;
}

static void filesResetPreview(void) {
    filesDropImage();
    free(files.image);
    files.image=NULL;
    filesFreeList(&files.previewList);
    filesPage *page=&files.firstPage;
    while (page) {
        filesPage *next=page->next;
        filesFreePage(page);
        if (page!=&files.firstPage) free(page);
        page=next;
    }
    files.firstPage=(filesPage){0};
    files.topPage=&files.firstPage;
    files.previewTop=files.expandable=files.binary=files.previewDirty=0;
    files.previewPath[0]=files.contents[0]='\0';
}

static void filesSchedulePreview(void) {
    filesResetPreview();
    files.previewTracked=0;
    files.previewAt=files.current.count?editorNowMs()+FILES_PREVIEW_DELAY:0;
    files.dirty=1;
}

static void filesReloadParent(filesStamp stamp) {
    filesFreeList(&files.siblings);
    files.parentStamp = stamp;
    files.parentSelected = SIZE_MAX;
    if (!stamp.error && filesReadList(files.parent, &files.siblings, 0) == 0)
        files.parentSelected = filesFind(&files.siblings, filesBasename(files.directory), SIZE_MAX);
    files.dirty = 1;
}

static int filesChangeDirectory(const char *path, const char *selection) {
    char resolved[PATH_MAX];
    if (!realpath(path,resolved)) return -1;
    filesStamp stamp = filesStat(resolved);
    filesList list;
    if (filesReadList(resolved,&list,0)<0) return -1;
    size_t selected=filesFind(&list,selection,0);
    if (!strcmp(resolved, files.directory)) filesTransferMarks(&files.current, &list);
    filesFreeList(&files.current);
    files.current=list;
    files.currentStamp=stamp;
    files.currentError=0;
    memcpy(files.directory,resolved,strlen(resolved)+1);
    memcpy(files.displayPath,resolved,strlen(resolved)+1);
    editorAbbreviateHome(files.displayPath);
    filesParent(files.parent,resolved);
    if (strcmp(files.parent,resolved)) filesReloadParent(filesStat(files.parent));
    else {
        filesFreeList(&files.siblings);
        files.parentSelected = SIZE_MAX;
    }
    files.selected=selected;
    files.currentTop=0;
    files.message[0]='\0';
    filesSchedulePreview();
    files.refreshAt = editorNowMs() + FILES_REFRESH_INTERVAL;
    return 0;
}

static void filesReloadCurrent(filesStamp stamp) {
    const filesEntry *previous = files.current.count ? &files.current.entries[files.selected] : NULL;
    filesList list = {0};
    files.currentStamp = stamp;
    files.currentError = stamp.error;
    if (!stamp.error && filesReadList(files.directory, &list, 0) < 0) files.currentError = errno;
    size_t selected = previous ? filesFind(&list, previous->name, SIZE_MAX) : SIZE_MAX;
    int keepPreview = previous && selected < list.count && list.entries[selected].directory == previous->directory;
    if (selected < list.count) {
        size_t offset = files.selected > files.currentTop ? files.selected - files.currentTop : 0;
        files.currentTop = selected > offset ? selected - offset : 0;
    } else selected = files.selected < list.count ? files.selected : list.count ? list.count - 1 : 0;
    filesTransferMarks(&files.current, &list);
    filesFreeList(&files.current);
    files.current = list;
    files.selected = selected;
    if (!keepPreview) filesSchedulePreview();
    files.dirty = 1;
}

/* Compare directory metadata before reading a listing. An idle browser only
   stats the displayed paths, without scanning, sorting or repainting them. */
static void filesCheckForChanges(void) {
    int64_t now = editorNowMs();
    if (now < files.refreshAt) return;
    files.refreshAt = now + FILES_REFRESH_INTERVAL;

    filesStamp current = filesStat(files.directory);
    if (filesStampChanged(&files.currentStamp, &current)) filesReloadCurrent(current);

    if (strcmp(files.parent, files.directory)) {
        filesStamp parent = filesStat(files.parent);
        if (filesStampChanged(&files.parentStamp, &parent)) filesReloadParent(parent);
    }

    if (files.previewTracked && files.current.count) {
        char path[PATH_MAX];
        const filesEntry *selected = &files.current.entries[files.selected];
        if (filesJoin(path, files.directory, selected->name)) {
            filesStamp entry, preview = filesPreviewStat(path, &entry);
            /* A link target can become a directory without touching the
               displayed directory. Reclassify it and restore sort order. */
            if (!entry.error && S_ISLNK(entry.info.st_mode) &&
                selected->directory != (!preview.error && S_ISDIR(preview.info.st_mode)))
                filesReloadCurrent(current);
            else if (filesStampChanged(&files.previewEntry, &entry) ||
                     filesStampChanged(&files.previewStamp, &preview)) filesSchedulePreview();
        }
    }
}

static int filesRenameNoReplace(const char *from, const char *to) {
#if defined(__APPLE__)
    return renameatx_np(AT_FDCWD, from, AT_FDCWD, to, RENAME_EXCL);
#elif defined(__linux__) && defined(SYS_renameat2)
    enum { renameNoReplace = 1 }; /* RENAME_NOREPLACE in the Linux syscall ABI. */
    return (int)syscall(SYS_renameat2, AT_FDCWD, from, AT_FDCWD, to, renameNoReplace);
#else
    errno = ENOTSUP;
    return -1;
#endif
}

static editorConfig *filesBufferForRename(const char *path, int link) {
    char resolved[PATH_MAX];
    if (!realpath(path, resolved)) return NULL;
    size_t index = editorBufferAtPath(resolved);
    if (index == bufferCount) return NULL;
    editorConfig *buffer = buffers[index];
    if (link) {
        char *opened = editorPathWithResolvedParent(buffer->filename);
        int matches = opened && !strcmp(path, opened);
        free(opened);
        if (!matches) return NULL;
    }
    return buffer;
}

static void filesUpdateRenamedBuffer(editorConfig *buffer, char *filename, char *canonical,
                                     const struct stat *before) {
    editorConfig *saved = activeBuffer;
    activeBuffer = buffer;
    free(E.filename);
    free(E.canonicalPath);
    E.filename = filename;
    E.canonicalPath = canonical;

    /* Rename may change ctime. Keep conflict checks and the paged HEX backing
       aligned with the same inode without accepting an external content edit. */
    struct stat after;
    if (E.snapshotValid && editorSameFile(&E.fileSnapshot, before) &&
        stat(filename, &after) == 0 && editorSameFileContents(before, &after)) {
        E.fileSnapshot = after;
        if (E.hexPaged && editorSameFile(&E.hexPaged->snapshot, before)) E.hexPaged->snapshot = after;
        E.externalNotice = EXTERNAL_NONE;
    }

    if (!E.hexView && E.syntaxLanguage != editorSyntaxLanguageForFilename(filename)) {
        editorMarkdownFoldInvalidate();
        E.mdOutlineFocus = 0;
        editorFreeHtmlPreview();
        editorFreeSyntax();
        editorInitTreeSitter();
        E.syntaxDirty = 1;
    }
    free(E.fileImage);
    E.fileImage = NULL;
    E.fileImageChecked = 0;
    E.fileImageInfoDirty = E.hexChanged = 1;
#if NERD_FILE_ICONS
    E.fileIcon = NULL;
#endif
    activeBuffer = saved;
    tabDirty = fileWatchDirty = 1;
    screenChanged = 1;
}

static int filesRenamePath(const char *from, const char *to, const struct stat *expected) {
    struct stat before;
    if (lstat(from, &before) < 0) return -1;
    if (!editorSameFile(expected, &before)) { errno = ESTALE; return -1; }
    if (S_ISDIR(before.st_mode)) { errno = EISDIR; return -1; }
    int link = S_ISLNK(before.st_mode);
    editorConfig *buffer = filesBufferForRename(from, link);
    char *filename = NULL, *canonical = NULL;
    if (buffer) {
        if (link && stat(from, &before) < 0) return -1;
        filename = strdup(to);
        canonical = strdup(link ? buffer->canonicalPath : to);
        if (!filename || !canonical) {
            free(filename);
            free(canonical);
            errno = ENOMEM;
            return -1;
        }
    }
    if (filesRenameNoReplace(from, to) < 0) {
        int error = errno;
        free(filename);
        free(canonical);
        errno = error;
        return -1;
    }
    if (buffer) filesUpdateRenamedBuffer(buffer, filename, canonical, &before);
    return 0;
}

static void editorOpenFiles(void) {
    char root[PATH_MAX];
    const char *path=E.canonicalPath, *selection=NULL;
    if (path && path[0]=='/' && strlen(path)<PATH_MAX) {
        filesParent(root,path);
        selection=filesBasename(path);
    } else if (!getcwd(root,sizeof(root))) {
        editorSetStatusMessage(" Files: %s",strerror(errno));
        return;
    }
    if (filesChangeDirectory(root,selection)<0) {
        editorSetStatusMessage(" Files: %s",strerror(errno));
        return;
    }
    mouseHeld=0;
    editorKeyReset(activeBuffer);
    editorTextSearchCancel();
    editorHexSearchCancel();
    files.active=files.dirty=1;
    screenChanged=1;
}

static void editorCloseFiles(void) {
    filesResetPreview();
    filesFreeList(&files.current);
    filesFreeList(&files.siblings);
    free(files.frame.b);
    memset(&files,0,sizeof(files));
    screenChanged=1;
}

static filesLayout filesWindow(void) {
    int width=G.screencols>=56?G.screencols*9/10:G.screencols-2;
    if (width>136) width=136;
    int height=G.terminalrows*4/5;
    if (height>FILES_MAX_HEIGHT) height=FILES_MAX_HEIGHT;
    if (width<38 || height<8) return (filesLayout){0};
    int parent=width/5, current=width*3/10;
    return (filesLayout){.x=(G.screencols-width)/2+1,.y=(G.terminalrows-height)/2+1,
        .width=width,.height=height,.parent=parent,.current=current,
        .preview=width-parent-current-4,.rows=height-5};
}

static abuf *filesLine(filesPage *page) {
    if (page->count==page->capacity) {
        page->capacity=(int)editorGrowCapacity((size_t)page->capacity,(size_t)page->count+1);
        page->lines=xrealloc(page->lines,(size_t)page->capacity*sizeof(*page->lines));
    }
    /* Avoid abAppend's 4 KiB default allocation per short cached line. */
    abuf *line=&page->lines[page->count++];
    *line=(abuf){.b=xmalloc(96),.cap=96};
    return line;
}

static void filesPreviewMessage(filesPage *page, const char *message, int width) {
    abuf *line=filesLine(page);
    abAppend(line,MOCHA_SUBTEXT,sizeof(MOCHA_SUBTEXT)-1);
    editorDrawLabel(line,message,width);
}

static int filesReadSample(const char *path, off_t offset, char *data, size_t *length, struct stat *statbuf) {
    int fd=open(path,O_RDONLY|O_NONBLOCK|O_CLOEXEC);
    if (fd<0) return -1;
    int error=0;
    size_t used=0;
    if (fstat(fd,statbuf)<0) error=errno;
    else if (!S_ISREG(statbuf->st_mode)) error=ENOTSUP;
    while (!error && used<FILES_PREVIEW_BYTES) {
        ssize_t n=pread(fd,data+used,FILES_PREVIEW_BYTES-used,offset+(off_t)used);
        if (n<0 && errno==EINTR) continue;
        if (n<0) error=errno;
        if (n<=0) break;
        used+=(size_t)n;
    }
    close(fd);
    *length=used;
    if (!error) return 0;
    errno=error;
    return -1;
}

static void filesPreviewBytes(filesPage *page, const unsigned char *data, size_t size, int width, int lines) {
    if (!page->offset) filesPreviewMessage(page,"Binary file",width);
    int digits=4;
    for (uintmax_t n=(uintmax_t)page->offset+size; n>0xffff; n>>=4) digits++;
    int address=digits+5<=width;
    int columns=(width-(address?digits+2:0))/3;
    if (columns<1) return;
    size_t at=0;
    while (at<size && page->count<lines) {
        abuf *line=filesLine(page);
        char out[24];
        if (address) {
            int n=snprintf(out,sizeof(out),"%0*jX  ",digits,(uintmax_t)page->offset+at);
            abAppend(line,MOCHA_SUBTEXT,sizeof(MOCHA_SUBTEXT)-1);
            abAppend(line,out,(size_t)n);
        }
        abAppend(line,MOCHA_TEXT,sizeof(MOCHA_TEXT)-1);
        for (int x=0;x<columns && at<size;x++,at++) {
            int n=snprintf(out,sizeof(out),"%02X ",(unsigned)data[at]);
            abAppend(line,out,(size_t)n);
        }
    }
    page->end=page->offset+(off_t)at;
}

/* Render a bounded sample as a temporary buffer. The selected file is only
   added to the real tab list when it is opened. */
static void filesPreviewText(filesPage *page, const char *path, char *data, size_t length, int width, int lines) {
    editorConfig preview={0}, *saved=activeBuffer;
    int scrollRows=G.screenrows, columns=G.screencols, savedGraphics=kittyGraphics, savedScreen=screenChanged;
    activeBuffer=&preview;
    initEditor();
    E.filename=strdup(path);
    E.canonicalPath=strdup(path);
    int plain = editorSyntaxLanguageForFilename(path) == SYNTAX_NONE;
    E.loadingRows=1;
    for (size_t start=0;start<length && (!plain || E.numrows<lines);) {
        const char *newline=memchr(data+start,'\n',length-start);
        size_t next=newline?(size_t)(newline-data)+1:length;
        size_t end=newline?next-1:next;
        if (end>start && data[end-1]=='\r') end--;
        editorInsertRow(E.numrows,data+start,end-start);
        start=next;
    }
    E.loadingRows=0;
    if (E.filename) editorInitTreeSitter();
    E.mdOutline=0;
    E.mdWrap=!files.source && E.syntaxLanguage==SYNTAX_MARKDOWN;
    E.mdSourceView=files.source;
    E.cy=E.numrows;
    kittyGraphics=0;
    G.screenrows=lines<E.numrows?lines:E.numrows;
    G.screencols=width+editorGutterWidth();
    editorUpdateSyntax();
    if (!E.syntaxTree && E.syntaxResumeAt && (E.syntaxLanguage==SYNTAX_MARKDOWN || E.syntaxLanguage==SYNTAX_HTML)) {
        E.syntaxResumeAt=editorNowMs();
        editorUpdateSyntax();
    }

    if (!files.source && E.syntaxLanguage==SYNTAX_HTML && E.syntaxTree) {
        editorBuildHtmlLayout(width,lines,30);
        for (size_t i=0;i<E.htmlPreview->count && page->count<lines;i++) {
            const abuf *paint=&E.htmlPreview->lines[i].paint;
            abuf *line=filesLine(page);
            abAppend(line,paint->b,paint->len);
        }
        if (!page->count) filesPreviewMessage(page,"No visible content",width);
    } else if (E.mdWrap && E.syntaxTree) {
        mdScreenLine segment=editorWrapSegment(0,0);
        while (segment.y<E.numrows && page->count<lines) {
            abuf *line=filesLine(page);
            erow *row=&E.row[segment.y];
            if (segment.table) editorDrawWrappedTableRow(line,row,editorWrappedTable(segment.y),segment.left,0);
            else {
                E.coloff=segment.wrapped?segment.left:0;
                editorDrawSpaces(line,segment.indent);
                mdDrawColumns=segment.wrapped?segment.end-segment.left:width-segment.indent;
                if (mdDrawColumns>0) editorDrawRow(line,row,0);
            }
            segment=editorWrapNextLine(segment);
        }
    } else {
        mdDrawColumns=width;
        for (int y=0;y<E.numrows && page->count<lines;y++) editorDrawRow(filesLine(page),&E.row[y],0);
    }
    if (!page->count) filesPreviewMessage(page,"Empty file",width);
    mdDrawColumns=0;
    editorFreeBuffer();
    activeBuffer=saved;
    G.screenrows=scrollRows; G.screencols=columns; kittyGraphics=savedGraphics; screenChanged=savedScreen;
}

static void filesDrawEntryLabel(abuf *ab, filesEntry *entry, int width, int selected, const char *fileColor) {
#if NERD_FILE_ICONS
    static const struct fileIcon folder = {"", "\uF07B", MOCHA_BLUE};
    static const struct fileIcon openFolder = {"", "\uF07C", MOCHA_SKY};
    const int iconColumns = NERD_FILE_ICON_WIDTH + 1;
    if (width >= iconColumns + 3) {
        const struct fileIcon *icon;
        if (entry->directory) icon = selected ? &openFolder : &folder;
        else {
            if (!entry->icon) entry->icon = editorFileIcon(entry->name);
            icon = entry->icon;
        }
        abAppend(ab, icon->color, strlen(icon->color));
        abAppend(ab, icon->glyph, strlen(icon->glyph));
        abAppend(ab, " ", 1);
        width -= iconColumns;
    }
#endif
    const char *color = entry->directory ? (selected ? MOCHA_SKY : MOCHA_BLUE) : fileColor;
    abAppend(ab, color, strlen(color));
    if (entry->directory) width--;
    if (width >= 2 && editorLabelWidth(entry->name, width) > width) {
        editorDrawLabel(ab, entry->name, width - 1);
        editorMarkdownGlyph(ab, "…", "~");
    } else editorDrawLabel(ab, entry->name, width);
    if (entry->directory) abAppend(ab, "/", 1);
}

static size_t filesPreviewTextLength(const char *data, size_t length, int truncated) {
    return editorTextPrefixLength(data,length,truncated);
}

/* Return false when the snapshot has changed and every page is invalid. */
static int filesLoadPage(filesPage *page, int initial) {
    int width=files.previewWidth, lines=files.previewHeight;
    const char *resolved=files.previewPath;
    page->end=page->offset;
    if (files.current.entries[files.selected].directory) {
        /* For directories the page offsets index the sorted listing. */
        filesList *list=&files.previewList;
        if (!list->entries && filesReadList(resolved,list,initial?(size_t)lines:0)<0) {
            filesPreviewMessage(page,strerror(errno),width);
            return 1;
        }
        snprintf(files.contents,sizeof(files.contents),"%zu%s",list->total,list->limited?"+" : "");
        size_t end=(size_t)page->offset+FILES_PAGE_ROWS;
        if (end>list->count) end=list->count;
        for (size_t i=(size_t)page->offset;i<end;i++)
            filesDrawEntryLabel(filesLine(page),&list->entries[i],width,0,MOCHA_TEXT);
        if (!list->count) filesPreviewMessage(page,"Empty directory",width);
        page->end=(off_t)end;
        files.expandable=list->count<list->total;
        if (initial) { filesFreeList(list); page->end=0; }
        return 1;
    }
    char data[FILES_PREVIEW_BYTES];
    size_t length;
    struct stat st;
    if (filesReadSample(resolved,page->offset,data,&length,&st)<0) {
        filesPreviewMessage(page,errno==ENOTSUP?"Only regular files can be previewed":strerror(errno),width);
        return 1;
    }
    if (!files.previewStamp.error && !editorSameFile(&st,&files.previewStamp.info)) return 0;
    int png=length>=8 && !memcmp(data,"\x89PNG\r\n\x1a\n",8);
    int jpeg=length>=3 && (unsigned char)data[0]==255 && (unsigned char)data[1]==216 && (unsigned char)data[2]==255;
    if (initial && (png || jpeg) && !files.source) {
        files.image=editorLoadImagePath(resolved,NULL);
        if (!files.image) { filesPreviewMessage(page,"Image preview unavailable",width); return 1; }
        if (!kittyGraphics) {
            char summary[64];
            snprintf(summary,sizeof(summary),"%s  %u x %u px",png?"PNG":"JPEG",
                files.image->metadata.width,files.image->metadata.height);
            filesPreviewMessage(page,summary,width);
            filesPreviewMessage(page,"Terminal graphics unavailable",width);
        }
        return 1;
    }
    int more=st.st_size-page->offset>(off_t)length;
    if (initial) {
        size_t probe=filesPreviewTextLength(data,length,more);
        size_t nonPrintable,multibyte;
        files.binary=!bufferScanValidText(data,probe,1,&nonPrintable,&multibyte);
    }
    if (files.binary) {
        filesPreviewBytes(page,(unsigned char *)data,length,width,initial?lines:FILES_PAGE_ROWS);
        files.expandable=initial && page->end<st.st_size;
        return 1;
    }
    length=filesPreviewTextLength(data,length,more);
    if (!initial && more) {
        size_t end=length;
        while (end && data[end-1]!='\n') end--;
        if (end) length=end;
    }
    /* Bound work for newline-heavy inputs without losing the remaining rows. */
    if (!initial) {
        int rows=0;
        for (size_t i=0;i<length;i++) {
            if (data[i]=='\n' && ++rows==FILES_PAGE_ROWS) { length=i+1; break; }
        }
    }
    page->end=page->offset+(off_t)length;
    filesPreviewText(page,resolved,data,length,width,initial?lines:HTML_PREVIEW_LINES);
    files.expandable=initial && (page->count==lines || more);
    return 1;
}

static void filesBuildPreview(int width, int lines) {
    filesResetPreview();
    files.previewAt=0;
    files.previewWidth=width;
    files.previewHeight=lines;
    files.graphics=kittyGraphics;
    if (!files.current.count) return;
    filesPage *page=&files.firstPage;
    char path[PATH_MAX], *resolved=files.previewPath;
    if (!filesTrackSelection(path)) {
        filesPreviewMessage(page,"Path is too long",width);
        return;
    }
    if (!realpath(path,resolved)) {
        filesPreviewMessage(page,"Unable to resolve this path",width);
        return;
    }
    if (!filesLoadPage(page,1)) filesSchedulePreview();
}

/* A viewport can straddle pages. Probe for the next bottom row before
   advancing the top, so even a short final page fills the whole panel. */
static const abuf *filesPreviewRow(int index, int load) {
    filesPage *page=files.topPage;
    index+=files.previewTop;
    while (page && page->count) {
        if (index<page->count) return &page->lines[index];
        index-=page->count;
        if (!page->next) {
            off_t end=files.previewList.entries?(off_t)files.previewList.count:files.previewStamp.info.st_size;
            if (!load || files.expandable || page->end<=page->offset || page->end>=end) break;
            page->next=xmalloc(sizeof(*page));
            *page->next=(filesPage){.prev=page,.offset=page->end};
        }
        page=page->next;
        if (!page->count && load && !filesLoadPage(page,0)) {
            filesSchedulePreview();
            return NULL;
        }
    }
    return NULL;
}

static void filesScrollPreview(filesLayout view, int delta) {
    if (files.previewAt || files.previewWidth!=view.preview-2 || files.previewHeight!=view.rows) {
        filesBuildPreview(view.preview-2,view.rows);
        if (files.previewAt) return;
        files.dirty=1;
    }
    if (!files.topPage || files.image || !files.current.count) return;
    if (delta>0 && files.expandable) {
        files.expandable=0;
        filesFreePage(&files.firstPage);
        if (!filesLoadPage(&files.firstPage,0)) { filesSchedulePreview(); return; }
        files.dirty=1;
    }
    while (delta) {
        filesPage *page=files.topPage;
        if (delta>0) {
            if (!filesPreviewRow(files.previewHeight,1)) break;
            if (++files.previewTop==page->count) {
                if (page->prev) filesFreePage(page->prev);
                files.topPage=page->next;
                files.previewTop=0;
            }
            delta--;
        } else {
            if (!files.previewTop) {
                if (!page->prev) break;
                page=page->prev;
                if (!page->count && !filesLoadPage(page,0)) { filesSchedulePreview(); return; }
                if (!page->count) return;
                files.topPage=page;
                files.previewTop=page->count;
                /* Discard pages beyond the visible tail when scrolling back. */
                int remaining=files.previewHeight;
                while (page->next && remaining>0) {
                    page=page->next;
                    remaining-=page->count;
                }
                for (page=page->next;page && page->count;page=page->next) filesFreePage(page);
            }
            files.previewTop--;
            delta++;
        }
        files.previewDirty=1;
    }
}

static int filesCurrentColumn(filesLayout view) { return view.x+view.parent+2; }
static int filesPreviewColumn(filesLayout view) { return filesCurrentColumn(view)+view.current+1; }

static size_t filesFirst(const filesList *list, size_t selected, int rows, size_t top) {
    if (selected==SIZE_MAX || !list->count) return 0;
    size_t available=(size_t)rows;
    if (selected<top) top=selected;
    else if (selected-top>=available) top=selected-available+1;
    size_t last=list->count>available?list->count-available:0;
    return top<last?top:last;
}

static void filesPaintCell(abuf *ab, int row, int column, int width, const char *background) {
    editorPosition(ab,row,column);
    abAppend(ab,background,strlen(background));
    editorDrawSpaces(ab,width);
    editorPosition(ab,row,column);
}

static void filesPaintEntry(abuf *ab, int row, int x, int width, filesList *list,
                            size_t index, size_t selected, int current) {
    int active=index==selected;
    int marked=index<list->count && list->entries[index].marked;
    const char *background=active?(current?MOCHA_OUTLINE_CURRENT_BG:MOCHA_OUTLINE_HEAD_BG):
        marked?MOCHA_OUTLINE_HEAD_BG:current?MOCHA_BASE_BG:MOCHA_MANTLE_BG;
    filesPaintCell(ab,row,x,width,background);
    if (index>=list->count) return;
    if (marked) {
        abAppend(ab, MOCHA_YELLOW, sizeof(MOCHA_YELLOW)-1);
        editorMarkdownGlyph(ab, "✓", "*");
    } else if (active && current) {
        abAppend(ab, MOCHA_TEAL, sizeof(MOCHA_TEAL)-1);
        editorMarkdownGlyph(ab, "▎", ">");
    } else abAppend(ab," ",1);
    filesDrawEntryLabel(ab, &list->entries[index], width - 2, active,
                        current || active ? MOCHA_TEXT : MOCHA_SUBTEXT);
}

static void filesBorder(abuf *ab, filesLayout view, int bottom) {
    editorPosition(ab,bottom?view.y+view.height-1:view.y,view.x);
    abAppend(ab,MOCHA_MANTLE_BG MOCHA_OUTLINE_EDGE,sizeof(MOCHA_MANTLE_BG MOCHA_OUTLINE_EDGE)-1);
    editorMarkdownGlyph(ab,bottom?"╰":"╭","+");
    for (int i=0;i<view.width-2;i++) editorMarkdownGlyph(ab,"─","-");
    editorMarkdownGlyph(ab,bottom?"╯":"╮","+");
}

static void filesDivider(abuf *ab, int y, int x) {
    editorPosition(ab,y,x);
    abAppend(ab,MOCHA_MANTLE_BG MOCHA_OUTLINE_EDGE,sizeof(MOCHA_MANTLE_BG MOCHA_OUTLINE_EDGE)-1);
    editorMarkdownGlyph(ab,"│","|");
}

static void filesPaintImage(abuf *ab, filesLayout view) {
    markdownImage *image=files.image;
    if (!kittyGraphics || !image || image->failed) return;
    int width=view.preview-2, rows=view.rows-1;
    if (!files.imageId) {
        size_t length;
        unsigned char *data=editorImagePayload(image,&length);
        if (!data) {
            image->failed=1;
            editorPosition(ab,view.y+3,filesPreviewColumn(view)+1);
            editorDrawLabel(ab,"Image preview unavailable",width);
            return;
        }
        if (++kittyNextImageId==0) ++kittyNextImageId;
        files.imageId=kittyNextImageId;
        editorSendImage(ab,files.imageId,image,data,length);
        free(data);
    }
    int columns;
    int height=editorFitImage(image,width,rows,&columns);
    kittyPlacement placement={.id=files.imageId,.screenRow=view.y+1+(rows-height)/2,
        .column=filesPreviewColumn(view)+1+(width-columns)/2,.columns=columns,.rows=height,
        .sourceWidth=image->width,.sourceHeight=image->height};
    editorPlaceImage(ab,&placement);
    char summary[80];
    snprintf(summary,sizeof(summary),"%s  %u x %u px",image->format==100?"PNG":"JPEG",
        image->metadata.width,image->metadata.height);
    editorPosition(ab,view.y+3+rows,filesPreviewColumn(view)+1);
    abAppend(ab,MOCHA_SUBTEXT,sizeof(MOCHA_SUBTEXT)-1);
    editorDrawLabel(ab,summary,width);
}

static void filesDrawHeader(abuf *ab, filesLayout view) {
    int row = view.y + 1;
    char position[56];
    if (files.current.marked)
        snprintf(position, sizeof(position), "%zu marked", files.current.marked);
    else
        snprintf(position, sizeof(position), "%zu / %zu%s", files.current.count ? files.selected + 1 : 0,
                 files.current.count, files.current.limited ? "+" : "");
    int pos = view.x + view.width - 2 - (int)strlen(position);
    filesPaintCell(ab, row, view.x + 1, view.width - 2, MOCHA_OUTLINE_HEAD_BG);
    abAppend(ab, MOCHA_LAVENDER "\x1b[1m Files \x1b[22m ", sizeof(MOCHA_LAVENDER "\x1b[1m Files \x1b[22m ") - 1);
    if (*files.message) {
        abAppend(ab, MOCHA_PEACH, sizeof(MOCHA_PEACH) - 1);
        editorDrawLabel(ab, files.message, pos - view.x - 10);
    } else {
        abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
        editorDrawPath(ab, files.displayPath, pos - view.x - 10, 0);
    }
    editorPosition(ab, row, pos);
    const char *color = files.current.marked ? MOCHA_YELLOW : MOCHA_SUBTEXT;
    abAppend(ab, color, strlen(color));
    abAppend(ab, position, strlen(position));
}

static void filesFormatMode(char mode[static 17], mode_t bits, int octal) {
    mode[0] = S_ISDIR(bits) ? 'd' : S_ISLNK(bits) ? 'l' : S_ISFIFO(bits) ? 'p' :
              S_ISSOCK(bits) ? 's' : S_ISBLK(bits) ? 'b' : S_ISCHR(bits) ? 'c' : '-';
    for (int i = 0; i < 9; i++) mode[i + 1] = bits & (0400 >> i) ? "rwx"[i % 3] : '-';
    if (bits & S_ISUID) mode[3] = bits & S_IXUSR ? 's' : 'S';
    if (bits & S_ISGID) mode[6] = bits & S_IXGRP ? 's' : 'S';
    if (bits & S_ISVTX) mode[9] = bits & S_IXOTH ? 't' : 'T';
    mode[10] = '\0';
    if (octal) snprintf(mode + 10, 7, "  %04o", (unsigned)bits & 07777);
}

static void filesFormatTime(char text[static 20], time_t value, int columns) {
    struct tm local;
    const char *format = columns == 19 ? "%Y-%m-%d %H:%M:%S" : columns == 16 ? "%Y-%m-%d %H:%M" :
                         columns == 10 ? "%Y-%m-%d" : "%m-%d";
    if (!localtime_r(&value, &local) || !strftime(text, 20, format, &local)) strcpy(text, "N/A");
}

static void filesDrawDetails(abuf *ab, int row, int column, int width) {
    if (!files.current.count || !files.previewTracked || files.previewEntry.error) {
        editorPosition(ab, row, column + 1);
        abAppend(ab, MOCHA_SUBTEXT, sizeof(MOCHA_SUBTEXT) - 1);
        const char *message = !files.current.count ? "No selection" :
            files.previewTracked ? strerror(files.previewEntry.error) : "Path is too long";
        editorDrawLabel(ab, message, width - 2);
        return;
    }

    /* A link's own attributes describe what a rename or delete will affect. */
    const struct stat *entry = &files.previewEntry.info;
    char size[32], mode[17], created[20] = "N/A", modified[20];
    if (S_ISDIR(entry->st_mode))
        snprintf(size, sizeof(size), "%s", *files.contents ? files.contents : files.previewAt ? "..." : "N/A");
    else if (entry->st_size >= 0) editorFormatFileSize(size, sizeof(size), (uintmax_t)entry->st_size);
    else strcpy(size, "N/A");

    /* Fixed slots keep the icons in place as the selection changes. */
    int icon = NERD_FILE_ICONS ? (width >= 84 ? 3 : NERD_FILE_ICON_WIDTH + 1) : 0;
    if (width < 40 && icon == 3) icon = 2;
    const int sizeWidth = 11;
    int room = width - 4 * icon - sizeWidth;
    static const struct { int mode, date; } layouts[] = {
        {16, 19}, {10, 19}, {10, 16}, {10, 10}, {4, 10}, {4, 5}
    };
    size_t layout = 0;
    while (layout + 1 < sizeof(layouts) / sizeof(*layouts) &&
           layouts[layout].mode + 2 * layouts[layout].date + 5 > room) layout++;
    int modeWidth = layouts[layout].mode, dateWidth = layouts[layout].date;
    if (modeWidth == 4) snprintf(mode, sizeof(mode), "%04o", (unsigned)entry->st_mode & 07777);
    else filesFormatMode(mode, entry->st_mode, modeWidth == 16);
    if (files.hasCreated) filesFormatTime(created, files.created, dateWidth);
    filesFormatTime(modified, entry->st_mtime, dateWidth);

    const char *icons[] = {S_ISDIR(entry->st_mode) ? "\uF07B" : S_ISLNK(entry->st_mode) ? "\uF0C1" : "\uF0A0",
                           "\uF023", "\uF271", "\uF017"};
    const char *colors[] = {MOCHA_TEAL, MOCHA_LAVENDER, MOCHA_BLUE, MOCHA_PEACH};
    const char *values[] = {size, mode, created, modified};
    int lengths[] = {sizeWidth, modeWidth, dateWidth, dateWidth};
    int spare = room - modeWidth - 2 * dateWidth;
    int margin = spare >= 10 ? 2 : spare >= 5 ? 1 : 0;
    int x = column + margin;
    for (int i = 0; i < 4; i++) {
        int at = x + i * (spare - 2 * margin) / 3;
        if (icon) {
            editorPosition(ab, row, at);
            abAppend(ab, colors[i], strlen(colors[i]));
            abAppend(ab, icons[i], strlen(icons[i]));
        }
        editorPosition(ab, row, at + icon);
        abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
        editorDrawLabel(ab, values[i], lengths[i]);
        x += icon + lengths[i];
    }
}

static int filesDrawFooter(abuf *ab, filesLayout view) {
    int row = view.y + view.height - 2, column = view.x + 1, width = view.width - 2;
    filesPaintCell(ab, row, column, width, MOCHA_OUTLINE_HEAD_BG);
    if (files.prompt == FILES_BROWSE) {
        filesDrawDetails(ab, row, column, width);
        return 0;
    }

    const char *prompt = files.prompt == FILES_RENAME ? (NERD_FILE_ICONS ? "\uF044" : ">") :
                                                       (NERD_FILE_ICONS ? "\uF067" : "+");
    editorPosition(ab, row, column + 1);
    abAppend(ab, MOCHA_TEAL, sizeof(MOCHA_TEAL) - 1);
    abAppend(ab, prompt, strlen(prompt));
    int nameColumn = column + 2 + (NERD_FILE_ICONS ? NERD_FILE_ICON_WIDTH : 1);
    int nameWidth = column + width - nameColumn - 1;
    int start = 0, caret = editorLabelWidth(files.name, nameWidth);
    if (files.nameCursor != files.nameLen || caret >= nameWidth) {
        caret = 0;
        for (int at = 0; at < files.nameCursor;) {
            int cells, cp;
            at += utf8Unit(files.name + at, files.nameCursor - at, caret, &cells, &cp);
            caret += cells;
        }
        int skipped = 0;
        while (caret - skipped >= nameWidth) {
            int cells, cp;
            start += utf8Unit(files.name + start, files.nameCursor - start, skipped, &cells, &cp);
            skipped += cells;
        }
        caret -= skipped;
    }
    editorPosition(ab, row, nameColumn);
    abAppend(ab, MOCHA_TEXT, sizeof(MOCHA_TEXT) - 1);
    editorDrawLabelBytes(ab, files.name + start, files.nameLen - start, nameWidth);
    return nameColumn + caret;
}

static void filesPaintPreview(abuf *ab, filesLayout view) {
    int right=filesPreviewColumn(view);
    for (int i=0;i<view.rows;i++) {
        int row=view.y+3+i;
        filesPaintCell(ab,row,right,view.preview,MOCHA_MANTLE_BG);
        editorPosition(ab,row,right+1);
        abAppend(ab,MOCHA_TEXT,sizeof(MOCHA_TEXT)-1);
        const abuf *line=filesPreviewRow(i,0);
        if (line) abAppend(ab,line->b,line->len);
        else if (!i && files.previewAt) {
            abAppend(ab,MOCHA_SUBTEXT,sizeof(MOCHA_SUBTEXT)-1);
            editorDrawLabel(ab,"Loading preview…",view.preview-2);
        } else if (!i && !files.current.count)
            editorDrawLabel(ab,files.currentError ? strerror(files.currentError) : "Empty directory",view.preview-2);
        else if (!i && files.image && files.image->failed)
            editorDrawLabel(ab,"Image preview unavailable",view.preview-2);
    }
}

static void editorDrawFiles(void) {
    filesLayout view=filesWindow();
    abuf *ab=&files.frame;
    if (!view.width) {
        files.previewAt=0;
        files.previewWidth=files.previewHeight=0;
        if (!files.dirty || !G.terminalrows || !G.screencols) return;
        files.dirty=0;
        ab->len=0;
        abAppend(ab,"\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE,
            sizeof("\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE)-1);
        editorPosition(ab,(G.terminalrows+1)/2,1);
        editorDrawLabel(ab,files.prompt ? " Files needs a larger window (Esc cancels)" :
            " Files needs a larger window (Esc closes)",G.screencols);
        abAppend(ab,"\x1b[?2026l",8);
        writeAll(ab->b,ab->len);
        return;
    }
    if (files.previewWidth!=view.preview-2 || files.previewHeight!=view.rows || files.graphics!=kittyGraphics) {
        files.previewWidth=view.preview-2;
        files.previewHeight=view.rows;
        files.graphics=kittyGraphics;
        filesSchedulePreview();
    }
    if (files.previewAt && editorNowMs()>=files.previewAt) {
        filesBuildPreview(view.preview-2,view.rows);
        files.dirty=1;
    }
    if (!files.dirty && !files.previewDirty) return;
    files.previewDirty=0;
    ab->len=0;
    abAppend(ab,"\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE,
        sizeof("\x1b[?2026h\x1b[?25l" MOCHA_EDITOR_STYLE)-1);
    if (!files.dirty) {
        filesPaintPreview(ab,view);
        abAppend(ab,MOCHA_EDITOR_STYLE "\x1b[?2026l",sizeof(MOCHA_EDITOR_STYLE "\x1b[?2026l")-1);
        writeAll(ab->b,ab->len);
        return;
    }
    files.dirty=0;
    if (files.current.count && !files.previewTracked) {
        char path[PATH_MAX];
        filesTrackSelection(path);
    }
    files.currentTop=filesFirst(&files.current,files.selected,view.rows,files.currentTop);
    size_t parentTop=filesFirst(&files.siblings,files.parentSelected,view.rows,0);
    int middle=filesCurrentColumn(view), right=filesPreviewColumn(view);
    filesBorder(ab,view,0);
    for (int y=view.y+1;y<view.y+view.height-1;y++) {
        filesDivider(ab,y,view.x);
        filesDivider(ab,y,view.x+view.width-1);
    }
    filesDrawHeader(ab,view);
    int y=view.y+2;
    filesPaintCell(ab,y,view.x+1,view.parent,MOCHA_MANTLE_BG);
    abAppend(ab,MOCHA_SUBTEXT " Parent",sizeof(MOCHA_SUBTEXT " Parent")-1);
    filesPaintCell(ab,y,middle,view.current,MOCHA_BASE_BG);
    abAppend(ab,MOCHA_SKY " Directory",sizeof(MOCHA_SKY " Directory")-1);
    filesPaintCell(ab,y,right,view.preview,MOCHA_MANTLE_BG);
    abAppend(ab,MOCHA_SUBTEXT " ",sizeof(MOCHA_SUBTEXT " ")-1);
    editorDrawLabel(ab,files.source?"Preview (source)":"Preview",view.preview-2);
    for (int i=0;i<view.rows;i++) {
        int row=y+i+1;
        filesPaintEntry(ab,row,view.x+1,view.parent,&files.siblings,parentTop+(size_t)i,files.parentSelected,0);
        filesPaintEntry(ab,row,middle,view.current,&files.current,files.currentTop+(size_t)i,files.selected,1);
    }
    filesPaintPreview(ab,view);
    for (int i=0;i<=view.rows;i++) {
        filesDivider(ab,y+i,middle-1);
        filesDivider(ab,y+i,right-1);
    }
    int caret = filesDrawFooter(ab, view);
    filesBorder(ab,view,1);
    filesPaintImage(ab,view);
    if (caret) {
        editorPosition(ab, view.y + view.height - 2, caret);
        abAppend(ab, "\x1b[6 q\x1b[?25h", sizeof("\x1b[6 q\x1b[?25h") - 1);
    }
    abAppend(ab,MOCHA_EDITOR_STYLE "\x1b[?2026l",sizeof(MOCHA_EDITOR_STYLE "\x1b[?2026l")-1);
    writeAll(ab->b,ab->len);
}

static void filesSelect(size_t selected) {
    if (selected>=files.current.count || selected==files.selected) return;
    files.selected=selected;
    files.message[0]='\0';
    filesSchedulePreview();
}

static void filesOpenSelection(int directoryOnly) {
    if (!files.current.count) return;
    const filesEntry *entry=&files.current.entries[files.selected];
    char path[PATH_MAX];
    if (!filesJoin(path,files.directory,entry->name)) {
        snprintf(files.message,sizeof(files.message)," Path is too long");
    } else if (entry->directory) {
        if (filesChangeDirectory(path,NULL)==0) return;
        snprintf(files.message,sizeof(files.message)," %s",strerror(errno));
    } else if (!directoryOnly) {
        if (editorEditExistingPath(path)==0) { editorCloseFiles(); return; }
        snprintf(files.message,sizeof(files.message)," %.150s",E.statusmsg);
    }
    files.dirty=1;
}

static void filesGoUp(void) {
    if (!strcmp(files.directory,files.parent)) return;
    if (filesChangeDirectory(files.parent,filesBasename(files.directory))==0) return;
    snprintf(files.message,sizeof(files.message)," %s",strerror(errno));
    files.dirty=1;
}

static void filesMove(int amount) {
    if (!files.current.count) return;
    filesSelect((size_t)terminalClamp((int)files.selected+amount,0,(int)files.current.count-1));
}

static int filesPathOpen(const char *path, const struct stat *entry) {
    if (editorBufferAtPath(path) < bufferCount) return 1;
    char resolved[PATH_MAX];
    if (realpath(path, resolved) && editorBufferAtPath(resolved) < bufferCount) return 1;
    for (size_t i = 0; i < bufferCount; i++) {
        editorConfig *buffer = buffers[i];
        if (buffer->snapshotValid && filesSameIdentity(entry, &buffer->fileSnapshot)) return 1;
        struct stat opened;
        if (S_ISLNK(entry->st_mode) && lstat(buffer->filename, &opened) == 0 &&
            filesSameIdentity(entry, &opened)) return 1;
    }
    return 0;
}

static int filesCheckDelete(const char *path, const struct stat *expected, struct stat *entry) {
    if (lstat(path, entry) < 0) return -1;
    if (!S_ISREG(entry->st_mode) && !S_ISLNK(entry->st_mode)) { errno = ENOTSUP; return -1; }
    if (filesPathOpen(path, entry)) { errno = EBUSY; return -1; }
    if (expected && !editorSameFile(expected, entry)) { errno = ESTALE; return -1; }
    return 0;
}

static const char *filesOperationError(int error) {
    if (error == EEXIST) return "Name already exists";
    if (error == EBUSY) return "File is open in a buffer";
    if (error == ESTALE) return "File changed since selection";
    return strerror(error);
}

static void filesToggleMark(void) {
    if (!files.current.count) return;
    filesEntry *entry = &files.current.entries[files.selected];
    files.message[0] = '\0';
    files.dirty = 1;
    if (entry->marked) {
        free(entry->marked);
        entry->marked = NULL;
        files.current.marked--;
        return;
    }
    if (entry->directory) {
        snprintf(files.message, sizeof(files.message), " Select a file to mark");
        return;
    }
    char path[PATH_MAX];
    struct stat snapshot;
    if (!filesJoin(path, files.directory, entry->name)) {
        snprintf(files.message, sizeof(files.message), " Path is too long");
        return;
    }
    if (lstat(path, &snapshot) < 0) {
        snprintf(files.message, sizeof(files.message), " %s", strerror(errno));
        return;
    }
    if (filesSelectionChanged(&snapshot)) {
        snprintf(files.message, sizeof(files.message), " %s", filesOperationError(ESTALE));
        return;
    }
    if (!S_ISREG(snapshot.st_mode) && !S_ISLNK(snapshot.st_mode)) {
        snprintf(files.message, sizeof(files.message), " Select a regular file or link");
        return;
    }
    entry->marked = xmalloc(sizeof(*entry->marked));
    *entry->marked = snapshot;
    files.current.marked++;
}

static int filesPrepareDelete(filesUndoAction *action) {
    size_t index = 0;
    for (size_t i = 0; i < files.current.count; i++) {
        const filesEntry *entry = &files.current.entries[i];
        if (files.current.marked ? !entry->marked : i != files.selected) continue;
        char path[PATH_MAX];
        int error = 0;
        filesUndoEntry *step = &action->entries[index++];
        if (entry->directory) error = ENOTSUP;
        else if (!filesJoin(path, files.directory, entry->name)) error = ENAMETOOLONG;
        else if (filesCheckDelete(path, entry->marked, &step->snapshot) < 0) error = errno;
        else if (!entry->marked && filesSelectionChanged(&step->snapshot)) error = ESTALE;
        if (error) {
            snprintf(files.message, sizeof(files.message), " %s: %s",
                error == ENOTSUP ? "Select a regular file or link" : filesOperationError(error), entry->name);
            return -1;
        }
        step->original = filesCopyPath(path);
    }
    return 0;
}

/* Move the whole selection aside on the same filesystem. Keep any entries
   that cannot be rolled back in the undo history so their contents survive. */
static int filesStageDeletion(filesUndoAction *action) {
    char trash[PATH_MAX];
    if (!filesJoin(trash, files.directory, ".skyvim-trash-XXXXXX")) { errno = ENAMETOOLONG; return -1; }
    if (!mkdtemp(trash)) return -1;
    action->trash = filesCopyPath(trash);
    for (size_t i = 0; i < action->count; i++) {
        filesUndoEntry *step = &action->entries[i];
        char path[PATH_MAX];
        if (!filesJoin(path, trash, filesBasename(step->original))) { errno = ENAMETOOLONG; return -1; }
        step->current = filesCopyPath(path);
    }

    size_t moved = 0;
    for (; moved < action->count; moved++) {
        filesUndoEntry *step = &action->entries[moved];
        struct stat current;
        if (filesCheckDelete(step->original, NULL, &current) < 0) break;
        if (!editorSameFileContents(&step->snapshot, &current)) { errno = ESTALE; break; }
        if (filesRenameNoReplace(step->original, step->current) < 0) break;
        step->pending = 1;
    }
    if (moved == action->count) return 0;

    int error = errno;
    int recoveryPending = 0;
    while (moved) {
        filesUndoEntry *step = &action->entries[--moved];
        if (filesRenameNoReplace(step->current, step->original) == 0) step->pending = 0;
        else recoveryPending = 1;
    }
    errno = error;
    return recoveryPending ? 1 : -1;
}

static void filesDeleteSelection(void) {
    if (!files.current.count) return;
    files.dirty = 1;
    size_t count = files.current.marked ? files.current.marked : 1;
    filesUndoAction *action = filesNewUndo(FILES_UNDO_DELETE, count);
    if (filesPrepareDelete(action) < 0) { filesFreeUndo(action); return; }
    int result = filesStageDeletion(action);
    if (result < 0) {
        snprintf(files.message, sizeof(files.message), " Delete failed: %s", filesOperationError(errno));
        filesFreeUndo(action);
    } else {
        filesPushUndo(action);
        if (result) snprintf(files.message, sizeof(files.message), " Delete incomplete. Recovery available");
        else snprintf(files.message, sizeof(files.message), " Deleted %zu file%s", count, count == 1 ? "" : "s");
    }
    filesReloadCurrent(filesStat(files.directory));
}

static int filesValidateUndo(const filesUndoEntry *step, struct stat *current) {
    if (lstat(step->current, current) < 0) return -1;
    if (!filesSameIdentity(&step->snapshot, current)) { errno = ESTALE; return -1; }
    if (step->original && editorBufferAtPath(step->original) < bufferCount) { errno = EBUSY; return -1; }
    return 0;
}

static int filesUndoDelete(filesUndoAction *action) {
    /* An occupied destination rejects the batch before any file is restored. */
    for (size_t i = 0; i < action->count; i++) {
        filesUndoEntry *step = &action->entries[i];
        if (!step->pending) continue;
        struct stat current;
        if (filesValidateUndo(step, &current) < 0) return -1;
        if (lstat(step->original, &current) == 0) { errno = EEXIST; return -1; }
        if (errno != ENOENT) return -1;
    }
    for (size_t i = 0; i < action->count; i++) {
        filesUndoEntry *step = &action->entries[i];
        if (!step->pending) continue;
        struct stat current;
        if (filesValidateUndo(step, &current) < 0 ||
            filesRenamePath(step->current, step->original, &current) < 0) return -1;
        step->pending = 0;
    }
    return 0;
}

static int filesUndoSingle(filesUndoAction *action) {
    filesUndoEntry *step = &action->entries[0];
    struct stat current;
    if (filesValidateUndo(step, &current) < 0) return -1;
    if (action->kind == FILES_UNDO_RENAME) return filesRenamePath(step->current, step->original, &current);
    if (current.st_size != 0) { errno = ENOTEMPTY; return -1; }
    if (filesPathOpen(step->current, &current)) { errno = EBUSY; return -1; }
    return unlink(step->current);
}

static void filesUndoLast(void) {
    files.dirty = 1;
    filesUndoAction *action = filesHistory;
    if (!action) { snprintf(files.message, sizeof(files.message), " No file operation to undo"); return; }
    int result = action->kind == FILES_UNDO_DELETE ? filesUndoDelete(action) : filesUndoSingle(action);
    if (result < 0) {
        snprintf(files.message, sizeof(files.message), " Undo failed: %s",
            errno == ENOTEMPTY ? "Created file now contains data" : filesOperationError(errno));
        filesReloadCurrent(filesStat(files.directory));
        return;
    }

    const char *restored = action->entries[0].original;
    if (restored && *filesBasename(restored) == '.') {
        char parent[PATH_MAX];
        filesParent(parent, restored);
        if (!strcmp(parent, files.directory)) files.hidden = 1;
    }
    filesHistory = action->previous;
    filesFreeUndo(action);
    filesReloadCurrent(filesStat(files.directory));
    snprintf(files.message, sizeof(files.message), " File operation undone");
}

static void filesStartPrompt(enum filesPrompt prompt) {
    files.message[0] = '\0';
    files.dirty = 1;
    files.name[0] = '\0';
    if (prompt == FILES_RENAME) {
        if (!files.current.count || files.current.entries[files.selected].directory) {
            snprintf(files.message, sizeof(files.message), " Select a file to rename");
            return;
        }
        const char *name = files.current.entries[files.selected].name;
        if (strlen(name) >= sizeof(files.name)) {
            snprintf(files.message, sizeof(files.message), " File name is too long");
            return;
        }
        char path[PATH_MAX];
        if (!filesJoin(path, files.directory, name)) {
            snprintf(files.message, sizeof(files.message), " Path is too long");
            return;
        }
        if (lstat(path, &files.renameSource) < 0) {
            snprintf(files.message, sizeof(files.message), " %s", strerror(errno));
            return;
        }
        if (filesSelectionChanged(&files.renameSource)) {
            snprintf(files.message, sizeof(files.message), " %s", filesOperationError(ESTALE));
            return;
        }
        strcpy(files.renameName, name);
        strcpy(files.name, name);
    }
    files.prompt = prompt;
    files.nameCursor = files.nameLen = (int)strlen(files.name);
}

static void filesConfirmPrompt(void) {
    const char *name = files.name;
    char path[PATH_MAX];
    if (!*name || strchr(name, '/') || !strcmp(name, ".") || !strcmp(name, "..")) {
        snprintf(files.message, sizeof(files.message), " Enter a file name without /");
        return;
    }
    if (!filesJoin(path, files.directory, name)) {
        snprintf(files.message, sizeof(files.message), " Path is too long");
        return;
    }
    if (files.prompt == FILES_RENAME && !strcmp(name, files.renameName)) {
        files.prompt = FILES_BROWSE;
        return;
    }
    if (editorBufferAtPath(path) < bufferCount) {
        snprintf(files.message, sizeof(files.message), " Name is open in a buffer");
        return;
    }
    enum filesUndoKind kind = files.prompt == FILES_RENAME ? FILES_UNDO_RENAME : FILES_UNDO_CREATE;
    filesUndoAction *action = filesNewUndo(kind, 1);
    filesUndoEntry *step = &action->entries[0];
    step->current = filesCopyPath(path);
    int error = 0, cleanupError = 0, trackError = 0;
    if (files.prompt == FILES_RENAME) {
        char from[PATH_MAX];
        if (!filesJoin(from, files.directory, files.renameName)) error = ENAMETOOLONG;
        else {
            step->original = filesCopyPath(from);
            step->snapshot = files.renameSource;
            if (filesRenamePath(from, path, &step->snapshot) < 0) error = errno;
        }
    } else {
        int fd = open(path, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0666);
        if (fd < 0) error = errno;
        else {
            if (fstat(fd, &step->snapshot) < 0) trackError = errno;
            if (close(fd) < 0) cleanupError = errno;
        }
    }
    if (error) {
        const char *message = error == ESTALE ? "File changed; reopen Rename" : filesOperationError(error);
        snprintf(files.message, sizeof(files.message), " %s", message);
        filesFreeUndo(action);
        return;
    }
    if (trackError) filesFreeUndo(action);
    else filesPushUndo(action);
    const char *done = files.prompt == FILES_RENAME ? "Renamed" : "Created";
    files.prompt = FILES_BROWSE;
    if (*name == '.') files.hidden = 1;
    if (filesChangeDirectory(files.directory, name) < 0)
        snprintf(files.message, sizeof(files.message), " %s, refresh failed: %s", done, strerror(errno));
    else if (trackError)
        snprintf(files.message, sizeof(files.message), " %s, undo unavailable: %s", done, strerror(trackError));
    else if (cleanupError)
        snprintf(files.message, sizeof(files.message), " %s, close failed: %s", done, strerror(cleanupError));
}

static int filesNameNext(int from) {
    int cells, cp;
    return from + utf8Unit(files.name + from, files.nameLen - from, 0, &cells, &cp);
}

static int filesNamePrevious(int from) {
    int previous = 0;
    for (int at = 0; at < from; at = filesNameNext(at)) previous = at;
    return previous;
}

static void filesEditName(int key) {
    int at = files.nameCursor, end = at, length = 0;
    char bytes[4];
    if (files.pasting && (!editorIsTextKey(key) || key == '\t')) return;
    files.dirty = 1;
    if (key == '\r' || key == '\n') { filesConfirmPrompt(); return; }
    files.message[0] = '\0';
    switch (key) {
        case '\x1b': files.prompt = FILES_BROWSE; return;
        case KEY_HOME: files.nameCursor = 0; return;
        case KEY_END: files.nameCursor = files.nameLen; return;
        case ARROW_LEFT: files.nameCursor = filesNamePrevious(at); return;
        case ARROW_RIGHT: files.nameCursor = filesNameNext(at); return;
        case 21: at = 0; break; /* Ctrl+U clears to the start. */
        case BACKSPACE: at = filesNamePrevious(at); break;
        case DEL_KEY: end = filesNameNext(at); break;
        default:
            if (!editorIsTextKey(key) || key == '\t') return;
            length = utf8Encode(key, bytes);
            if (!length) return;
            break;
    }
    int newLen = files.nameLen - (end - at) + length;
    if (newLen >= (int)sizeof(files.name)) {
        snprintf(files.message, sizeof(files.message), " File name is too long");
        return;
    }
    memmove(files.name + at + length, files.name + end, (size_t)(files.nameLen - end + 1));
    if (length) memcpy(files.name + at, bytes, (size_t)length);
    files.nameLen = newLen;
    files.nameCursor = at + length;
}

static void editorFilesKey(int key) {
    if (key==PASTE_BEGIN) { files.pasting=1; return; }
    if (key==PASTE_END) { files.pasting=0; return; }
    if (files.prompt) { filesEditName(key); return; }
    if (files.pasting) return;
    filesLayout view=filesWindow();
    switch (key) {
        case '\x1b': case 'q': editorCloseFiles(); break;
        case 'h': case ARROW_LEFT: case BACKSPACE: filesGoUp(); break;
        case 'l': case ARROW_RIGHT: filesOpenSelection(1); break;
        case '\r': case '\n': filesOpenSelection(0); break;
        case 'j': case ARROW_DOWN: filesMove(1); break;
        case 'k': case ARROW_UP: filesMove(-1); break;
        case PAGE_UP: filesMove(-view.rows); break;
        case PAGE_DOWN: filesMove(view.rows); break;
        case KEY_HOME: case 'g': filesSelect(0); break;
        case KEY_END: case 'G': if (files.current.count) filesSelect(files.current.count-1); break;
        case 's': files.source=!files.source; filesSchedulePreview(); break;
        case 'r': filesStartPrompt(FILES_RENAME); break;
        case 'a': filesStartPrompt(FILES_CREATE); break;
        case ' ': filesToggleMark(); break;
        case 'd': filesDeleteSelection(); break;
        case 'u': filesUndoLast(); break;
        case '.': {
            const char *name=files.current.count?files.current.entries[files.selected].name:NULL;
            files.hidden=!files.hidden;
            if (filesChangeDirectory(files.directory,name)<0) {
                files.hidden=!files.hidden;
                snprintf(files.message,sizeof(files.message)," %s",strerror(errno));
                files.dirty=1;
            }
            break;
        }
        case MOUSE_UP: case MOUSE_DOWN: case MOUSE_CLICK:
            if (!view.width || G.mousey<view.y+3 || G.mousey>=view.y+3+view.rows) break;
            if (G.mousex>=filesPreviewColumn(view) && G.mousex<filesPreviewColumn(view)+view.preview) {
                if (key!=MOUSE_CLICK) filesScrollPreview(view,key==MOUSE_UP?-MOUSE_SCROLL_LINES:MOUSE_SCROLL_LINES);
            } else if (G.mousex>=filesCurrentColumn(view) && G.mousex<filesPreviewColumn(view)-1) {
                if (key==MOUSE_CLICK) filesSelect(files.currentTop+(size_t)(G.mousey-view.y-3));
                else filesMove(key==MOUSE_UP?-1:1);
            }
            break;
        default: break;
    }
}

static int64_t editorFilesWake(void) {
    return files.previewAt && files.previewAt < files.refreshAt ? files.previewAt : files.refreshAt;
}

static void editorRefreshScreen(void) {
    if (!editorFilesActive()) { editorRefreshEditor(); return; }
    filesCheckForChanges();
    if (screenChanged) {
        filesDropImage();
        editorClearImages();
        editorRefreshEditor();
        files.dirty=1;
    } else {
        editorUpdateSystemStatus();
        editorCheckExternalFiles();
    }
    editorDrawFiles();
}

/* Cooperative tasks run after input batches. The current buffer owns their
 * state; no detached workers or concurrent mutations are introduced. */
static int editorWhichKeyTick(int64_t now) {
    if (E.keys.phase != KEY_PREFIX_WAIT || now < E.keys.hintAt) return 0;
    E.keys.phase = KEY_PREFIX_HINT;
    E.keys.hintAt = 0;
    return 1;
}
static int64_t editorSyntaxWake(void) {
    if (editorFilesActive()) return editorFilesWake();
    if (E.hexView || G.screenrows <= 0 || G.screencols <= 0) return 0;
    if (E.syntaxResumeAt) return E.syntaxResumeAt;
    if (editorHtmlRendered() && E.htmlRenderAt) return E.htmlRenderAt;
    return E.bracketScan.resumeAt;
}
static int64_t editorTaskWake(int64_t now,int64_t wake){
    if (gitView.owner) {
        int64_t due=gitView.pid?gitView.deadline:gitView.checkAt;
        if (gitView.pid && gitView.fd<0 && due>now+20) due=now+20;
        if (gitView.diffAt && gitView.diffAt<due) due=gitView.diffAt;
        if (due<wake) wake=due;
    }
    if (E.keys.phase == KEY_PREFIX_WAIT && E.keys.hintAt < wake) wake = E.keys.hintAt;
    int64_t syntaxWake = editorSyntaxWake();
    if (syntaxWake && syntaxWake < wake) wake = syntaxWake;
    if(E.hexView?E.hexSearchJob.active:E.textSearchJob.active)wake=now;
    return wake;
}
static int editorPumpSearchTasks(void){
    return E.hexView?editorHexSearchPump():editorTextSearchPump();
}
static int editorPumpTasks(void){
    int changed=editorPumpSearchTasks();int64_t now=editorNowMs();
    if(editorWhichKeyTick(now))changed=1;
    if(gitPump(now))changed=1;
    return changed;
}

static int editorGuideAnimating(void) {
    return !editorFilesActive() && !E.hexView && E.guide.elapsed < E.guide.duration && G.screenrows>0 && G.screencols>0;
}

int main(int argc, char *argv[]) {
    int firstPath = 1;
    if (argc > 1) {
        if (!strcmp(argv[1], "--help")) {
            puts("Usage: svim [--] [file ...]");
            return EXIT_SUCCESS;
        }
        if (!strcmp(argv[1], "--")) firstPath++;
    }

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
    editorProbeImages();
    initEditor();
    for (int i = 0; i < 2; i++) G.resourceUsage[i] = -1;
    G.batteryIcon = "BAT";
    if (atexit(editorFreeAllBuffers) != 0) { errno = ENOMEM; die("atexit buffers"); }
    resizePending = 0;
    editorUpdateWindowSize();
    char startupError[sizeof(E.statusmsg)] = "";
    for (int i = firstPath; i < argc; i++) {
        if (editorEditBuffer(argv[i]) < 0) snprintf(startupError, sizeof(startupError), "%s", E.statusmsg);
    }
    if (bufferCount) editorActivateBuffer(0);
    if (*startupError) editorSetStatusMessage("%s", startupError);

    gitPump(editorNowMs());
    editorRefreshScreen();
    int64_t nextFrame = editorNowMs() + FRAME_INTERVAL_MS;
    int pendingFrame = 0;
    while (!stopSignal) {
        editorWatchEnsure();
        int64_t now = editorNowMs();
        int64_t wake = nextStatusSample < nextFileCheck ? nextStatusSample : nextFileCheck;
        if ((pendingFrame || editorGuideAnimating()) && nextFrame < wake) wake = nextFrame;
        if (escapeDeadline && escapeDeadline < wake) wake = escapeDeadline;
        wake=editorTaskWake(now,wake);
        if ((clipboardReapCount || mdOpenCount) && now + 50 < wake) wake = now + 50;
        if (clipJob.pid) {
            int64_t clipWake = clipJob.deadline < now + 10 ? clipJob.deadline : now + 10;
            if (clipWake < wake) wake = clipWake;
        }
        int timeout = wake <= now ? 0 : wake - now > INT_MAX ? INT_MAX : (int)(wake - now);
        if (editorInputBuffered() || resizePending) timeout = 0;
        short terminalEvents=POLLIN;
        if (terminal.inputSent<terminal.input.len) terminalEvents|=POLLOUT;
        struct pollfd fds[] = {{STDIN_FILENO, POLLIN, 0}, {signalPipe[0], POLLIN, 0},
                              {fileWatchFd, POLLIN, 0}, {clipJob.fd, POLLOUT, 0},
                              {terminal.fd,terminalEvents,0}, {gitView.fd,POLLIN,0}};
        int ready = poll(fds, sizeof(fds)/sizeof(*fds), timeout);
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
        editorReapLinkOpen();
        if (editorClipboardPump()) { pendingFrame = 1; E.hexChanged = 1; }
        int terminalUpdate=terminalPump(fds[4].revents);
        if (G.screenrows > 0 && G.screencols > 0 && screenChanged) editorScroll();
        int64_t batchEnd = editorNowMs() + FRAME_INTERVAL_MS / 2;
        char pasted[PASTE_BATCH_MAX * 4]; size_t pastedLen = 0;
        int panKey=0,panSteps=0,panX=0,panY=0;
        int handledInput = 0, drainedInput = 0;
        /* Keep the regular key limit and frame deadline. A contiguous paste
           can fill a larger batch without moving the document for each line. */
        for (int i = 0; i < (pastedLen ? PASTE_BATCH_MAX : INPUT_BATCH_MAX) && !stopSignal; i++) {
            int key = editorReadKey();
            if(key!=-1 && panSteps && (key!=panKey || G.mousex!=panX || G.mousey!=panY)){
                int x=G.mousex,y=G.mousey;G.mousex=panX;G.mousey=panY;
                editorFlushWheel(panKey,panSteps);panSteps=0;G.mousex=x;G.mousey=y;
            }
            if (key != -1) {
                handledInput = 1;
                if (editorFilesActive()) {
                    editorFilesKey(key);
                    pendingFrame=1;
                    if (editorNowMs()>=batchEnd) break;
                    continue;
                }
                if (editorTerminalKey(key)) {
                    pendingFrame=1;
                    if (editorNowMs()>=batchEnd) break;
                    continue;
                }
                if(!pasteActive && E.keys.phase == KEY_IDLE && (key==MOUSE_LEFT||key==MOUSE_RIGHT||((key==MOUSE_UP||key==MOUSE_DOWN)&&editorCanBatchVertical()))){
                    panKey=key;panX=G.mousex;panY=G.mousey;panSteps++;
                } else if (pasteActive && E.mode == MODE_INSERT && !E.hexView && E.filename &&
                           (editorIsTextKey(key) || key == '\r' || key == '\n')) {
                    pastedLen += editorPasteEncode(pasted + pastedLen, key);
                } else {
                    if (pastedLen) { editorPasteBatch(pasted, pastedLen); pastedLen = 0; }
                    editorProcessKeypress(key);
                    if (!pasteActive && G.screenrows > 0 && G.screencols > 0) editorScroll();
                    else editorClampNormalCursor();
                }
                pendingFrame = 1;
            } else if (!editorInputBuffered()) { drainedInput = 1; break; }
            if (editorNowMs() >= batchEnd) break;
        }
        if(panSteps){G.mousex=panX;G.mousey=panY;editorFlushWheel(panKey,panSteps);}
        if (pastedLen) editorPasteBatch(pasted, pastedLen);
        if (terminal.inputSent<terminal.input.len) terminalUpdate|=terminalPump(POLLOUT);
        if (terminalUpdate) pendingFrame=1;
        if(editorPumpTasks() || imageDrawPending)pendingFrame=1;
        now = editorNowMs();
        int timed = now >= nextStatusSample || now >= nextFileCheck;
        int64_t syntaxWake = editorSyntaxWake();
        int syntaxDue = syntaxWake && now >= syntaxWake;
        int animation = editorGuideAnimating();
        /* Echo a drained input batch now. Keep continuous traffic and
           bracketed paste on the frame clock. */
        if (timed || syntaxDue || (terminalUpdate&TERMINAL_ECHO) ||
            (handledInput && drainedInput && !pasteActive && !terminal.pasting) ||
            ((pendingFrame || animation) && now >= nextFrame)) {
            editorRefreshScreen();
            int interval = editorGuideAnimating() ? GUIDE_FRAME_INTERVAL_MS : FRAME_INTERVAL_MS;
            int64_t done = editorNowMs();
            nextFrame = now + interval;
            if (nextFrame <= done) nextFrame += ((done - nextFrame) / interval + 1) * interval;
            pendingFrame = imageDrawPending;
        }
    }

    return stopSignal ? 128 + (int)stopSignal : 0;
}
