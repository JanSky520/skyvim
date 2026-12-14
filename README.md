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

When updating an existing checkout, run `make deps` before rebuilding to fetch missing parsers, including the Makefile grammar.

## Quick start

- Run `svim` to open the [dashboard](docs/guide.md#edit-and-navigate). Press `f` to browse files, `e` to open or create a file, `t` for the terminal, or `?` for shortcuts.
- Run `svim README.md skyvim.c` to open both files. Click a tab to switch, or use `:edit <file>` to open another.
- Press `Space e` in Normal mode or enter `:files` to browse files. Scroll over the right pane to read the preview without changing the selection. Press `Enter` to open the file.
- Move with `h`, `j`, `k`, `l` or the arrow keys. Press `i` to edit and `Esc` to return to Normal mode.
- Use `/text` to search, `:write` to save, and `:quit` to exit. Press `Space` and pause for Which-key.
- Open a Markdown or HTML file for a rendered view. Press `i` to edit its current source line, or use `s` in Normal mode to switch between the rendered view and full source.
- Open the terminal with `Ctrl+/` or `:terminal`. In a terminal with Kitty graphics support, run `svim docs/screenshots/markdown.png` and use `+` and `-` to zoom.

## Features

- **Modal editing** with tabs, Visual selection, undo, live search, Which-key, and command completion.
- **[Git integration](docs/guide.md#git-changes)** shows the current branch and counts of added, modified, and deleted lines in the active file. Markers beside line numbers include unsaved edits.
- **[File manager](docs/guide.md#browse-files)** with three panes, scrollable previews, a one-line metadata bar, automatic refresh, batch deletion, and undo.
- **Code editing** with Tree-sitter highlighting for C, NASM, Makefiles, HTML, CSS, and Markdown. C and NASM also have rainbow brackets and animated single-color indentation guides.
- **Markdown** with live rendering, a synchronized outline, heading folds, wrapped tables, tasks, links, footnotes, and formatting shortcuts.
- **HTML preview** with common CSS text and block styles from inline declarations, style blocks, and local stylesheets.
- **Image previews** for local PNG and optional JPEG, in Markdown or directly. The standalone viewer adds zoom, pan, and a details sidebar.
- **Embedded terminal** for running bash, zsh, and tools such as clang alongside the current document.
- **HEX editor** with byte editing, byte-pattern and text search, UTF-8 preview, and paged storage for large binaries.

## Screenshots

![File manager with a Markdown preview, two marked files, and a single row for size, permissions, and timestamps](docs/screenshots/files.png)

| HTML preview and source editing | Image preview |
| --- | --- |
| ![HTML preview with only the current line shown as highlighted source in Insert mode](docs/screenshots/html.png) | ![A landscape image with a right-hand sidebar showing dimensions, format, and file metadata](docs/screenshots/image.png) |

| Code editing | Embedded terminal |
| --- | --- |
| ![C source with Git line markers, a single-color indentation guide, and branch and line counts in the status bar](docs/screenshots/code.png) | ![Compiling and running a C program in the terminal pane beside the Markdown outline](docs/screenshots/terminal.png) |

## Roadmap

- **Project navigation.** Fuzzy file opening, workspace-wide search, and a results panel.
- **Code intelligence.** More Tree-sitter grammars and optional LSP diagnostics and go-to-definition.
- **Markdown tools.** Workspace backlinks and HTML export.
- **Terminal workflows.** Multiple sessions and searchable scrollback.
- **Customization.** A configuration file for themes, key mappings, and editor preferences.
