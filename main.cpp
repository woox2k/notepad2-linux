#include <QtWidgets>
#include <QtPrintSupport/QPrintDialog>
#include <QSaveFile>
#include <QTextCodec>
#include <Qsci/qsciscintilla.h>
#include <Qsci/qsciprinter.h>
#include <Qsci/qscilexerbash.h>
#include <Qsci/qscilexerbatch.h>
#include <Qsci/qscilexercmake.h>
#include <Qsci/qscilexercpp.h>
#include <Qsci/qscilexercsharp.h>
#include <Qsci/qscilexercss.h>
#include <Qsci/qscilexerdiff.h>
#include <Qsci/qscilexerhtml.h>
#include <Qsci/qscilexerjava.h>
#include <Qsci/qscilexerjavascript.h>
#include <Qsci/qscilexerjson.h>
#include <Qsci/qscilexerlua.h>
#include <Qsci/qscilexermakefile.h>
#include <Qsci/qscilexermarkdown.h>
#include <Qsci/qscilexerpascal.h>
#include <Qsci/qscilexerperl.h>
#include <Qsci/qscilexerproperties.h>
#include <Qsci/qscilexerpython.h>
#include <Qsci/qscilexerruby.h>
#include <Qsci/qscilexersql.h>
#include <Qsci/qscilexertcl.h>
#include <Qsci/qscilexerxml.h>
#include <Qsci/qscilexeryaml.h>
#include <algorithm>
#include <functional>

using Editor = QsciScintilla;
template<class T> QsciLexer *lexer(QObject *parent) { return new T(parent); }

// QScintilla ships these Scintilla lexers without a Qt wrapper for each language.
class LanguageLexer : public QsciLexer {
public:
    LanguageLexer(QObject *parent, const char *name, const char *engine,
                  const char *words, const char *types = nullptr)
        : QsciLexer(parent), name(name), engine(engine), words(words), types(types) {}

    const char *language() const override { return name; }
    const char *lexer() const override { return engine; }
    const char *keywords(int set) const override {
        if (set == 1) return words;
        if (set == 2) return types;
        return nullptr;
    }
    QString description(int style) const override {
        return style >= 0 && style < 32 ? QString::number(style) : QString();
    }

private:
    const char *name, *engine, *words, *types;
};

class TypeScriptLexer : public QsciLexerJavaScript {
public:
    using QsciLexerJavaScript::QsciLexerJavaScript;
    const char *language() const override { return "TypeScript"; }
    const char *keywords(int set) const override {
        if (set != 1) return QsciLexerJavaScript::keywords(set);
        return "abstract accessor any as asserts async await bigint boolean break case catch class const "
               "constructor continue debugger declare default delete do else enum export extends false finally "
               "for from function get global if implements import in infer instanceof interface is keyof let "
               "module namespace never new null number object of out override package private protected public "
               "readonly require return satisfies set static string super switch symbol this throw true try "
               "type typeof undefined unique unknown using var void while with yield";
    }
};

struct Scheme {
    const char *name;
    const char *extensions;
    QsciLexer *(*create)(QObject *);
};
static const Scheme schemes[] = {
    {"Plain Text", "", nullptr},
    {"C / C++", "c cc cpp cxx h hh hpp hxx", lexer<QsciLexerCPP>},
    {"C#", "cs", lexer<QsciLexerCSharp>},
    {"CSS", "css", lexer<QsciLexerCSS>},
    {"Diff", "diff patch", lexer<QsciLexerDiff>},
    {"HTML", "htm html php", lexer<QsciLexerHTML>},
    {"INI / Properties", "ini inf properties desktop", lexer<QsciLexerProperties>},
    {"Java", "java", lexer<QsciLexerJava>},
    {"JavaScript", "js mjs cjs", lexer<QsciLexerJavaScript>},
    {"JSON", "json jsonc", lexer<QsciLexerJSON>},
    {"Lua", "lua", lexer<QsciLexerLua>},
    {"Makefile", "mk", lexer<QsciLexerMakefile>},
    {"Markdown", "md markdown", lexer<QsciLexerMarkdown>},
    {"Pascal", "pas dpr", lexer<QsciLexerPascal>},
    {"Perl", "pl pm", lexer<QsciLexerPerl>},
    {"Python", "py pyw", lexer<QsciLexerPython>},
    {"Ruby", "rb", lexer<QsciLexerRuby>},
    {"Shell Script", "sh bash zsh ksh", lexer<QsciLexerBash>},
    {"SQL", "sql", lexer<QsciLexerSQL>},
    {"Tcl", "tcl", lexer<QsciLexerTCL>},
    {"Windows Batch", "bat cmd", lexer<QsciLexerBatch>},
    {"XML", "xml svg xsl xsd", lexer<QsciLexerXML>},
    {"YAML", "yaml yml", lexer<QsciLexerYAML>},
    {"CMake", "cmake", lexer<QsciLexerCMake>},
    {"Go", "go", [](QObject *parent) -> QsciLexer * {
        return new LanguageLexer(parent, "Go", "cpp",
            "break case chan const continue default defer else fallthrough for func go goto if import interface "
            "map package range return select struct switch type var",
            "any bool byte comparable complex64 complex128 error false float32 float64 int int8 int16 int32 int64 "
            "iota nil rune string true uint uint8 uint16 uint32 uint64 uintptr");
    }},
    {"Kotlin", "kt kts", [](QObject *parent) -> QsciLexer * {
        return new LanguageLexer(parent, "Kotlin", "cpp",
            "abstract actual annotation as break by catch class companion const constructor continue crossinline "
            "data delegate do dynamic else enum expect external false field final finally for fun get if import "
            "in infix init inline inner interface internal is lateinit noinline null object open operator out "
            "override package private protected public reified return sealed set super suspend tailrec this throw "
            "true try typealias typeof val value var vararg when where while");
    }},
    {"PowerShell", "ps1 psm1 psd1", [](QObject *parent) -> QsciLexer * {
        return new LanguageLexer(parent, "PowerShell", "powershell",
            "begin break catch class clean continue data define do dynamicparam else elseif end enum exit filter "
            "finally for foreach from function if in param process return switch throw trap try until using "
            "var while workflow",
            "get-childitem get-command get-content get-help get-item get-member get-process get-service "
            "get-variable import-module invoke-command new-item remove-item select-object set-content set-item "
            "set-variable where-object write-error write-host write-output");
    }},
    {"Rust", "rs", [](QObject *parent) -> QsciLexer * {
        return new LanguageLexer(parent, "Rust", "rust",
            "abstract as async await become box break const continue crate do dyn else enum extern false final "
            "fn for gen if impl in let loop macro match mod move mut override priv pub ref return safe self Self "
            "static struct super trait true try type typeof union unsafe unsized use virtual where while yield",
            "bool char f32 f64 i8 i16 i32 i64 i128 isize str u8 u16 u32 u64 u128 usize");
    }},
    {"TypeScript", "ts tsx mts cts", lexer<TypeScriptLexer>},
};
static const QStringList encodings = {"UTF-8", "UTF-8 BOM", "UTF-16LE",
    "UTF-16BE", "Windows-1252", "Windows-1257", "ISO-8859-1", "CP437"};

