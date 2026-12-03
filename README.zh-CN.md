# SkyVim

**一个受 Vim 启发的终端编辑器，可编辑代码、Markdown 和二进制文件。**

[English](README.md) · 简体中文

SkyVim 使用 C11 编写，支持 macOS 和 Linux。它在同一个终端窗口里提供模态编辑、带大纲的 Markdown 实时渲染和单字节编辑。源码、笔记和二进制文件可以同时打开，通过标签栏切换。

![SkyVim 的 Markdown 渲染界面，展示彩色表格边框、同步大纲、提示块和语法高亮代码块](docs/screenshots/markdown.png)

## 主要功能

- **模态编辑。** 提供普通、插入和可视模式，支持各缓冲区独立撤销、即时搜索、鼠标选择和终端粘贴。界面采用 Catppuccin Mocha 配色，状态栏显示文件信息和系统可提供的 CPU、内存及电池状态。
- **Markdown 工作区。** 可切换源码和渲染视图、折叠标题、跳转链接和脚注，并勾选任务。大纲随正文同步，软换行让段落和表格单元格适应终端宽度。
- **代码高亮。** 使用 Tree-sitter 高亮 C、NASM 和 Markdown。C 和 NASM 还支持括号着色和缩进引导线。
- **十六进制编辑器。** 可查看和修改单字节，按十六进制字节序列或文本搜索，并在 ASCII 和 UTF-8 预览之间切换。较大的二进制文件使用分页存储。
- **文件处理。** 保存文本时保留 LF、CRLF 和原有的末尾换行状态。检测到外部修改后，自动重载没有未保存编辑的缓冲区，遇到冲突时给出提示。

## 构建与运行

