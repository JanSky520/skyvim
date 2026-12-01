# SkyVim

[English](README.md) | **简体中文**

> 使用 C 语言编写的、受 Vim 启发的轻量级终端文本与十六进制编辑器。

![Language](https://img.shields.io/badge/language-C17-89b4fa?style=flat-square)
![Platforms](https://img.shields.io/badge/platform-macOS%20%7C%20Linux-a6e3a1?style=flat-square)
![Syntax](https://img.shields.io/badge/syntax-Tree--sitter-cba6f7?style=flat-square)
![Theme](https://img.shields.io/badge/theme-Catppuccin%20Mocha-f5c2e7?style=flat-square)

SkyVim 将模态文本编辑、UTF-8 支持、Tree-sitter 语法高亮与二进制编辑集成在一个终端程序中。核心采用 C17，通过 POSIX `termios` 和 ANSI/VT 控制序列直接完成输入处理与界面绘制，无须 ncurses 或 GUI 框架。源码采用 camelCase 函数命名、4 空格缩进和详细的逐行中文注释，也适合用于学习编辑器内部原理。

项目仍在持续开发中，借鉴 Vim 的模态编辑思想，但不以完整兼容 Vim 为目标。

## 目录

- [功能特性](#功能特性)
- [安装与编译](#安装与编译)
- [快速入门](#快速入门)
- [编辑模式与快捷键](#编辑模式与快捷键)
- [内置命令](#内置命令)
- [文本编辑与搜索](#文本编辑与搜索)
- [十六进制编辑器](#十六进制编辑器)
- [状态栏与外观](#状态栏与外观)
- [系统架构与文件安全](#系统架构与文件安全)
- [开发与测试](#开发与测试)
- [当前限制与开发计划](#当前限制与开发计划)
- [贡献与致谢](#贡献与致谢)

## 功能特性

| 模块 | 已实现功能 |
| --- | --- |
| 模态编辑 | NORMAL、INSERT、COMMAND、SEARCH，以及 HEX 导航、编辑和搜索 |
| 文本编辑 | UTF-8 输入与显示、插入与追加、单字符删除、换行、行合并、Tab、翻页 |
| 代码编辑 | Tree-sitter C 语言高亮（`.c`、`.h`）、增量语法树复用、六色彩虹括号、括号与引号自动配对 |
| 文本搜索 | 实时字面搜索、区分大小写、匹配高亮、全文循环跳转 |
| 二进制编辑 | 自动识别二进制文件、原始字节查看、覆盖、追加、删除、文本与 HEX 视图切换 |
| 二进制搜索 | `/` 搜索十六进制字节、`//` 搜索 UTF-8 文本，支持跨显示行与重叠匹配 |
| HEX 界面 | 固定 ADDRESS / 列编号 / ASCII 标题，当前列与行高亮，HEX 和 ASCII 同步选择 |
| 文件管理 | 打开与新建文件、原子保存、外部修改检测、文件元数据保留、未保存退出保护 |
| 界面 | Catppuccin Mocha 真彩色主题、模式光标切换、当前行背景高亮、终端尺寸自适应 |
| 状态栏 | Nerd Fonts 文件类型图标、新建/修改标识、位置、编码、实时大小、电量、功耗、动态时钟 |
| 输入与绘制 | 鼠标点击、滚轮、括号粘贴、批量输入、文本局部重绘、同步输出 |
| 平台 | macOS（IOKit/CoreFoundation）与 Linux（sysfs），共用 C17/POSIX 核心 |

### 界面预览

以下是终端布局的文字示意，并非实机截图。纯文本示例省略了 Nerd Fonts 图标及颜色。

```text
#include <stdio.h>

int main(void) {
    printf("Hello, SkyVim!\n");
    return 0;
}
~
 SEARCH  main.c                         4:5  ASCII  85 B  86%  5.42  15:02:08
 /printf
```

```text
ADDRESS   00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F |ASCII
00000000  48 65 6C 6C 6F 00 FF 01 02 03 04 05 06 07 08 09 |Hello...........|
00000010  55 AA --                                        |..              |

 HEX  sample.bin                     0x10/12  HEX  18 B  86%  5.42  15:02:08
```

## 安装与编译

### 环境要求

- macOS 或 Linux、POSIX 终端和可用的 UTF-8 locale。
- 支持 C17 的 Clang 或 GCC、GNU Make、Git，以及 `pkg-config` 或 `pkgconf`。
- Tree-sitter 核心库 **0.25.0 或更高版本**，兼容 Grammar ABI 15。
- 推荐使用支持真彩色的现代终端（例如 Kitty），图标建议使用 Nerd Fonts 3.x Mono 字体。

### macOS

如尚未安装命令行开发工具，先安装工具，再通过 Homebrew 安装依赖：

```sh
xcode-select --install
brew install tree-sitter pkgconf
```

### Linux

使用发行版包管理器安装编译器、GNU Make、Git、pkg-config 和 Tree-sitter 开发库。以 Debian/Ubuntu 为例：

```sh
sudo apt update
sudo apt install clang make git pkg-config libtree-sitter-dev
pkg-config --modversion tree-sitter
```

发行版软件仓库可能提供较旧的版本。如果低于 0.25.0，需要安装兼容的上游运行时。项目的 Linux CI 配置使用固定版本 v0.25.10：

```sh
git clone --depth 1 --branch v0.25.10 https://github.com/tree-sitter/tree-sitter.git
make -C tree-sitter -j2
sudo make -C tree-sitter install PREFIX=/usr/local
sudo ldconfig
pkg-config --modversion tree-sitter
```

请在 SkyVim 项目目录之外执行上述运行时安装命令。如果 pkg-config 找不到安装后的库，需要检查其搜索路径。

### 编译 SkyVim

下载或克隆 SkyVim 仓库，进入包含 `skyvim.c` 和 `Makefile` 的根目录：

```sh
make -j4
./skyvim main.c
```

首次执行 Makefile 会自动下载 `tree-sitter-c` **v0.24.1**，后续复用本地 Grammar。高亮 Query 已内置于源码，无须安装 Tree-sitter CLI。macOS 自动链接 IOKit 和 CoreFoundation，Linux 使用 sysfs。

| 编译命令 | 用途 |
| --- | --- |
| `make` | 生成 `skyvim` 可执行文件 |
| `make CC=gcc` | 指定 GCC 编译 |
| `make SOURCE=another.c` | 指定其他源码文件 |
| `make clean` | 删除可执行文件及编译对象，保留 Grammar |
| `make distclean` | 同时删除下载的 Grammar，下次重新下载 |

可选：安装到用户自己的 PATH 目录：

```sh
mkdir -p "$HOME/.local/bin"
install -m 755 skyvim "$HOME/.local/bin/skyvim"
```

如有需要，将 `~/.local/bin` 添加到 shell 的 PATH。无须全局安装。

### Nerd Fonts 字体（可选）

macOS 安装示例：

```sh
brew install --cask font-jetbrains-mono-nerd-font
```

在终端选择 `JetBrainsMono Nerd Font Mono`。Kitty 的 `kitty.conf` 配置如下：

```conf
font_family JetBrainsMono Nerd Font Mono
```

其他平台可参考 [Nerd Fonts](https://www.nerdfonts.com/)。也可以在编译时关闭图标，详见[状态栏与外观](#状态栏与外观)。

## 快速入门

SkyVim 启动时需要且只接受一个文件路径：

```sh
./skyvim main.c       # 打开已有源码
./skyvim notes.txt    # 打开或新建文本文件
./skyvim boot.bin     # 二进制文件，自动进入 HEX
./skyvim "my notes.txt"
```

文件不存在时将打开空缓冲区，父目录必须已经存在。首次成功保存时才实际创建文件。

**文本编辑：** 按 `i`，输入文本，按 `Esc`，再依次按 `Space` 和 `w` 保存。依次按 `Space` 和 `q` 安全退出。

**二进制编辑：** 打开 `boot.bin`，使用方向键定位，按 `i` 输入两位十六进制数字，按 `Esc` 后保存。对于普通文本，在 NORMAL 模式执行 `:hex` 查看原始字节，内容适合 UTF-8 文本编辑时可执行 `:text` 返回。

## 编辑模式与快捷键

快捷键区分大小写。`Space w` 表示先按空格、再按小写 `w`，并非同时按下。`Esc` 用于取消输入或返回导航状态。

| 模式 | 进入方式 | 用途 |
| --- | --- | --- |
| NORMAL | 打开文本 / Esc | 导航及快捷编辑 |
| INSERT | NORMAL 中按 `i` 或 `a` | 输入与编辑文本 |
| COMMAND | NORMAL 或 HEX 中按 `:` | 在底部输入命令 |
| SEARCH | NORMAL 中按 `/` | 实时文本搜索 |
| HEX | 打开二进制文件 / `:hex` | 原始字节导航 |
| HEX EDIT | HEX 中按 `i` | 覆盖或追加字节 |
| HEX SEARCH | HEX 中按 `/` | 实时二进制搜索 |

### NORMAL 普通模式

| 按键 | 功能 |
| --- | --- |
| `i` | 在当前字符前插入 |
| `a` | 在当前字符后插入，不跨越行尾 |
| `x` | 删除光标所在的单个字符/编辑单元，不会合并行 |
| `:` | 打开命令栏 |
| `/` | 开始实时文本搜索 |
| `n` / `N` | 下一个 / 上一个匹配，循环跳转 |
| `Space w` | 保存 |
| `Space q` | 安全退出，存在未保存修改时拒绝退出 |
| `Esc` | 取消待处理的前缀键 / 保持 NORMAL |
| 方向键 | 移动光标 |
| PageUp / PageDown | 向上 / 向下翻页 |
| 鼠标左键 | 定位光标 |
| 鼠标滚轮 | 滚动，光标保持在可见行内 |

### INSERT 插入模式

| 按键 | 功能 |
| --- | --- |
| 可打印字符 | 输入 UTF-8 文本 |
| Enter | 插入换行 |
| Tab | 插入制表符（显示宽度按 4 列制表位） |
| Backspace | 删除前一个编辑单元，可合并行 |
| Delete | 删除下一个编辑单元或换行符 |
| 方向键 | 移动光标 |
| PageUp / PageDown | 翻页 |
| 鼠标左键 / 滚轮 | 定位 / 滚动 |
| 终端粘贴 | 粘贴文本，不触发自动配对 |
| Esc | 返回 NORMAL |

### COMMAND 命令模式

| 按键 | 功能 |
| --- | --- |
| 可打印 ASCII | 输入命令名称 |
| Tab | 补全唯一匹配前缀或循环候选 |
| Backspace | 删除末尾字符 |
| Enter | 执行命令 |
| Esc | 取消命令 |

### SEARCH 与 HEX SEARCH 搜索模式

| 按键 | 功能 |
| --- | --- |
| 输入字符 / 粘贴 | 更新搜索词及实时高亮 |
| Backspace | 删除末尾完整 UTF-8 编辑单元 |
| Enter | 确认，保留高亮并返回导航 |
| Esc | 取消，恢复之前的查询与位置 |

确认后在 NORMAL 或 HEX 中按 `n`、`N` 跳转匹配结果。

### HEX 导航状态

| 按键 | 功能 |
| --- | --- |
| `i` | 进入 HEX EDIT |
| `x` / Delete | 删除当前字节，后续字节前移 |
| `:` | 打开命令栏 |
| `/` | 搜索十六进制字节；再输入一个 `/` 切换为文本搜索 |
| `n` / `N` | 下一个 / 上一个匹配 |
| `Space w` / `Space q` | 保存 / 安全退出 |
| 左 / 右方向键 | 移动一个字节 |
| 上 / 下方向键 | 移动一个显示行 |
| PageUp / PageDown | 按数据区高度翻页 |
| 鼠标左键 | 在 HEX 或 ASCII 区定位字节 |
| 鼠标滚轮 | 滚动数据区，保持选择位置可见 |
| Esc | 取消待处理输入 / 保持 HEX |

### HEX EDIT 编辑状态

| 按键 | 功能 |
| --- | --- |
| `0–9`、`A–F`、`a–f` | 输入十六进制数字，两位数字提交一个字节 |
| Backspace | 取消未提交的第一位数字 |
| Esc | 返回 HEX，取消未提交数字 |
| `:` | 取消未提交数字并打开命令栏 |
| 方向键、翻页、鼠标 | 导航，取消未提交数字 |

未列出的绑定尚未实现。`Ctrl+h`、`Ctrl+s`、`Ctrl+c`、HEX 的 `?`、`I`、`h/j/k/l`、`g/G` 及 HEX 导航中的 `a` 均没有绑定。Backspace 需要发送 DEL（`0x7F`），不再接受 BS（`0x08`）。底部消息栏不显示常驻快捷键帮助。

## 内置命令

在 NORMAL 或 HEX 中按 `:`，输入命令后按 Enter。

| 命令 | 功能 |
| --- | --- |
| `:write` | 保存当前文本或原始二进制字节 |
| `:quit` | 安全退出，拒绝丢弃未保存的修改 |
| `:quit!` | 放弃未保存修改并强制退出 |
| `:hex` | 不保存文件，切换至 HEX 视图 |
| `:text` | 字节内容符合 UTF-8 文本要求时返回文本视图 |

Tab 补全支持 `write`、`quit`、`hex`、`text`。例如输入 `:wr` 后按 Tab，再按 Enter 执行。`:quit!` 需要手动输入。命令不接受参数，也尚未实现 Vim 的 `:w`、`:q`、`:wq` 等简写。

## 文本编辑与搜索

SkyVim 将原始 UTF-8 字节与终端显示宽度分离，支持中文及基础组合字符编辑单元。保存未修改的内容时保留原始 Tab、LF/CRLF 及文件末尾是否有换行。新增换行使用文件首次出现的 LF/CRLF 格式，默认 LF。

### 语法高亮与自动配对

- Tree-sitter 高亮和六色彩虹括号目前适用于 `.c`、`.h` 文件。彩虹括号使用语法捕获识别真实括号，避免注释、字符串中的括号干扰正常嵌套。
- 解析器复用经过编辑的旧语法树；文本变化后仍会重新拼接源代码和构建高亮缓存。超过 4 MiB 语法处理限制时停用语法高亮。
- INSERT 中输入 `(`、`[`、`{`、`'`、`"` 自动补上另一半，光标停在中间。再次输入光标处已有的同类引号时跳过，转义引号不触发配对。
- 括号粘贴协议下禁用自动配对。右括号自动跳过、成对删除暂未实现。

### 实时文本搜索

在 NORMAL 输入 `/main` 即可搜索 `main`。可见的普通匹配使用黄色高亮，当前匹配使用桃色。Enter 确认，`n` / `N` 循环跳转，Esc 恢复旧搜索及光标。搜索为区分大小写的 UTF-8 字面匹配，仅在单行内匹配，暂不支持正则和跨行文本查询。搜索词最长 255 字节。

## 十六进制编辑器

### 打开与切换视图

常见二进制扩展名如 `.bin`、`.img`、`.iso`、`.rom`、`.elf`、`.exe`、`.com`、`.o`、`.so`、`.dylib`、`.wasm`、`.zip`、`.png`、`.pdf` 会自动进入 HEX。包含 NUL、非法 UTF-8 或不支持的控制字符的文件也会进入 HEX。这是启发式识别，并非文件格式解析。

`:hex` 将当前文本缓冲区转换为原始字节；`:text` 仅在字节内容和文本行长度符合文本编辑要求时成功。切换不会自动保存。

### 界面布局

- 第一行固定显示 `ADDRESS`、字节列编号 `00–0F` 和空间允许时的 `ASCII` 标题。
- 当前列编号、数据行及选中字节随键盘、鼠标、搜索跳转和滚动同步高亮。
- 宽窗口每行 16 字节，窄窗口自动调整为 8、4 或 1 字节；必要时隐藏地址和 ASCII 区。HEX 至少需要四行终端空间。
- 地址为从零开始的十六进制偏移，ASCII 区显示可打印 ASCII，其余字节显示为点。`--` 为文件末尾的追加位置，不是真实字节。
- 导航使用软件背景高亮表示完整两位数字，而不是终端方块光标；HEX EDIT 使用竖线光标。

### 编辑原始字节

1. 使用方向键或鼠标定位字节。
2. 按 `i`，输入两位十六进制数字，例如 `FF`。
3. 两位数字提交后覆盖当前位置并自动前进；位于 EOF 时追加新字节。只输入一位时仅预览，Esc 或 Backspace 取消。
4. 按 Esc 返回导航；按 `x` 或 Delete 删除当前字节（文件长度减少）。
5. 执行 `:write` 或 `Space w` 保存。

HEX 编辑按原始字节操作，保留 NUL 及任意字节值，并不理解或反汇编二进制文件结构。ASCII 区仅用于预览；暂不支持任意位置插入字节、直接在 ASCII 区输入或粘贴 HEX 数据。

### 二进制搜索

| 查询 | 含义 |
| --- | --- |
| `/55 AA` 或 `/55AA` | 精确匹配两个字节，十六进制数字不区分大小写 |
| `/00 FF 00` | 包含 NUL 与 FF 的字节序列 |
| `/7F 45 4C 46` | ELF 文件魔数 |
| `//Hello` | 字面 ASCII/UTF-8 字节 |
| `//你好` | 字面 UTF-8 中文字节 |
| `///path` | 以斜杠开头的字面文本 |

允许在完整字节之间加入空格，不允许在同一字节的高低四位之间加空格。非法或未完成的十六进制查询不产生匹配。文本查询区分大小写。

支持跨显示行和重叠匹配，HEX 与 ASCII 区同步高亮。Enter 确认后用 `n` / `N` 循环跳转，Esc 取消。查询总长不超过 255 字节，双斜杠搜索实际文本最长 254 字节。暂不支持通配符、正则或搜索替换。

**示例：安全查看引导扇区。** 打开 `boot.bin` 的备份副本，输入 `/55 AA` 搜索并确认，检查偏移地址。标准 512 字节 MBR 的引导签名位于 `0x1FE–0x1FF`，但文件其他位置也可能有同样字节，修改前应核实位置。编辑重要二进制文件之前请备份。

## 状态栏与外观

| 字段 | 含义 |
| --- | --- |
| 模式 | NORMAL、INSERT、COMMAND、SEARCH、HEX、HEX EDIT、HEX SEARCH |
| 文件图标与名称 | 根据扩展名或特殊文件名显示 Nerd Fonts 图标，未知类型使用通用图标 |
| 状态标记 | `[new]`、`[modified]` |
| 位置 | 文本：从 1 开始的行号/显示列；HEX：`0xOFFSET/LENGTH`，均为十六进制 |
| 编码 | ASCII、UTF-8、UTF-8 BOM、Invalid UTF-8 或 HEX |
| 文件大小 | 当前缓冲区大小，自动采用 B、KiB、MiB、GiB 等单位，包含未保存修改 |
| 电量 | 动态电池/充电图标及百分比 |
| 功耗 | 电池端功率（瓦特），不显示正负号与单位；放电红色、充电绿色，零值/未知灰色；`--` 表示不可用，方向未知时附 `?` |
| 时间 | 本地 `HH:MM:SS`，12 档轮廓时钟图标每小时切换 |

窗口变窄时按空间隐藏完整字段。电量和功耗每秒采样一次，硬件或系统数据实际更新频率可能更低。插电时的电池端功率不代表整机总功耗。正常电池接口不需要管理员权限。

内置 Catppuccin Mocha 主题：Base `#1e1e2e`、Surface0 `#313244`（当前行/标题背景）、Mauve `#cba6f7`、Blue `#89b4fa`、Green `#a6e3a1`、Red `#f38ba8`、Yellow `#f9e2af`、Peach `#fab387`。文件图标覆盖多种主流语言与文件格式；**支持图标不代表支持对应的语法高亮**。

编译期图标配置（默认启用）：

| 宏 | 用途 |
| --- | --- |
| `NERD_FILE_ICONS` | 文件类型图标 |
| `NERD_BATTERY_ICONS` | 电池图标 |
| `NERD_STATUS_ICONS` | 功耗和时钟图标 |
| `NERD_FILE_ICON_WIDTH` | 文件图标列宽（1 或 2） |
| `NERD_BATTERY_ICON_WIDTH` | 电池图标列宽（1 或 2） |
| `NERD_STATUS_ICON_WIDTH` | 功耗与时钟图标列宽（1 或 2） |

没有 Nerd Fonts 的终端可关闭图标：

```sh
make CPPFLAGS='-DNERD_FILE_ICONS=0 -DNERD_BATTERY_ICONS=0 -DNERD_STATUS_ICONS=0'
```

如字体图标占两列，可调整列宽：

```sh
make CPPFLAGS='-DNERD_BATTERY_ICON_WIDTH=2 -DNERD_FILE_ICON_WIDTH=2 -DNERD_STATUS_ICON_WIDTH=2'
```

## 系统架构与文件安全

```mermaid
flowchart TD
    A[终端输入 termios / poll] --> B[模式与输入分派]
    B --> C[UTF-8 文本行缓冲区]
    B --> D[原始字节缓冲区]
    C --> E[Tree-sitter 与彩虹括号]
    C --> F[文本搜索]
    D --> G[字节搜索]
    E --> H[ANSI 终端渲染]
    F --> H
    G --> H
    C --> I[共用安全保存函数]
    D --> I
    J[电池、时钟与缓冲区大小] --> H
    I --> K[磁盘普通文件]
```

文本模型区分字节偏移与显示列；HEX 使用带明确长度的原始字节缓冲区。二者共用安全保存逻辑：在目标目录内创建临时文件，写入并同步后原子发布；首次保存不会覆盖其他程序抢先创建的同名文件。通过文件快照检测外部修改，尝试保留所有者、权限、扩展属性和 ACL 数据。拒绝保存具有多个硬链接的文件，不支持目录、设备等特殊文件。原子发布前保存失败会保留内存中的修改；发布后目录同步问题可能产生警告。并发竞争窗口无法完全消除，请保留备份。

事件循环采用批量输入和约 16 ms 帧间隔，跳过空闲重复绘制并复用输出缓冲区。文本滚动使用局部重绘及终端滚动区域；HEX 按需重绘可见数据。退出时恢复备用屏幕、终端属性和主题，处理 SIGTERM/SIGINT/SIGHUP 等信号。SIGKILL 无法捕获。

## 开发与测试

```text
SkyVim/
├── skyvim.c                  # C17 编辑器核心
├── Makefile                  # 构建及固定 Grammar 下载
├── README.md                 # 默认英文文档
├── README.zh-CN.md           # 简体中文文档
├── HEX-README.md             # 可选保留的原 HEX 说明
├── .gitignore
├── .github/workflows/ci.yml  # macOS/Linux 构建测试矩阵
├── tests/smoke.py            # Python 3 伪终端回归测试
├── grammars/                # 首次编译下载
└── build/                   # 编译生成的目标文件
```

在项目根目录编译并运行已有测试：

```sh
make CC=clang CFLAGS='-std=c17 -O2 -Wall -Wextra -Wpedantic -Werror'
python3 tests/smoke.py
```

可选的内存安全检查构建：

```sh
make clean
make CC=clang CFLAGS='-std=c17 -O1 -g -Wall -Wextra -fsanitize=address,undefined' LDFLAGS='-fsanitize=address,undefined'
python3 tests/smoke.py
```

已有 GitHub Actions 工作流配置了 macOS 和 Ubuntu 环境、真实 Tree-sitter 依赖以及回归测试。配置存在不等于已经运行成功，请在仓库 Actions 页面查看实际结果。本 README 对应含 HEX 固定标题栏的源码版本，并不宣称本次重新通过了双平台测试。

## 当前限制与开发计划

当前限制：每个进程只编辑单文件/缓冲区；完整加载文件至内存，不适合数 GB 的大镜像；仅支持 C 语法高亮；Unicode 字素簇处理尚不完整；不自动转换 GBK、UTF-16 等编码；字面全文搜索在大文件上可能较慢；滚动以终端字符行为单位，而非像素级滚动。真实终端字体表现与双平台集成仍需持续验证。

拟议开发计划（尚未实现）：

- [ ] 文本与二进制编辑的撤销、重做
- [ ] VISUAL 选择、复制粘贴与整行操作
- [ ] HEX 地址跳转、ASCII 编辑、数据解析器、修改字节高亮
- [ ] 通配符搜索、搜索替换、清除搜索高亮命令
- [ ] 大文件分页或内存映射、校验值、文件比较
- [ ] 更多 Tree-sitter Grammar、自动缩进与 Unicode 改进
- [ ] 配置文件、自定义快捷键/主题、多缓冲区与分屏
- [ ] 可选 LSP、Git 集成、源码模块化与更多测试

## 贡献与致谢

欢迎提交 Bug 报告与 Pull Request。报告问题时建议提供操作系统、终端与字体、编译器、Tree-sitter 版本、复现步骤，以及预期和实际结果。修改应保持聚焦，尽量保留现有功能并增加回归测试。

感谢 [Vim](https://www.vim.org/)、[Tree-sitter](https://github.com/tree-sitter/tree-sitter)、[Tree-sitter C](https://github.com/tree-sitter/tree-sitter-c)、[Catppuccin](https://github.com/catppuccin/catppuccin)、[Nerd Fonts](https://www.nerdfonts.com/) 和 [Kitty](https://github.com/kovidgoyal/kitty) 提供的设计思想与技术支持。

### 许可证

项目许可证以仓库中正式发布的 `LICENSE` 文件（如有）为准。本说明不另行指定许可证。