static QTextCodec *codecFor(const QString &encoding)
{
    return QTextCodec::codecForName((encoding == "UTF-8 BOM" ? "UTF-8" : encoding).toLatin1());
}

static QByteArray headerFor(const QString &encoding)
{
    if (encoding == "UTF-8 BOM") return QByteArray::fromHex("efbbbf");
    if (encoding == "UTF-16LE") return QByteArray::fromHex("fffe");
    if (encoding == "UTF-16BE") return QByteArray::fromHex("feff");
    return {};
}

class Window : public QMainWindow {
public:
    Window()
    {
        setWindowIcon(QIcon(":/assets/notepad2-linux.png"));
        setAcceptDrops(true);
        resize(820, 560);
        restoreGeometry(settings.value("geometry").toByteArray());
        edit->setUtf8(true);
        font.setStyleHint(QFont::TypeWriter);
        font.setFixedPitch(true);
        edit->SendScintilla(Editor::SCI_SETSCROLLWIDTHTRACKING, 1);
        edit->SendScintilla(Editor::SCI_SETSCROLLWIDTH, 1);
        edit->setMarginsFont(font);
        edit->setMarginWidth(1, 0);
        edit->setAutoIndent(true);
        edit->setTabWidth(settings.value("tabWidth", 4).toInt());
        edit->setIndentationsUseTabs(settings.value("useTabs", false).toBool());
        edit->setBraceMatching(Editor::SloppyBraceMatch);
        edit->setCaretLineBackgroundColor(QColor("#fffbdc"));
        edit->setEdgeColumn(80);
        edit->setEdgeColor(QColor("#cccccc"));
        edit->setMarkerBackgroundColor(QColor("#377ab9"), 0);
        edit->markerDefine(Editor::Circle, 0);
        edit->setMarginMarkerMask(1, 1);
        edit->SendScintilla(Editor::SCI_SETMOUSESELECTIONRECTANGULARSWITCH, 1);
        setCentralWidget(edit);
        connect(&watcher, &QFileSystemWatcher::fileChanged, this, [this](const QString &file) {
            if (file != path) return;
            if (QFileInfo::exists(file) && !watcher.files().contains(file)) watcher.addPath(file);
            statusBar()->showMessage("File changed on disk. Use Revert to reload it.", 8000);
            changedOnDisk = true;
        });
        toolbar = addToolBar("Toolbar");
        toolbar->setObjectName("toolbar");
        toolbar->setMovable(false);
        toolbar->setIconSize(QSize(16, 16));
        icons.load(":/assets/Toolbar.png");
        statusBar()->addWidget(position, 1);
        statusBar()->addPermanentWidget(format);
        statusBar()->addPermanentWidget(language);
        connect(edit, &Editor::cursorPositionChanged, this, [this] { updateStatus(); });
        connect(edit, &Editor::textChanged, this, [this] { updateStatus(); });
        connect(edit, &Editor::modificationChanged, this, [this] { updateTitle(); });
        menus();
        setDocument({});
        edit->setFocus();
    }

    bool load(const QString &filename, QString encoding = {})
    {
        QFile file(filename);
        if (!file.open(QIODevice::ReadOnly)) return error("Open failed", file.errorString());
        QByteArray data = file.readAll();
        if (file.error() != QFileDevice::NoError) return error("Open failed", file.errorString());
        if (encoding.isEmpty()) {
            encoding = "UTF-8";
            for (const auto &candidate : {"UTF-8 BOM", "UTF-16LE", "UTF-16BE"}) {
                if (data.startsWith(headerFor(candidate))) {
                    encoding = candidate;
                    break;
                }
            }
        }
        const auto header = headerFor(encoding);
        if (data.startsWith(header)) data.remove(0, header.size());
        auto codec = codecFor(encoding);
        if (!codec) return error("Open failed", "The selected encoding is unavailable.");
        QTextCodec::ConverterState state(QTextCodec::IgnoreHeader);
        const auto text = codec->toUnicode(data.constData(), data.size(), &state);
        if (state.invalidChars || state.remainingChars || text.contains(QChar::Null))
            return error("Open failed", "This file is not valid text in " + encoding +
                         ". Use File → Open with Encoding to select its encoding.");
        setDocument(text, QFileInfo(filename).absoluteFilePath(), encoding);
        return true;
    }

protected:
    void closeEvent(QCloseEvent *event) override
    {
        if (!mayDiscard()) {
            event->ignore();
            return;
        }
        settings.setValue("geometry", saveGeometry());
        event->accept();
    }
    void dragEnterEvent(QDragEnterEvent *event) override
    {
        if (event->mimeData()->hasUrls() && event->mimeData()->urls().size() == 1 &&
            event->mimeData()->urls().first().isLocalFile())
            event->acceptProposedAction();
    }
    void dropEvent(QDropEvent *event) override
    {
        if (mayDiscard() && load(event->mimeData()->urls().first().toLocalFile()))
            event->acceptProposedAction();
    }

private:
    QSettings settings;
    QFileSystemWatcher watcher;
    bool changedOnDisk = false;
    bool selectionMargin = false;
    Editor *edit = new Editor;
    QToolBar *toolbar;
    QLabel *position = new QLabel;
    QLabel *format = new QLabel;
    QLabel *language = new QLabel;
    QFont font = QFont("monospace", 10);
    QPixmap icons;
    QString path, encoding = "UTF-8", savedEncoding = "UTF-8", query, replacement;
    bool matchCase = false, wholeWord = false, regex = false;
    int scheme = 0, lastEmptyMatch = -1;
    QStringList recent;
    QMenu *recentMenu;
    QAction *readOnly;
    QsciLexer *activeLexer = nullptr;