需要 Git、GNU Make、C 编译器及 **Tree-sitter C 运行库和头文件**。默认语法库需要 Tree-sitter **0.25 或更新版本**。界面需要 UTF-8 locale，建议使用支持真彩色的终端。默认图标使用 [Nerd Font](https://www.nerdfonts.com/)。

| 平台 | 安装构建依赖 |
| --- | --- |
| macOS（Homebrew） | 先用 `xcode-select --install` 安装 Xcode Command Line Tools，再运行 `brew install tree-sitter pkgconf`。 |
| Arch Linux | `sudo pacman -S --needed base-devel git pkgconf tree-sitter` |
| Debian / Ubuntu | `sudo apt install build-essential git pkg-config libtree-sitter-dev` |

Debian 或 Ubuntu 用户可用 `pkg-config --modversion tree-sitter` 查看已安装的版本。如果发行版的软件包版本较旧，请从 [Tree-sitter 上游](https://github.com/tree-sitter/tree-sitter) 安装兼容的 C 运行库和头文件。

```sh
git clone https://github.com/JanSky520/skyvim.git
cd skyvim
make deps
make -j4
./svim README.md skyvim.c
```

`make deps` 将 C、NASM 和 Markdown 的已生成解析器源码下载到 `.deps/`。Markdown 仓库同时提供块级和行内解析器。依赖就绪后，`make` 可离线构建。如果你的三份语法库已经存放在 `grammars/` 下，可以直接运行 `make -j4 DEPS_DIR=grammars`。

安装后可以在任意目录使用 `svim` 打开文件。

```sh
make install
svim README.md
```

如果 `$HOME/.local/bin` 已在 `PATH` 中，`make install` 优先安装到这里。macOS 上还会检查 Homebrew 的 bin 目录是否在 `PATH` 中。其他情况下使用 `/usr/local/bin`，该目录可能需要管理员权限。也可以用 `make install PREFIX="$HOME/.local"` 指定用户安装目录，并按需把 `$HOME/.local/bin` 加入 `PATH`。卸载时运行 `make uninstall`，并沿用安装时指定的 `PREFIX` 或 `BINDIR`。

<details>
<summary>自定义构建与图标设置</summary>

- `make deps` 会保留已有的语法库检出。首次下载时，可用 `C_REF`、`NASM_REF`、`MD_REF` 指定分支或标签。Markdown 默认使用 `split_parser` 分支。
- 自定义运行库路径时，设置 `TS_CFLAGS` 和 `TS_LIBS`。若使用本地已生成源码，指定 `C_SRC`、`NASM_SRC`、`MD_SRC` 和 `MD_INLINE_SRC`。也可以用 `GRAMMAR_LIBS` 链接提供全部四个语法入口的预编译库。
- 若需关闭 Nerd Font 图标，先运行 `make clean`，再用下方参数构建。若字体图标占两列，可将对应的 `NERD_*_ICON_WIDTH` 宏设为 `2`。

```sh
make CPPFLAGS='-DNERD_FILE_ICONS=0 -DNERD_MARKDOWN_ICONS=0 -DNERD_STATUS_ICONS=0 -DNERD_BATTERY_ICONS=0'
```

运行 `make help` 查看构建目标。变更编译参数或语法库源码后，请清理并重新构建。

</details>

## 编辑与导航

在命令行传入多个文件即可同时打开，点击标签切换缓冲区。用 `:edit "带空格的路径.md"` 打开其他文件，或在第一次保存时创建新文件。直接运行 `svim` 会打开空工作区。

| 按键 | 操作 |
| --- | --- |
| `h` `j` `k` `l` 或方向键 | 移动光标。 |
| `i` / `a` / `o` | 在光标处插入、从光标后开始插入，或在下方新建一行。 |
| `Esc` | 返回普通模式或取消当前输入提示。 |
| `v`，再按 `y` 或 `x` | 选择文本，然后复制，或删除并复制。 |
| `dd` / `x` / `u` | 删除当前行、删除当前字符或撤销一次编辑。 |
| `/`，再按 `n` 或 `N` | 输入时即时搜索。回车确认后，跳转到下一个或上一个匹配。 |
| `:` | 打开命令输入框，按 Tab 补全命令。 |
| `Space w` / `Space q` | 保存当前缓冲区或安全退出。 |

![Tree-sitter 高亮的 C 源码，展示括号着色和即时搜索结果](docs/screenshots/code.png)

按下 `Space` 或 `d` 后停顿约半秒，**Which-key** 会提示可用的后续按键。按 `Space k` 浏览快捷键，按 `Space c` 浏览命令。命令输入框也支持 `:write`、`:close` 和 `:quit`。带 `!` 的关闭及退出命令会丢弃未保存的编辑。

![NASM 源码及 Which-key 显示的空格前缀快捷键](docs/screenshots/which-key.png)

复制使用 macOS 上的 `pbcopy`，或 Linux 上可用的 `wl-copy`、`xclip`、`xsel`。在插入模式下，使用终端的粘贴快捷键。

## Markdown 工作区

打开 `.md`、`.markdown`、`.mdown` 或 `.mkd` 文件。渲染视图、软换行和大纲默认开启。终端达到 72 列时显示大纲。

| 按键或命令 | 操作 |
| --- | --- |
| `s` | 切换源码和渲染视图。 |
| `Tab` | 折叠或展开标题，或跳到下一个表格单元格。 |
| `Ctrl+g` | 在正文和大纲之间切换焦点。在大纲中用 `j` / `k` 选择标题，Tab 切换折叠，回车跳转，Esc 返回正文。 |
| `Space Space` | 切换当前行的任务勾选状态。 |
| `Enter` / `:back` / `:footback` | 跳转到光标处的链接或脚注，从链接跳转返回，或从脚注返回。 |
| `:outline` / `:wrap` / `:nowrap` | 切换大纲或控制仅影响显示的软换行。 |
| `:tablefmt` / `:mdstats` / `:linkcheck` | 整理当前表格源码、查看文档统计或检查光标处的链接。 |

在渲染视图中进入插入模式时，当前编辑行会显示源码，其余行保持渲染。界面支持表格、围栏代码块、提示块、任务列表、链接和脚注。常见 LaTeX 表达式如 `$a^2+b^2=c^2$` 可近似显示为 Unicode 公式，原始 Markdown 会保留。

表格内较长的内容会在各自的单元格内换行，列边框保持对齐。窗口太窄而无法容纳所有列时，可横向滚动。围栏代码块和 `:nowrap` 模式下的表格同样支持横向滚动。

### 图片预览

在 Markdown 渲染视图中，Kitty、Ghostty 等支持 [Kitty 图形协议探测](https://sw.kovidgoyal.net/kitty/graphics-protocol/) 的终端会在图片说明下方显示本地图片。每行写一张图片，例如 `![示意图](assets/diagram.png)`。也支持引用式图片链接，相对路径以 Markdown 文件所在目录为准。

默认构建支持 PNG。需要 JPEG 时，安装 libjpeg 开发包，确认 `pkg-config --exists libjpeg` 成功后运行 `make clean && make`。单张图片的文件大小上限为 4 MiB，像素总数上限为 16,777,216。远程图片、无法读取的文件以及不支持图形的终端会显示文字说明。运行 `SKYVIM_IMAGES=0 svim` 可关闭图片预览。

## 十六进制编辑器

用 `svim packet.bin` 打开二进制文件，或对当前缓冲区执行 `:hex`。文件内容和大小符合文本模式要求时，可用 `:text` 切回文本视图。

![HEX 编辑器显示字节地址、匹配字节高亮和 UTF-8 预览](docs/screenshots/hex.png)

| 按键 | 操作 |
| --- | --- |
| `h` `j` `k` `l` 或方向键 | 在字节或行之间移动。 |
| `i`，再输入两位十六进制数字 | 修改当前字节。Backspace 清除尚未配对的第一位数字，Esc 退出字节编辑。 |
| `x` / `u` | 在 HEX 浏览模式下删除一个字节，或撤销一次字节编辑。 |
| `/de ad be ef` | 搜索十六进制字节序列，按回车确认。 |
| `//channel` | 按文本字节搜索，按回车确认。 |
| `n` / `N` | 跳到下一个或上一个匹配。 |
| `s` | 在 ASCII 和 UTF-8 预览之间切换。 |

## 支持范围与许可证

SkyVim 实现了自己的 Vim 风格命令和按键。语言专用的高亮覆盖 C（`.c`、`.h`）、NASM（`.asm`、`.nasm`、`.inc`）和 Markdown。默认情况下，超过 4 MiB 时暂停 Tree-sitter 解析，达到 16 MiB 的二进制文件使用分页存储。

SkyVim 使用 [MIT 许可证](LICENSE)。项目使用 [Tree-sitter](https://github.com/tree-sitter/tree-sitter) 及其 [C](https://github.com/tree-sitter/tree-sitter-c)、[NASM](https://github.com/naclsn/tree-sitter-nasm) 和 [Markdown](https://github.com/tree-sitter-grammars/tree-sitter-markdown) 语法库，配色灵感来自 [Catppuccin Mocha](https://github.com/catppuccin/catppuccin)。
