# SkyVim user guide

[Project README](../README.md) · [简体中文](guide.zh-CN.md)

- [Build and install](#build-and-install)
- [Edit and navigate](#edit-and-navigate)
- [Git changes](#git-changes)
- [Browse files](#browse-files)
- [Write Markdown](#write-markdown)
- [Preview and edit HTML](#preview-and-edit-html)
- [Preview images](#preview-images)
- [Use the embedded terminal](#use-the-embedded-terminal)
- [Inspect and edit binary files](#inspect-and-edit-binary-files)

## Build and install

Install the dependencies listed in the [README](../README.md#build-and-install). Run these commands from the SkyVim directory.

```sh
pkg-config --modversion tree-sitter
make deps
make check-deps
make -j4
./svim README.md
```

Use a UTF-8 locale and a true-color terminal. A [Nerd Font](https://www.nerdfonts.com/) provides the default icons. The `make deps` target fetches the generated C, NASM, Makefile, HTML, CSS, and Markdown parsers. Subsequent builds use those files offline. If you keep the parsers in `grammars/`, use `make deps DEPS_DIR=grammars` to fill in any missing parsers.

Run `make test-fast` for the optimized regression suite. With a compiler that supports AddressSanitizer and UndefinedBehaviorSanitizer, `make test` also checks three build configurations.

### Install to your account

For a local install, `make install` prefers `$HOME/.local/bin` when it is on `PATH`, then the Homebrew bin directory on macOS when it is on `PATH`. The fallback is `/usr/local/bin`. To choose an account-local destination explicitly, use the following commands.

```sh
make install PREFIX="$HOME/.local"
export PATH="$HOME/.local/bin:$PATH"
svim README.md
```

Add the PATH line to your shell startup file to use it in later sessions. Run `make uninstall` with the same `PREFIX` or `BINDIR` you used for installation.

### Build against a newer local Tree-sitter

Some distributions ship a Tree-sitter runtime older than 0.25. If your version check reports an older release, you can build a compatible runtime as a static library next to the SkyVim checkout. [Debian package details](https://packages.debian.org/trixie/libtree-sitter-dev) · [Tree-sitter 0.26.7](https://github.com/tree-sitter/tree-sitter/releases/tag/v0.26.7)

Run these commands from the SkyVim directory. Keep the exported settings for subsequent `make` or `make install` invocations in that directory.

```sh
git clone --branch v0.26.7 --depth 1 https://github.com/tree-sitter/tree-sitter.git ../tree-sitter-0.26.7
make -C ../tree-sitter-0.26.7 -j4 libtree-sitter.a

export TS_CFLAGS=-I../tree-sitter-0.26.7/lib/include
export TS_LIBS=../tree-sitter-0.26.7/libtree-sitter.a
make deps
make -j4
```

### JPEG and display options

| Option | How to enable it |
| --- | --- |
| JPEG previews | Install the libjpeg development package. Use `brew install jpeg-turbo` on macOS, `sudo pacman -S libjpeg-turbo` on Arch, `sudo apt install libjpeg-dev` on Debian or Ubuntu, or `apk add libjpeg-turbo-dev` on Alpine. Check with `pkg-config --exists libjpeg`, then rebuild with `make -j4`. |
| Plain text icons | Rebuild with `CPPFLAGS` as shown below. |
| Icons that occupy two terminal cells | Set the relevant compile-time icon widths to 2, such as `-DNERD_FILE_ICON_WIDTH=2` or `-DNERD_MARKDOWN_ICON_WIDTH=2`. |

```sh
make CPPFLAGS='-DNERD_FILE_ICONS=0 -DNERD_MARKDOWN_ICONS=0 -DNERD_STATUS_ICONS=0 -DNERD_BATTERY_ICONS=0'
```

For a custom grammar checkout, set `DEPS_DIR` or the individual `C_SRC`, `NASM_SRC`, `HTML_SRC`, `CSS_SRC`, `MAKE_SRC`, `MD_SRC`, and `MD_INLINE_SRC` paths. `GRAMMAR_LIBS` links prebuilt libraries for all seven grammar entry points. On fresh checkouts, `C_REF`, `NASM_REF`, `HTML_REF`, `CSS_REF`, `MAKE_REF`, and `MD_REF` select branches or tags for `make deps`. HTML and CSS default to `v0.23.2`, Makefile to `v1.1.1`, and Markdown to `split_parser`. Use `make help` for build targets and overrides.

## Edit and navigate

Run `svim` without arguments to open the dashboard. Use `j` / `k` or the arrow keys to select an action, then press `Enter`. You can also click an action or press its key directly.

| Key | Action |
| --- | --- |
| `f` | Browse the working directory. |
| `e` | Start an `:edit` command to open or create a file. |
| `t` | Open the terminal. |
| `?` | Show keyboard shortcuts. |
| `q` | Quit SkyVim. |

![SkyVim dashboard with five actions and the working directory](screenshots/dashboard.png)

Pass several paths to `svim` to open them as tabs. Inside SkyVim, enter `:edit "notes with spaces.md"` to open a file. Saving a new buffer creates its file.

### Edit a file

1. Move with `h`, `j`, `k`, `l`, the arrow keys, or the mouse. Use Page Up and Page Down to move by a page.
2. Press `i` to insert at the cursor, `a` to append after it, or `o` to open a line below. Use your terminal's paste shortcut while in Insert mode.
3. Press `Esc` to return to Normal mode. Use `x` to delete a character, `dd` to delete a line, or `u` to undo.
4. Enter `:write` or press `Space w` to save. Enter `:close` to close a tab, or `:quit` or `Space q` to exit. Use `:close!` and `:quit!` to discard unsaved edits.

Press `v` and move the cursor to select text, or drag with the mouse. In Visual mode, `y` copies and `x` deletes and copies the selection. Copy uses `pbcopy` on macOS or an available `wl-copy`, `xclip`, or `xsel` on Linux.

Text saves preserve LF, CRLF, and whether the file ends in a newline. SkyVim reloads clean buffers after external changes. If a buffer has unsaved edits, it reports the conflict and keeps the local edits.

### Search and discover commands

- Press `/`, enter a search term, and press Enter. Matches update while you type and appear near the middle of the body when there is enough surrounding content. Use `n` or `N` to move forward or backward through the matches.
- Press `:` to open the command prompt. Use Tab for completion and Esc to cancel.
- In Normal mode, press `Space` or `d` and pause briefly for **Which-key**. Use `Space k` or `:help-keys` for shortcuts, and `Space c` or `:help-commands` for commands. Use arrows or the mouse wheel to turn pages, and `q` or Esc to close the panel.

![Which-key over a NASM source file](screenshots/which-key.png)

### Syntax highlighting and indentation

Tree-sitter highlights C (`.c`, `.h`), NASM (`.asm`, `.nasm`, `.inc`), Markdown, HTML (`.html`, `.htm`), and CSS (`.css`), including CSS in HTML `<style>` blocks. The default syntax parsing limit is 4 MiB.

Makefile highlighting recognizes `Makefile`, `GNUmakefile`, `BSDmakefile`, `Makefile.in`, `Makefile.am`, `Makefile.local`, and the extensions `.mk`, `.mak`, and `.make`. These names are case-insensitive.

In C and NASM, the active block has a single-color indentation guide. Short blocks fade in immediately and longer guides extend down the block. Rebuild with `make CPPFLAGS=-DINDENT_ANIMATION_MS=0` for static guides or `make CPPFLAGS=-DINDENT_GUIDES=0` to hide them.

## Git changes

Open a file inside a Git working tree with `git` on your `PATH`. SkyVim finds the repository from the active file's directory. The status bar shows the branch, or a short commit ID beginning with `@` for a detached HEAD. Narrow windows may hide the counts or shorten the branch name.

![Git changes in C source with two additions, two modifications, and one deletion](screenshots/code.png)

In this example, `main +2 ~2 -1` describes the current file relative to the last commit (`HEAD`). The comparison includes staged, unstaged, and unsaved edits. Saving or staging alone leaves the markers in place. SkyVim refreshes them after a commit or branch switch.

| Count | Sign beside the line number |
| --- | --- |
| `+2` | Green bar on each added line. |
| `~2` | Blue bar on each modified line. |
| `-1` | Red line below the preceding row, or above the first row for a deletion at the start. |

New files absent from `HEAD` show additions unless Git ignores them. SkyVim reads Git data in the background and compares edits in memory after a short pause. It never stages or commits files. Line markers are disabled in HEX view and when either text version exceeds 4 MiB or 150,000 lines. Large rewrites that exceed the diff budget use an approximate line-by-line comparison.

## Browse files

Enter `:files` or press `Space e` in Normal mode. The centered window shows the parent directory on the left, the current directory in the middle, and a preview on the right. It starts in the active file's directory, or in the shell's working directory when no file is open.

Scroll over the **right pane** to read more of a document, source file, directory listing, or binary dump. The middle pane keeps its selection. Changing the selection or pressing `s` resets the preview to the top. Large files load in chunks, so formatting that spans chunks can differ from the full editor.

The single-line footer shows file size or directory entry count, permissions, creation time, and modification time. Creation time shows `N/A` when unavailable. For a symbolic link, the footer describes the link and the preview follows its target.

The preview renders Markdown and HTML, highlights code, and displays local PNG or JPEG images. Image display uses Kitty graphics. JPEG support depends on the build. The lists refresh automatically when another program adds, removes, or renames entries. The current selection and any filename you are typing are preserved when possible.

| Key | Action |
| --- | --- |
| `j` / `k` or ↑ / ↓ | Move the selection. You can also click or scroll in the middle pane. |
| `h` / `l` or ← / → | Go to the parent directory or enter the selected directory. |
| `g` / `G` | Select the first or last entry. |
| `Enter` | Enter a directory or open a file in a new tab. An already-open file keeps its existing tab and unsaved edits. |
| `.` / `s` | Toggle hidden entries or switch the preview between rendering and source. |
| `a` / `r` | Create an empty file or rename the selected file. Enter the name in the footer and press `Enter` to confirm or `Esc` to cancel. |
| `Space` | Mark or unmark a file in the current directory for batch deletion. |
| `d` | Delete the marked files, or the selected file when nothing is marked. |
| `u` | Undo the latest file operation. |
| `Esc` / `q` | Close the file manager. |

Creating a file selects it in the list. Press `Enter` to open it. Renaming an open file updates its tab and save path while keeping unsaved edits. If any file in a deletion batch is open in a buffer, SkyVim displays a warning and leaves the entire batch in place.

Undo can restore a batch of deleted files, reverse a rename, or remove a newly created file that is still empty and closed. An occupied destination blocks restoration. Undo history lasts until SkyVim exits, even if you close and reopen the file manager. Deleted files stay under `.skyvim-trash-*` in their original directory, where you can recover them manually after exiting.

## Write Markdown

Open a `.md`, `.markdown`, `.mdown`, or `.mkd` file. Rendered view, soft wrap, and the outline are enabled by default. The outline appears at 72 columns or wider. Switching to Insert mode reveals the current line's source while keeping the rest rendered.

### Navigate and organize

| Key or command | Action |
| --- | --- |
| `s` / `:source` | Switch between source and rendered views. |
| `Tab` | Fold or unfold a heading, or advance to the next table cell. |
| `Ctrl+G` | In Normal mode or the terminal, cycle through the visible document, outline, and terminal. |
| `j` / `k`, `Tab`, Enter, Esc in the outline | Select a heading, fold it, jump to it, or return to the document. |
| `Space Space` | Toggle the task checkbox on the current line. |
| Enter / `:follow` / `:footnote` | Follow a link or navigate between a footnote and its definition. |
| `:back` / `:footback` | Return from a link jump or footnote jump. |
| `:outline` / `:wrap` / `:nowrap` | Toggle the outline or control display-only wrapping. |
| `:tablefmt` / `:mdstats` / `:linkcheck` | Align the current table's source, show document statistics, or check the link under the cursor. |
| `:mdext` | Toggle extra Markdown rendering. |

Wrapped lists and quotes keep their continuation lines aligned with the content. Tables wrap text within aligned columns. Use horizontal scrolling for very narrow tables, long code lines, or tables with soft wrap disabled.

### Format a selection

Press `v` on Markdown prose, select the text, and enter a formatting shortcut. Repeating a shortcut toggles the formatting on a matching selection. Link and footnote actions use a selection on one line.

| Shortcut | Format |
| --- | --- |
| `Space m b` | Bold |
| `Space m i` | Italic |
| `Space m s` | Strikethrough |
| `Space m h` | Highlight |
| `Space m c` | Inline code |
| `Space m l` | Link. Enter the destination when prompted. |
| `Space m f` | Footnote. The selected text becomes the definition at the end of the file. |
| `Space m e` | Inline math |

The renderer supports fenced code, callouts such as `> [!TIP]`, task lists, links, footnotes, and common math such as `$a^2+b^2=c^2$`. Some math displays as Unicode approximations. Extra rendering also covers forms such as `H~2~O`, `x^2^`, `:rocket:`, `++underlined++`, `<mark>highlighted</mark>`, HTML comments, details blocks, and definition lists. These display transformations preserve the Markdown source.

## Preview and edit HTML

Run `svim index.html` to open the rendered page. Use the arrow keys, `h` `j` `k` `l`, or the mouse to move through the preview. On rendered text, press `i` to reveal and edit its source line. Moving the caret in Insert mode reveals the new line and renders the previous one again. Press Esc for the full rendered view, or use `s` or `:source` in Normal mode to switch to the complete source. `:html-preview` also toggles the view.

![HTML preview with one highlighted source line open for editing](screenshots/html.png)

The preview reads the current buffer, including unsaved edits. It applies inline styles, `<style>` blocks, and relative links such as `<link rel="stylesheet" href="styles.css">`. Common CSS selectors and declarations cover text color, backgrounds, emphasis, alignment, spacing, and `display: none`. Reopen the preview to pick up changes to linked stylesheets. This mode is designed for static text and block layout and displays HTML images through their alternative text. HTML source over 256 KiB opens in source view.

## Preview images

Use Kitty, Ghostty, or another terminal that answers the graphics capability probe. [Kitty graphics protocol](https://sw.kovidgoyal.net/kitty/graphics-protocol/)

- **Open a file directly.** Run `svim "diagram.png"` or `svim "photo.jpg"`. The viewer fits the image to the body pane. Use `+` and `-` to zoom, and the arrow keys to pan when the image extends past the viewport. A zoom of 100% means fit to the viewport. Use `s` or `:source` to switch between the image and HEX view. `:hex` and `:image` explicitly select a view. Terminals without graphics support open the file in HEX view.
- **Read details.** The right sidebar opens automatically when the window is wide enough. Press `i` or use `:image-info` to toggle it. Use the mouse wheel over the sidebar, or focus it with `Ctrl+G` and use the arrow keys or Page Up and Page Down. It shows dimensions, file size, color, and any supported DPI and EXIF fields embedded in the image.
- **Embed an image in Markdown.** Write `![Diagram](assets/diagram.png)` on its own line. Reference-style image links also work. Paths are relative to the Markdown file. Remote or unavailable images and terminals without graphics support show the text description.
- The default build supports PNG. JPEG needs a build with libjpeg. Previews accept up to 4 MiB per file and 16,777,216 pixels. Launch with `SKYVIM_IMAGES=0 svim diagram.png` to disable graphics.

## Use the embedded terminal

1. Open a document or code file, then press `Ctrl+/` or enter `:terminal`. The pane opens beneath the body, above the status bar. The outline remains beside both panes. The shell starts in the directory where you launched `svim`.
2. Run shell commands as usual. For example, from a directory with `hello.c`, run `clang -Wall -Wextra hello.c -o hello`, then `./hello`.
3. Click a pane or use `Ctrl+G` to switch focus. Scroll over the terminal to read its history. Typing in the terminal returns to the live output.
4. Press `Ctrl+/` again to hide the terminal and keep the session running. Run `exit` inside the shell to end the session.

Use `:terminal bash` or `:terminal zsh` to choose the shell when starting a session. If another shell is already active, exit it before selecting a different one. Scrollback keeps up to 2048 lines within an 8 MiB memory limit.

## Inspect and edit binary files

Open a binary with `svim packet.bin` or switch the current file to HEX view with `:hex`. Use `:text` to switch back when the contents can be represented as text.

| Key or command | Action |
| --- | --- |
| `h` `j` `k` `l` or arrow keys | Move between bytes and rows. |
| `i` followed by two hex digits | Replace a byte. Backspace clears a pending first digit, and Esc leaves byte editing. |
| `x` / `u` | Delete a byte or undo an edit from HEX browse mode. |
| `/de ad be ef` | Search for a hexadecimal byte sequence. Press Enter to accept. |
| `//channel` | Search for the bytes of a text string. Press Enter to accept. |
| `n` / `N` | Move to the next or previous match. |
| `s` | Toggle ASCII and UTF-8 previews. For an image with an available graphics preview, switch between the image and HEX view. |
| `:write` | Save the changes. |

By default, binaries of 16 MiB or larger use paged storage.

![HEX editor with highlighted search matches and a UTF-8 preview](screenshots/hex.png)

SkyVim is released under the [MIT License](../LICENSE). The color palette is inspired by [Catppuccin Mocha](https://github.com/catppuccin/catppuccin).
