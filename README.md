# SkyVim

**一个使用纯 C 语言编写的、受 Vim 启发的轻量级终端文本编辑器。**

SkyVim 是一个面向 macOS 和 Linux 终端环境的个人开源编辑器项目。它以 Vim 的模态编辑思想为基础，结合 Tree-sitter 语法解析、UTF-8 中文编辑以及 Catppuccin Mocha 配色，探索如何从底层构建一个简洁、易于理解且可持续扩展的文本编辑器。

项目不依赖 ncurses 或图形界面框架，而是通过 POSIX `termios`、ANSI/VT 终端控制序列直接实现输入处理与界面绘制。源码采用 C 语言编写，并附有详细的逐行中文注释，方便学习终端编程、文本缓冲区管理、Unicode 字符处理和编辑器内部原理。

> 当前版本：**0.0.1**。项目仍处于早期开发阶段，暂不以完整兼容 Vim 为目标。

## 目录

- [当前功能](#当前功能)
- [安装与编译](#安装与编译)
- [使用方法](#使用方法)
- [系统架构](#系统架构)
- [实现特点](#实现特点)
- [当前限制](#当前限制)
- [未来开发计划](#未来开发计划)
- [参与贡献](#参与贡献)
- [致谢](#致谢)

## 当前功能

| 模块 | 已实现功能 |
| :--- | :--- |
| 模态编辑 | Normal、Insert、Command 三种模式，按 `i`、`Esc`、`:` 切换 |
| 基础编辑 | 字符插入、删除、换行、行合并、Tab、方向键移动、翻页 |
| 文件管理 | 打开已有文件、新建文件、保存文件、修改状态提示 |
| 命令系统 | `:write`、`:quit`，支持 Tab 前缀补全及候选循环 |
| 组合键 | 普通模式下使用 Space 作为 Leader Key，支持 `Space w`、`Space q` |
| 中文支持 | UTF-8 输入、显示、保存，宽字符定位及基础组合字符处理 |
| 语法高亮 | Tree-sitter C 语言高亮，自动识别 `.c`、`.h` 文件 |
| 鼠标操作 | 左键点击定位、滚轮上下滚动 |
| 终端适配 | 动态窗口尺寸检测、备用屏幕、退出时恢复终端状态 |
| 界面主题 | Catppuccin Mocha、24-bit True Color、分区状态栏 |
| 光标样式 | 普通模式使用 Block，插入及命令模式使用 Bar |
| 状态栏 | 模式、文件名、修改状态、语法高亮状态、行列、文本编码、电池电量、本地时间 |
| 性能优化 | 单行滚动、局部重绘、同步输出、输入事件合并、输出缓冲区复用、按需刷新 |

### 界面布局

以下是终端界面的文字示意（不是实机截图）：

```text
#include <stdio.h>

// 你好，SkyVim！
int main(void) {
    printf("Hello, World!\n");
    return 0;
}
~
~
~
 NORMAL  main.c  C:TS                         5:5  UTF-8  BAT 86%  12:30:00
 :write
```

正常启动时，底部消息栏保持空白；进入命令模式后，该区域用于输入命令。状态栏中的电量和时间为示例值。

## 安装与编译

### 环境要求

- 支持 POSIX 终端接口的 macOS 或 Linux 系统；
- 支持 C17 的 Clang 或 GCC 编译器；
- Tree-sitter C 运行时库和 C 语言 Grammar；
- `pkg-config`（或兼容的 `pkgconf`）；
- Git，以及支持 UTF-8 的终端和字体。

建议使用 [Kitty](https://github.com/kovidgoyal/kitty) 等支持真彩色、SGR 鼠标协议及同步输出的现代终端，以获得更好的显示效果。SkyVim 本身不直接调用 GPU；图形渲染由终端模拟器负责。

### 1. 安装依赖（macOS）

```bash
brew install tree-sitter pkgconf
```

### 2. 获取 C 语言 Grammar

在 SkyVim 项目根目录中执行：

```bash
mkdir -p grammars

git clone --depth 1 --branch v0.24.1 \
    https://github.com/tree-sitter/tree-sitter-c.git \
    grammars/tree-sitter-c
```

C 语言高亮 Query 已内置于编辑器源码，不需要额外安装 `highlights.scm`。Grammar 和运行时库须满足 ABI 兼容性要求。

### 3. 编译

以下命令以当前开发源码 `skyvim_status.c` 为例。如果在仓库中将其重命名为 `skyvim.c`，请相应修改编译命令。

**macOS：**

```bash
clang -std=c17 -Wall -Wextra \
    skyvim_status.c \
    grammars/tree-sitter-c/src/parser.c \
    -Igrammars/tree-sitter-c/src \
    $(pkg-config --cflags --libs tree-sitter) \
    -framework IOKit \
    -framework CoreFoundation \
    -o skyvim
```

**Linux：**（先通过发行版包管理器安装 Tree-sitter 开发库、C 编译器及 `pkg-config`。）

```bash
cc -std=c17 -Wall -Wextra \
    skyvim_status.c \
    grammars/tree-sitter-c/src/parser.c \
    -Igrammars/tree-sitter-c/src \
    $(pkg-config --cflags --libs tree-sitter) \
    -o skyvim
```

macOS 使用 IOKit 和 CoreFoundation 获取电池信息；Linux 使用 sysfs 电源设备接口。没有电池或无法读取时显示 `BAT --`。

## 使用方法

打开已有文件：

```bash
./skyvim main.c
```

打开不存在的文件名即可开始编辑新文件：

```bash
./skyvim notes.txt
```

新文件在首次保存时才会实际创建，父目录需要提前存在。

### 编辑模式

| 模式 | 进入方式 | 光标 | 行为 |
| :--- | :--- | :--- | :--- |
| NORMAL | 启动程序或按 `Esc` | Block | 导航、保存、退出，不直接修改正文 |
| INSERT | 普通模式按 `i` | Bar | 输入、删除、换行及编辑文本 |
| COMMAND | 普通模式按 `:` | Bar（命令栏） | 输入命令，回车执行，Esc 取消 |

### 快捷键

| 按键 | 功能 | 适用模式 |
| :--- | :--- | :--- |
| `i` | 进入插入模式 | Normal |
| `Esc` | 返回普通模式或取消命令、前缀键 | 各模式 |
| `:` | 进入命令模式 | Normal |
| `Space` → `w` | 保存文件 | Normal |
| `Space` → `q` | 退出编辑器 | Normal |
| `Ctrl-H` | 显示操作帮助 | Normal / Insert |
| 方向键 | 移动光标 | Normal / Insert |
| `Page Up` / `Page Down` | 向上 / 向下翻页 | Normal / Insert |
| 鼠标左键 | 定位光标 | Normal / Insert |
| 鼠标滚轮 | 上下滚动 | Normal / Insert |
| `Backspace` / `Delete` | 向后 / 向前删除 | Insert |
| `Enter` / `Tab` | 换行 / 插入制表符 | Insert |
| `Tab` | 补全命令 | Command |
| `Backspace` | 删除命令末尾字符 | Command |
| `Enter` | 执行命令 | Command |

### 内置命令

| 命令 | 说明 |
| :--- | :--- |
| `:write` | 将缓冲区内容保存到磁盘 |
| `:quit` | 退出编辑器 |

例如，在普通模式输入 `:wr` 后按 Tab，即可补全为 `:write`；空命令下连续按 Tab，可在 `write` 和 `quit` 之间循环选择。补全不会直接执行命令，仍需按 Enter 确认。

> **注意：** 当前 `:quit` 和 `Space q` 会直接退出，尚未实现未保存内容的退出保护，请先保存重要修改。`Ctrl-S`、`Ctrl-C` 已不再作为保存或退出快捷键。

## 系统架构

SkyVim 目前采用**单文件、逻辑模块化、单线程事件循环**架构。各功能以独立函数组织在同一个 C 源文件中，便于阅读、调试和学习；暂未拆分为多个独立编译单元。

```mermaid
flowchart TD
    A[终端键盘 / 鼠标输入] --> B[输入读取与协议解析]
    B --> C[模态编辑与命令分派]
    C --> D[文本缓冲区与光标]
    C --> E[文件读写模块]
    E <--> D
    D --> F[UTF-8 字符与列宽处理]
    D --> G[Tree-sitter 语法解析]
    F --> H[终端渲染模块]
    G --> H
    D --> H
    I[系统状态: 电量 / 时间 / 编码] --> H
    J[窗口尺寸检测与帧调度] --> H
    H --> K[ANSI 输出缓冲区]
    K --> L[终端模拟器]
```

### 逻辑模块

| 模块 | 职责 | 代表函数 |
| :--- | :--- | :--- |
| Terminal | Raw Mode、备用屏幕、鼠标协议、窗口大小与终端恢复 | `enableRawMode()`、`disableRawMode()`、`editorUpdateWindowSize()` |
| Input | 输入缓冲、ESC/CSI/SGR 解析、Unicode 按键、模式分派 | `editorReadKey()`、`editorReadTerminalKey()`、`editorProcessKeypress()` |
| UTF-8 | 字节解码、编码、宽度计算与编辑单元划分 | `utf8Decode()`、`utf8Encode()`、`utf8Width()`、`utf8Unit()` |
| Buffer | 行数组、字符插删、拆分及合并、渲染缓存 | `editorInsertRow()`、`editorUpdateRow()`、`editorInsertNewline()` |
| File | 文件加载、新建、临时文件安全保存 | `editorOpen()`、`editorNewFilePath()`、`editorSave()` |
| Syntax | C Grammar、Query、高亮分类及字节范围映射 | `editorInitTreeSitter()`、`editorUpdateSyntax()`、`editorSyntaxPaint()` |
| Command | 命令缓冲区、执行、Tab 补全 | `editorExecuteCommand()`、`editorCompleteCommand()` |
| Render | Mocha 配色、滚动区域、局部刷新、光标和状态栏 | `editorDrawRow()`、`editorDrawScroll()`、`editorRefreshScreen()` |
| System Status | 电量、时间和缓冲区编码分类 | `editorBatteryPercent()`、`editorUpdateSystemStatus()`、`editorEncodingName()` |

### 核心数据结构

| 结构体 | 设计用途 |
| :--- | :--- |
| `editorConfig` | 全局编辑器状态：行数组、光标、视图偏移、文件属性、编辑模式、命令缓冲区与系统状态缓存 |
| `erow` | 单行文本：原始字节 `chars`、渲染缓存 `render`、高亮数组 `hl`、行尾换行类型与编码分类 |
| `abuf` | 终端输出缓冲区：数据指针、已使用长度及容量，减少重复内存分配和写入调用 |

光标的三个位置变量相互独立：`cx` 为原始行中的字节偏移，`cy` 为文件行号，`rx` 为终端显示列位置。这是支持中文宽字符、Tab 对齐和 Tree-sitter 字节范围映射的基础。

### 主事件循环

```mermaid
flowchart TD
    A[初始化终端与 UTF-8 locale] --> B[打开文件并初始化语法高亮]
    B --> C[首次绘制]
    C --> D[poll 等待输入或刷新期限]
    D --> E[检测窗口尺寸]
    E --> F[批量读取及处理输入事件]
    F --> G{达到刷新期限?}
    G -- 否 --> D
    G -- 是 --> H[更新必要的语法与状态缓存]
    H --> I{画面发生变化?}
    I -- 否 --> D
    I -- 是 --> J[局部或完整绘制并提交输出]
    J --> D
```

## 实现特点

### UTF-8 与原始文本分离

原始字节、显示宽度和高亮信息分别管理。编辑、保存使用原始文本，而绘制时根据字符宽度处理 Tab、中文宽字符和窗口边界。非法 UTF-8 字节采用安全的替代显示，不主动转码原文件。

状态栏可以区分 `ASCII`、`UTF-8`、`UTF-8 BOM` 和 `Invalid UTF-8`；ASCII 是 UTF-8 的兼容子集，这些标签反映缓冲区字节特征，而不是对任意编码的自动识别。

### Tree-sitter 语法高亮

使用 Tree-sitter C API 与内置 Query 查询规则，识别关键字、类型、函数、注释、字符串、数字、运算符、宏及结构体成员等语法成分，并映射到 Mocha 真彩色。

当前在文本发生变化时重新解析全文，滚动及光标移动复用高亮缓存。超过 4 MiB 的文本暂停高亮，以限制全文解析成本；其他文件仍可普通编辑。

### 文件保存

将原始文本写入目标目录内的临时文件，在写入及 `fsync()` 成功后替换已有文件；首次保存新文件时避免覆盖其他程序已经创建的同名文件。保存时保留原始 Tab、LF/CRLF 及末尾换行信息，并尽可能保留已有文件的所有者、所属组和权限位。语法高亮与主题控制序列不会写入正文。

### 按需绘制与滚动优化

- `poll()` 与单调时钟驱动事件循环，避免空闲忙等；
- 批量合并输入事件，约 60 FPS 的刷新上限（16 ms 帧间隔）；
- 利用终端滚动区域复用已有画面，仅补绘新露出的行；
- 复用输出缓冲区，支持同步输出协议以减少闪烁；
- 时钟精确到秒、电量每 30 秒查询一次，状态变化时只更新必要区域。

## 当前限制

SkyVim 仍是开发中的原型。目前需要注意：

- 只支持单文件、单缓冲区编辑，尚无多窗口与分屏功能；
- 只支持 C 语言语法高亮，尚未实现增量解析；
- 普通模式尚未实现 `hjkl`、`dd`、`yy`、`p` 等常见 Vim 命令；
- 中文支持覆盖常规 UTF-8 编辑，但尚非完整 Unicode 字素簇分割，复杂 Emoji 的宽度或删除行为可能不一致；
- 不自动检测或转换 GBK、UTF-16 等其他编码；
- 滚动仍以终端字符行为单位，不是真正的像素级滚动；
- 保存时拒绝多硬链接文件，不保证保留 ACL、扩展属性或防止外部程序并发修改导致的覆盖；
- 退出前尚无未保存内容确认；
- macOS 实机、真实 Tree-sitter Grammar 链接及不同终端兼容性仍需进一步验证。

## 未来开发计划

以下为拟议路线图，不代表这些功能已经实现，也不承诺具体发布时间。

### 第一阶段：完善核心编辑能力

- [ ] 未保存内容退出确认、安全强制退出与自动备份
- [ ] Vim 风格 `hjkl` 导航、单词移动与行首行尾跳转
- [ ] `a`、`o`、`x`、`dd`、`yy`、`p` 等编辑命令
- [ ] 撤销与重做（Undo / Redo）
- [ ] 搜索、替换、跳转至指定行
- [ ] Visual 模式与鼠标拖拽选中
- [ ] 行号、相对行号、自动缩进及括号匹配

### 第二阶段：增强语法解析与代码编辑

- [ ] 使用 `TSInputEdit`、`ts_tree_edit()` 实现 Tree-sitter 增量解析
- [ ] 支持 C++、Python、Shell、Rust、JSON、Emacs Lisp 等更多语言
- [ ] 动态加载 Grammar 及外部高亮 Query
- [ ] 基于语法树的结构化导航、文本对象与代码折叠
- [ ] 完善 Unicode 字素簇及复杂字符支持

### 第三阶段：可配置化与工程化

- [ ] 多文件缓冲区、标签页及窗口分屏
- [ ] 命令历史、参数补全、自定义快捷键与 Leader Key
- [ ] 配置文件与多主题切换
- [ ] 将单文件源码按逻辑模块拆分为独立的 `.c` / `.h` 文件
- [ ] Makefile、自动化测试、CI 与 macOS/Linux 兼容性验证
- [ ] 优化大文件文本缓冲区和渲染性能

### 长期探索

- [ ] LSP 语言服务器协议：诊断、代码补全、跳转定义及悬浮文档
- [ ] Git 状态集成、文件浏览器与项目管理
- [ ] 探索可扩展的脚本或插件接口
- [ ] 在保留 TUI 的前提下，探索可选的 GPU GUI 后端与像素级滚动

SkyVim 的长期方向是在保持 C 语言核心简洁、可阅读的基础上，逐步发展为兼具模态编辑、现代语法解析和代码编辑能力的轻量级编辑器，而不是简单复制 Vim 的全部功能。

## 参与贡献

欢迎通过 GitHub Issues 提交 Bug 报告和功能建议，也欢迎通过 Pull Request 参与改进。报告问题时，建议提供操作系统、终端名称与版本、编译方式、Tree-sitter 版本及复现步骤。

项目倾向于保持清晰的函数命名、4 空格缩进和中文注释。新增功能应尽量避免破坏原有编辑行为，并兼顾终端兼容性与 UTF-8 支持。

## 致谢

- [Vim](https://github.com/vim/vim) — 模态编辑思想。
- [Tree-sitter](https://github.com/tree-sitter/tree-sitter) — 语法解析与 Query 接口。
- [Tree-sitter C](https://github.com/tree-sitter/tree-sitter-c) — C 语言 Grammar。
- [Catppuccin](https://github.com/catppuccin/catppuccin) — Mocha 配色方案。
- [Kitty](https://github.com/kovidgoyal/kitty) — GPU 加速终端及相关终端协议。

## 许可证

项目许可证以仓库中正式发布的 `LICENSE` 文件为准。