    bool error(const QString &title, const QString &message)
    {
        QMessageBox::warning(this, title, message);
        return false;
    }

    QAction *action(QMenu *menu, const QString &label, const QString &key,
                    const std::function<void()> &callback, int icon = -1)
    {
        auto item = menu->addAction(label);
        item->setShortcut(QKeySequence(key));
        connect(item, &QAction::triggered, this, callback);
        if (icon >= 0) {
            item->setIcon(QIcon(icons.copy(icon * 16, 0, 16, 16)));
            item->setIconVisibleInMenu(false);
            toolbar->addAction(item);
        }
        return item;
    }

    QAction *toggle(QMenu *menu, const QString &label, const QString &key,
                    bool initial, const std::function<void(bool)> &callback,
                    const QString &setting = {}, int icon = -1)
    {
        auto item = action(menu, label, key, [] {}, icon);
        item->setCheckable(true);
        item->setChecked(setting.isEmpty() ? initial : settings.value(setting, initial).toBool());
        callback(item->isChecked());
        connect(item, &QAction::toggled, this, [this, callback, setting](bool on) {
            callback(on);
            if (!setting.isEmpty()) settings.setValue(setting, on);
        });
        return item;
    }

    void menus()
    {
        auto file = menuBar()->addMenu("&File");
        action(file, "&New", "Ctrl+N", [this] { if (mayDiscard()) setDocument({}); }, 0);
        action(file, "&Open…", "Ctrl+O", [this] { open(); }, 1);
        action(file, "Open with &Encoding…", "", [this] { open(true); });
        action(file, "Re&vert", "F5", [this] {
            if (!path.isEmpty() && (!dirty() || QMessageBox::question(this, "Revert",
                "Discard your changes and reload the file?") == QMessageBox::Yes))
                load(path, savedEncoding);
        });
        action(file, "&Save", "Ctrl+S", [this] { save(); }, 3);
        action(file, "Save &As…", "F6", [this] { save(true); });
        action(file, "Save &Copy…", "Ctrl+F6", [this] { save(true, true); });
        readOnly = toggle(file, "&Read Only", "", false, [this](bool on) { edit->setReadOnly(on); });
        file->addSeparator();
        auto enc = file->addMenu("&Encoding");
        for (const auto &name : encodings)
            action(enc, name, "", [this, name] { encoding = name; updateTitle(); updateStatus(); });
        auto ends = file->addMenu("Line &Endings");
        action(ends, "Windows (CRLF)", "", [this] { lineEnding(Editor::EolWindows); });
        action(ends, "Unix (LF)", "", [this] { lineEnding(Editor::EolUnix); });
        action(ends, "Classic Mac (CR)", "", [this] { lineEnding(Editor::EolMac); });
        file->addSeparator();
        action(file, "&Print…", "Ctrl+P", [this] {
            QsciPrinter printer;
            QPrintDialog dialog(&printer, this);
            if (dialog.exec() == QDialog::Accepted) printer.printRange(edit);
        });
        recentMenu = file->addMenu("Recent Files");
        recent = settings.value("recent").toStringList();
        updateRecent();
        file->addSeparator();
        action(file, "E&xit", "Alt+F4", [this] { close(); });
        toolbar->addSeparator();

        auto menu = menuBar()->addMenu("&Edit");
        action(menu, "&Undo", "Ctrl+Z", [this] { edit->undo(); }, 4);
        action(menu, "&Redo", "Ctrl+Y", [this] { edit->redo(); }, 5);
        toolbar->addSeparator();
        menu->addSeparator();
        action(menu, "Cu&t", "Ctrl+X", [this] { edit->cut(); }, 6);
        action(menu, "&Copy", "Ctrl+C", [this] { edit->copy(); }, 7);
        action(menu, "Copy A&ll", "Alt+C", [this] { QApplication::clipboard()->setText(edit->text()); });
        action(menu, "&Paste", "Ctrl+V", [this] { edit->paste(); }, 8);
        action(menu, "Select &All", "Ctrl+A", [this] { edit->selectAll(); });
        auto lines = menu->addMenu("&Lines");
        command(lines, "Move Up", "Ctrl+Shift+Up", Editor::SCI_MOVESELECTEDLINESUP);
        command(lines, "Move Down", "Ctrl+Shift+Down", Editor::SCI_MOVESELECTEDLINESDOWN);
        command(lines, "Duplicate Line", "Ctrl+D", Editor::SCI_LINEDUPLICATE);
        command(lines, "Cut Line", "Ctrl+Shift+X", Editor::SCI_LINECUT);
        command(lines, "Copy Line", "Ctrl+Shift+C", Editor::SCI_LINECOPY);
        command(lines, "Delete Line", "Ctrl+Shift+D", Editor::SCI_LINEDELETE);
        action(lines, "Strip Trailing Blanks", "Alt+W", [this] {
            transformLines([](QStringList &items) {
                for (auto &line : items) line.remove(QRegularExpression("[ \\t]+$"));
            });
        });
        action(lines, "Remove Blank Lines", "Alt+R", [this] {
            transformLines([](QStringList &items) {
                items.erase(std::remove_if(items.begin(), items.end(),
                    [](const QString &line) { return line.trimmed().isEmpty(); }), items.end());
            });
        });
        action(lines, "Sort Lines", "Alt+O", [this] {
            transformLines([](QStringList &items) {
                std::stable_sort(items.begin(), items.end(), [](const QString &a, const QString &b) {
                    return a.compare(b, Qt::CaseInsensitive) < 0;
                });
            });
        });
        action(lines, "Toggle Line Comment", "Ctrl+Q", [this] { commentLines(); });
        auto convert = menu->addMenu("&Convert");
        command(convert, "Uppercase", "Ctrl+Shift+U", Editor::SCI_UPPERCASE);
        command(convert, "Lowercase", "Ctrl+U", Editor::SCI_LOWERCASE);
        command(convert, "Duplicate Selection", "Alt+D", Editor::SCI_SELECTIONDUPLICATE);
        menu->addSeparator();
        toolbar->addSeparator();
        action(menu, "&Find…", "Ctrl+F", [this] { searchDialog(false); }, 9);
        action(menu, "Find &Next", "F3", [this] { findOrPrompt(true); });
        action(menu, "Find &Previous", "Shift+F3", [this] { findOrPrompt(false); });
        action(menu, "&Replace…", "Ctrl+H", [this] { searchDialog(true); }, 10);
        action(menu, "&Goto Line…", "Ctrl+G", [this] {
            int line, column;
            edit->getCursorPosition(&line, &column);
            bool ok;
            int destination = QInputDialog::getInt(this, "Goto Line", "Line number", line + 1,
                                                   1, edit->lines(), 1, &ok);
            if (ok) { edit->setCursorPosition(destination - 1, 0); edit->ensureCursorVisible(); }
        });

        auto view = menuBar()->addMenu("&View");
        toolbar->addSeparator();
        toggle(view, "Word &Wrap", "Ctrl+W", false, [this](bool on) {
            edit->setWrapMode(on ? Editor::WrapWord : Editor::WrapNone);
        }, "wrap", 11);
        toggle(view, "Line &Numbers", "Ctrl+Shift+N", true, [this](bool on) {
            edit->setMarginLineNumbers(0, on);
            if (!on) edit->setMarginWidth(0, 0);
            updateStatus();
        }, "lineNumbers");
        toggle(view, "Long Line Marker", "Ctrl+Shift+L", false, [this](bool on) {
            edit->setEdgeMode(on ? Editor::EdgeLine : Editor::EdgeNone);
        }, "edge");
        toggle(view, "Indentation Guides", "Ctrl+Shift+G", false,
               [this](bool on) { edit->setIndentationGuides(on); }, "guides");
        toggle(view, "Show Whitespace", "Ctrl+Shift+8", false, [this](bool on) {
            edit->setWhitespaceVisibility(on ? Editor::WsVisible : Editor::WsInvisible);
        }, "whitespace");
        toggle(view, "Show Line Endings", "Ctrl+Shift+9", false,
               [this](bool on) { edit->setEolVisibility(on); }, "eol");
        toggle(view, "Show Wrap Symbols", "Ctrl+Shift+0", false, [this](bool on) {
            edit->SendScintilla(Editor::SCI_SETWRAPVISUALFLAGS, on ? Editor::SC_WRAPVISUALFLAG_END : 0);
        }, "wrapSymbols");
        toggle(view, "Visual Brace Matching", "Ctrl+Shift+V", true, [this](bool on) {
            edit->setBraceMatching(on ? Editor::SloppyBraceMatch : Editor::NoBraceMatch);
        }, "braceMatching");
        toggle(view, "Selection Margin", "Ctrl+Shift+M", false, [this](bool on) {
            selectionMargin = on;
            updateSelectionMargin();
        }, "selectionMargin");
        toggle(view, "Highlight Current Line", "Ctrl+Shift+I", false,
               [this](bool on) { edit->setCaretLineVisible(on); }, "caretLine");
        toolbar->addSeparator();
        action(view, "Zoom &In", "Ctrl++", [this] { edit->zoomIn(); }, 12);
        action(view, "Zoom &Out", "Ctrl+-", [this] { edit->zoomOut(); }, 13);
        action(view, "Reset &Zoom", "Ctrl+/", [this] { edit->zoomTo(0); });
        toolbar->addSeparator();
        action(view, "&Syntax Scheme…", "F12", [this] { chooseScheme(); }, 14);
        action(view, "Customize &Scheme…", "Ctrl+F12", [this] { customizeScheme(); }, 15);
        action(view, "Default &Font…", "Alt+F12", [this] {
            bool ok;
            auto chosen = QFontDialog::getFont(&ok, font, this);
            if (ok) { font = chosen; settings.setValue("font", font); setScheme(scheme); }
        });
        action(view, "Editor &Background…", "", [this] {
            const auto chosen = QColorDialog::getColor(editorBackground(), this, "Editor Background");
            if (!chosen.isValid()) return;
            settings.setValue("editorBackground", chosen.name());
            setScheme(scheme);
        });
        action(view, "Reset Editor Background", "", [this] {
            settings.remove("editorBackground");
            setScheme(scheme);
        });
        if (settings.contains("font")) font = settings.value("font").value<QFont>();
        auto marks = view->addMenu("&Bookmarks");
        action(marks, "Toggle Bookmark", "Ctrl+F2", [this] {
            int line, column;
            edit->getCursorPosition(&line, &column);
            if (edit->markersAtLine(line) & 1) edit->markerDelete(line, 0);
            else edit->markerAdd(line, 0);
            updateSelectionMargin();
        });
        action(marks, "Next Bookmark", "Alt+F2", [this] {
            int line, column;
            edit->getCursorPosition(&line, &column);
            int next = edit->markerFindNext(line + 1, 1);
            if (next < 0) next = edit->markerFindNext(0, 1);
            if (next >= 0) { edit->setCursorPosition(next, 0); edit->ensureCursorVisible(); }
        });

        auto options = menuBar()->addMenu("&Settings");
        toggle(options, "Insert Tabs as Spaces", "", !edit->indentationsUseTabs(),
               [this](bool on) { edit->setIndentationsUseTabs(!on); settings.setValue("useTabs", !on); });
        toggle(options, "Auto Indent Text", "", true, [this](bool on) { edit->setAutoIndent(on); }, "autoIndent");
        action(options, "Tab Settings…", "Ctrl+T", [this] {
            bool ok;
            int width = QInputDialog::getInt(this, "Tab Settings", "Tab width",
                                            edit->tabWidth(), 1, 32, 1, &ok);
            if (ok) { edit->setTabWidth(width); settings.setValue("tabWidth", width); }
        });
        toggle(options, "File Change Notification", "Alt+F5", true, [this](bool on) {
            watchFiles = on;
            watchDocument();
        }, "watchFiles");
        toggle(options, "Always On Top", "Alt+T", false, [this](bool on) {
            const bool visible = isVisible();
            setWindowFlag(Qt::WindowStaysOnTopHint, on);
            if (visible) show();
        }, "alwaysOnTop");
        toggle(options, "Toolbar", "", true, [this](bool on) { toolbar->setVisible(on); }, "toolbar");
        toggle(options, "Status Bar", "", true, [this](bool on) { statusBar()->setVisible(on); }, "statusBar");

        auto help = menuBar()->addMenu("&Help");
        action(help, "&About", "", [this] {
            QMessageBox::about(this, "Notepad2 Linux",
                "An independent Linux port of Notepad2 4.2.25 by Florian Balmer.\n"
                "Built with Qt and QScintilla.");
        });
    }

