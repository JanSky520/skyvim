# SkyVim

**一个使用 C17 编写、受 Vim 启发的轻量级终端文本与十六进制编辑器。**

[English](README.md) · [简体中文](README.zh-CN.md)

![Language](https://img.shields.io/badge/language-C17-89b4fa?style=flat-square)
![Platforms](https://img.shields.io/badge/platform-macOS%20%7C%20Linux-a6e3a1?style=flat-square)
![Syntax](https://img.shields.io/badge/syntax-Tree--sitter-cba6f7?style=flat-square)
![Theme](https://img.shields.io/badge/theme-Catppuccin%20Mocha-fab387?style=flat-square)

SkyVim 将模态文本编辑、字节级二进制编辑和 Tree-sitter 语法高亮集成于一个单文件 C 程序中。项目直接使用 POSIX 终端接口与 ANSI/VT 控制序列，不依赖 ncurses、GUI 框架或内嵌脚本运行时。

项目旨在构建一个小巧、响应迅速的日常编程与底层开发工具，尤其适合 C 语言和 NASM 汇编开发，而非完整复刻 Vim。

## 主要功能

- **模态编辑：** NORMAL、INSERT、VISUAL、COMMAND、SEARCH 模式，支持 UTF-8 文本编辑、鼠标导航与字符级选区。
- **内置 HEX 编辑器：** 自动检测二进制文件，支持字节覆盖、追加、删除、十六进制与 UTF-8 字节搜索，以及 ASCII/UTF-8 预览切换。
- **多 Buffer：** 鼠标操作标签栏，各缓冲区独立保存光标和搜索状态，防止误关闭未保存文件。
- **Tree-sitter：** C/NASM 增量解析、视口语法高亮、彩虹括号及当前作用域的彩虹虚线缩进动画。
- **智能编辑：** 括号与引号自动配对、缩进继承、C 代码块展开，以及 INSERT 模式下成对删除括号。
- **Which-key：** 为已注册的两键组合提供后续按键提示，包括 `Space w`、`Space q`、`dd`。
- **文件安全：** 对支持的普通文件采用原子替换保存，检测外部修改，自动刷新未修改的缓冲区。
- **终端界面：** Catppuccin Mocha 真彩色、Nerd Fonts 图标、固定标签栏及 CPU、RAM、电量、功耗和本地时间状态栏。
- **性能优化：** 单线程事件循环、稀疏文本索引、增量字节统计、行级差异渲染及原生文件变化监听。

## 快速开始

### 环境要求

- macOS 或 Linux，支持 POSIX 接口的终端与可用的 UTF-8 locale。
- 支持 C17 的 Clang 或 GCC、GNU Make、Git、`pkg-config`（或 `pkgconf`）。
- Tree-sitter 运行时 **0.25.0 或更新版本**（兼容 grammar ABI 15）。
- 支持真彩色的终端，例如 [Kitty](https://github.com/kovidgoyal/kitty)。推荐使用 [Nerd Fonts](https://www.nerdfonts.com/) Mono 字体显示图标，但它不是编译依赖。

### macOS

如尚未安装命令行开发工具，先安装，再通过 Homebrew 安装运行时：

```sh
xcode-select --install
brew install tree-sitter pkgconf
```

Makefile 会自动链接 IOKit 和 CoreFoundation 系统框架。

### Linux

Arch Linux：

```sh
sudo pacman -S --needed clang make git pkgconf tree-sitter
```

Debian / Ubuntu：

```sh
sudo apt update
sudo apt install clang make git pkg-config libtree-sitter-dev
```

检查开发库及其 pkg-config 元数据是否可用：

```sh
pkg-config --atleast-version=0.25.0 tree-sitter && pkg-config --modversion tree-sitter
```

部分发行版的 Tree-sitter 软件包可能版本较旧，或需要额外安装开发包。如果版本不足，可从上游源码构建兼容的运行时。项目的 Linux CI 配置使用 v0.25.10：

```sh
git clone --depth 1 --branch v0.25.10 https://github.com/tree-sitter/tree-sitter.git
make -C tree-sitter -j4
sudo make -C tree-sitter install PREFIX=/usr/local
sudo ldconfig
pkg-config --modversion tree-sitter
```

请在 SkyVim 源码目录之外执行运行时安装命令。如果 pkg-config 无法发现已安装的库，请检查 `PKG_CONFIG_PATH`。

### 编译与运行

下载或克隆本仓库，进入包含 `skyvim.c` 和 `Makefile` 的目录，然后执行：

```sh
make -j8
./skyvim main.c boot.asm boot.bin
```

首次编译会将生成好的 C grammar（v0.24.1）和 NASM grammar（默认 `main` 分支）下载至 `grammars/`。后续编译直接复用本地解析器。语法高亮无须安装 Tree-sitter CLI、Node.js 或 NASM 汇编器。首次下载 grammar 需要网络连接。

```sh
./skyvim                  # 空工作区，使用 :edit 打开文件
./skyvim new.c            # 新建缓冲区，保存时才创建磁盘文件
./skyvim main.c boot.bin  # 同时打开多个文件，独立使用文本/HEX 视图
```

可选：安装到用户自己的可执行文件目录：

```sh
mkdir -p "$HOME/.local/bin"
install -m 755 skyvim "$HOME/.local/bin/skyvim"
```

如有需要，将 `~/.local/bin` 加入 Shell 的 PATH。

| 构建命令 | 用途 |
| --- | --- |
| `make -j8` | 并行编译 |
| `make CC=gcc` | 使用 GCC 替代默认的 Clang |
| `make clean` | 清理编译产物，保留已下载的 grammar |
| `make distclean` | 同时删除已下载的 grammar 目录 |

## 编辑指南

### 文本模式

| 按键 | 功能 |
| --- | --- |
| 方向键、Page Up/Down | 光标移动、翻页 |
| 鼠标点击 / 滚轮 | 光标定位 / 滚动 |
| `i` / `a` | 在当前字符之前 / 之后进入 INSERT |
| `o` | 在下方新建缩进行并进入 INSERT |
| `Esc` | 返回 NORMAL 或取消当前输入 |
| `x` | 删除当前字符并复制到系统剪贴板 |
| `dd` | 删除当前行并复制至剪贴板，附带 LF 换行 |
| `v` | 进入字符级 VISUAL 选区 |
| VISUAL `y` / `x` | 复制选区 / 复制并删除选区 |
| `/` | 实时字面文本搜索 |
| `n` / `N` | 下一个 / 上一个匹配 |
| `:` | 进入命令输入 |
| `Space w` / `Space q` | 保存当前缓冲区 / 安全退出 |

INSERT 模式下正常输入文字，Enter 继承缩进，Tab 插入制表符，Backspace/Delete 删除文本。删除已匹配的 `()`、`[]` 或 `{}` 中任意一半时，会同时删除另一半，保留括号内部文本。成对删除仅在 INSERT 模式生效，结合语法信息与词法回退实现；能够识别的 C/NASM 注释、字符串中的括号不会触发配对删除。Bracketed paste（括号粘贴）直接插入文本，不触发自动配对及智能缩进。原有尾随空格及 LF/CRLF 换行格式不会被自动清除。

### Which-key 与多 Buffer

按 `Space` 查看 `w`、`q` 提示；在文本 NORMAL 模式按 `d` 查看 `dd` 的后续按键。提示窗口约占终端高度的五分之一。按下未绑定的后续按键只会取消前缀，不会执行无关的编辑命令；Esc 可关闭提示。

鼠标点击标签切换 Buffer。点击 `×` 安全关闭未修改的缓冲区；桃色 `●` 表示存在未保存修改，并防止误关闭。标签超出显示范围时，可通过标签栏两侧箭头或滚轮浏览。鼠标拖动正文进入 VISUAL 选区，松开后保留选区。关闭最后一个标签返回空工作区。

### 命令系统

在 NORMAL 或 HEX 导航模式输入命令，按 Enter 执行。Tab 可补全已支持的命令名，不提供文件路径补全。

| 命令 | 功能 |
| --- | --- |
| `:edit main.c` | 打开、新建或激活缓冲区 |
| `:edit "my file.c"` | 打开含空格的路径，也支持 `~/` |
| `:write` | 保存当前缓冲区 |
| `:close` | 安全关闭当前未修改的缓冲区 |
| `:close!` | 放弃当前缓冲区的修改并关闭 |
| `:quit` | 所有缓冲区均无未保存修改时退出 |
| `:quit!` | 放弃所有未保存修改并退出 |
| `:hex` | 切换当前文件至 HEX 视图 |
| `:text` | 字节内容符合文本要求时返回文本模式 |

相对路径以程序的当前工作目录为基准。尚未实现 `:w`、`:q` 等 Vim 别名、分屏或 `:writeall`。

### HEX 模式

常见二进制扩展名、NUL 字节、无效 UTF-8 及某些控制字节会触发 HEX 检测。该检测属于启发式判断；可以使用 `:hex` 手动查看文本文件的原始字节。

| 按键 | 功能 |
| --- | --- |
| 方向键 / Page Up/Down / 鼠标 | 字节导航与滚动 |
| `i` | 进入字节编辑状态 |
| `0`–`9`、`A`–`F`（也支持小写） | 输入两位十六进制数字覆盖或追加一个字节 |
| `Esc` | 退出字节编辑，取消未完成的半字节 |
| Backspace（编辑状态） | 取消未完成的半字节 |
| `x` / Delete（导航状态） | 删除当前字节 |
| `s`（导航状态） | 切换 ASCII / UTF-8 预览 |
| `/55 AA` | 搜索十六进制字节序列 |
| `//你好` | 搜索对应文本的 UTF-8 字节 |
| `n` / `N` | 下一个 / 上一个匹配 |

固定标题栏显示字节列编号与当前预览模式。`--` 表示 EOF 追加位置，不是文件中真实存在的字节。默认 ASCII 预览；UTF-8 预览会解码可打印的多字节字符，同时保持字节列对齐。跨显示行的字符及不可打印字符使用占位点。各 Buffer 独立记录预览模式，外部文件自动刷新后仍保留。切换预览不会修改文件，HEX 导航及编辑始终以字节为单位。

### 系统剪贴板

| 操作 | 更新剪贴板 |
| --- | --- |
| NORMAL `x`、`dd` | 是 |
| VISUAL `y`、`x` | 是 |
| INSERT Backspace/Delete 及成对删除 | 否 |
| HEX 删除 | 否 |

macOS 使用 `pbcopy`；Linux 根据桌面环境使用 Wayland 的 `wl-copy` 或 X11 的 `xclip`/`xsel`（需要时安装对应工具）。复制到剪贴板的换行统一为 LF，不修改原文件格式。复制失败不会阻止主动删除，但会显示警告；VISUAL `y` 失败会保留选区。管道 I/O 与子进程等待共享 300 ms 超时预算（不包含进程启动本身及异常内核阻塞的严格时限）。SSH 远程会话不会自动共享本地桌面的剪贴板。

## 语法支持与界面

| 语言 | 文件扩展名 | 功能 |
| --- | --- | --- |
| C | `.c`、`.h` | 增量高亮、彩虹括号、智能缩进、活动代码块参考线 |
| NASM | `.asm`、`.nasm`、`.inc`（不区分大小写） | 指令、寄存器、标签高亮，彩虹括号，已识别的宏、重复块与结构体参考线 |
| 其他文本 | UTF-8 文本 | 基础编辑、配对、缩进与搜索 |

彩虹虚线缩进参考线只显示在光标所在的最内层已识别多行作用域。默认展开动画 220 ms，目标动画帧间隔 8 ms，普通帧间隔 16 ms。这些是调度目标，并非实测帧率。Tree-sitter 规范化解析输入上限为 4 MiB，超过限制后仍可进行普通文本编辑。

状态栏显示模式、光标位置、编码、缓冲区大小及系统资源信息。CPU、RAM、电量、功耗和时钟每秒采样；电池数据取决于硬件，无法获取的指标可能省略或显示为不可用。不包含 GPU 监控。

编译期配置项（默认值定义于 `skyvim.c`）：

| 宏 | 默认值 | 用途 |
| --- | --- | --- |
| `INDENT_GUIDES` | `1` | 启用活动作用域参考线 |
| `INDENT_ANIMATION_MS` | `220` | 动画时长，`0` 表示关闭动画 |
| `NERD_FILE_ICONS` | `1` | 标签栏文件图标 |
| `NERD_STATUS_ICONS` | `1` | 状态栏图标 |
| `NERD_BATTERY_ICONS` | `1` | 电池图标 |
| `NERD_FILE_ICON_WIDTH`、`NERD_STATUS_ICON_WIDTH`、`NERD_BATTERY_ICON_WIDTH` | `1` | 图标列宽，必要时设为 `2` |

例如，关闭 Nerd Fonts 图标：

```sh
make CPPFLAGS='-DNERD_FILE_ICONS=0 -DNERD_STATUS_ICONS=0 -DNERD_BATTERY_ICONS=0'
```

## 系统架构与性能

SkyVim 是单线程 C17 应用。主事件循环使用 `poll()` 协调输入、SIGWINCH、文件变化通知及定时任务。每个 Buffer 独立持有编辑数据及语法状态，共享的 Query 依次执行。目前没有内嵌终端、后台语法工作线程或 LSP 客户端。

```text
键鼠输入 / 信号 / 文件变化通知
                 |
            poll() 循环
                 |
      +----------+----------+
      |                     |
   文本 Buffer           HEX Buffer
      |                     |
 Tree-sitter 解析          字节搜索
      +----------+----------+
                 |
           行级差异渲染器
                 |
           ANSI/VT 终端输出
```

Performance v2 增量维护字节统计，建立稀疏 UTF-8 列索引和语法偏移索引，回收远离视口的高亮缓存，并避免发送未变化的终端行。C 标识符内部修改且 Tree-sitter 确认语法结构未变化时，可复用括号索引；其他编辑仍需重建。Linux 使用 inotify，macOS 使用 kqueue 进行尽力而为的文件监听，并以周期性元数据检查作为回退。无未保存修改的缓冲区可自动重载，存在未保存修改时保留内容并提示冲突。文件读取、保存及语法解析仍是同步操作。

部分开发阶段实测结果（Linux、Clang `-O2`、Tree-sitter 替代接口）：

| 测试负载 | v2 优化前 | v2 优化后 |
| --- | ---: | ---: |
| 20 万字节含 Tab 的长行，追加与列定位 300 次 | 374.831 ms | 1.316 ms |
| 20 万行缓冲区，追加字符与读取字节数 300 次 | 58.801 ms | 0.005 ms |
| 插入一个字符，120×24 终端输出量 | 1,850 字节 | 976 字节 |
| HEX 向右移动一个字节，120×24 终端输出量 | 33,465 字节 | 2,006 字节 |

上述数据来自已记录的开发测试报告，属于微基准与终端输出样例，不代表整个编辑器或真实语法解析器的加速倍数。详细方法与限制见 [PERFORMANCE-V2.md](PERFORMANCE-V2.md)。

## 测试与验证

使用真实 Tree-sitter 运行时与两种 grammar 完成构建后，可以执行以下测试（伪终端测试需要 Python 3）：

```sh
make test-syntax
make test-performance
make benchmark
python3 tests/smoke.py
python3 tests/buffers.py
python3 tests/which_key.py
python3 tests/auto_reload.py
python3 tests/hex_utf8.py
```

Linux 模拟剪贴板回归测试：

```sh
python3 tests/visual.py
python3 tests/delete_clipboard.py
```

项目附带的 [CI 工作流](.github/workflows/ci.yml) 面向 macOS 和 Ubuntu。已记录的 Linux 开发验证使用 Tree-sitter 替代接口通过了 239 项历史回归检查，以及部分 sanitizer 与性能测试。真实 C/NASM grammar 集成、macOS 构建与 Kitty 实机显示仍需进一步验证；存在 CI 配置并不表示 CI 已运行通过。

## 当前限制与开发方向

- 不追求完整 Vim 兼容，尚未实现 Undo/Redo、粘贴命令、分屏、LSP、插件系统或内嵌终端。
- 文件整体载入内存，超大磁盘镜像与大型文本文件可能耗尽内存，内存申请失败恢复机制尚不完善。编辑重要二进制文件前应做好备份。
- 语法解析存在固定大小限制；不完整或复杂语法可能影响智能配对。文本模式尚不提供非 UTF-8 编码转换。
- 文件监听及原子保存能够减少误覆盖，但无法完全消除与外部写入程序的竞争风险，且不提供自动冲突合并。
- NASM grammar 默认跟踪 `main` 分支；首次下载前可通过 `NASM_GRAMMAR_VERSION` 选择其他分支或标签。

后续方向包括文件与内存安全、撤销与重做、进一步的增量语法索引、大文件存储及可选后台处理。内嵌终端是未来可考虑的功能，不属于当前版本。

## 参与贡献

欢迎提交 BUG 反馈和有针对性的改进。建议提供操作系统、终端、编译器、Tree-sitter 版本、复现步骤及最小样例文件。保持 C17/POSIX 技术路线，并验证相关文本、HEX 和多 Buffer 行为。主程序为 `skyvim.c`，构建配置为 `Makefile`，回归测试位于 `tests/`。

## 致谢

感谢 [Vim](https://www.vim.org/) 与 [Neovim](https://neovim.io/) 的编辑思想启发，以及 [Tree-sitter](https://github.com/tree-sitter/tree-sitter)、[tree-sitter-c](https://github.com/tree-sitter/tree-sitter-c)、[tree-sitter-nasm](https://github.com/naclsn/tree-sitter-nasm) 提供的解析技术。感谢 [Catppuccin](https://github.com/catppuccin/catppuccin)、Nerd Fonts 和 Kitty 带来的终端生态与视觉设计灵感。

## 许可证

当前提供的发布源码中尚未声明项目许可证。正式授权条款以仓库后续发布的 `LICENSE` 文件为准。第三方组件保留各自的许可证。
