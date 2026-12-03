# SkyVim

**A Vim-inspired terminal editor for code, Markdown, and binary files.**

English · [简体中文](README.zh-CN.md)

SkyVim is written in C11 and runs on macOS and Linux. It brings modal editing, a live Markdown view with an outline, and a byte editor into one terminal window. Use multiple tabs to move between source files, notes, and binary data.

![SkyVim rendering Markdown with colored table borders, a synchronized outline, a callout, and a highlighted code block](docs/screenshots/markdown.png)

## Highlights

- **Modal editing.** Use Normal, Insert, and Visual modes, with per-buffer undo, incremental search, mouse selection, and terminal paste. The Catppuccin Mocha interface shows file metadata, CPU and RAM usage, and battery status where available.
- **Markdown workspace.** Switch between source and rendered views, fold headings, follow links and footnotes, and toggle task checkboxes. The outline follows the document, and soft wrap keeps prose and table cells within the viewport when the columns fit.
- **Code highlighting.** Tree-sitter highlights C, NASM, and Markdown. C and NASM also have colored brackets and indentation guides.
- **HEX editor.** Inspect or change individual bytes, search by byte sequence or text, and switch between ASCII and UTF-8 previews. Larger binaries use paged storage.
- **File handling.** Text saves preserve LF, CRLF, and the presence of a final newline. SkyVim reloads clean buffers after external changes and alerts you if a modified buffer conflicts with the file on disk.

## Build and run