    void command(QMenu *menu, const QString &label, const QString &key, unsigned message)
    {
        action(menu, label, key, [this, message] { edit->SendScintilla(message); });
    }

    bool dirty() const { return edit->isModified() || encoding != savedEncoding; }
    void updateTitle()
    {
        setWindowTitle(QString(dirty() ? "*" : "") +
                       (path.isEmpty() ? "Untitled" : QFileInfo(path).fileName()) + " - Notepad2 Linux");
    }
    void updateStatus()
    {
        int line, index;
        edit->getCursorPosition(&line, &index);
        const int bytePosition = edit->positionFromLineIndex(line, index);
        const int column = edit->SendScintilla(Editor::SCI_GETCOLUMN, bytePosition);
        position->setText(QString("  Ln %1, Col %2  |  %3 lines").arg(line + 1).arg(column + 1).arg(edit->lines()));
        format->setText(encoding + "  |  " +
            (edit->eolMode() == Editor::EolWindows ? "CRLF" : edit->eolMode() == Editor::EolMac ? "CR" : "LF") + "  ");
        if (edit->marginLineNumbers(0)) {
            int digits = std::max(3, QString::number(edit->lines()).size() + 1);
            edit->setMarginWidth(0, QString(digits, QLatin1Char('0')));
        }
    }

