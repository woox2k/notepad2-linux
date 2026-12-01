# Notepad2 Linux

An independent C++ port of Florian Balmer's Notepad2 4.2.25. It uses standard
Qt 5 menus and dialogs, QScintilla, and the original 16-pixel toolbar artwork.

> **This is a vibecoded port.** I built it with AI assistance because I missed
> Notepad2 on Linux. Use it at your own risk. If it makes your computer catch
> fire or attracts Ram Saltman, I'm not responsible.

## Arch Linux

From the repository checkout or extracted release bundle, run:

```sh
sudo pacman -S --needed base-devel
makepkg -si
```

All dependencies come from Arch's official repositories. If the bundle includes
a prebuilt package for your architecture, install it with
`sudo pacman -U ./notepad2-linux-0.2.1-1-x86_64.pkg.tar.zst`.
Launch **Notepad2 Linux** from the desktop menu or run `notepad2-linux [file]`.

## Build from source elsewhere

Install the Qt 5 development tools and QScintilla development package
(`qtbase5-dev` and `libqscintilla2-qt5-dev` on Debian). In the source folder:

```sh
qmake notepad2.pro PREFIX=/usr/local
make
./notepad2-linux
```

Use `make install` with suitable permissions to install the executable and
desktop entry. Qt and QScintilla are dynamically linked.

## Features

- Single-document editing, drag and drop, recent files, revert, Save As,
  Save Copy, read-only mode, external change notification, and printing.
- UTF-8, UTF-8 BOM, UTF-16LE/BE, and selected legacy encodings. Use
  **File → Open with Encoding** for legacy text. Existing line endings survive
  saves. **File → Line Endings** converts them explicitly.
- Syntax highlighting, word wrap, rectangular selection, bookmarks, zoom,
  line numbers, whitespace and line endings, and persistent view settings.
- Find and replace, line navigation, line moves and duplication, sorting,
  comment toggling, and whitespace cleanup.

Choose **View → Editor Background…** to set a saved colour for the editing
area. The colour applies to plain text and syntax schemes. Special backgrounds
for tokens such as diff additions remain visible. Use
**View → Reset Editor Background** to restore white.

## Syntax schemes

New in 0.2.0 are Rust, TypeScript, Go, Kotlin, PowerShell and CMake.
TypeScript, Go and Kotlin reuse related Scintilla lexers with language-specific
keywords. These profiles cover common syntax. TSX markup and language-specific
constructs such as Go raw strings can differ from a dedicated lexer.

The Bash-based Shell Script scheme now follows the classic Notepad2 palette,
along with JSON, YAML, Markdown and Lua. Shell startup files, PKGBUILDs and
extensionless scripts with supported shebangs are detected automatically.
Use F12 to pick a scheme manually and Ctrl+F12 to change its foreground colours.

Remaining parity work includes Windows INI import, more syntax schemes and
legacy encodings, full style customisation, extended alignment and text
conversion commands, and Windows shell integrations.

## Upstream credits and license

Florian Balmer wrote the original Notepad2. The Linux port reuses its artwork
and syntax style data and follows its single-window editing workflow.

- [Original Notepad2 project by Florian Balmer](https://www.flos-freeware.ch/notepad2.html)
- [Notepad2 4.2.25 source archive](https://www.flos-freeware.ch/zip/notepad2_4.2.25_src.zip)
- [BSD 3-Clause license and original copyright notice](LICENSE)

The license permits redistribution of modified source and binaries under
its stated conditions. This is an independent port.
