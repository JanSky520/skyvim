# SkyVim

English · [简体中文](README.zh-CN.md) · [User guide](docs/guide.md)

SkyVim is a Vim-style terminal editor for code, Markdown, HTML, images, and binary files. It is written in a single C11 source file and runs on macOS and Linux.

![SkyVim rendering Markdown with a synchronized outline, a table, a callout, and a highlighted code block](docs/screenshots/markdown.png)

## Build and install

You need Git, GNU Make, a C compiler, and the Tree-sitter C library and headers. Use Tree-sitter 0.25 or newer with the default grammars.

| Platform | Install dependencies |
| --- | --- |
| macOS with Homebrew | `xcode-select --install`, then `brew install tree-sitter pkgconf` |
| Arch Linux | `sudo pacman -S --needed base-devel git pkgconf tree-sitter` |
| Debian / Ubuntu | `sudo apt install build-essential git pkg-config libtree-sitter-dev` |
| Alpine Linux | `apk add build-base git pkgconf tree-sitter-dev` |

```sh
git clone https://github.com/JanSky520/skyvim.git
cd skyvim
make deps
make -j4
./svim README.md
```

Run `make install` to install the `svim` command. See the [build guide](docs/guide.md#build-and-install) for older distribution packages, installation paths, and optional JPEG support.

If you're updating an existing checkout, run `make deps` again before building to fetch the HTML and CSS grammars.

## Quick start

- Run `svim README.md skyvim.c` to open both files. Click a tab to switch, or use `:edit <file>` to open another.
- Press `Space e` in Normal mode or enter `:files` to browse files. Use `Enter` to open the selected file as a tab.
- Move with `h`, `j`, `k`, `l` or the arrow keys. Press `i` to edit and `Esc` to return to Normal mode.
- Use `/text` to search, `:write` to save, and `:quit` to exit. Press `Space` and pause for Which-key.
- Open a Markdown or HTML file for a rendered view. Press `i` to edit its current source line, or use `s` in Normal mode to switch between the rendered view and full source.
- Open the terminal with `Ctrl+/` or `:terminal`. In a terminal with Kitty graphics support, run `svim docs/screenshots/markdown.png` and use `+` and `-` to zoom.

## Features

- **Modal editing** with tabs, Visual selection, undo, live search, Which-key, and command completion.
- **File manager** with three-pane browsing, image and document previews, automatic directory refresh, batch deletion, and undo. [File manager guide](docs/guide.md#browse-files)
- **Code editing** with Tree-sitter highlighting for C, NASM, HTML, CSS, and Markdown, plus rainbow brackets and indentation guides for C and NASM.
- **Markdown** with live rendering, a synchronized outline, heading folds, wrapped tables, tasks, links, footnotes, and formatting shortcuts.
- **HTML preview** with common CSS text and block styles from inline declarations, style blocks, and local stylesheets.
- **Image previews** for local PNG and optional JPEG, in Markdown or directly. The standalone viewer adds zoom, pan, and a details sidebar.
- **Embedded terminal** for running bash, zsh, and tools such as clang alongside the current document.
- **HEX editor** with byte editing, byte-pattern and text search, UTF-8 preview, and paged storage for large binaries.

## Screenshots

![Three-pane file manager with a rendered Markdown preview and two files marked for a batch operation](docs/screenshots/files.png)

| HTML preview and source editing | Image preview |
| --- | --- |
| ![HTML preview with only the current line shown as highlighted source in Insert mode](docs/screenshots/html.png) | ![A landscape image with a right-hand sidebar showing dimensions, format, and file metadata](docs/screenshots/image.png) |

| Code editing | Embedded terminal |
| --- | --- |
| ![C syntax highlighting, rainbow brackets, and live search matches](docs/screenshots/code.png) | ![Compiling and running a C program in the terminal pane beside the Markdown outline](docs/screenshots/terminal.png) |

## Roadmap

- **Project navigation.** Fuzzy file opening, workspace-wide search, and a results panel.
- **Code intelligence.** More Tree-sitter grammars and optional LSP diagnostics and go-to-definition.
- **Markdown tools.** Workspace backlinks and HTML export.
- **Terminal workflows.** Multiple sessions and searchable scrollback.
- **Customization.** A configuration file for themes, key mappings, and editor preferences.