    bool watchFiles = true;
    void watchDocument()
    {
        if (!watcher.files().isEmpty()) watcher.removePaths(watcher.files());
        if (watchFiles && !path.isEmpty() && QFileInfo::exists(path)) watcher.addPath(path);
    }

    void updateSelectionMargin()
    {
        edit->setMarginWidth(1, selectionMargin || edit->markerFindNext(0, 1) >= 0 ? 14 : 0);
    }

    void setDocument(const QString &text, const QString &filename = {}, const QString &charset = "UTF-8")
    {
        path = filename;
        encoding = savedEncoding = charset;
        readOnly->setChecked(false);
        lastEmptyMatch = -1;
        edit->setText(text);
        const auto ending = QRegularExpression("\\r\\n|\\r|\\n").match(text).captured();
        edit->setEolMode(ending == "\r\n" ? Editor::EolWindows : ending == "\r" ? Editor::EolMac : Editor::EolUnix);
        edit->setCursorPosition(0, 0);
        edit->setModified(false);
        updateSelectionMargin();
        changedOnDisk = false;
        watchDocument();
        statusBar()->clearMessage();
        setScheme(detectScheme());
        if (!path.isEmpty()) remember(path);
        updateTitle();
        updateStatus();
    }

    int detectScheme() const
    {
        const QFileInfo file(path);
        const auto name = file.fileName().toLower();
        const auto extension = file.suffix().toLower();
        QString special;
        if (name == "makefile" || name == "gnumakefile") special = "Makefile";
        else if (name == "cmakelists.txt") special = "CMake";
        else if (QStringList{".bashrc", ".bash_profile", ".bash_aliases", ".profile",
                             ".zshrc", ".zprofile", "pkgbuild"}.contains(name))
            special = "Shell Script";
        else if (extension.isEmpty() && !path.isEmpty()) {
            const auto first = edit->text(0);
            static const QRegularExpression interpreter(
                R"(^#!\s*(?:\S*/)?(?:env\s+(?:-S\s+)?)?(bash|sh|zsh|ksh|python(?:[23](?:\.\d+)?)?|pwsh|ruby|perl)(?=\s|$))");
            const auto command = interpreter.match(first).captured(1);
            if (QStringList{"bash", "sh", "zsh", "ksh"}.contains(command)) special = "Shell Script";
            else if (command.startsWith("python")) special = "Python";
            else if (command == "pwsh") special = "PowerShell";
            else if (command == "ruby") special = "Ruby";
            else if (command == "perl") special = "Perl";
        }
        for (size_t i = 1; i < std::size(schemes); ++i) {
            if (special == schemes[i].name ||
                (!extension.isEmpty() && QString(schemes[i].extensions).split(' ').contains(extension)))
                return i;
        }
        return 0;
    }

