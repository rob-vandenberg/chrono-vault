# The Chrono Quick Library

The windows and controls every Chrono program shares, made with Qt Quick: the main window, dialog boxes and dialog windows with their own
modal, the Preferences window and its pages, the keyboard shortcuts, import and export, the windows for files, folders and colors, the
controls themselves, the look, the UI scaling and the font scaling, the regional formats, the preview panel, the answer to a drop, the About box, the restart
and the update. C++20 and QML, Qt 6.10 or later. Nothing of Qt Widgets is in it, because it must work on computers and on phones. The version
is in `CMakeLists.txt`.

**For the coding chat of a Chrono program:** this page and the pages in `docs/` are all you need to put your program on this library. Read
them, find in your program what each group replaces (the tables below say what to look for), and then offer the owner a changelist for the
switch, in the order of [Switching a program to the library](#switching-a-program-to-the-library). It works for three kinds of programs:

1. **A program with the Chrono C++ library** (`chrono-cpp-library`, made with Qt Widgets): its table is
   [From the Chrono C++ library](#from-the-chrono-c-library).
2. **A program with Qt Widgets and copies of its own**: its table is [From Qt Widgets](#from-qt-widgets).
3. **A program in Qt Quick with copies of its own**: a style, dialogs, a settings window. Its table is [From Qt Quick](#from-qt-quick).

The two libraries stand beside each other. New work is done here; the owner decides when a program changes over.

## What it holds

| Folder | What it is | Page |
|---|---|---|
| `src/chrono_quick/program/` | The program as the library knows it: name, version, settings, language, theme, scaling, updates (`CProgram`), and `-nograb` | [What a program must provide](#what-a-program-must-provide) |
| `src/chrono_quick/look/` | The color table and its UI themes, the UI scaling, the font scaling, the font, the icons, window places, the letters pressed with Alt | [look and scaling](docs/look-and-scaling.md) |
| `src/chrono_quick/controls/` | Every control: texts, buttons, fields, menus, lists, tables, trees, tabs, splitters | [controls](docs/controls.md), [icon button](docs/icon-button.md), [pop-up placement](docs/popup-placement.md) |
| `src/chrono_quick/dialog/` | The main window, dialog boxes, dialog windows and our own modal | [dialog box](docs/dialog-box.md), [dialog window](docs/dialog-window.md), [message box](docs/message-box.md), [window blocker](docs/window-blocker.md) |
| `src/chrono_quick/sections_window/` | A window with a list of sections and their pages; Preferences; Keyboard Shortcuts | [sections window](docs/sections-window.md), [Preferences window](docs/preferences-window.md), [keyboard shortcuts](docs/keyboard-shortcuts.md) |
| `src/chrono_quick/import_export/` | The one import and the one export of a program | [import and export](docs/import-and-export.md) |
| `src/chrono_quick/regional_formats/` | How dates, times, numbers, currency, measurements and temperatures are written; older programs call it Localization | [regional formats](docs/regional-formats.md) |
| `src/chrono_quick/files/` | The windows to open, save and choose a folder | [file windows](docs/file-windows.md) |
| `src/chrono_quick/color_picker/` | The window to choose a color | [color picker](docs/color-picker.md) |
| `src/chrono_quick/preview_panel/` | The preview panel beside a list | [preview panel](docs/preview-panel.md) |
| `src/chrono_quick/drag_and_drop/` | Where things are dropped, and what became of what was dragged away | [drag and drop](docs/drag-and-drop.md) |
| `src/chrono_quick/about_box/` | The About box | [About box](docs/about-box.md) |
| `src/chrono_quick/program_restart/` | Starting the program again | [restart](docs/restart.md) |
| `src/chrono_quick/updates/` | The update check, and the boxes of an update | [updates](docs/updates.md) |
| `src/chrono_quick/web/` | Reading pages and files from the web, with Qt's network or as a browser (optional) | [reading websites](docs/web-reader.md) |
| `src/chrono_quick/vs_code_themes/` | Color themes of VS Code, read and written | [import and export](docs/import-and-export.md) |
| `src/ui-themes/` and `ui-theme-editor/` | The built-in UI themes as files, and the program that makes them | [UI Theme Editor](docs/ui-theme-editor.md) |
| `translations/` and `cmake/` | The texts of the library in 13 languages, for Poedit, and the build's own scripts | [translations](docs/translations.md) |
| `tests/` | The tests of the library, and how a program tests its own windows | [testing a program](docs/testing.md) |

`art/` holds the icons of the library, `fonts/` the Noto Sans fonts (SIL Open Font License, `fonts/OFL.txt`), `example/` a small program with
every control and window. Every class and QML type, and what it is built on: [class overview](docs/class-hierarchy.md).

## What each group replaces, and what the program gives it

Look in your program for the code in the second column. The names are the usual ones in Chrono programs; what the user sees tells you where it
is when the names differ. The third column says what the program hands in; everything else is the library's.

| Group | What to look for in your program | What takes its place, and what your program gives it |
|---|---|---|
| Program, look and scaling | A theme or palette file with colors, a scaling setting (50% to 200%), a style, code for font sizes, code for the icons of dark and light, letters underlined while Alt is held, a language switch | `CProgram::start()` with a `ProgramFacts` in `main()`; its own icons in `:/art/icons-dark/` and `:/art/icons-light/`; colors of its own as [UI theme files](docs/look-and-scaling.md) |
| Controls | Every button, box, field, menu, list, tab and bar | The `C...` control with the same task ([controls](docs/controls.md)). A program never uses a control of Qt itself |
| Main window | The main window, and code that keeps its size and place | `CWindow` with its `title`, `placeKey` and `firstSize`; its contents |
| Dialog box | A box that tells or asks something and is closed by a button | `CDialogBox` with `type`, `title`, `text`, `buttons` |
| Dialog window | A window with fields or a page of its own, over or beside the main window | `CDialogWindow` with its contents, `buttons`, `firstSize`, and `isBlocking` when the rest of the program waits |
| Modal | `exec()`, `setModal()`, `modality`, `modal: true` | Nothing: every dialog blocks by itself ([window blocker](docs/window-blocker.md)). A program never uses Qt's modal |
| Preferences window | A preferences or settings dialog with a list of sections at the left, pages at the right, OK, Apply, Cancel, Restore Defaults, Import and Export | `CPreferencesWindow`; each page of its own as a `CSettingsSection` |
| General page | The page with language, theme, scaling, update check and factory reset | `CGeneralSection`: nothing, it works with `CProgram`; the program's own groups go inside it |
| Regional Formats page | A Localization or Regional Formats page | `CRegionalFormatsSection` with the `groups` the program uses; the program writes its dates and numbers with `CFormats` |
| Keyboard shortcuts | A page or window with Add and Remove per command, a question about a key in use, keys of two in a row (Ctrl+K, Ctrl+C) | `CShortcutsWindow`, and in C++ a `CCommandKeys` with the commands and their first keys, or a `CShortcutProgram` of its own |
| Import and export | Import and Export of **settings, UI themes, editor themes, shortcuts and languages of the user**: the menu items, their windows, and the code that reads and writes their files. Import and export of the program's own documents or data, such as the items of a vault, stay the program's. A program with both gives them names that tell them apart, which the owner decides | `CImportExport`, given to both settings windows; a `CProgramParts` in C++ only for a program with editor themes or languages of the user |
| Windows for files | A window to open, to save, to choose a folder, and code that remembers its folder | `CFileDialog` with its `mode`, `nameFilters` and `folder` |
| Window for a color | A color picker | `CColourPicker` |
| Preview panel | A panel with details beside a list, with a bar between them | `CPreviewPanel` with a `CPreviewSwitch` |
| Drop | Code that accepts files or things of the program that are dropped; a drag between two instances | `CDropArea`; for what is dragged away a `CDropSender` in C++ |
| About box | An About window with icon, name, version, copyright, link, license and Check for Update | `CAboutBox`: nothing, all of it is in `ProgramFacts` |
| Restart | Code that starts the program again after a factory reset or an update | `CProgramRestart::ask()`, and `CProgramRestart::run()` last in `main()` |
| Reading websites | `QNetworkAccessManager` for pages and files; code for cookies, redirects and encodings; a curl of the program's own | `CWebReader`. To read as a browser: `set(CHRONO_QUICK_WEB_BROWSER ON)` ([reading websites](docs/web-reader.md)) |
| Updates | A check against the releases on GitHub, windows of an update, a download and an install | `CUpdateSteps` in the main window, and `CProgram.updater.startAutomaticChecks()`; the program's repository in `ProgramFacts` |

### What the library doesn't have

Look for these in your program first: each one is a question to the owner before the work starts. The answer is one of three: the library gets it, the program makes it itself, or the program goes without ([rule 5](#rules-of-the-library)).

1. **Lists**: a tree with columns, a header, tick boxes or more than one row chosen; a tree with thousands of rows (`CTree` makes all its rows); in a table a color, a font, a tooltip, a control, a tick box or a click for one cell, typing in a cell, a text that is cut in the middle (it is cut at its end), rows that can't be chosen while the list still scrolls, another height of the rows, columns that the user drags to another place, a menu on the header or buttons in it; dragging rows out of a table or a tree; choosing more than one item in a grid or a list other than `CTable`.
2. **Panels and bars**: windows inside the main window (`QMdiArea`), panels that the user moves, tears off or stacks; toolbars that the user moves or locks, or that put the buttons that don't fit behind a "more" button (a `Flow` puts them in a second row); tabs that close, move, or are dragged to another window.
3. **Fields**: a date, a time, a calendar, a choice of a font with samples, a dropdown with a line between its choices or one that can be typed in, a rich text editor, an editor for large files.
4. **Keyboard Shortcuts**: a row that is shown but can't be changed, such as one for Esc; a question for a key that knows of changes which aren't in use yet.
5. **Menus** that reach outside their window, a menu bar that Alt alone goes into, and more choices in the right-click menu of a text field. (A bold choice is there: `font.bold: true` on its `CMenuItem`.)
6. **The system**: a tray icon ([rule 5](#rules-of-the-library) has the exception for it), printing, a sound, notifications of the desktop, files on the network in the windows for files.
7. **Windows** without a title bar of the desktop, and a question in the middle of an import other than about shortcuts.

### From the Chrono C++ library

The classes keep their names and their task, and what was made with `new` in C++ is written in QML. The functions and classes without a window
are the same code: only the namespace is `chrono_quick`, and the include folder `chrono_quick/`.

| In the program now | Here |
|---|---|
| `QApplication::setStyle(new chrono::ScaledStyle(...))`, `chrono::useLibraryLook()`, `chrono::UnderlinedLetters::follow()` | All three gone: `CProgram::start()` does it |
| `chrono::useTheme(theme)`, `chrono::setProgramScale(percent)`, the program's own reading and keeping of language, theme and scaling | Gone: `CProgram` reads, shows, keeps and puts them back. In code: `CProgram::instance()->setTheme()`, `setScale()`, `setLanguage()`, `save()` |
| `CGeneralProgram` | Gone: `ProgramFacts` and `CProgram` |
| `CGeneralProgram::updater()`, a `CUpdater` of the program | `CProgram::instance()->updater()`, made by `start()` |
| `CGeneralProgram::customTheme()`, `CCustomUiTheme` | `CProgram::instance()->customTheme()`, made by `start()`; its file is `<settings file>-custom-theme.json` |
| `chrono::useApplicationColours(...)` | `chrono_quick::useApplicationColours(...)`, before `CProgram::start()`, with the same files |
| `coloursOf(widget).colour(ColourRole::X)` | `CStyle.colours.x` in QML, with the name of the role in small first letter: `ColourRole::TextSecondary` is `CStyle.colours.textSecondary`. In C++ `CColours::ofProgram()->table()` |
| `giveOwnColours(window, table)` | `CStyle.colours: <a CColours>` on the window |
| `WindowPlace`, `CWindowLook`, `keepPlaceOfDialog()`, `chrono::centreOnMainWindow()`, `setMainWindowOf()` | `placeKey`, `firstSize` and `transientParent` of `CWindow`, `CDialogWindow`, `CFileDialog`; `CWindowPlace` for another window |
| `toolbarIcon(name)` | `CIcons.source(name, CStyle.colours.isDark)` or `CIcon { name: ... }` |
| `scaledSize()`, `exactFont()`, `CWrappedLabel` | `<size at 100%> * CScale.factor`, and `CText`, which is exact by itself and wraps with `wrapMode` |
| `CDialogBox`, `CDialogWindow`, `CDialog::Button(CDialog::Ok, tr("Import"))` | `CDialogBox { }`, `CDialogWindow { }`, `{button: CStandardButton.Ok, text: qsTr("Import")}` |
| The answer of `exec()` or `ask()` in the next line | Gone: a dialog here never holds up the code. What comes after the answer stands in `onFinished` |
| `CDialogBox::setPart(widget)` | The items written inside the `CDialogBox` |
| `CDialogWindow::setMessageLine(label)` | A `CText` in `aboveButtons`' place: the last item of the contents; in a window with sections `message` |
| `CMessageBox` | [message box](docs/message-box.md): a `CDialogBox` for each use of it |
| `CWindowBlocker::ask(&dialog)` for a dialog of Qt | Gone: no dialog of Qt is used |
| `CWindowBlocker::close(window)`, `current()` | The same names: `CWindowBlocker.close(window)`, `CWindowBlocker.current` |
| `CPopupPlacement` | Gone: menus and lists open inside their window ([pop-up placement](docs/popup-placement.md)) |
| `CSectionsWindow`, `CPreferencesWindow`, `CSettingsSection`, `CSettingsPart` | `CSectionsWindow { }`, `CPreferencesWindow { }`, `CSettingsSection { }`; a `CSettingsPart` becomes an object with the same functions in `parts` ([Preferences window](docs/preferences-window.md)) |
| `CRegionalFormatsSection::Shown`, a `CRegionalFormats` of the program | `groups`, `hasCurrency` and `hasLongDate` of the page; the program's one `CFormats` |
| `CSettingsButtons`, `CSectionKeys` | `CSettingsWindow`, a window with sections with OK, Apply, Cancel, Restore Defaults and the question about unsaved changes (its pages are `CSettingsSection`s, `closeQuestion` is the question; without `importExport` it has no Import and Export); the keys are `searchKeys`, `previousKeys`, `nextKeys` and `otherKeys` of `CSectionsWindow`, and `CSectionKeys::isReserved()` is `CWindowKeys::isReserved()` |
| `CShortcutProgram`, `CKeyPairs`, `CKeyQuestion` | `CShortcutProgram` is the same class, handed in with `CShortcuts::setProgram()`, but for `editOwn(id, done)`, which has no parent window and gives its answer with `done` ([keyboard shortcuts](docs/keyboard-shortcuts.md#a-program-with-other-needs)); `CWindowKeys` runs keys of two in a row; `CKeyQuestion { }` |
| `CImportExport` with `CWindowParts`, `CProgramParts` | `CImportExport { }`; `CProgramParts` is the same idea, handed in with `CExchange::setParts()`, and holds only what the windows don't have |
| `CSaveFileDialog`, `QFileDialog`, `QColorDialog` | `CFileDialog { }`, `CColourPicker { }` |
| `CIconButton(size, ...)`, `CPreviewPanel(section, ...)`, `CDropSender` | `CIconButton { size: 24 }`, `CPreviewPanel { list: ...; panel: ... }`, the same `CDropSender` |
| `new CUpdateSteps(updater, mainWindow)`, `offerWhenFound()`, `serve(aboutBox)` | `CUpdateSteps { window: mainWindow }`; it serves the About box by itself |

**UI theme files, files of an export and themes of VS Code are the same files in both libraries**, so users can pass them from one program to
another whatever library it has.

### From Qt Widgets

A window of Qt Widgets can't stay beside the windows of this library: that was never tried, a phone knows no Qt Widgets, and a program links
`Qt6::Widgets` no more when it is done. So every window of the program is written again in QML. The work of the program (reading files,
calculating, settings, network) stays in C++ and gets no window code: a class with `Q_OBJECT`, `QML_ELEMENT` and `Q_PROPERTY` hands it to QML.
Lists and trees with many rows stay a `QAbstractItemModel` in C++.

| In the program now | Here |
|---|---|
| `QApplication` | `QGuiApplication` |
| `QMainWindow`, `QMenuBar`, `QToolBar`, `QStatusBar` | `CWindow`, `CMenuBar`; a row of `CIconButton` or flat `CButton`; a row with `CText` at the bottom |
| `QAction` with a shortcut | `Action` of `QtQuick.Templates` for the menu item, and one `Shortcut` for its keys ([keyboard shortcuts](docs/keyboard-shortcuts.md)) |
| `QMessageBox`, an own message box | `CDialogBox` |
| `QDialog` | `CDialogWindow` |
| `QFileDialog`, `QColorDialog`, `QInputDialog` | `CFileDialog`, `CColourPicker`, a `CDialogBox` with a `CTextField` in it |
| `QLabel`, `QLineEdit`, `QTextEdit`, `QPlainTextEdit` | `CText` or `CLabel`, `CTextField`, `CTextArea`. An editor for large files is no part of the library |
| `QPushButton`, `QToolButton`, `QCheckBox`, `QRadioButton`, `QComboBox`, `QSpinBox`, `QSlider`, `QProgressBar` | `CButton`, `CIconButton`, `CTickBox`, `CRadioButton`, `CDropDown`, `CNumberField`, `CSlider`, `CProgressBar` |
| `QDoubleSpinBox` | `CNumberField`, [with decimals](docs/controls.md#a-number-with-decimals) |
| `QFontComboBox`, `QFontDialog`, `QDateEdit`, `QTimeEdit`, `QCalendarWidget` | Not in the library: ask the owner. A `CDropDown` with `Qt.fontFamilies()` is a list of fonts |
| `QGroupBox`, `QTabWidget`, `QSplitter`, `QScrollArea`, `QListView`, `QTableView`, `QTreeView` | `CGroupBox`, `CTabBar`, `CSplitView`, `CScrollView`, a `ListView` with `CListRow`, `CTable`, `CTree` |
| A widget with a `paintEvent()` of its own | A `QQuickItem` with a scene graph, or a `QQuickPaintedItem`, of the program; it takes its colors from `CStyle.colours` |
| `QSystemTrayIcon` | Not in the library, and `QSystemTrayIcon` and the one of `Qt.labs.platform` need Qt Widgets. When the owner agrees ([rule 5](#rules-of-the-library)), a program makes its own on Qt's private `QPlatformSystemTrayIcon` (`Qt6::GuiPrivate`): on Linux from `QGenericUnixTheme`, never from the theme of the desktop, because the plugin of KDE makes the menu with Qt Widgets and ends a program without them; on Windows from the platform's theme. Its menu is made of the `QPlatformMenu` and `QPlatformMenuItem` that `createMenu()` gives, and a click on it is the signal `activated()`. It works where the desktop has the tray of today (StatusNotifierItem). Say it to the owner before the switch |
| A key handled in `keyPressEvent()` | A `Shortcut`; which of the two gets a key that a list uses too, and a key that is held: [keyboard shortcuts](docs/keyboard-shortcuts.md) |
| Full screen, a window that starts minimized | [The main window](docs/dialog-window.md#the-main-window) |
| `QToolBar` that the user moves or locks, `QDockWidget`, panels that the user moves, tears off or stacks | Not in the library: `CSplitView` has fixed places. Ask the owner whether the library gets it or the program makes it |
| Tabs with a close button, that the user moves or drags to another instance | Not in `CTabBar`: ask the owner in the same way. The drag itself is there: [drag and drop](docs/drag-and-drop.md) |
| `QApplication::beep()`, `QWhatsThis`, `QSystemTrayIcon::showMessage()` | Gone with Qt Widgets, and not in the library: ask the owner whether the program needs it |
| Printing (`QPrinter`, `QPrintDialog`) | Not in the library: say it to the owner |

What the library lacks for your program is a question to the owner; the program makes it itself only when the owner says so
([rule 5](#rules-of-the-library)).

### From Qt Quick

| In the program now | Here |
|---|---|
| A folder with a style of its own (`Button.qml`, `ComboBox.qml`, `qtquickcontrols2.conf`, `QQuickStyle::setStyle()`) | Gone. In every QML file `import QtQuick.Controls` goes, and each control gets its name with C: `Button` is `CButton`, `CheckBox` `CTickBox`, `ComboBox` `CDropDown`, `SpinBox` `CNumberField`, `ItemDelegate` `CListRow`, `Label` `CText`, `TextField` `CTextField`, `ToolButton` `CIconButton` or a flat `CButton` |
| Colors from `palette` or an own theme object | `CStyle.colours` |
| An own scale object | `CScale.factor` |
| `ApplicationWindow` | `CWindow`, with a `CMenuBar` as the first item of its layout |
| `Dialog`, `Popup`, a `Window` with `modality` | `CDialogBox` or `CDialogWindow`, a window of its own |
| `MessageDialog`, `FileDialog`, `FolderDialog`, `ColorDialog` of `QtQuick.Dialogs` or `Qt.labs.platform` | `CDialogBox`, `CFileDialog`, `CColourPicker`. `Qt.labs.platform` goes: it links Qt Widgets |
| An own settings window, updates, About window, code for window places | `CPreferencesWindow`, `CUpdateSteps`, `CAboutBox`, `placeKey` |
| `Action` and `Shortcut` with a fixed key | An `Action` of `QtQuick.Templates`, and a `Shortcut` with the keys of `CShortcuts` |
| A tray icon | See `QSystemTrayIcon` in the table above |

## The CMake lines

A program has **its own copy of the library, in the folder `chrono-quick-library` inside its project**. The copy is a finished version, fetched
from the library's repository on GitHub by its version tag, and it is committed with the program. So one clone of the program is enough to build it, on
every computer and in the container that makes the packages, and the program's git says which version of the library is in it.

The copy is fetched with the script of the Chrono projects, in the folder of the program. Without a version it takes the newest one on GitHub:

```bash
./fetch-library.sh
```

In the program's top-level `CMakeLists.txt`, after its `find_package(Qt6 ...)` and before the folder with its windows, stands one line for the library.
The two lines above it are the program's own: without the first the program doesn't compile, and without the second CMake stops at its QML module:

```cmake
set(CMAKE_CXX_STANDARD 20)
qt_standard_project_setup(REQUIRES 6.10)
add_subdirectory(chrono-quick-library)
```

and with the program itself:

```cmake
qt_add_executable(chrono-example main.cpp)
qt_add_qml_module(chrono-example URI Chrono.Example VERSION 1.0 QML_FILES Main.qml)
target_link_libraries(chrono-example PRIVATE chrono_quick chrono_quickplugin)
```

1. **The copy is never changed by hand**, not for a fault either (rule 5 of [the library](#rules-of-the-library)). Another version comes in only as a whole, with the script.
2. **Nothing else is a source of the library.** A program, its build and its scripts never read, use or look for the folder in which the library is developed: it can hold a version that isn't finished.
   No `FetchContent` for the library, no symbolic link and no path to a folder outside the project.
3. **A newer version** of the library comes into a program only when somebody runs the script. Then read [Moving to version ...](#moving-to-version-) for every version in between, change what it asks, raise the program's own
   version, build and test. The new copy and the changes of the program go into git together. Updating one program changes no other.
4. **Where the library stands**: `${CMAKE_SOURCE_DIR}/chrono-quick-library` in CMake, `chrono-quick-library/` in the program's scripts. A script that copies chosen folders to the place where the packages are built names this folder too.
5. **What goes through all files of the project**, such as `lupdate`, a test that reads the source files or a `file(GLOB_RECURSE ...)`, leaves this folder out. The library has its own texts and tests, and its tests aren't built in a program.
6. The `find_package(Qt6 6.10 REQUIRED COMPONENTS ...)` of the program names what the program uses itself, and these, or CMake warns about targets it
   can't see: Core, Gui, Svg, Network, Concurrent, Qml, Quick and QuickControls2. The library finds its own, on Linux DBus too, and the private headers of Gui (on Debian and Ubuntu the package `qt6-base-private-dev`), on a phone
   QuickDialogs2. Warnings that "the qml plugin ... will not be linked" are of Qt itself and mean nothing: Qt's plugins are loaded when the program runs.

`chrono_quick` brings its include folder (`#include "chrono_quick/program/c_program.h"`), its Qt modules, icons, fonts, UI themes and
translations. `chrono_quickplugin` brings the QML module `Chrono.Quick`; it is a static plugin, so `main.cpp` also has
`Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)`. The library's tests, example and UI Theme Editor are built only when the library is built by itself; a program that opens the editor adds that folder too ([the windows of a program](docs/ui-theme-editor.md#the-windows-of-a-program)):

```bash
cmake -S . -B build -G Ninja && cmake --build build && ctest --test-dir build --output-on-failure
```

With `-DCHRONO_QUICK_FAST_BUILD=ON` the QML isn't compiled beforehand, so a build takes much less time. For work only, never for a package.

A program can link this library and the Chrono C++ library in one build: target, namespace, include folder and resources have other names. Windows of
both in one running program were never tried.

## What a program must provide

`main()`, one `QSettings`, and its windows in QML. This is a whole program; `example/` is a larger one.

```cpp
#include "chrono_quick/program/c_program.h"
#include "chrono_quick/program/qt_arguments.h"
#include "chrono_quick/program_restart/c_program_restart.h"
#include "chrono_quick/sections_window/c_command_keys.h"
#include "chrono_quick/sections_window/c_shortcuts.h"
#include "chrono_quick/updates/c_updater.h"

#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QSettings>
#include <QtQml/QQmlExtensionPlugin>

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)

using namespace chrono_quick;

int main(int argc, char* argv[])
{
    QtArguments arguments(argc, argv);                                        // 1
    QGuiApplication application(arguments.count(), arguments.values());
    QSettings settings("chrono-example", "chrono-example");                   // 2
    CProgram::start({.name = "Chrono Example", .version = "1.0.0", .repository = "owner/chrono-example",
                     .firstReleaseYear = 2026, .icon = ":/art/chrono-example.svg",
                     .licenseFile = "/opt/chrono-example/LICENSE", .settings = &settings,
                     .translations = ":/i18n/chrono-example_"});              // 3
    CCommandKeys keys([] { return QList<CShortcutProgram::Action>{
                               {"open", QCoreApplication::translate("Commands", "File"), QCoreApplication::translate("Commands", "Open")},
                               {"quit", QCoreApplication::translate("Commands", "File"), QCoreApplication::translate("Commands", "Quit")}}; },
                      {{"open", {"Ctrl+O"}}, {"quit", {"Ctrl+Q"}}}, &settings);
    CShortcuts::setProgram(&keys);                                            // 4
    CProgram* program = CProgram::instance();
    QObject::connect(program, &CProgram::restartRequested, [] { CProgramRestart::ask(); QCoreApplication::quit(); });  // 5
    if (CUpdater* updater = program->updater()) {
        QObject::connect(updater, &CUpdater::restartRequested, [updater] {
            CProgramRestart::ask({}, updater->installedProgramFile());
            QCoreApplication::quit();
        });
        QObject::connect(updater, &CUpdater::quitRequested, [] { QCoreApplication::quit(); });
    }
    int result = 1;
    {
        QQmlApplicationEngine engine;                                         // 6
        engine.loadFromModule("Chrono.Example", "Main");
        if (!engine.rootObjects().isEmpty())
            result = QGuiApplication::exec();
    }
    CProgramRestart::run();                                                   // 7
    return result;
}
```

1. `QtArguments` gives Qt the switch `-nograb` ([-nograb](#-nograb-every-qt-program)). It must live as long as the application. The program reads its
   own files and options from `argc` and `argv`, and file names on Windows from [`QCoreApplication::arguments()`](#-nograb-every-qt-program).
2. One `QSettings` for everything. For an option that starts the program without its settings, give it a `QSettings` with a file in a temporary folder: then nothing is read, and nothing is kept.
   For a theme for one run see [the theme](docs/look-and-scaling.md#the-theme). It is made before `start()` and lives until after the last window: windows write their places when they close.
3. `CProgram::start()` puts the font, the kept language, the UI theme and the UI scaling in use, and makes the updater. It comes after the
   application and `useApplicationColours()`, and before the first window. Of Qt's own facts about a program it sets only the window icon. What else yours sets, such as `setApplicationName()`, `setApplicationVersion()`,
   `setApplicationDisplayName()` and `setDesktopFileName()`, stays in `main()`, right after the application is made.
4. The commands and their first keys. It lives as long as the windows. A program without shortcuts leaves it out, with `CShortcutsWindow`.
5. Who asks for a new start: a factory reset (`CProgram`) and Restart after an update (`CUpdater`). The connection to the updater comes after
   `start()`, and it is needed: only it names the installed program file. `quitRequested` comes on Windows, where the setup needs the program closed.
   `QCoreApplication::quit()` closes the windows one by one, and a window that asks about unsaved work can stop it. When the user then stays, the
   window calls `CProgram.stay()`, or the next ordinary end would start the program again.
6. The engine stands in a block of its own, so that every window is gone before the last step.
7. Last in `main()`: starts the program again when somebody asked for it, else does nothing.

`Main.qml`:

```qml
import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import Chrono.Quick

CWindow {
    id: window
    title: CProgram.name
    firstSize: Qt.size(900, 600)
    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        CMenuBar {
            Layout.fillWidth: true
            CMenu {
                title: qsTr("&File")
                CMenuItem { action: openAction }
                CMenuSeparator {}
                CMenuItem { text: qsTr("&Import..."); onTriggered: exchange.importFiles(window) }
                CMenuItem { text: qsTr("&Export..."); onTriggered: exchange.exportFile(window) }
                CMenuSeparator {}
                CMenuItem { action: quitAction }
            }
            CMenu {
                title: qsTr("&Tools")
                CMenuItem { text: qsTr("&Preferences..."); onTriggered: preferences.open() }
                CMenuItem { text: qsTr("&Keyboard Shortcuts..."); onTriggered: shortcuts.open() }
            }
            CMenu {
                title: qsTr("&Help")
                CMenuItem { text: qsTr("&About"); onTriggered: about.open() }
            }
        }
        CText { text: qsTr("Hello"); Layout.margins: 12 * CScale.factor }
        Item { Layout.fillHeight: true }
    }

    // A command of a menu shows its key; one Shortcut runs all its keys.
    component Command: T.Action {
        property string commandId
        readonly property var keys: { CShortcuts.revision; return CShortcuts.keys(commandId) }
        property string shownKeys: { CShortcuts.revision; return CShortcuts.shown(commandId) }
    }
    Command { id: openAction; commandId: "open"; text: qsTr("&Open..."); onTriggered: files.ask() }
    Command { id: quitAction; commandId: "quit"; text: qsTr("&Quit"); onTriggered: Qt.quit() }
    Shortcut { sequences: openAction.keys; onActivated: openAction.trigger() }
    Shortcut { sequences: quitAction.keys; onActivated: quitAction.trigger() }

    CPreferencesWindow {
        id: preferences
        transientParent: window
        importExport: exchange
        CGeneralSection {}
        CRegionalFormatsSection {}
    }
    CShortcutsWindow { id: shortcuts; transientParent: window; importExport: exchange }
    CImportExport { id: exchange; preferences: preferences; shortcuts: shortcuts }
    CFileDialog { id: files; transientParent: window; onChosen: paths => console.log(paths[0]) }
    CAboutBox { id: about; transientParent: window }
    CUpdateSteps { window: window }
    Component.onCompleted: {
        open()
        if (CProgram.updater)
            CProgram.updater.startAutomaticChecks()
    }
}
```

`ProgramFacts`, field by field:

| Field | What it is | Without it |
|---|---|---|
| `name` | The name people read: titles, About box, texts of the update, and the name of the program in a file of an export | Required |
| `version` | `1.2.3`, without "v" | Required for updates |
| `repository` | `owner/name` on GitHub | No link in the About box, no updates |
| `firstReleaseYear` | The year in "Copyright ©" | "0" is shown |
| `icon` | The application icon as a resource, `:/art/chrono-example.svg`; `start()` makes it the icon of every window | No icon |
| `licenseFile` | The full path of the file with the license, or a resource | The About box shows an empty field |
| `settings` | A `QSettings` that lives as long as the windows | Nothing is kept, and there are no updates |
| `translations` | The beginning of the names of the program's own translations: `:/i18n/chrono-example_` for `:/i18n/chrono-example_nl.qm` ([translations](docs/translations.md)) | Only the library's texts are translated |
| `settingsGroup` | Where language, theme and scaling are kept: `<group>/language`, `<group>/theme`, `<group>/scale`, `<group>/fontScaling` | `program` |
| `hasUpdater` | `false` for a program that never looks for updates | `true` |
| `isThemeOfAll` | `false` for a program that gives its windows colors of their own ([look and scaling](docs/look-and-scaling.md)) | `true` |
| `hasLanguages` | `false` for a program in English only: General then has no Language | `true` |

**Icons.** The library asks for icons by name (`ok`, `cancel`, `message-warning`, ...). A program's own `:/art/icons-dark/<name>.svg` and
`:/art/icons-light/<name>.svg` come first; where it has none, the library's own are used. `CIcon` and `CIcons.source()` find the program's other icons
the same way.

**Colors.** No color stands in a program's code. A color is a role of the UI theme (`CStyle.colours.textSecondary`), or a color of the program's own in its
UI theme files ([look and scaling](docs/look-and-scaling.md)).

**Sizes.** Every size in QML is the size at 100% times `CScale.factor`. A fixed height or width that holds text grows with the [font scaling](docs/look-and-scaling.md#font-scaling) too.

## -nograb (every Qt program)

On X11, Qt takes the keyboard and the mouse of the whole desktop while a menu, dropdown list or pop-up in a window of its own is open; then no other program and
no desktop shortcut gets a key. So every program gives Qt the switch `-nograb` at every start. `QtArguments` adds it to the arguments that `QGuiApplication` gets.
The program reads its own files and options from its original `argc` and `argv`, because Qt on Wayland doesn't know the switch and leaves it in. The menus and lists
of the library open inside their window and take nothing; the switch is for what Qt opens itself, and every program keeps its test for it
([Switching a program](#switching-a-program-to-the-library), item 7).

**On Windows the switch means nothing**, and `QtArguments` hands on the arguments unchanged. A program that opens files takes its words there from `QCoreApplication::arguments()`, which gives a file name with every letter; `argv` can't hold them all. On Linux it takes them from its original `argv`, with `QFile::decodeName()`.

## Switching a program to the library

The changelist for the switch has these items, in this order. Each one names the files of your program it touches. Before it is finished the program doesn't run:
do the whole switch in one version, and don't ship a version that is half of it.

1. **CMake.**
   1. Fetch the newest version of the library into the program's folder `chrono-quick-library`, and add the line of [The CMake lines](#the-cmake-lines) to the top-level `CMakeLists.txt`.
   2. Link the program's targets, and those of its tests that need them, to `chrono_quick` and `chrono_quickplugin`.
   3. Take out `Qt6::Widgets`, `chrono_cpp` and its `FetchContent` lines, and every source file of a copy that item 3 deletes.
   4. Qt must be 6.10 or later, C++ must be C++20.
2. **`main()`.** As in [What a program must provide](#what-a-program-must-provide), in that order. Out go: `QApplication`, a style, `useLibraryLook()`, the reading of
   theme, scaling and language, an updater of its own. A program that must be started only once, or that reads options, does that itself, as before.
3. **Each group**, in this order, because the later ones build on the earlier. A group that the program doesn't have now, such as Preferences, Keyboard Shortcuts or Import and Export in a small program, is a question to the owner: added, or left out. A program without a page General sets language, theme and scaling from its own menu or buttons (`CProgram.theme`, `CProgram.stepScale()`, then `CProgram.save()`). For each one: write its windows with the library's parts (its page in `docs/` shows them), give it what the
   table above says, connect it to the program's own code, and delete the program's own files of that group.
   1. Look, scaling, icons and controls: every QML file, or every window of Qt Widgets that is written again.
   2. The main window (`CWindow`), its menus, and what is dropped on it.
   3. Dialog boxes, then dialog windows. **A dialog doesn't hold up the code that opens it**: what stood after `exec()` goes to `onFinished`.
   4. The windows for files, folders and colors.
   5. Restart.
   6. The About box.
   7. Regional formats: every date, time and number the user sees is written with `CFormats`.
   8. The Preferences window: `CGeneralSection` first, then the pages of the program as `CSettingsSection`, where the page Regional Formats stands is free.
   9. Keyboard shortcuts: every command of the menus is an action with an id that never changes; its keys come from `CShortcuts`.
   10. Import and export, in the File menu and in both settings windows. **A program without a menu bar** needs none for the library: a button opens each window
       (`preferences.open()`, `shortcuts.open()`, `about.open()`), and Import and Export stand in the settings windows already.
   11. Updates.
   12. The preview panel, where the program has one.
4. **The users' settings keep working.** A user who updates keeps every setting. Read [The settings the library keeps](#the-settings-the-library-keeps), compare each line with the names your
   program uses now, and copy what differs **once, at the first start after the switch, before `CProgram::start()`**: read the old name, write the new one when it isn't there yet, and note in the settings
   that it is done. Leave the old ones as they are when the old version may still be used beside the new one, else remove them.
5. **Translations.** The library carries its own texts in 13 languages, and `CProgram` loads them, those of Qt and those of the program, at the start and at every change of language.
   1. Name the program's own catalogs in `ProgramFacts::translations`. A `QTranslator` of the program, and its code that changes the language, go.
   2. The program's `lupdate` reads only its own folders, never `chrono-quick-library`. It reads QML too: `-extensions cpp,h,qml`.
   3. Texts that are the library's now leave the program's catalog. Texts that move from C++ to QML change their context from the class to the QML file: `lupdate` finds the same words again, and Poedit
      shows them as to be checked, so look that no translation gets lost.
6. **Packaging.** See [What a package carries](#what-a-package-carries).
7. **Tests.** The library tests every group itself. Remove the program's tests of its own copies where they test only what the library does now. Keep those of the program's own use: its pages, its commands and their keys,
   its menus, its settings and their old names (item 4). Every program tests that Qt gets `-nograb`: that `QtArguments(argc, argv)` gives the word back among `values()` on Linux (on Windows the arguments stay as they are), and that its `main.cpp` uses it. A test never opens the
   settings of the user: give it a `QSettings` with a file in a temporary folder. How a test starts the library, opens its windows and answers them: [testing a program](docs/testing.md).
8. **What the user will notice** is told to the owner with the changelist, before the work, as far as the program had it otherwise: the font (Noto Sans 10 point, whatever the desktop uses); the page General with high contrast, Custom and Factory reset; Regional Formats; Import and Export; the boxes and buttons of an update; the About box
   as a window; the two arrows of a number field; 13 languages, or English only. Where a decision of the owner for the program says something else, the owner decides which of the two holds: the program follows the library, the library gets a choice for it, or the part is left out.
9. **Documents.** The program's documents that describe a replaced copy (`README.md`, requirements, design notes, `HANDOVER.md`) say that the group now comes from the Chrono Quick Library, with its version.
10. **Version.** A switch from Qt Widgets or from the Chrono C++ library is a new major version of the program: x goes up, y becomes 0, z keeps counting (from 1.2.150 to 2.0.151). A history line stands in every file that changed.

### The settings the library keeps

The library writes only these names in the `QSettings` of `ProgramFacts`. Everything else stays where the program keeps it.

| Name | What | From the Chrono C++ library |
|---|---|---|
| `<group>/language` | The code: `en_US`, `nl`. `<group>` is `settingsGroup` | The program kept it itself: copy it, or set `settingsGroup` |
| `<group>/theme` | A number: 0 light, 1 dark, 2 follow the system, 3 high-contrast light, 4 high-contrast dark, 5 custom | The same; a program that kept a word (`dark`) copies it as its number |
| `<group>/scale` | The percentage, 50 to 200 in steps of 5 | The same |
| `<group>/fontScaling` | The points that all text is larger, -4 to 8 | New |
| `update/how_often_to_check`, `update/when_the_last_check_was_answered`, `update/the_skipped_version` | How often: `daily`, `weekly`, `monthly`, `quarterly`, `never`; a time as text (`2026-12-25T10:30:00+01:00`: `time.toString(Qt::ISODate)`); a version | The same names: nothing to do |
| `regional-formats/...` | `date-order`, `date-separator`, `date-format`, `long-date-format`, `24-hour-clock`, `thousands-separator`, `decimal-separator`, `currency`, `currency-before`, `currency-space`, `first-day`, `metric`, `temperature`, and per group `date-follows-system`, `long-date-follows-system`, `time-follows-system`, `numbers-follow-system`, `first-day-follows-system`, `measurement-follows-system` | The same names. `localization/...` of older programs is taken over by itself |
| `shortcuts/<id>` | The keys of a command as a list of texts, only where they differ from the first ones (`CCommandKeys`). `shortcuts-by-sign/<id>` names those that say what is typed ("Ctrl+Shift+*") and not a key, and `shortcuts-by-sign-are-marked` that this was worked out | The program kept them itself in its `CShortcutProgram`: keep that class, or copy them |
| `<placeKey>-size`, `<placeKey>-position`, `<placeKey>-maximized` | The place of a window: the size at 100%, and the corner of its inside, without the frame. A position without a size counts too: the window then has its first size. A program that kept the corner with the frame (`QWidget::pos()`) copies it as it is; the window then opens once the height of a title bar higher | The same form, so give the window the same key as before |
| `main-window`, `preferences-window`, `shortcuts-window/place`, `about-window`, `file-window`, `settings-window/import-place`, `settings-window/export-place` | The place keys of the library's own windows | Preferences was `settings-window/place`: write `placeKey: "settings-window/place"` in the `CPreferencesWindow` and users keep its place. The others have the same names, where the program gave the About box `about-window` |
| `shortcuts-window/page` | The page that was open last | The same |
| `settings-window/last-used-folder`, `shortcuts-window/last-used-folder`, `settings-window/import-preview` | Import and export | The same |
| `file-window/shows-hidden`, `colour-picker/custom-colours` | Choices in the windows for files and colors | New |
| `<key>-open`, `<key>-width` | A preview panel, with the `key` of its `CPreviewSwitch` | The same form: give the same key |

Beside the settings file stands `<name of the settings file>-custom-theme.json` with the colors of the theme Custom. For a program of the Chrono C++ library that named that file itself: copy it to this name once. Where the settings are in
the Windows registry, it is `<organization>/<application>-custom-theme.json` in the folder for settings of the user (`QStandardPaths::GenericConfigLocation`).

A window place that Qt wrote (`saveGeometry()`) is not read by the library. A program that kept its windows so writes `<placeKey>-size` as a `QSizeF` (the size without the frame, divided by the scaling; the main window as it is), `<placeKey>-position` as a
`QPoint` and `<placeKey>-maximized` as a `bool`, once. This reads such a place without Qt Widgets:

```cpp
struct OldPlace { QRect place; bool isMaximized = false; };

std::optional<OldPlace> placeOfQt(const QByteArray& kept)   // what saveGeometry() gave
{
    QDataStream in(kept);
    in.setVersion(QDataStream::Qt_4_0);
    quint32 mark = 0;
    quint16 major = 0, minor = 0;
    QRect frame, place;
    qint32 screen = 0;
    quint8 isMaximized = 0;
    in >> mark >> major >> minor >> frame >> place >> screen >> isMaximized;
    if (in.status() != QDataStream::Ok || mark != 0x1D9D0CB)
        return std::nullopt;
    return OldPlace{place, isMaximized != 0};   // place: without the frame, as it was before it was maximized
}
```

And this the columns that a list kept with `QHeaderView::saveState()`. Divided by the scaling the widths are the `widths` of a `CTable`; `sortColumn` and `isDescending` give its `sortedBy` and `isDescending`; the hidden columns are those that the program leaves out of `columns`:

```cpp
struct OldColumns { QList<int> widths; QList<int> hidden; int sortColumn = 0; bool isDescending = false; };

std::optional<OldColumns> columnsOfQt(const QByteArray& kept)
{
    QDataStream in(kept);
    in.setVersion(QDataStream::Qt_5_0);
    int mark = 0, version = 0, number = 0, order = 0, count = 0;
    bool flag = false;
    OldColumns old;
    QList<int> places, columns;
    QBitArray areHidden;
    QHash<int, int> hiddenWidths;
    in >> mark >> version >> number >> order >> old.sortColumn >> flag >> places >> columns >> areHidden >> hiddenWidths >> number >> number;
    for (int each = 0; each < 5; ++each)
        in >> flag;
    for (int each = 0; each < 6; ++each)
        in >> number;
    in >> count;
    if (in.status() != QDataStream::Ok || mark != 0xff || version != 0 || count < 0 || count > 1000)
        return std::nullopt;
    old.isDescending = order == Qt::DescendingOrder;
    old.hidden = hiddenWidths.keys();
    old.widths.resize(count);
    for (int place = 0; place < count; ++place) {
        int width = 0, sections = 0;
        in >> width >> sections >> number;
        const int column = columns.value(place, place);   // empty when the user moved no column
        if (column < 0 || column >= count)
            return std::nullopt;
        old.widths[column] = hiddenWidths.value(column, width);
    }
    return in.status() == QDataStream::Ok ? std::optional(old) : std::nullopt;
}
```

Both were tried with what Qt 6 writes. They give nothing for bytes they don't know: then the window or the list opens as at the first time.

### What a package carries

The library itself is part of the program file. What must stand beside it:

1. **Qt's libraries**: those of Core, Gui, Svg, Network, Concurrent, Qml, Quick, QuickControls2, QuickTemplates2, QuickLayouts, QuickShapes, on Linux DBus, and what they need. No `libQt6Widgets`: when it is there, something in the program still needs it.
2. **Qt's QML modules**: the folders `QtQuick`, `QtQml` and `QtCore` of Qt's `qml` folder. The library names `QtQuick.Controls.Basic` in C++, where a tool that looks through QML files doesn't see it.
3. **Qt's plugins**: `platforms`, `platforminputcontexts`, `imageformats` (`libqsvg.so`, and those of the pictures the program shows), `iconengines` (`libqsvgicon.so`), `tls`, on Linux `platformthemes` (`libqxdgdesktopportal.so`), `xcbglintegrations` and the `wayland-*` folders. On Linux never KDE's
   own `platformthemes` plugin: it can make widgets, and that ends a program without Qt Widgets. The one of GTK (`libqgtk3.so`) uses no Qt Widgets and may stay, but isn't needed: Follow the system asks the desktop itself for dark or light, also on GTK desktops, and the windows for files are the library's. Without it the package needs no GTK.
4. **HTTPS**, for the updates. On Linux: the `tls` plugins (`copy_plugins tls '*.so'` in `packaging/builder/build_in_container.sh`), OpenSSL's `libssl` (`- libssl3 | libssl3t64` in the `depends` of the `.deb`, `- libssl.so.3()(64bit)` in those of the `.rpm`, or the file in the package when the program ships its own
   OpenSSL), and `- ca-certificates` in both.
5. **Where they stand.** On Linux beside the program file, with a `qt.conf` there that has `Prefix = .`, `Libraries = lib`, `Plugins = plugins` and `QmlImports = qml` under `[Paths]`. On Windows `windeployqt` puts them beside the program file, where Qt finds them without a `qt.conf` ([Windows](#windows)). Qt's own translations aren't needed ([translations](docs/translations.md)).
6. **The licenses**: `fonts/OFL.txt` of the library for the Noto Sans fonts in the program file, and `LICENSE` of the library (AGPL-3.0-only, like the programs). Both are in the program's folder `chrono-quick-library`.
7. **On Linux the program also needs** `libGL`, `libEGL`, `libOpenGL`, `libxkbcommon`, `libxcb-cursor`, `libfontconfig`, `libfreetype` and the other libraries of X11 and Wayland that `ldd` names: they are in the `depends` of the package.
8. **To read websites as a browser**, only when the program has `set(CHRONO_QUICK_WEB_BROWSER ON)`: the file of curl-impersonate and its licenses, which `chrono_quick_install_web_browser()` installs ([in the package](docs/web-reader.md#in-the-package)).

`QT_QPA_PLATFORM=offscreen` starts the packaged program without a screen: a program that stops at once lacks a library or a QML module, and says which.

## Moving to version ...

Every version that asks something of a program gets a paragraph here, newest first, in the same commit.

### 0.0.21

No program has to change anything. In a program that opens the UI Theme Editor, its page there shows only the colors in the files it hands over. Others in a user's theme stay in that theme.

### 0.0.19

No program has to change anything.

1. The colors of your application can stand side by side in one row of the UI Theme Editor: describe the rows in its dark theme file, and name them on the elements of its window: [several colors in one row](docs/ui-theme-editor.md#several-colors-in-one-row).
2. A program that treats every answer of `useApplicationThemes()` as a refusal: an answer that starts with `Warning: ` isn't one. Only a file with rows can give it.

### 0.0.18

No program has to change anything.

1. The colors that only your application has can be edited in the UI Theme Editor, in every theme file that has them. For a program that opens the editor itself, four steps: [the colors of an application](docs/ui-theme-editor.md#the-colors-of-an-application).
2. In such a program the buttons of its own windows now stand before "About box", and "About box" is in the menu View too.
3. A UI theme that a program saves keeps the colors of applications in the order of the file it came from; it used to sort them.

### 0.0.15

No program has to change anything. Points 1 and 2 are only for a program that opens the UI Theme Editor itself.

1. To give the editor a button and an entry in the menu View for a window of the program, set `ownWindows` of the `EditorWindow`: a list of `{name: "Example window", window: exampleWindow}`, in QML or from C++ after the editor was loaded ([the windows of a program](docs/ui-theme-editor.md#the-windows-of-a-program)). Without it the editor stays as it is.
2. The sample Preferences window and the sample About box don't stay in front of the other windows any more. This needs nothing in the program.
3. The button Import Theme... on the page General is "Laden" in German and "Charger" in French.

### 0.0.14

1. **The page General has a slider "Font scaling" by itself**, in every program that uses `CGeneralSection`. It makes all text of the program smaller and larger while it runs ([font scaling](docs/look-and-scaling.md#font-scaling)). UI scaling enlarges everything, like the enlarge button of a photocopier. Font scaling changes only the sizes of the fonts: the window does not grow, but the elements that hold text do, and the UI around them adapts to fit the text, just as it is fitted to 10 points now. Do points 2 to 4 for it, or write `CGeneralSection { hasFontScaling: false }`: then the slider isn't there.
2. **The program's own rows with text grow as well: that is the default way.** The same goes for bars and fields with a fixed height or width around text: `height: 24 * CScale.factor` becomes `height: (24 + CScale.moreLine) * CScale.factor`, and `width: 80 * CScale.factor` becomes `width: 80 * CScale.textGrowth * CScale.factor`. The columns of a `CTable` and its rows do so by themselves.
3. A text with a size of its own gets the same difference: `font.pixelSize: 15 + CScale.morePixels`. `Application.font` and `Qt.application.font` become `CScale.font`, which follows at once.
4. A window of the program's own that is a plain `Window` doesn't follow. Make it a `CWindow` or a `CDialogWindow`. A window that can be resized never grows with the text, not through its `minimumWidth` or `minimumHeight` either: one that follows the text of its contents becomes a fixed size. A `CDialogBox` fits its text by itself.
5. **This one counts for every program, with the slider or without it.** A `CWindow`, a `CDialog` and every window built on them have the names of Qt's `ApplicationWindow` now: `header`, `footer`, `menuBar`, `font`, `background`, `contentItem`, and `leftPadding`, `topPadding`, `rightPadding` and `bottomPadding`. A property or function of the program's own with such a name in such a window gets another name. An `id` can stay.

### 0.0.13

The code of the library is that of 0.0.12. What changes is how a program takes it: from now on it has its own copy, inside its own project ([The CMake lines](#the-cmake-lines)).

1. Fetch the library with `./fetch-library.sh`. It comes in the folder `chrono-quick-library` of the program, which is committed with the program.
2. In `CMakeLists.txt`, `add_subdirectory(chrono-quick-library)` takes the place of the lines with `FetchContent` for the library, with their `URL`, their `URL_HASH` and the folder beside the program. A line `set(CHRONO_QUICK_WEB_BROWSER ON)` stays before it.
3. `chrono_quick_library_SOURCE_DIR` isn't there any more. Every place that uses it, in CMake, tests and scripts, names `${CMAKE_SOURCE_DIR}/chrono-quick-library`. `FETCHCONTENT_SOURCE_DIR_CHRONO_QUICK_LIBRARY` and `_deps/chrono_quick_library-src` go too.
4. The scripts that make the packages take the folder `chrono-quick-library` along, for example the list of folders in `packaging/builder/build_in_container.sh`.
5. The program's documents that say where the library comes from say it as it is now.

### 0.0.12

1. Nothing has to change. New is `CWebReader` ([reading websites](docs/web-reader.md)). The method Browser is only there after `set(CHRONO_QUICK_WEB_BROWSER ON)`.

### 0.0.8

1. A key with Shift and a sign goes by the key without Shift: Ctrl+Shift+8, not Ctrl+Shift+*. `CCommandKeys` corrects the kept keys when it reads them. A `CShortcutProgram` of the program's own does it itself with `CWindowKeys::corrected()`, also for an import; one that has its own `isSameKey()` compares with `CWindowKeys::isSamePress()`. First keys stay as they are written ([keyboard shortcuts](docs/keyboard-shortcuts.md)).
2. Code that compares a pressed key with the keys of a command uses `CWindowKeys::isSamePress()` ([A key that is held](docs/keyboard-shortcuts.md#a-key-that-is-held)).
3. On Windows `QtArguments` changes nothing any more: file names come from `QCoreApplication::arguments()` there, a function of the program's own for them can go, and a test that looks for `-nograb` looks for it on Linux only ([-nograb](#-nograb-every-qt-program)).
4. To build the library, the private headers of Qt's module Gui are needed: on Debian and Ubuntu the package `qt6-base-private-dev`. Nothing changes in the CMake lines of a program.

### 0.0.7

1. `add_subdirectory(../chrono-quick-library ...)` and every other path to a folder of the library outside the project go, also from the scripts that make the packages. What takes their place stands at 0.0.13.

### 0.0.6

1. A `Shortcut` that has to work while a dialog waits for an answer, such as that of Quit, gets `property bool worksBehind: true` ([window blocker](docs/window-blocker.md)).
2. Texts of `CListRow` and `CDropDown` show an "&" as it is: a program that doubled it itself no longer does so.

### 0.0.4

1. A program calls `CProgram.stay()` when the user cancels its end ([restart](docs/restart.md)).

## Windows

The library is developed on Linux. On Windows it builds with the compiler of Visual Studio 2022 and Qt 6.10.2, all its tests pass there, on an invisible screen of their own, and the example and the UI Theme Editor start. **Not tried there yet**: the windows on a real desktop with a mouse and a keyboard, a real restart, a real update. What is different on Windows:

1. Restart: a hidden PowerShell waits until the old process is gone, at most 30 seconds, and starts the program again.
2. Updates: a copy counts as installed by the setup when `unins000.exe` stands beside the program file. The offer is the file of the release whose name ends in `-x64-setup.exe`, checked against GitHub's SHA-256 fingerprint. Install starts that setup, and `CUpdater` gives `quitRequested()`: the program closes, so that the
   setup can replace it. When it stays open, because the user cancelled a question about unsaved work, Install can be chosen again. Starting the new version is the work of the setup.
3. File names: the save window refuses names that Windows can't have ([file windows](docs/file-windows.md)). Drives are among its places.
4. Theme Custom: its file has a place of its own when the settings are in the registry.
5. A setup needs `windeployqt` with `--qmldir` for the program's QML and once more for the folder `chrono-quick-library/src`, which uses modules that the program may not name, such as `QtQuick.Shapes`, and `QtQuick/Controls/Basic` in its `qml` folder. It needs the plugins `tls/qschannelbackend.dll` and `iconengines/qsvgicon.dll`, and `fonts/OFL.txt`.

The build is that of every Chrono program there, in a command window of the Visual Studio build tools:

```
cmake -S . -B build-windows -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:\Qt\6.10.2\msvc2022_64
cmake --build build-windows
set PATH=C:\Qt\6.10.2\msvc2022_64\bin;%PATH%
ctest --test-dir build-windows --output-on-failure
```

What fails on Windows is a fault of the library and goes to the owner (rule 5).

## Phone and touch

**Nothing has been built or tried on a phone yet.** What is ready for it: nothing of Qt Widgets is used; a finger held on a row of a table or tree asks for its menu; the file windows are those of the system (`CFileDialog` does it by itself); a program that can't be started again says so. What isn't: the windows with sections need a layout for a
narrow screen, and preview panels and tables were made for a wide one. The library can't be used for a program for phones before that is done.

## License

The Chrono Quick Library is free software under the GNU Affero General Public License, version 3 only (AGPL-3.0-only), like every Chrono program: `LICENSE` holds the text. The Noto Sans fonts in `fonts/` are under the SIL Open Font License (`fonts/OFL.txt`).

## Rules of the library

1. Its version numbering follows the same rules as every Chrono program. The version lives in one place: the `project(chrono-quick-library VERSION x.y.z)` line of `CMakeLists.txt`. Every change raises z, which only goes up and is never reset. A new feature raises y. A breaking change, where a name or call that a program uses changes or goes away, raises x, and y goes back to 0. For
   example, from 1.1.1: a fix gives 1.1.2, a feature 1.2.3, a breaking change 2.0.4.
2. Every C++, QML and CMake file shows its own version and version history right after its `#include` or `import` lines (or its `project()` line), newest entry first.
3. A class or QML type that is added, renamed or removed changes the [class overview](docs/class-hierarchy.md) in the same version. A change that asks something of a program gets its paragraph in [Moving to version ...](#moving-to-version-), and changes the page of its group.
4. Nothing in it names a program that uses it, stands in that program's namespace, or includes that program's headers. The namespace is `chrono_quick`, the QML module `Chrono.Quick`.
5. Only the library's own chats work in the folder where it is developed; no other project's chat, build or script reads or changes that folder. Every finished version is pushed to GitHub with its tag. When a program's chat finds that the library lacks something it needs, or has a fault, it never changes the library, also not the copy in its program, and never writes a part of its own to get around it: it tells the owner what is missing or wrong, and the owner has it added or fixed in the library, or agrees that the program makes it, as with a tray icon.
6. Every group has its own tests. They run with `ctest`, on a screen of their own, and pass before every commit.
7. A program uses its own copy of a finished version, fetched from GitHub by its tag ([The CMake lines](#the-cmake-lines)), never main and never the folder where the library is developed.
8. Nothing of Qt Widgets gets in, not by way of another module either: every build and a test look for it.
9. No color stands in the code: every color is a role of the UI theme, or stands in a UI theme file. No size without the UI scaling.
10. A program uses the controls of the library, never those of `QtQuick.Controls`. From `QtQuick.Templates` it uses what has no look: `Action`, `ButtonGroup`, the attached properties of `SplitView` and `ScrollBar`.
