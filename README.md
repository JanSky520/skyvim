# SkyVim

**A lightweight, Vim-inspired terminal text and hex editor written in C17.**

[English](README.md) · [简体中文](README.zh-CN.md)

![Language](https://img.shields.io/badge/language-C17-89b4fa?style=flat-square)
![Platforms](https://img.shields.io/badge/platform-macOS%20%7C%20Linux-a6e3a1?style=flat-square)
![Syntax](https://img.shields.io/badge/syntax-Tree--sitter-cba6f7?style=flat-square)
![Theme](https://img.shields.io/badge/theme-Catppuccin%20Mocha-fab387?style=flat-square)

SkyVim combines modal text editing, byte-level binary editing and Tree-sitter syntax highlighting in a single-file C application. It uses POSIX terminal interfaces and ANSI/VT escape sequences directly, without ncurses, a GUI framework or an embedded scripting runtime.

The goal is a small, responsive editor for everyday programming and low-level development, particularly C and NASM assembly—not a full Vim clone.

## Features

- **Modal editing:** NORMAL, INSERT, VISUAL, COMMAND and SEARCH modes, with UTF-8 text editing, mouse navigation and characterwise selection.
- **Built-in hex editor:** automatic binary detection, byte overwrite/append/delete, hex and UTF-8 byte searches, and switchable ASCII/UTF-8 previews.
- **Multiple buffers:** mouse-driven tabs, per-buffer cursor and search state, and protection against accidentally closing modified files.
- **Tree-sitter:** incremental C/NASM parsing, viewport-based highlighting, rainbow brackets and an animated dashed rainbow guide for the active scope.
- **Smart editing:** automatic delimiter pairing, indentation inheritance, C block expansion and matched-bracket deletion in INSERT mode.
- **Which-key:** contextual hints for registered two-key sequences, including `Space w`, `Space q` and `dd`.
- **File safety:** atomic replacement for supported regular-file saves, external-change checks and automatic reload of unmodified buffers.
- **Terminal UI:** Catppuccin Mocha true color, Nerd Fonts icons, fixed tabs and a status bar with CPU, RAM, battery, power and local time.
- **Performance:** a single-threaded event loop, sparse text indexes, incremental byte counts, row-difference rendering and native file notifications.

## Quick start

### Requirements

- macOS or Linux with a POSIX terminal and a working UTF-8 locale.
- Clang or GCC with C17 support, GNU Make, Git, and `pkg-config` (or `pkgconf`).
- Tree-sitter runtime **0.25.0 or later** (compatible with grammar ABI 15).
- A true-color terminal such as [Kitty](https://github.com/kovidgoyal/kitty). A [Nerd Fonts](https://www.nerdfonts.com/) Mono font is recommended for icons, but is not a build dependency.

### macOS

Install the command-line tools if necessary, then install the runtime with Homebrew:

```sh
xcode-select --install
brew install tree-sitter pkgconf
```

IOKit and CoreFoundation are linked automatically by the Makefile.

### Linux

Arch Linux:

```sh
sudo pacman -S --needed clang make git pkgconf tree-sitter
```

Debian / Ubuntu:

```sh
sudo apt update
sudo apt install clang make git pkg-config libtree-sitter-dev
```

Check that the development library and its pkg-config metadata are available:

```sh
pkg-config --atleast-version=0.25.0 tree-sitter && pkg-config --modversion tree-sitter
```

Some distributions package an older runtime or split development files into a separate package. If the installed version is insufficient, build a compatible runtime upstream. The project's Linux CI configuration uses v0.25.10:

```sh
git clone --depth 1 --branch v0.25.10 https://github.com/tree-sitter/tree-sitter.git
make -C tree-sitter -j4
sudo make -C tree-sitter install PREFIX=/usr/local
sudo ldconfig
pkg-config --modversion tree-sitter
```

Run the runtime installation outside the SkyVim source directory. Check `PKG_CONFIG_PATH` if pkg-config cannot find the installed library.

### Build and run

Download or clone this repository, enter the directory containing `skyvim.c` and `Makefile`, then run:

```sh
make -j8
./skyvim main.c boot.asm boot.bin
```

The first build downloads the generated C grammar (v0.24.1) and NASM grammar (`main` by default) into `grammars/`. Subsequent builds reuse them. No Tree-sitter CLI, Node.js or NASM assembler is required for highlighting. The initial grammar download needs network access.

```sh
./skyvim                  # Empty workspace; use :edit to open a file
./skyvim new.c            # New buffer; created on disk only when saved
./skyvim main.c boot.bin  # Multiple files, independent text/HEX views
```

Optional installation:

```sh
mkdir -p "$HOME/.local/bin"
install -m 755 skyvim "$HOME/.local/bin/skyvim"
```

Add `~/.local/bin` to your shell's PATH if needed.

| Build command | Purpose |
| --- | --- |
| `make -j8` | Build with parallel compilation |
| `make CC=gcc` | Select GCC instead of the default Clang |
| `make clean` | Remove build products; keep downloaded grammars |
| `make distclean` | Also remove downloaded grammar directories |

## Editing guide

### Text mode

| Key | Action |
| --- | --- |
| Arrow keys, Page Up/Down | Move or page through the buffer |
| Mouse click / wheel | Position the cursor / scroll |
| `i` / `a` | Insert before / after the current character |
| `o` | Open an indented line below and enter INSERT |
| `Esc` | Return to NORMAL or cancel the current input |
| `x` | Delete the current character and copy it to the system clipboard |
| `dd` | Delete the current line and copy it with an LF terminator |
| `v` | Begin characterwise VISUAL selection |
| VISUAL `y` / `x` | Copy / copy and delete the selection |
| `/` | Incremental literal text search |
| `n` / `N` | Next / previous match |
| `:` | Enter a command |
| `Space w` / `Space q` | Save current buffer / safely quit |

In INSERT, type normally; Enter inherits indentation, Tab inserts a tab, and Backspace/Delete edit the text. Deleting one half of a matched `()`, `[]` or `{}` pair removes the other half as well, preserving enclosed text. Pair deletion is INSERT-only; it uses syntax information and a lexical fallback. C/NASM comments and strings are excluded when recognized. Bracketed paste inserts text without triggering smart pairing or indentation. Existing trailing spaces and LF/CRLF line endings are not automatically stripped.

### Which-key and buffers

Press `Space` to see `w` and `q`, or press `d` in text NORMAL mode to see the continuation for `dd`. The hint overlay occupies roughly one fifth of the terminal height. An unbound continuation cancels the prefix without executing an unrelated editing action; Esc dismisses the overlay.

Click a tab to activate it. Click `×` to close an unmodified buffer; a Peach `●` indicates unsaved changes and prevents accidental closing. Use the tab bar's arrows or mouse wheel to browse overflow tabs. Drag the mouse over text to enter VISUAL selection; release to keep the selection. Closing the last tab returns to an empty workspace.

### Commands

Type commands in NORMAL or HEX navigation mode, then press Enter. Tab completes supported command names (not filesystem paths).

| Command | Action |
| --- | --- |
| `:edit main.c` | Open, create or activate a buffer |
| `:edit "my file.c"` | Open a path containing spaces; `~/` is also supported |
| `:write` | Save the active buffer |
| `:close` | Close the active buffer if unmodified |
| `:close!` | Discard changes and close the active buffer |
| `:quit` | Quit only if all buffers are unmodified |
| `:quit!` | Discard unsaved changes in all buffers and quit |
| `:hex` | Switch the current file to HEX view |
| `:text` | Return to text mode if the bytes are valid supported text |

Relative paths resolve against the process working directory. Vim aliases such as `:w` and `:q`, split windows and `:writeall` are not implemented.

### HEX mode

Binary extensions, NUL bytes, invalid UTF-8 and certain control bytes trigger HEX detection. Detection is heuristic; use `:hex` to inspect a text file as bytes.

| Key | Action |
| --- | --- |
| Arrows / Page Up/Down / mouse | Byte navigation and scrolling |
| `i` | Enter byte-editing mode |
| `0`–`9`, `A`–`F` (also lowercase) | Enter two hex digits to overwrite or append a byte |
| `Esc` | Leave byte editing; discard any incomplete nibble |
| Backspace (while editing) | Cancel an incomplete nibble |
| `x` / Delete (navigation) | Delete the selected byte |
| `s` (navigation) | Toggle ASCII / UTF-8 preview |
| `/55 AA` | Search for a byte sequence |
| `//你好` | Search for the UTF-8 bytes of text |
| `n` / `N` | Next / previous match |

The fixed header shows byte offsets and the current preview mode. `--` marks the append position at EOF, not an existing byte. ASCII is the default; UTF-8 preview decodes printable multibyte characters while preserving byte-column alignment. Characters crossing a display-row boundary and nonprintable characters use placeholders. The preview mode is independent per buffer and survives automatic reload. Switching previews does not modify the file. HEX navigation and editing remain byte-based.

### System clipboard

| Operation | Updates clipboard |
| --- | --- |
| NORMAL `x`, `dd` | Yes |
| VISUAL `y`, `x` | Yes |
| INSERT Backspace/Delete and paired deletion | No |
| HEX deletion | No |

macOS uses `pbcopy`; Linux uses `wl-copy` on Wayland or `xclip`/`xsel` on X11 when available. Install the appropriate Linux helper if needed. Clipboard copies normalize line endings to LF without changing the original file's format. A failed copy does not prevent explicit deletion, but reports a warning; failed VISUAL `y` keeps the selection. Pipe I/O and child waiting share a 300 ms timeout (not a hard bound on process launch or kernel stalls). Remote SSH sessions do not automatically share the local desktop clipboard.

## Syntax and appearance

| Language | Extensions | Features |
| --- | --- | --- |
| C | `.c`, `.h` | Incremental highlighting, rainbow brackets, smart indentation, active block guide |
| NASM | `.asm`, `.nasm`, `.inc` (case-insensitive) | Instruction/register/label highlighting, rainbow brackets, recognized macro/repetition/structure guides |
| Other text | UTF-8 text | Basic editing, pairing, indentation and search |

Only the active innermost recognized multiline scope gets a dashed rainbow indent guide. It unfolds over 220 ms, with an 8 ms target animation interval. The normal frame interval is 16 ms. These are scheduling targets, not measured frame rates. Syntax processing is capped at 4 MiB of normalized parser input; ordinary editing remains available beyond the cap.

The status bar shows mode, cursor position, encoding, buffer size and system metrics. CPU, RAM, battery, power and the clock are sampled every second. Battery data depends on hardware; unavailable values may be omitted or shown as unavailable. No GPU monitoring is included.

Build-time options (default values are in `skyvim.c`):

| Macro | Default | Purpose |
| --- | --- | --- |
| `INDENT_GUIDES` | `1` | Enable the active-scope guide |
| `INDENT_ANIMATION_MS` | `220` | Guide animation duration; `0` disables animation |
| `NERD_FILE_ICONS` | `1` | File icons in tabs |
| `NERD_STATUS_ICONS` | `1` | Status-bar icons |
| `NERD_BATTERY_ICONS` | `1` | Battery icons |
| `NERD_FILE_ICON_WIDTH`, `NERD_STATUS_ICON_WIDTH`, `NERD_BATTERY_ICON_WIDTH` | `1` | Icon width; use `2` if needed |

For example, to disable Nerd Fonts icons:

```sh
make CPPFLAGS='-DNERD_FILE_ICONS=0 -DNERD_STATUS_ICONS=0 -DNERD_BATTERY_ICONS=0'
```

## Architecture and performance

SkyVim is a single-threaded C17 application. The main event loop uses `poll()` to coordinate input, SIGWINCH, file notifications and timer deadlines. Each buffer owns its editing data and syntax state; shared queries are used sequentially. There is no embedded terminal, background syntax worker or LSP client in this version.

```text
Input / signals / file notifications
                 |
            poll() loop
                 |
      +----------+----------+
      |                     |
 Text buffers          HEX buffers
      |                     |
 Tree-sitter            Byte search
      +----------+----------+
                 |
      Row-difference renderer
                 |
        ANSI/VT terminal output
```

Performance v2 maintains byte totals incrementally, builds sparse UTF-8 column and syntax-offset indexes, reclaims distant highlight caches and suppresses unchanged terminal-row output. C identifier-interior edits can reuse the bracket index when Tree-sitter confirms no structural change; other edits still rebuild it. Linux uses inotify and macOS uses kqueue for best-effort file watching, with periodic metadata checks as fallback. Clean buffers reload automatically; dirty buffers retain unsaved changes and report conflicts. File loading, saving and syntax parsing are still synchronous.

Selected development measurements (Linux, Clang `-O2`, substitute Tree-sitter interface):

| Workload | Before v2 | v2 |
| --- | ---: | ---: |
| 300 appends and column lookups on a 200,000-byte Tab-containing line | 374.831 ms | 1.316 ms |
| 300 appends and byte-count reads in a 200,000-row buffer | 58.801 ms | 0.005 ms |
| One character insertion, 120×24 terminal output | 1,850 bytes | 976 bytes |
| One HEX cursor-right movement, 120×24 terminal output | 33,465 bytes | 2,006 bytes |

These are microbenchmarks and sample terminal-output measurements from the recorded development report, not whole-editor or real-parser speedups. See [PERFORMANCE-V2.md](PERFORMANCE-V2.md) for methodology and limitations.

## Testing

After building with the real Tree-sitter runtime and both grammars (Python 3 is required for PTY tests):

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

Linux mock-clipboard regression tests:

```sh
python3 tests/visual.py
python3 tests/delete_clipboard.py
```

The bundled [CI workflow](.github/workflows/ci.yml) targets macOS and Ubuntu. The recorded development validation passed 239 historical regression checks using a substitute Tree-sitter interface on Linux, alongside selected sanitizer and performance checks. Actual C/NASM grammar integration, macOS builds and Kitty visual behavior still require real-environment verification; a CI configuration is not evidence of a passing CI run.

## Current limitations and roadmap

- The editor is intentionally not Vim-compatible beyond its documented keys. Undo/redo, paste commands, split windows, LSP, plugins and an embedded terminal are not implemented.
- Files are loaded into memory in full. Large disk images and very large text files can exhaust memory; allocation failure recovery is not yet comprehensive. Back up important files before binary editing.
- Syntax processing has a fixed size limit; incomplete or complex source may defeat smart matching. Non-UTF-8 text encodings are not decoded in text mode.
- File monitoring and atomic saves reduce accidental overwrites but do not eliminate all races with external writers. There is no automatic conflict merge.
- NASM grammar currently tracks `main` unless a different branch or tag is selected with `NASM_GRAMMAR_VERSION` before a fresh download.

Future directions include safer memory and save handling, undo/redo, deeper incremental syntax indexing, large-file storage and optional background processing. An embedded terminal is a possible future feature, not part of the present build.

## Contributing

Bug reports and focused patches are welcome. Include the OS, terminal, compiler, Tree-sitter version, reproduction steps and a small sample file where possible. Keep the C17/POSIX design and test relevant text, HEX and multi-buffer behavior. The main implementation is `skyvim.c`; the build configuration is `Makefile`, and regression tests live in `tests/`.

## Acknowledgements

Inspired by [Vim](https://www.vim.org/) and [Neovim](https://neovim.io/). Built with [Tree-sitter](https://github.com/tree-sitter/tree-sitter), [tree-sitter-c](https://github.com/tree-sitter/tree-sitter-c) and [tree-sitter-nasm](https://github.com/naclsn/tree-sitter-nasm). Thanks to [Catppuccin](https://github.com/catppuccin/catppuccin), Nerd Fonts and Kitty for the terminal ecosystem and visual inspiration.

## License

No project license has been declared in the supplied release source. Consult the repository's `LICENSE` file once one is published. Third-party components retain their respective licenses.