    QColor editorBackground() const
    {
        const QColor chosen(settings.value("editorBackground").toString());
        return chosen.isValid() ? chosen : QColor(Qt::white);
    }

    void setScheme(int index)
    {
        scheme = index;
        auto previous = activeLexer;
        auto create = schemes[index].create;
        activeLexer = create ? create(edit) : nullptr;
        const QColor background = editorBackground();
        if (activeLexer) {
            activeLexer->setDefaultFont(font);
            if (background != Qt::white) {
                activeLexer->setDefaultPaper(background);
                for (int style = 0; style <= Editor::STYLE_MAX; ++style) {
                    if (!activeLexer->description(style).isEmpty() && activeLexer->paper(style) == Qt::white)
                        activeLexer->setPaper(background, style);
                }
            }
            activeLexer->setFont(font);
            for (const auto &style : originalStyles()) {
                const int number = style[1].toInt();
                auto styledFont = font;
                styledFont.setBold(style[5].contains('b'));
                styledFont.setItalic(style[5].contains('i'));
                styledFont.setUnderline(style[5].contains('u'));
                activeLexer->setFont(styledFont, number);
                activeLexer->setColor(QColor(settings.value(styleKey(number), style[3]).toString()), number);
                const QColor paper(style[4]);
                activeLexer->setPaper(paper == Qt::white ? background : paper, number);
            }
        }
        edit->setLexer(activeLexer);
        if (!activeLexer) edit->setPaper(background);
        edit->setFont(font);
        edit->setMarginsFont(font);
        delete previous;
        language->setText(QString(schemes[index].name) + "  ");
        updateStatus();
    }

    QList<QStringList> originalStyles() const
    {
        QFile file(":/assets/original-styles.tsv");
        QList<QStringList> result;
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return result;
        QTextStream stream(&file);
        while (!stream.atEnd()) {
            auto fields = stream.readLine().split('\t');
            if (fields.size() == 6 && fields[0] == (QString(schemes[scheme].name) == "TypeScript" ? "JavaScript" : schemes[scheme].name)) result << fields;
        }
        return result;
    }

    QString styleKey(int number) const
    {
        return QString("schemeColours/%1/%2").arg(scheme).arg(number);
    }

    void customizeScheme()
    {
        const auto styles = originalStyles();
        if (styles.isEmpty()) {
            statusBar()->showMessage("No customizable original styles for this scheme", 2500);
            return;
        }
        QStringList names;
        for (const auto &style : styles)
            if (!names.contains(style[2])) names << style[2];
        bool ok;
        const auto name = QInputDialog::getItem(this, "Customize Scheme", "Style", names, 0, false, &ok);
        if (!ok) return;
        auto first = std::find_if(styles.begin(), styles.end(), [&](const QStringList &style) {
            return style[2] == name;
        });
        const QColor current(settings.value(styleKey((*first)[1].toInt()), (*first)[3]).toString());
        const auto colour = QColorDialog::getColor(current, this, name + " Colour");
        if (!colour.isValid()) return;
        for (const auto &style : styles)
            if (style[2] == name) settings.setValue(styleKey(style[1].toInt()), colour.name());
        setScheme(scheme);
    }

    void chooseScheme()
    {
        QStringList names;
        for (const auto &entry : schemes) names << entry.name;
        bool ok;
        auto name = QInputDialog::getItem(this, "Syntax Scheme", "Scheme", names, scheme, false, &ok);
        if (ok) setScheme(names.indexOf(name));
    }

    void lineEnding(Editor::EolMode mode)
    {
        if (edit->isReadOnly()) return;
        edit->setEolMode(mode);
        edit->convertEols(mode);
        updateStatus();
    }

    bool mayDiscard()
    {
        if (!dirty()) return true;
        const auto answer = QMessageBox::warning(this, "Notepad2 Linux", "Save changes to this document?",
            QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel, QMessageBox::Save);
        return answer == QMessageBox::Discard || (answer == QMessageBox::Save && save());
    }

    void open(bool chooseEncoding = false)
    {
        const auto file = QFileDialog::getOpenFileName(this, "Open", path);
        if (file.isEmpty()) return;
        QString charset;
        if (chooseEncoding) {
            bool ok;
            charset = QInputDialog::getItem(this, "Open with Encoding", "Encoding", encodings, 0, false, &ok);
            if (!ok) return;
        }
        if (mayDiscard()) load(file, charset);
    }

    bool save(bool choosePath = false, bool copy = false)
    {
        if (!choosePath && edit->isReadOnly()) return save(true);
        const auto target = choosePath || path.isEmpty()
            ? QFileDialog::getSaveFileName(this, copy ? "Save Copy" : "Save As", path) : path;
        if (target.isEmpty()) return false;
        return write(target, copy);
    }

public:
    bool write(const QString &target, bool copy = false)
    {
        if (copy && !path.isEmpty() && QFileInfo(target) == QFileInfo(path))
            return error("Save Copy failed", "Choose a different file for the copy.");
        if (!path.isEmpty() && QFileInfo(target) == QFileInfo(path) && changedOnDisk &&
            QMessageBox::question(this, "File Changed on Disk",
                "Overwrite the file with the version in the editor?") != QMessageBox::Yes)
            return false;
        auto codec = codecFor(encoding);
        const auto text = edit->text();
        if (!codec || !codec->canEncode(text))
            return error("Save failed", "The document contains characters unavailable in " + encoding + ".");
        QTextCodec::ConverterState state(QTextCodec::IgnoreHeader);
        auto data = headerFor(encoding) + codec->fromUnicode(text.constData(), text.size(), &state);
        QSaveFile file(target);
        if (!file.open(QIODevice::WriteOnly) || file.write(data) != data.size())
            return error("Save failed", file.errorString());
        if (!copy && watcher.files().contains(path)) watcher.removePath(path);
        if (!file.commit()) {
            if (!copy) watchDocument();
            return error("Save failed", file.errorString());
        }
        if (copy) return true;
        if (path != target) {
            path = target;
            readOnly->setChecked(false);
            setScheme(detectScheme());
        }
        remember(path);
        savedEncoding = encoding;
        changedOnDisk = false;
        watchDocument();
        statusBar()->clearMessage();
        edit->setModified(false);
        updateTitle();
        return true;
    }

private:
    void remember(const QString &filename)
    {
        recent.removeAll(filename);
        recent.prepend(filename);
        while (recent.size() > 10) recent.removeLast();
        settings.setValue("recent", recent);
        updateRecent();
    }
    void updateRecent()
    {
        recentMenu->clear();
        for (const auto &name : recent) {
            auto item = recentMenu->addAction(QString(name).replace("&", "&&"));
            connect(item, &QAction::triggered, this, [this, name] {
                if (mayDiscard()) QTimer::singleShot(0, this, [this, name] { load(name); });
            });
        }
        recentMenu->setEnabled(!recent.isEmpty());
    }

