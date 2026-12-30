# Architecture of Chrono Quick Library

C++20 and Qt 6.10 or later with Qt Quick, built with CMake. One static library, `chrono_quick`, with one QML module, `Chrono.Quick`. A folder per group under `src/chrono_quick/`, with its C++ and its QML together:

| Folder | What it is |
|---|---|
| `program/` | `CProgram` and `ProgramFacts`: what a program says about itself, its language, theme and scaling; the arguments for Qt; the settings |
| `controls/` | The controls, made on `QtQuick.Templates`, which has behavior and no look. No style of Qt is used |
| `look/` | The color table and UI theme files, the colors for QML, UI scaling, fonts, icons, window places, letters for Alt |
| `dialog/` | The main window, dialog boxes and dialog windows; our own modal; the clipboard |
| `sections_window/` | A window with sections; Preferences, Keyboard Shortcuts and their pages |
| `regional_formats/` | Dates, times, numbers and measurements |
| `import_export/` | The one import and export, and its file |
| `vs_code_themes/` | Themes for VS Code: read, and the colors of the windows in them |
| `files/` | The windows for files and folders |
| `color_picker/` | The window to choose a color |
| `preview_panel/` | The preview panel beside a list |
| `drag_and_drop/` | What is dropped, and the answer to it |
| `about_box/` | The About box |
| `updates/` | The update check, the updater and its dialog boxes |
| `program_restart/` | Starting the program again |
| `web/` | Reading websites, with Qt's network or as a browser. curl-impersonate is loaded when it is needed, never linked ([why](docs/web-reader.md#why-it-is-loaded-and-not-linked)) |

Beside it: `src/ui-themes/` (the built-in UI themes), `translations/` (the library's texts), `art/` (icons), `fonts/` (Noto Sans), `cmake/` (translations, the check for Qt Widgets, and curl-impersonate for a program that asks for it), `example/` (a small program with everything a program needs), `ui-theme-editor/` (the UI Theme Editor program) and `tests/`. Every class and what it is built on: [class hierarchy](docs/class-hierarchy.md).

## How it works together

1. **A color.** `loadUiTheme()` reads a UI theme file into a `ColourTable`, which gives each role its color. `CProgram` holds the table that is in use, `CColours` gives its roles to QML as properties, and `CStyle.colours` finds the one for the window an item is in: that of the program, or that of a window with colors of its own. A change of theme changes the table, and every binding follows.
2. **A size.** `CScale.factor` is the UI scaling. Sizes in QML are multiplied by it. A text is never given another size: it is drawn at 100% and enlarged, so 110% is exactly 110%.
3. **A setting.** What a settings page changes is kept in one C++ object per subject (`CProgram`, `CShortcuts`, `CFormats`, or a `CSettingsPart` of the program), each with `hasChanges`, `save()`, `revert()` and `restoreDefaults()`. The window asks these, never the page, so a page that was never opened counts too. Import and Export work with the same objects, and with the `QSettings` that the program handed over.
4. **A text** is `qsTr()` in QML and `tr()` in C++. `CProgram` loads the translators and tells the engines to show their texts again.
5. **A window that blocks** says so to `CWindowBlocker`, which refuses keys, clicks and drops for the windows behind it. No window is modal for Qt.

## Where a new part goes

1. A folder of its own, or that of its group, named by what it is. Its files are added to the lists in `CMakeLists.txt`, which names every file.
2. A type for QML starts with C; C++ files are named with underscores, QML files as their type.
3. A part without windows is plain C++ and has a test program; a part with windows is tested in `tests/windows/tst_<group>.qml`.
4. It gets its page in `docs/`, its lines in the [class hierarchy](docs/class-hierarchy.md) and README.md, and its texts in every language.
5. `cmake/check_no_widgets.cmake` runs in every build and as a test: nothing of Qt Widgets gets in.
