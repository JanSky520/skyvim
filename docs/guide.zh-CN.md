# SkyVim 使用指南

[项目 README](../README.zh-CN.md) · [English](guide.md)

- [编译与安装](#编译与安装)
- [编辑与导航](#编辑与导航)
- [管理文件](#管理文件)
- [编写 Markdown](#编写-markdown)
- [预览与编辑 HTML](#预览与编辑-html)
- [预览图片](#预览图片)
- [使用内置终端](#使用内置终端)
- [查看与编辑二进制文件](#查看与编辑二进制文件)

## 编译与安装

按 [README 的依赖表](../README.zh-CN.md#编译与安装)安装依赖，然后在 SkyVim 项目目录执行以下命令。

```sh
pkg-config --modversion tree-sitter
make deps
make check-deps
make -j4
./svim README.zh-CN.md
```

使用 UTF-8 locale 和支持真彩色的终端。安装 Nerd Font 后可显示默认图标。`make deps` 下载 C、NASM、HTML、CSS 和 Markdown 的解析器源码，之后可以离线编译。如果使用 `grammars/` 目录存放解析器，可用 `make deps DEPS_DIR=grammars` 补齐缺少的语法。 [Nerd Font](https://www.nerdfonts.com/)

### 安装到当前账户

`make install` 优先选择已在 `PATH` 中的 `$HOME/.local/bin`，macOS 上再检查 Homebrew 的 bin 目录，最后使用 `/usr/local/bin`。如需明确安装到当前账户，执行以下命令。

```sh
make install PREFIX="$HOME/.local"
export PATH="$HOME/.local/bin:$PATH"
svim README.zh-CN.md
```

将 PATH 那行加入 shell 启动文件，后续打开终端也能直接运行 `svim`。卸载时执行 `make uninstall`，并沿用安装时指定的 `PREFIX` 或 `BINDIR`。

### 使用较新的本地 Tree-sitter

部分发行版提供的 Tree-sitter 低于 0.25。如果版本检查显示当前包过旧，可以在 SkyVim 的同级目录编译兼容版本的静态库。 [Debian 软件包详情](https://packages.debian.org/trixie/libtree-sitter-dev) · [Tree-sitter 0.26.7](https://github.com/tree-sitter/tree-sitter/releases/tag/v0.26.7)

在 SkyVim 项目目录执行这些命令。之后在同一目录执行 `make` 或 `make install` 时，沿用导出的变量。

```sh
git clone --branch v0.26.7 --depth 1 https://github.com/tree-sitter/tree-sitter.git ../tree-sitter-0.26.7
make -C ../tree-sitter-0.26.7 -j4 libtree-sitter.a

export TS_CFLAGS=-I../tree-sitter-0.26.7/lib/include
export TS_LIBS=../tree-sitter-0.26.7/libtree-sitter.a
make deps
make -j4
```

### JPEG 和显示选项

| 选项 | 启用方法 |
| --- | --- |
| JPEG 预览 | 安装 libjpeg 开发包。macOS 用 `brew install jpeg-turbo`，Arch 用 `sudo pacman -S libjpeg-turbo`，Debian 或 Ubuntu 用 `sudo apt install libjpeg-dev`，Alpine 用 `apk add libjpeg-turbo-dev`。用 `pkg-config --exists libjpeg` 检查后执行 `make -j4`。 |
| 使用普通字符替代图标 | 用下方命令设置 `CPPFLAGS` 并重新编译。 |
| 图标占两个终端字符格 | 将相应的编译期宽度设为 2，例如 `-DNERD_FILE_ICON_WIDTH=2` 或 `-DNERD_MARKDOWN_ICON_WIDTH=2`。 |

```sh
make CPPFLAGS='-DNERD_FILE_ICONS=0 -DNERD_MARKDOWN_ICONS=0 -DNERD_STATUS_ICONS=0 -DNERD_BATTERY_ICONS=0'
```

如果解析器源码放在自定义位置，可设置 `DEPS_DIR`，或分别指定 `C_SRC`、`NASM_SRC`、`HTML_SRC`、`CSS_SRC`、`MD_SRC` 和 `MD_INLINE_SRC`。`GRAMMAR_LIBS` 可链接提供六个语法入口的预编译库。首次下载时，可用 `C_REF`、`NASM_REF`、`HTML_REF`、`CSS_REF` 和 `MD_REF` 指定分支或标签。HTML 和 CSS 默认使用 `v0.23.2`，Markdown 默认使用 `split_parser`。运行 `make help` 可查看构建目标和可配置参数。

## 编辑与导航

直接运行 `svim` 会进入空工作区。启动时传入多个文件路径，可在多个标签中打开它们。编辑器里可用 `:edit "带空格的文件名.md"` 打开文件。新缓冲区在首次保存时创建文件。

### 编辑文件

1. 用 `h`、`j`、`k`、`l`、方向键或鼠标移动光标。用 Page Up 和 Page Down 翻页。
2. 按 `i` 在光标处插入，按 `a` 从光标后插入，按 `o` 在下方新建一行。在插入模式使用终端自身的粘贴快捷键。
3. 按 `Esc` 回到普通模式。用 `x` 删除字符、`dd` 删除当前行、`u` 撤销。
4. 用 `:write` 或 `Space w` 保存。用 `:close` 关闭标签，用 `:quit` 或 `Space q` 退出。需要放弃未保存的修改时，用 `:close!` 或 `:quit!`。

按 `v` 后移动光标，也可以拖动鼠标选择文本。在可视模式按 `y` 复制，按 `x` 删除并复制。复制使用 macOS 的 `pbcopy`，或 Linux 上可用的 `wl-copy`、`xclip`、`xsel`。

保存时保留 LF、CRLF 和文件末尾是否有换行。文件在外部发生变化时，SkyVim 会重新载入无修改的缓冲区。有未保存的编辑时会提示冲突并保留本地修改。

### 搜索与快捷键帮助

- 按 `/` 输入搜索文字，匹配结果会随输入更新。上下文足够时，匹配会显示在正文中间附近。回车确认后，按 `n` 或 `N` 跳到下一个或上一个匹配。
- 按 `:` 打开命令输入框，按 Tab 补全，按 Esc 取消。
- 在普通模式按空格或 `d`，稍等片刻可查看 **Which-key** 的后续按键提示。用 `Space k` 或 `:help-keys` 查看快捷键，用 `Space c` 或 `:help-commands` 查看命令列表。按方向键或滚轮翻页，按 `q` 或 Esc 关闭帮助。

![NASM 源码及 Which-key 快捷键提示](screenshots/which-key.png)

Tree-sitter 语法高亮支持 C（`.c`、`.h`）、NASM（`.asm`、`.nasm`、`.inc`）、Markdown、HTML（`.html`、`.htm`）和 CSS（`.css`），包括 HTML 的 `<style>` 代码块。语法解析的默认上限为 4 MiB。

## 管理文件

在普通模式输入 `:files`，或依次按空格和 `e`。浮窗居中打开，左栏显示上级目录，中栏显示当前目录，右栏预览选中项。已打开文件时从该文件所在目录开始浏览，空工作区则从启动 `svim` 时的工作目录开始。

右栏可以预览目录内容、Markdown 和 HTML 渲染、带语法高亮的源码，以及本地 PNG 和 JPEG 图片。图片显示依赖 Kitty 图形协议，JPEG 需要启用编译支持。其他程序增删或重命名文件时，列表会自动刷新，并尽量保留当前选中项和正在输入的文件名。

| 按键 | 操作 |
| --- | --- |
| `j` / `k` 或 ↑ / ↓ | 移动选中项。也可以在中栏点击或滚动。 |
| `h` / `l` 或 ← / → | 返回上级目录或进入选中的目录。 |
| `g` / `G` | 选中第一项或最后一项。 |
| `Enter` | 进入目录，或在新标签页中打开文件。已打开的文件会切回原标签，并保留未保存的修改。 |
| `.` / `s` | 显示或隐藏隐藏项，或在渲染预览和源码之间切换。 |
| `a` / `r` | 创建空文件或重命名选中的文件。在底栏输入文件名，按 `Enter` 确认，按 `Esc` 取消。 |
| `Space` | 标记或取消标记当前目录中的文件，用于批量删除。 |
| `d` | 删除已标记的文件。没有标记时删除当前选中的文件。 |
| `u` | 撤销最近一次文件操作。 |
| `Esc` / `q` | 关闭文件管理器。 |

新建的文件会在列表中选中，按回车即可打开。重命名已打开的文件会同步更新标签和保存路径，并保留未保存的修改。待删除的文件中只要有一项已在缓冲区打开，底栏就会提示，整批文件都会保留在原处。

撤销可以恢复整批删除、改回原文件名，或移除新建后仍为空且已关闭的文件。恢复位置被占用时会提示。关闭并重新打开文件管理器后仍可使用撤销，记录保留到 `svim` 退出。删除的文件存放在原目录下的 `.skyvim-trash-*` 目录中，退出后可以手动取回。

## 编写 Markdown

打开 `.md`、`.markdown`、`.mdown` 或 `.mkd` 文件。默认启用渲染视图、软换行和大纲，终端宽度达到 72 列时显示大纲。进入插入模式时会显示当前行源码，其余内容继续渲染。

### 导航与整理

| 按键或命令 | 操作 |
| --- | --- |
| `s` / `:source` | 切换源码和渲染视图。 |
| `Tab` | 折叠或展开标题，或前往下一个表格单元格。 |
| `Ctrl+G` | 在普通模式或终端内按下，可在可见的正文、大纲和终端之间切换焦点。 |
| 大纲中的 `j` / `k`、`Tab`、回车、Esc | 选择标题、切换折叠、跳转到标题或返回正文。 |
| `Space Space` | 切换当前行的任务勾选状态。 |
| 回车 / `:follow` / `:footnote` | 跟随链接，或在脚注引用和定义之间跳转。 |
| `:back` / `:footback` | 从链接跳转或脚注跳转返回。 |
| `:outline` / `:wrap` / `:nowrap` | 切换大纲，或控制仅影响显示的软换行。 |
| `:tablefmt` / `:mdstats` / `:linkcheck` | 对齐当前表格源码、查看文档统计或检查光标处的链接。 |
| `:mdext` | 切换 Markdown 扩展渲染。 |

列表和引用的软换行续行会与内容对齐，表格文字会在对齐的列中折行。窗口很窄的表格、较长的代码行和关闭软换行的表格可以横向滚动。

### 格式化选中文本

在 Markdown 正文按 `v` 选中文字，然后使用下列快捷键。选区已有对应格式时，再按一次可取消。链接和脚注使用单行选区。

| 快捷键 | 格式 |
| --- | --- |
| `Space m b` | 粗体 |
| `Space m i` | 斜体 |
| `Space m s` | 删除线 |
| `Space m h` | 高亮 |
| `Space m c` | 行内代码 |
| `Space m l` | 链接。出现提示后输入链接地址。 |
| `Space m f` | 脚注。选中文字会成为文件末尾的脚注定义。 |
| `Space m e` | 行内公式 |

渲染支持围栏代码块、`> [!TIP]` 等提示块、任务、链接、脚注和 `$a^2+b^2=c^2$` 等常用数学表达式。部分公式会显示为近似的 Unicode 字符。扩展渲染还支持 `H~2~O`、`x^2^`、`:rocket:`、`++下划线++`、`<mark>高亮</mark>`、HTML 注释、折叠块和定义列表。这些显示效果会保留 Markdown 原文。

## 预览与编辑 HTML

运行 `svim index.html` 打开渲染视图。用方向键、`h`、`j`、`k`、`l` 或鼠标移动光标。将光标放在渲染文字上，按 `i` 展开并编辑对应的源码行。插入模式下移动光标时，上一行会恢复渲染。按 Esc 返回完整预览，或在普通模式用 `s` 或 `:source` 切换到完整源码。`:html-preview` 也可以切换视图。

![HTML 预览中展开当前行并高亮源码](screenshots/html.png)

预览会使用当前缓冲区，包括未保存的修改。样式可以写在行内、`<style>` 中，也可以通过 `<link rel="stylesheet" href="styles.css">` 引用相对路径的本地 CSS。常用选择器和样式可控制文字颜色、背景、强调、对齐、间距及 `display: none`。修改外部样式表后，重新进入预览即可读取新版样式。当前预览适合静态文本和块级排版，HTML 图片显示替代文字。超过 256 KiB 的 HTML 默认打开源码视图。

## 预览图片

使用 Kitty、Ghostty 或其他能够响应图形能力探测的终端。 [Kitty 图形协议](https://sw.kovidgoyal.net/kitty/graphics-protocol/)

- **直接打开文件。** 运行 `svim "diagram.png"` 或 `svim "photo.jpg"`。图片会适应正文区，用 `+` 和 `-` 缩放，超出视口时用方向键平移。缩放比例的 100% 表示适应视口。按 `s` 或用 `:source` 切换图片与 HEX 视图，也可以用 `:hex` 和 `:image` 直接选择视图。终端缺少图形支持时，文件会以 HEX 视图打开。
- **查看详情。** 窗口足够宽时默认打开右侧详情栏。按 `i` 或用 `:image-info` 切换显示。鼠标放在侧栏上可滚动，也可用 `Ctrl+G` 将焦点移到侧栏，再用方向键或翻页键查看。侧栏显示尺寸、文件大小、色彩，以及图片内可读取的 DPI 和 EXIF 信息。
- **在 Markdown 中插入图片。** 单独一行写 `![示意图](assets/diagram.png)`，也支持引用式链接。相对路径以 Markdown 文件所在目录为准。远程图片、无法读取的图片和终端缺少图形支持时会显示文字说明。
- 默认构建支持 PNG，JPEG 需要编译时启用 libjpeg。预览上限为 4 MiB 和 16,777,216 像素。用 `SKYVIM_IMAGES=0 svim diagram.png` 启动可禁用图形显示。

## 使用内置终端

1. 打开文档或代码，按 `Ctrl+/` 或输入 `:terminal`。终端出现在正文下方、状态栏上方，大纲保留在旁边。shell 从启动 `svim` 时的目录开始运行。
2. 正常执行 shell 命令。例如在包含 `hello.c` 的目录运行 `clang -Wall -Wextra hello.c -o hello`，再运行 `./hello`。
3. 点击窗格或按 `Ctrl+G` 切换焦点。将鼠标放在终端上用滚轮回看历史，在终端内输入时会回到底部。
4. 再按 `Ctrl+/` 可隐藏终端并保留会话。在 shell 中运行 `exit` 可结束会话。

启动新会话时，可用 `:terminal bash` 或 `:terminal zsh` 指定 shell。切换到另一种 shell 前先退出当前会话。滚动历史最多保留 2048 行，占用上限为 8 MiB。

## 查看与编辑二进制文件

运行 `svim packet.bin` 打开二进制文件，或在当前文件中执行 `:hex` 切换到 HEX 视图。内容可作为文本读取时，用 `:text` 切回文本视图。

| 按键或命令 | 操作 |
| --- | --- |
| `h` `j` `k` `l` 或方向键 | 在字节或行之间移动。 |
| `i`，再输入两位十六进制数字 | 替换字节。Backspace 清除尚未配对的第一位数字，Esc 退出字节编辑。 |
| `x` / `u` | 在 HEX 浏览模式删除一个字节或撤销一次编辑。 |
| `/de ad be ef` | 搜索十六进制字节序列，按回车确认。 |
| `//channel` | 搜索字符串对应的文本字节，按回车确认。 |
| `n` / `N` | 跳到下一个或上一个匹配。 |
| `s` | 切换 ASCII 和 UTF-8 预览。对于可显示预览的图片，切换图片与 HEX 视图。 |
| `:write` | 保存修改。 |

默认情况下，16 MiB 及以上的二进制文件使用分页存储。

![HEX 编辑器中的搜索高亮和 UTF-8 预览](screenshots/hex.png)

SkyVim 采用 [MIT 许可证](../LICENSE)，配色参考了 [Catppuccin Mocha](https://github.com/catppuccin/catppuccin)。