    int utf16Offset(int byteOffset) const
    {
        return QString::fromUtf8(edit->bytes(0, byteOffset).constData(), byteOffset).size();
    }

    void selectMatch(const QString &text, const QRegularExpressionMatch &match)
    {
        const int start = text.left(match.capturedStart()).toUtf8().size();
        const int end = start + match.captured().toUtf8().size();
        edit->SendScintilla(Editor::SCI_SETSEL, start, end);
        edit->ensureCursorVisible();
        lastEmptyMatch = start == end ? start : -1;
    }

    bool find(bool forward)
    {
        const auto text = edit->text();
        const auto expression = pattern();
        if (!expression.isValid() || query.isEmpty()) return false;
        int caret = edit->SendScintilla(Editor::SCI_GETCURRENTPOS);
        const int anchor = edit->SendScintilla(Editor::SCI_GETANCHOR);
        int start = utf16Offset(forward ? std::max(caret, anchor) : std::min(caret, anchor));
        if (forward && caret == anchor && caret == lastEmptyMatch)
            start = caret < edit->length()
                ? utf16Offset(edit->SendScintilla(Editor::SCI_POSITIONAFTER, caret)) : text.size() + 1;
        QRegularExpressionMatch match;
        if (forward) {
            if (start <= text.size()) match = expression.match(text, start);
            if (!match.hasMatch()) match = expression.match(text);
        } else {
            auto matches = expression.globalMatch(text);
            QRegularExpressionMatch last;
            while (matches.hasNext()) {
                last = matches.next();
                if (last.capturedStart() < start && last.capturedEnd() <= start)
                    match = last;
            }
            if (!match.hasMatch()) match = last;
        }
        if (!match.hasMatch()) {
            statusBar()->showMessage("Text not found", 2500);
            return false;
        }
        selectMatch(text, match);
        return true;
    }
    void findOrPrompt(bool forward)
    {
        if (query.isEmpty()) searchDialog(false);
        else find(forward);
    }

    QRegularExpression pattern() const
    {
        auto source = regex ? query : QRegularExpression::escape(query);
        if (wholeWord) source = "\\b(?:" + source + ")\\b";
        return QRegularExpression(source, QRegularExpression::UseUnicodePropertiesOption |
            (matchCase ? QRegularExpression::NoPatternOption : QRegularExpression::CaseInsensitiveOption));
    }

    void searchDialog(bool replace)
    {
        QDialog dialog(this);
        dialog.setWindowTitle(replace ? "Replace" : "Find");
        QFormLayout form(&dialog);
        const auto selection = edit->selectedText();
        QLineEdit needle(selection.isEmpty() || selection.contains(QRegularExpression("[\\r\\n]")) ? query : selection);
        QLineEdit substitute(replacement);
        QCheckBox caseBox("Match case"), wordBox("Whole word"), regexBox("Regular expression");
        caseBox.setChecked(matchCase);
        wordBox.setChecked(wholeWord);
        regexBox.setChecked(regex);
        form.addRow("Find what", &needle);
        if (replace) form.addRow("Replace with", &substitute);
        form.addRow(&caseBox);
        form.addRow(&wordBox);
        form.addRow(&regexBox);
        QDialogButtonBox buttons(QDialogButtonBox::Close);
        auto next = buttons.addButton("Find Next", QDialogButtonBox::ActionRole);
        next->setDefault(true);
        form.addRow(&buttons);
        connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
        auto read = [&] {
            if (query != needle.text() || regex != regexBox.isChecked() ||
                matchCase != caseBox.isChecked() || wholeWord != wordBox.isChecked()) lastEmptyMatch = -1;
            query = needle.text();
            replacement = substitute.text();
            matchCase = caseBox.isChecked();
            wholeWord = wordBox.isChecked();
            regex = regexBox.isChecked();
            if (query.isEmpty()) return false;
            if (!pattern().isValid()) return error("Invalid search pattern", pattern().errorString());
            return true;
        };
        connect(next, &QPushButton::clicked, &dialog, [&] {
            if (read() && find(true) && !replace) dialog.accept();
        });
        if (replace) {
            auto one = buttons.addButton("Replace Next", QDialogButtonBox::ActionRole);
            auto all = buttons.addButton("Replace All", QDialogButtonBox::ActionRole);
            one->setEnabled(!edit->isReadOnly());
            all->setEnabled(!edit->isReadOnly());
            connect(one, &QPushButton::clicked, &dialog, [&] {
                if (!read()) return;
                auto selection = [this] {
                    const int caret = edit->SendScintilla(Editor::SCI_GETCURRENTPOS);
                    const int anchor = edit->SendScintilla(Editor::SCI_GETANCHOR);
                    return qMakePair(std::min(caret, anchor), std::max(caret, anchor));
                };
                auto range = selection();
                const auto text = edit->text();
                const auto expression = pattern();
                auto match = expression.match(text, utf16Offset(range.first));
                if (!match.hasMatch() || match.capturedStart() != utf16Offset(range.first) ||
                    match.capturedEnd() != utf16Offset(range.second)) {
                    if (!find(true)) return;
                    range = selection();
                    match = expression.match(text, utf16Offset(range.first));
                }
                auto updated = replacement;
                if (regex) {
                    const QRegularExpression reference(R"(\\([1-9][0-9]?))");
                    auto references = reference.globalMatch(replacement);
                    int delta = 0;
                    while (references.hasNext()) {
                        const auto ref = references.next();
                        const int index = ref.captured(1).toInt();
                        if (index > match.lastCapturedIndex()) continue;
                        const auto value = match.captured(index);
                        updated.replace(ref.capturedStart() + delta, ref.capturedLength(), value);
                        delta += value.size() - ref.capturedLength();
                    }
                }
                edit->replaceSelectedText(updated);
                lastEmptyMatch = match.capturedLength() == 0
                    ? edit->SendScintilla(Editor::SCI_GETCURRENTPOS) : -1;
                find(true);
            });
            connect(all, &QPushButton::clicked, &dialog, [&] {
                if (!read()) return;
                auto text = edit->text();
                int count = 0;
                auto matches = pattern().globalMatch(text);
                while (matches.hasNext()) { matches.next(); ++count; }
                if (count) {
                    text.replace(pattern(), replacement);
                    edit->beginUndoAction();
                    edit->selectAll();
                    edit->replaceSelectedText(text);
                    edit->endUndoAction();
                }
                dialog.accept();
                statusBar()->showMessage(QString("%1 replacements").arg(count), 3000);
            });
        }
        needle.selectAll();
        needle.setFocus();
        dialog.exec();
    }