You need Git, GNU Make, a C compiler, and the **Tree-sitter C library and headers**. Use Tree-sitter **0.25 or newer** with the default grammars. For the interface, use a UTF-8 locale and a true-color terminal. The default icon set uses a [Nerd Font](https://www.nerdfonts.com/).

| Platform | Install build dependencies |
| --- | --- |
| macOS with Homebrew | Install Xcode Command Line Tools with `xcode-select --install`, then run `brew install tree-sitter pkgconf`. |
| Arch Linux | `sudo pacman -S --needed base-devel git pkgconf tree-sitter` |
| Debian / Ubuntu | `sudo apt install build-essential git pkg-config libtree-sitter-dev` |

On Debian or Ubuntu, use `pkg-config --modversion tree-sitter` to check the installed version. If your distribution ships an older runtime, install a compatible release of the C library and headers from [Tree-sitter](https://github.com/tree-sitter/tree-sitter).

```sh
git clone https://github.com/JanSky520/skyvim.git
cd skyvim
make deps
make -j4
./svim README.md skyvim.c
```

`make deps` downloads the generated C, NASM, and Markdown parsers into `.deps/`. The Markdown checkout provides both block and inline parsers. After dependencies are in place, `make` builds offline. If you already have the three grammar checkouts under `grammars/`, build with `make -j4 DEPS_DIR=grammars`.

Install the `svim` command to open a file from any directory.

```sh
make install
svim README.md
```

For a local install, `make install` uses `$HOME/.local/bin` if it is on `PATH`. On macOS it then checks whether Homebrew’s bin directory is on `PATH`. The fallback is `/usr/local/bin`, which may require administrator permissions. To choose a user-only location, run `make install PREFIX="$HOME/.local"` and add `$HOME/.local/bin` to `PATH` if needed. Run `make uninstall` with the same `PREFIX` or `BINDIR` you used to install.

<details>
<summary>Custom builds and icon settings</summary>

- `make deps` leaves existing checkouts in place. On fresh checkouts, `C_REF`, `NASM_REF`, and `MD_REF` select branches or tags. The Markdown default is `split_parser`.
- Use `TS_CFLAGS` and `TS_LIBS` for a runtime outside the default search path. Use `C_SRC`, `NASM_SRC`, `MD_SRC`, and `MD_INLINE_SRC` for local generated sources, or set `GRAMMAR_LIBS` to link prebuilt libraries for all four grammar entry points.
- To disable Nerd Font icons, run `make clean`, then rebuild with the flags below. For fonts that use two terminal cells per icon, set the corresponding `NERD_*_ICON_WIDTH` macros to `2`.

```sh
make CPPFLAGS='-DNERD_FILE_ICONS=0 -DNERD_MARKDOWN_ICONS=0 -DNERD_STATUS_ICONS=0 -DNERD_BATTERY_ICONS=0'
```

Run `make help` for build targets. Use a clean rebuild after changing compiler flags or grammar sources.

</details>

## Editing and navigation

Open multiple files on the command line and click their tabs to switch buffers. Use `:edit "path with spaces.md"` to open another file or create it on first save. Running `svim` without a filename starts with an empty workspace.

| Keys | Action |
| --- | --- |
| `h` `j` `k` `l` or arrow keys | Move the cursor. |
| `i` / `a` / `o` | Insert at the cursor, append after it, or open a line below. |
| `Esc` | Return to Normal mode or cancel a prompt. |
| `v`, then `y` or `x` | Select text, then copy it or delete and copy it. |
| `dd` / `x` / `u` | Delete a line, delete a character, or undo an edit. |
| `/`, then `n` or `N` | Search as you type. Press Enter to accept, then move to the next or previous match. |
| `:` | Open the command prompt. Press Tab to complete a command. |
| `Space w` / `Space q` | Save the current buffer or quit safely. |

![C source with Tree-sitter highlighting, colored brackets, and active search matches](docs/screenshots/code.png)

Pause after pressing `Space` or `d` to see the available continuations in **Which-key**. The hint appears after about half a second. Press `Space k` for a browsable shortcut reference or `Space c` for a command list. The command prompt also supports `:write`, `:close`, and `:quit`. The `!` variants of close and quit discard unsaved changes.

![Which-key showing the Space shortcuts over a syntax-highlighted NASM file](docs/screenshots/which-key.png)

Copying uses `pbcopy` on macOS or an available `wl-copy`, `xclip`, or `xsel` on Linux. Paste with your terminal’s paste shortcut while in Insert mode.

## Markdown workspace

Open a `.md`, `.markdown`, `.mdown`, or `.mkd` file. Rendered view, soft wrapping, and the outline are enabled by default. The outline appears when the terminal is at least 72 columns wide.

| Keys or command | Action |
| --- | --- |
| `s` | Switch between source and rendered views. |
| `Tab` | Fold or unfold a heading, or advance to the next table cell. |
| `Ctrl+g` | Switch focus between the document and outline. In the outline, use `j`/`k` to choose a heading, Tab to fold it, Enter to jump, and Esc to return to the document. |
| `Space Space` | Toggle the checkbox on the current task line. |
| `Enter` / `:back` / `:footback` | Follow the link or footnote at the cursor, return from a link, or return from a footnote. |
| `:outline` / `:wrap` / `:nowrap` | Toggle the outline or control display-only soft wrapping. |
| `:tablefmt` / `:mdstats` / `:linkcheck` | Reformat the current table, show document statistics, or check the link at the cursor. |

In rendered view, Insert mode reveals the current line’s source while the rest of the document stays rendered. The view supports tables, fenced code, callouts, tasks, links, and footnotes. Common LaTeX expressions such as `$a^2+b^2=c^2$` display as Unicode approximations, with the original Markdown preserved.

Wide table cells wrap within aligned columns. When the window is too narrow to fit all columns, use horizontal scrolling. Fenced code and tables in `:nowrap` mode can also scroll horizontally.

### Image previews

In rendered Markdown, Kitty, Ghostty, and other terminals that answer the [Kitty graphics protocol probe](https://sw.kovidgoyal.net/kitty/graphics-protocol/) display local images under their descriptions. Use one image per source line, for example `![Diagram](assets/diagram.png)`. Reference-style links also work. Relative paths are resolved from the Markdown file's directory.

PNG previews work with the standard build. For JPEG previews, install the libjpeg development package so `pkg-config --exists libjpeg` succeeds, then run `make clean && make`. Previews accept files up to 4 MiB and images up to 16,777,216 pixels. Remote URLs, unavailable files, and terminals without graphics support show the text description. Set `SKYVIM_IMAGES=0` before launching `svim` to use text descriptions everywhere.

## HEX editor

Open a binary file with `svim packet.bin`, or enter `:hex` on the current buffer. Use `:text` to return to text view when the file’s contents and size allow it.

![HEX editor highlighting a byte-pattern match alongside its address and UTF-8 preview](docs/screenshots/hex.png)

| Keys | Action |
| --- | --- |
| `h` `j` `k` `l` or arrow keys | Move between bytes and rows. |
| `i`, then two hex digits | Edit the current byte. Backspace clears a pending first digit and Esc exits byte editing. |
| `x` / `u` | Delete a byte or undo a byte edit from HEX browse mode. |
| `/de ad be ef` | Search for a hexadecimal byte sequence. Press Enter to accept. |
| `//channel` | Search for text bytes. Press Enter to accept. |
| `n` / `N` | Go to the next or previous match. |
| `s` | Switch between ASCII and UTF-8 previews. |

## Scope and license

SkyVim has its own Vim-style commands and key bindings. Language-specific highlighting covers C (`.c`, `.h`), NASM (`.asm`, `.nasm`, `.inc`), and Markdown. By default, Tree-sitter parsing pauses above 4 MiB, and binary files at or above 16 MiB use paged storage.

SkyVim is released under the [MIT License](LICENSE). It uses [Tree-sitter](https://github.com/tree-sitter/tree-sitter) and its [C](https://github.com/tree-sitter/tree-sitter-c), [NASM](https://github.com/naclsn/tree-sitter-nasm), and [Markdown](https://github.com/tree-sitter-grammars/tree-sitter-markdown) grammars. The color palette is inspired by [Catppuccin Mocha](https://github.com/catppuccin/catppuccin).
