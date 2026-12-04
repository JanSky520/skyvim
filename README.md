# SkyVim

English · [简体中文](README.zh-CN.md) · [User guide](docs/guide.md)

SkyVim is a Vim-style terminal editor for code, Markdown, images, and binary files. It is written in a single C11 source file and runs on macOS and Linux.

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

## Quick start

- Run `svim README.md skyvim.c` to open both files. Click a tab to switch, or use `:edit <file>` to open another.
- Move with `h`, `j`, `k`, `l` or the arrow keys. Press `i` to edit and `Esc` to return to Normal mode.
- Use `/text` to search, `:write` to save, and `:quit` to exit. Press `Space` and pause for Which-key.
- Open the terminal with `Ctrl+/` or `:terminal`. Run `svim docs/screenshots/markdown.png` in a graphics-capable terminal to try image preview.

## Features

- **Modal editing** with tabs, Visual selection, undo, live search, Which-key, and command completion.
- **Code editing** with Tree-sitter highlighting for C and NASM, rainbow brackets, and indentation guides.
- **Markdown** with live rendering, a synchronized outline, heading folds, wrapped tables, tasks, links, footnotes, and formatting shortcuts.
- **Image previews** for local PNG and optional JPEG, in Markdown or directly, on terminals with Kitty graphics support.
- **Embedded terminal** for running bash, zsh, and tools such as clang alongside the current document.
- **HEX editor** with byte editing, byte-pattern and text search, UTF-8 preview, and paged storage for large binaries.

## Screenshots

| Code editing | HEX editor |
| --- | --- |
| ![C syntax highlighting, rainbow brackets, and live search matches](docs/screenshots/code.png) | ![HEX editor showing highlighted search matches and a UTF-8 preview](docs/screenshots/hex.png) |

| Embedded terminal | Image preview |
| --- | --- |
| ![Compiling and running a C program in the terminal pane beside the Markdown outline](docs/screenshots/terminal.png) | ![A PNG landscape centered in SkyVim's read-only image view](docs/screenshots/image.png) |

## Roadmap

- **Project navigation.** Fuzzy file opening, workspace-wide search, and a results panel.
- **Code intelligence.** More Tree-sitter grammars and optional LSP diagnostics and go-to-definition.
- **Markdown tools.** Workspace backlinks and HTML export.
- **Terminal workflows.** Multiple sessions and searchable scrollback.
- **Customization.** A configuration file for themes, key mappings, and editor preferences.
