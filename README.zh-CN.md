# SkyVim

[English](README.md) · 简体中文 · [使用指南](docs/guide.zh-CN.md)

SkyVim 是一个采用 Vim 风格操作的终端编辑器，可处理代码、Markdown、HTML、图片和二进制文件。项目使用单文件 C11 实现，支持 macOS 和 Linux。

![SkyVim 的 Markdown 渲染界面，展示同步大纲、表格、提示块和高亮代码块](docs/screenshots/markdown.png)

## 编译与安装

需要 Git、GNU Make、C 编译器，以及 Tree-sitter 的 C 运行库和头文件。默认语法库建议搭配 Tree-sitter 0.25 或更新版本。

| 平台 | 安装依赖 |
| --- | --- |
| macOS（Homebrew） | 先执行 `xcode-select --install`，再执行 `brew install tree-sitter pkgconf` |
| Arch Linux | `sudo pacman -S --needed base-devel git pkgconf tree-sitter` |
| Debian / Ubuntu | `sudo apt install build-essential git pkg-config libtree-sitter-dev` |
| Alpine Linux | `apk add build-base git pkgconf tree-sitter-dev` |

```sh
git clone https://github.com/JanSky520/skyvim.git
cd skyvim
make deps
make -j4
./svim README.zh-CN.md
```

执行 `make install` 安装 `svim` 命令。旧版发行版依赖、安装路径和可选 JPEG 支持见[编译指南](docs/guide.zh-CN.md#编译与安装)。

从旧版本升级时，编译前再执行一次 `make deps`，补齐 Makefile 等缺少的语法解析器。

## 基本用法

- 直接运行 `svim` 进入[启动页](docs/guide.zh-CN.md#编辑与导航)。按 `f` 浏览文件，`e` 打开或新建文件，`t` 打开终端，`?` 查看快捷键。
- 运行 `svim README.zh-CN.md skyvim.c` 同时打开两个文件。点击标签页切换，或用 `:edit <文件>` 打开其他文件。
- 在普通模式依次按空格和 `e`，或输入 `:files` 打开文件管理器。在右栏滚动可翻看预览，选中的文件保持不变。按回车打开文件。
- 用 `h`、`j`、`k`、`l` 或方向键移动光标。按 `i` 开始编辑，按 `Esc` 回到普通模式。
- 用 `/文字` 搜索、`:write` 保存、`:quit` 退出。按下空格稍等片刻，可查看 Which-key 提示。
- 打开 Markdown 或 HTML 文件进入渲染视图。按 `i` 编辑当前行源码，在普通模式按 `s` 切换渲染视图和完整源码。
- 用 `Ctrl+/` 或 `:terminal` 打开内置终端。在支持 Kitty 图形协议的终端中运行 `svim docs/screenshots/markdown.png`，可以用 `+` 和 `-` 缩放图片。

## 主要功能

- **模态编辑**支持多标签、可视选择、撤销、即时搜索、Which-key 和命令补全。
- **[Git 集成](docs/guide.zh-CN.md#git-改动标记)**在状态栏显示分支和当前文件新增、修改、删除的行数。行号旁的标记也会反映未保存的编辑。
- **[文件管理器](docs/guide.zh-CN.md#管理文件)**提供三栏浏览、可滚动的预览和单行文件信息栏，支持目录自动刷新、批量删除和撤销。
- **代码编辑**支持 C、NASM、Makefile、HTML、CSS 和 Markdown 的 Tree-sitter 语法高亮。C 和 NASM 还支持彩虹括号和带淡入动画的单色缩进线。
- **Markdown**支持实时渲染、同步大纲、标题折叠、表格软换行、任务列表、链接、脚注和格式化快捷键。
- **HTML 预览**支持行内样式、`<style>` 和本地样式表中的常用 CSS 文本与块级样式。
- **图片预览**支持直接打开或在 Markdown 中显示本地 PNG 和可选 JPEG。独立查看器提供缩放、平移和右侧详情栏。
- **内置终端**可在当前文档旁运行 bash、zsh 和 clang 等工具。
- **HEX 编辑器**支持修改字节、按字节序列或文本搜索、UTF-8 预览，以及大文件分页读取。

## 功能截图

![文件管理器中已标记两个文件，右栏预览 Markdown，底栏显示大小、权限和时间](docs/screenshots/files.png)

| HTML 预览与源码编辑 | 图片预览 |
| --- | --- |
| ![HTML 在插入模式下仅显示当前行带高亮的源码，其余行继续渲染](docs/screenshots/html.png) | ![风景图和右侧详情栏，显示尺寸、格式和文件信息](docs/screenshots/image.png) |

| 代码编辑 | 内置终端 |
| --- | --- |
| ![C 源码中的 Git 行号标记、单色缩进线，以及状态栏里的分支和改动行数](docs/screenshots/code.png) | ![保留 Markdown 大纲的同时，在内置终端编译并运行 C 程序](docs/screenshots/terminal.png) |

## 未来方向

- **项目导航**支持文件模糊查找、全项目搜索和结果面板。
- **代码智能**增加 Tree-sitter 语言支持，并探索可选的 LSP 诊断和跳转到定义。
- **Markdown 工具**增加工作区反向链接与 HTML 导出。
- **终端工作流**支持多个终端会话和滚动历史搜索。
- **个性化配置**通过配置文件自定义主题、按键映射和编辑器选项。