    void transformLines(const std::function<void(QStringList &)> &apply, bool current = false)
    {
        if (edit->isReadOnly()) return;
        int first = 0, last = edit->lines() - 1, startIndex, endIndex;
        const bool selected = edit->hasSelectedText();
        if (selected) {
            edit->getSelection(&first, &startIndex, &last, &endIndex);
            if (last > first && endIndex == 0) --last;
        } else if (current) {
            edit->getCursorPosition(&first, &startIndex);
            last = first;
        }
        if (last == edit->lines() - 1 && last > first && edit->text(last).isEmpty()) --last;
        auto breaks = QRegularExpression("\\r\\n|\\r|\\n");
        QStringList items, endings;
        for (int line = first; line <= last; ++line) {
            auto text = edit->text(line);
            auto ending = breaks.match(text).captured();
            text.chop(ending.size());
            items << text;
            endings << ending;
        }
        const auto original = items;
        apply(items);
        if (original == items) return;
        QString output;
        for (int i = 0; i < items.size(); ++i)
            output += items[i] + (i + 1 == items.size() ? endings.last() : endings[i]);
        const int start = edit->positionFromLineIndex(first, 0);
        const int end = last + 1 < edit->lines() ? edit->positionFromLineIndex(last + 1, 0)
                                               : edit->SendScintilla(Editor::SCI_GETLENGTH);
        const auto bytes = output.toUtf8();
        edit->beginUndoAction();
        edit->SendScintilla(Editor::SCI_SETTARGETRANGE, start, end);
        edit->SendScintilla(Editor::SCI_REPLACETARGET, static_cast<uintptr_t>(bytes.size()), bytes.constData());
        edit->endUndoAction();
        edit->SendScintilla(Editor::SCI_SETSEL, start, selected ? start + bytes.size() : start);
    }

    void commentLines()
    {
        const QString name = schemes[scheme].name;
        QString mark;
        if (QStringList{"C / C++", "C#", "Java", "JavaScript", "TypeScript", "Rust", "Go", "Kotlin"}.contains(name)) mark = "//";
        else if (QStringList{"Python", "Shell Script", "Ruby", "Perl", "Makefile", "Tcl", "YAML", "CMake", "PowerShell"}.contains(name)) mark = "#";
        else if (QStringList{"SQL", "Lua"}.contains(name)) mark = "--";
        else if (name == "INI / Properties") mark = ";";
        else { statusBar()->showMessage("No line comment for this scheme", 2500); return; }
        transformLines([&](QStringList &items) {
            const auto indent = QRegularExpression("^[ \\t]*");
            auto commented = [&](const QString &line) { return line.trimmed().startsWith(mark); };
            const bool remove = std::all_of(items.begin(), items.end(), [&](const QString &line) {
                return line.trimmed().isEmpty() || commented(line);
            });
            for (auto &line : items) {
                if (line.trimmed().isEmpty()) continue;
                const int start = indent.match(line).capturedLength();
                if (remove) line.remove(start, mark.size() + (line.mid(start + mark.size(), 1) == " "));
                else line.insert(start, mark + " ");
            }
        }, true);
    }
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setOrganizationName("Notepad2Linux");
    app.setApplicationName("Notepad2 Linux");
    app.setApplicationVersion("0.2.1");
    QCommandLineParser arguments;
    arguments.setApplicationDescription("A single-document Linux port of Notepad2.");
    arguments.addHelpOption();
    arguments.addVersionOption();
    arguments.addPositionalArgument("file", "Text file to open.", "[file]");
    QCommandLineOption render("render-preview", "Save a preview image and exit.", "output");
    QCommandLineOption write("round-trip", "Open a file, save a copy and exit.", "output");
    arguments.addOption(render);
    arguments.addOption(write);
    arguments.process(app);
    Window window;
    window.show();
    const auto files = arguments.positionalArguments();
    if (!files.isEmpty() && !window.load(files.first())) return 1;
    if (arguments.isSet(write)) return window.write(arguments.value(write), true) ? 0 : 1;
    if (arguments.isSet(render)) {
        app.processEvents();
        return window.grab().save(arguments.value(render)) ? 0 : 1;
    }
    return app.exec();
}
