# SkyVim

**English** | [简体中文](README.zh-CN.md)

> A lightweight Vim-inspired terminal text and hex editor, written in C.

![Language](https://img.shields.io/badge/language-C17-89b4fa?style=flat-square)
![Platforms](https://img.shields.io/badge/platform-macOS%20%7C%20Linux-a6e3a1?style=flat-square)
![Syntax](https://img.shields.io/badge/syntax-Tree--sitter-cba6f7?style=flat-square)
![Theme](https://img.shields.io/badge/theme-Catppuccin%20Mocha-f5c2e7?style=flat-square)

SkyVim combines modal text editing, UTF-8 support, Tree-sitter syntax highlighting and an integrated binary editor in a single terminal application. Its C17 core uses POSIX `termios` and ANSI/VT escape sequences directly, without ncurses or a GUI framework. The source code uses camelCase function names, four-space indentation and detailed Chinese comments, making it useful for learning how editors work internally.

SkyVim is under active development. It is inspired by Vim, not a drop-in Vim replacement.

## Contents

- [Features](#features)
- [Installation](#installation)
- [Quick start](#quick-start)
- [Modes and keybindings](#modes-and-keybindings)
- [Commands](#commands)
- [Text editing and search](#text-editing-and-search)
- [Hex editor](#hex-editor)
- [Status bar and appearance](#status-bar-and-appearance)
- [Architecture and file safety](#architecture-and-file-safety)
- [Development and testing](#development-and-testing)
- [Limitations and roadmap](#limitations-and-roadmap)
- [Contributing and credits](#contributing-and-credits)

## Features

| Area | Implemented features |
| --- | --- |
| Modal editing | NORMAL, INSERT, COMMAND, SEARCH; HEX navigation, editing and search |
| Text editing | UTF-8 input and display, insert/append, single-character deletion, newline, line merging, tabs, paging |
| Code editing | Tree-sitter C highlighting (`.c`, `.h`), incremental tree reuse, six-color rainbow brackets, automatic bracket/quote pairing |
| Search | Live, case-sensitive literal search, highlighted matches, wraparound next/previous navigation |
| Binary editing | Automatic binary detection, raw-byte viewing, overwrite, append and delete, text/HEX switching |
| Binary search | `/` hex-byte patterns and `//` UTF-8 text patterns, cross-row and overlapping matches |
| HEX display | Fixed ADDRESS / column / ASCII header, active column and row highlighting, synchronized byte and ASCII selection |
| File management | Open/create files, atomic save, external-change checks, metadata preservation, unsaved-change protection |
| Interface | Catppuccin Mocha true color, mode-specific cursors, current-line background, dynamic terminal resizing |
| Status bar | File-type Nerd Fonts icons, modified/new flags, position, encoding, live file size, battery, power and dynamic clock |
| Input and rendering | Mouse click, wheel, bracketed paste, batched input, partial text redraw, synchronized output |
| Platforms | macOS (IOKit/CoreFoundation) and Linux (sysfs), C17/POSIX core |

### Interface preview

The following are illustrative terminal layouts, not screenshots. Nerd Fonts glyphs and colors are omitted in the plain-text examples.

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

## Installation

### Requirements

- macOS or Linux, a POSIX terminal, and a working UTF-8 locale.
- Clang or GCC with C17 support, GNU Make, Git, and `pkg-config` or `pkgconf`.
- Tree-sitter core library **0.25.0 or newer**, compatible with grammar ABI 15.
- A true-color terminal (Kitty recommended) and a Nerd Fonts 3.x Mono font for icons.

### macOS

Install the command-line tools if needed, then install dependencies with Homebrew:

```sh
xcode-select --install
brew install tree-sitter pkgconf
```

### Linux

Install the compiler, GNU Make, Git, pkg-config and Tree-sitter development library using your distribution's package manager. For example, on Debian/Ubuntu:

```sh
sudo apt update
sudo apt install clang make git pkg-config libtree-sitter-dev
pkg-config --modversion tree-sitter
```

Distribution packages may be older than required. If the reported version is below 0.25.0, install a compatible Tree-sitter runtime from upstream. The included Linux CI configuration builds the pinned v0.25.10 runtime:

```sh
git clone --depth 1 --branch v0.25.10 https://github.com/tree-sitter/tree-sitter.git
make -C tree-sitter -j2
sudo make -C tree-sitter install PREFIX=/usr/local
sudo ldconfig
pkg-config --modversion tree-sitter
```

Run these runtime-installation commands outside the SkyVim project directory. If pkg-config cannot locate the installed library, check its search path.

### Build SkyVim

Download or clone the SkyVim repository, enter its root directory (containing `skyvim.c` and `Makefile`), and run:

```sh
make -j4
./skyvim main.c
```

The supplied Makefile downloads `tree-sitter-c` **v0.24.1** on the first build and reuses it thereafter. The highlighting query is embedded in the C source; the Tree-sitter CLI is not required. macOS links IOKit and CoreFoundation automatically; Linux uses sysfs.

| Build command | Purpose |
| --- | --- |
| `make` | Build `skyvim` |
| `make CC=gcc` | Select GCC |
| `make SOURCE=another.c` | Build a different source file |
| `make clean` | Remove executable and build objects, keep grammar |
| `make distclean` | Also remove downloaded grammar; next build downloads it again |

Optional installation into a user-owned directory on your PATH:

```sh
mkdir -p "$HOME/.local/bin"
install -m 755 skyvim "$HOME/.local/bin/skyvim"
```

Add `~/.local/bin` to your shell's PATH if necessary. No system-wide installation is required.

### Nerd Fonts (optional)

For example, on macOS:

```sh
brew install --cask font-jetbrains-mono-nerd-font
```

Select `JetBrainsMono Nerd Font Mono` in your terminal. For Kitty, the corresponding `kitty.conf` setting is:

```conf
font_family JetBrainsMono Nerd Font Mono
```

See [Nerd Fonts](https://www.nerdfonts.com/) for other platforms and fonts. Icons can be disabled at build time; see [Status bar and appearance](#status-bar-and-appearance).

## Quick start

SkyVim expects exactly one file path:

```sh
./skyvim main.c       # Existing source file
./skyvim notes.txt    # Existing or new text file
./skyvim boot.bin     # Binary file, opens in HEX
./skyvim "my notes.txt"
```

A nonexistent file opens an empty buffer; its parent directory must exist. The file is created on the first successful save.

**Text workflow:** press `i`, enter text, press `Esc`, then press `Space` followed by `w` to save. Press `Space` followed by `q` to quit safely.

**Binary workflow:** open `boot.bin`, move with arrow keys, press `i`, type two hex digits, press `Esc`, and save. To inspect a text file's bytes, enter `:hex` in NORMAL mode; use `:text` to return when the bytes are valid for text editing.

## Modes and keybindings

Keys are case-sensitive. `Space w` means press Space and then lowercase `w`, not a simultaneous chord. `Esc` cancels a prompt or returns from editing to navigation.

| Mode | Enter | Purpose |
| --- | --- | --- |
| NORMAL | Open text / Esc | Navigate and execute editing shortcuts |
| INSERT | `i` or `a` in NORMAL | Insert and edit text |
| COMMAND | `:` in NORMAL or HEX | Execute commands in the bottom prompt |
| SEARCH | `/` in NORMAL | Live text search |
| HEX | Open binary / `:hex` | Navigate raw bytes |
| HEX EDIT | `i` in HEX | Overwrite or append bytes |
| HEX SEARCH | `/` in HEX | Live binary search |

### NORMAL

| Key | Action |
| --- | --- |
| `i` | Insert before the current character |
| `a` | Append after the current character, without crossing the line end |
| `x` | Delete one character/editing unit under the cursor; never joins lines |
| `:` | Open command prompt |
| `/` | Start live text search |
| `n` / `N` | Next / previous match, wrapping around |
| `Space w` | Save |
| `Space q` | Quit safely (refuses unsaved edits) |
| `Esc` | Cancel pending prefix / remain in NORMAL |
| Arrow keys | Move cursor |
| PageUp / PageDown | Page through the file |
| Left mouse click | Position cursor |
| Mouse wheel | Scroll, keeping cursor within visible rows |

### INSERT

| Key | Action |
| --- | --- |
| Printable text | Insert UTF-8 text |
| Enter | Insert a newline |
| Tab | Insert a tab (display tab stop: 4 columns) |
| Backspace | Delete previous editing unit; can join lines |
| Delete | Delete next editing unit or newline |
| Arrow keys | Move cursor |
| PageUp / PageDown | Page up/down |
| Left click / wheel | Position cursor / scroll |
| Terminal paste | Insert text without triggering automatic pairing |
| Esc | Return to NORMAL |

### COMMAND

| Key | Action |
| --- | --- |
| Printable ASCII | Enter command name |
| Tab | Complete a unique prefix or cycle candidates |
| Backspace | Remove the last character |
| Enter | Execute |
| Esc | Cancel |

### SEARCH and HEX SEARCH

| Key | Action |
| --- | --- |
| Printable query text / paste | Update the query and live match highlighting |
| Backspace | Delete the last UTF-8 editing unit |
| Enter | Confirm, retain highlighting and return to navigation |
| Esc | Cancel, restore previous query and position |

After confirming, press `n` or `N` in NORMAL/HEX to navigate matches.

### HEX navigation

| Key | Action |
| --- | --- |
| `i` | Enter HEX EDIT |
| `x` / Delete | Delete current byte; shift remaining bytes left |
| `:` | Open command prompt |
| `/` | Search hexadecimal bytes; type another `/` to search text |
| `n` / `N` | Next / previous match |
| `Space w` / `Space q` | Save / safe quit |
| Left / Right | Move one byte |
| Up / Down | Move one display row |
| PageUp / PageDown | Move one data viewport |
| Left click | Select byte in HEX or ASCII area |
| Mouse wheel | Scroll data, keeping selection visible |
| Esc | Cancel pending input / remain in HEX |

### HEX EDIT

| Key | Action |
| --- | --- |
| `0–9`, `A–F`, `a–f` | Enter a hex digit; two digits commit one byte |
| Backspace | Cancel pending first digit |
| Esc | Return to HEX, cancel pending digit |
| `:` | Cancel pending digit and open command prompt |
| Arrow keys, paging, mouse | Navigate, cancel pending digit |

Unlisted bindings are not implemented. `Ctrl+h`, `Ctrl+s`, `Ctrl+c`, HEX `?`, `I`, `h/j/k/l`, `g/G` and the HEX navigation `a` shortcut are not supported. Backspace must send DEL (`0x7F`), not BS (`0x08`). There is no persistent key-help message in the bottom bar.

## Commands

Press `:` in NORMAL or HEX and Enter after typing the command.

| Command | Description |
| --- | --- |
| `:write` | Save current text or raw bytes |
| `:quit` | Quit only if no unsaved changes remain |
| `:quit!` | Discard unsaved changes and quit |
| `:hex` | Switch to HEX view without saving |
| `:text` | Return to text view if the bytes are suitable UTF-8 text |

Tab completion covers `write`, `quit`, `hex`, and `text`. For example, type `:wr` and press Tab, then Enter. `:quit!` must be entered explicitly. Commands do not accept arguments, and Vim aliases such as `:w`, `:q` and `:wq` are not implemented.

## Text editing and search

SkyVim stores original UTF-8 bytes separately from their display widths. Chinese characters and basic combining-character sequences are handled as editing units. Original tabs, LF/CRLF line endings and the presence or absence of a final newline are retained when saving unmodified portions of the file. Newly inserted line endings use the first existing LF/CRLF style, or LF by default.

### Syntax highlighting and pairing

- Tree-sitter highlighting and six-color rainbow brackets are currently available for `.c` and `.h` files. Rainbow bracket matching uses syntax captures so quoted strings and comments do not affect normal bracket nesting.
- The parser reuses an edited previous syntax tree; highlighting caches and source serialization are still rebuilt after edits. Highlighting is disabled beyond the 4 MiB syntax-processing limit.
- In INSERT, typing `(`, `[`, `{`, `'` or `"` inserts its partner and leaves the cursor inside. Typing a matching quote already at the cursor skips it; escaped quotes are inserted without pairing.
- Automatic pairing is disabled for bracketed paste. Right-bracket skipping and pair deletion are not implemented.

### Live search

In NORMAL, type `/main` to search for `main`. All visible matches are highlighted in yellow and the current match in peach. Enter confirms; `n` and `N` cycle matches. Esc restores the prior search and cursor position. Text search is literal, case-sensitive, UTF-8 aware and limited to individual lines (no regex or cross-line queries). Query length is limited to 255 bytes.

## Hex editor

### Opening and switching views

Binary extensions such as `.bin`, `.img`, `.iso`, `.rom`, `.elf`, `.exe`, `.com`, `.o`, `.so`, `.dylib`, `.wasm`, `.zip`, `.png` and `.pdf` open in HEX automatically. Files containing NUL, invalid UTF-8 or unsupported control characters also open in HEX. This is heuristic detection, not file-format parsing. `:hex` converts the current text buffer to raw bytes; `:text` only succeeds when the bytes and line lengths are suitable for text editing. Switching views does not save the file.

### Layout

- Fixed first row: `ADDRESS`, byte columns `00–0F`, and `ASCII` when space allows.
- The current column header, active data row and selected byte follow keyboard, mouse, search and scroll operations.
- A wide terminal displays 16 bytes per row; narrower layouts use 8, 4 or 1. The address and ASCII areas are hidden when necessary. At least four terminal rows are required in HEX.
- Addresses are zero-based hexadecimal offsets. The ASCII area previews printable ASCII and displays other bytes as dots. The `--` cell marks the end-of-file append position, not an actual byte.
- Navigation uses a software-highlighted two-digit byte instead of a terminal block cursor; HEX EDIT uses a bar cursor.

### Editing raw bytes

1. Select a byte with arrow keys or a mouse click.
2. Press `i` and type two hex digits, for example `FF`.
3. A completed byte overwrites the selected byte and advances the cursor. At EOF, it appends a byte. A single digit is only a preview; Esc or Backspace cancels it.
4. Press Esc to return to navigation. Use `x` or Delete to remove a byte (file length decreases).
5. Save using `:write` or `Space w`.

HEX is raw-byte editing: it preserves NUL and arbitrary byte values. It does not disassemble or understand the semantics of a binary format. ASCII is preview-only; arbitrary-position insertion and HEX paste are not currently available.

### Binary search

| Query | Meaning |
| --- | --- |
| `/55 AA` or `/55AA` | Two exact bytes, case-insensitive hex notation |
| `/00 FF 00` | Sequence containing NUL and FF |
| `/7F 45 4C 46` | ELF magic bytes |
| `//Hello` | Literal ASCII/UTF-8 bytes |
| `//你好` | Literal UTF-8 bytes |
| `///path` | Literal text beginning with a slash |

Spaces are allowed between complete hex bytes, not between nibbles. Incomplete or invalid hex input does not match. Text queries are case-sensitive. Search supports cross-display-row and overlapping matches; both HEX and ASCII areas are highlighted. Press Enter and use `n`/`N` to navigate, or Esc to cancel. A double-slash query allows up to 254 bytes of actual text; total query storage is 255 bytes. No wildcards, regex, or replacement commands are implemented.

**Example: safely inspect a boot sector.** Open a backup copy of `boot.bin`, search `/55 AA`, confirm, and inspect the offset. A standard 512-byte MBR signature is at offsets `0x1FE–0x1FF`; the same bytes can occur elsewhere, so check the offset before editing. Back up important binaries before changes.

## Status bar and appearance

| Field | Description |
| --- | --- |
| Mode | NORMAL, INSERT, COMMAND, SEARCH, HEX, HEX EDIT, HEX SEARCH |
| File icon/name | Nerd Fonts icon based on extension or special basename; generic fallback |
| Flags | `[new]`, `[modified]` when applicable |
| Position | Text: 1-based line/display column. HEX: `0xOFFSET/LENGTH` (both hexadecimal) |
| Encoding | ASCII, UTF-8, UTF-8 BOM, Invalid UTF-8, or HEX |
| Size | Current buffer size in B, KiB, MiB, GiB, etc.; includes unsaved changes |
| Battery | Dynamic level/charging icons and percentage |
| Power | Battery-side watts, shown without sign or unit; red for discharge, green for charge, gray for zero/unknown; `--` unavailable, `?` suffix if direction unknown |
| Clock | Local `HH:MM:SS` with a 12-step outline clock icon that changes hourly |

The status bar hides whole fields as space runs out. Power and battery are sampled every second; hardware/OS updates may occur less often. Battery power is not total system consumption while plugged in. No elevated privileges are required for the intended battery interfaces.

Catppuccin Mocha is the built-in theme: Base `#1e1e2e`, Surface0 `#313244` for current row/header, Mauve `#cba6f7`, Blue `#89b4fa`, Green `#a6e3a1`, Red `#f38ba8`, Yellow `#f9e2af`, Peach `#fab387`. File icons cover many popular languages and formats; **an icon does not imply syntax-highlighting support**.

Compile-time icon options (all enabled by default):

| Macro | Purpose |
| --- | --- |
| `NERD_FILE_ICONS` | File-type icons |
| `NERD_BATTERY_ICONS` | Battery icons |
| `NERD_STATUS_ICONS` | Power and clock icons |
| `NERD_FILE_ICON_WIDTH` | File glyph columns (1 or 2) |
| `NERD_BATTERY_ICON_WIDTH` | Battery glyph columns (1 or 2) |
| `NERD_STATUS_ICON_WIDTH` | Power/clock glyph columns (1 or 2) |

For a font without Nerd Fonts symbols:

```sh
make CPPFLAGS='-DNERD_FILE_ICONS=0 -DNERD_BATTERY_ICONS=0 -DNERD_STATUS_ICONS=0'
```

For a two-column glyph configuration:

```sh
make CPPFLAGS='-DNERD_BATTERY_ICON_WIDTH=2 -DNERD_FILE_ICON_WIDTH=2 -DNERD_STATUS_ICON_WIDTH=2'
```

## Architecture and file safety

```mermaid
flowchart TD
    A[Terminal input: termios / poll] --> B[Mode and input dispatcher]
    B --> C[UTF-8 row buffer]
    B --> D[Raw byte buffer]
    C --> E[Tree-sitter and rainbow brackets]
    C --> F[Text search]
    D --> G[Byte search]
    E --> H[ANSI terminal renderer]
    F --> H
    G --> H
    C --> I[Shared safe-save routine]
    D --> I
    J[Battery, clock and buffer size] --> H
    I --> K[Regular file on disk]
```

The text model separates byte offsets from display columns; HEX uses a length-tracked byte buffer. Both share a safe-save routine. It writes a temporary file in the destination directory, syncs it and publishes it atomically; new files are created without overwriting a competing creation. It checks the original file snapshot for external changes and attempts to retain ownership, permissions, extended attributes and ACL data. Multiple-hard-link files are refused for saving; directories and devices are not supported. A failed pre-publication save keeps edits in memory. Directory synchronization problems after publication can produce a warning. Race windows cannot be eliminated completely; keep backups.

The event loop batches input and uses a roughly 16 ms frame interval, skips redundant idle draws, and reuses rendering buffers. Text scrolling uses partial redraws and terminal scroll regions; HEX redraws its visible data when needed. Alternate-screen mode, terminal settings and theme restoration are managed on exit, including handled SIGTERM/SIGINT/SIGHUP signals. SIGKILL cannot be handled.

## Development and testing

```text
SkyVim/
├── skyvim.c                  # C17 editor core
├── Makefile                  # Build and pinned grammar download
├── README.md                 # English (default)
├── README.zh-CN.md           # Simplified Chinese
├── HEX-README.md             # Optional existing HEX notes
├── .gitignore
├── .github/workflows/ci.yml  # macOS and Linux build/test matrix
├── tests/smoke.py            # Python 3 pseudo-terminal regression tests
├── grammars/                # Downloaded on first build
└── build/                   # Generated build objects
```

Run the included tests from the repository root after building:

```sh
make CC=clang CFLAGS='-std=c17 -O2 -Wall -Wextra -Wpedantic -Werror'
python3 tests/smoke.py
```

Optional sanitizer build:

```sh
make clean
make CC=clang CFLAGS='-std=c17 -O1 -g -Wall -Wextra -fsanitize=address,undefined' LDFLAGS='-fsanitize=address,undefined'
python3 tests/smoke.py
```

The supplied GitHub Actions workflow is configured for macOS and Ubuntu builds with real Tree-sitter dependencies and smoke tests. A workflow configuration is not proof of a passing run; check the repository's Actions tab. This README describes the HEX-header source snapshot and does not claim new cross-platform test results.

## Limitations and roadmap

Current limitations: one file/buffer per process; entire file loaded into memory (not intended for multi-GB images); C-only syntax highlighting; basic rather than complete Unicode grapheme handling; no automatic GBK/UTF-16 conversion; literal full-file search may be slow on large inputs; terminal-cell scrolling rather than pixel scrolling. Real terminal/font behavior and macOS/Linux integration need continued validation.

Possible future work (not implemented):

- [ ] Undo/redo for text and binary edits
- [ ] Visual selection, copy/paste and line operations
- [ ] HEX offset jump, ASCII editing, data inspector and modified-byte highlighting
- [ ] Wildcard search, search/replace and clear-search command
- [ ] Large-file paging or memory mapping, checksums, file comparison
- [ ] More Tree-sitter grammars, auto-indent and improved Unicode support
- [ ] Configuration file, customizable keys/themes, multiple buffers and splits
- [ ] Optional LSP, Git integration, modularization and additional tests

## Contributing and credits

Bug reports and pull requests are welcome. Include OS, terminal/font, compiler, Tree-sitter version, steps to reproduce and expected/actual behavior. Keep changes focused, preserve existing behavior and add regression tests when possible.

SkyVim draws inspiration from [Vim](https://www.vim.org/), [Tree-sitter](https://github.com/tree-sitter/tree-sitter), [Tree-sitter C](https://github.com/tree-sitter/tree-sitter-c), [Catppuccin](https://github.com/catppuccin/catppuccin), [Nerd Fonts](https://www.nerdfonts.com/) and [Kitty](https://github.com/kovidgoyal/kitty).

### License

Refer to the repository's `LICENSE` file, if published, for licensing terms. This documentation does not assign a new license.
