# AGENTS.md: guide for AI agents and contributors

**`REQUIREMENTS.md` is the brief. Read it before anything else.**

## 1. Orientation

README.md is the guide for a program that uses the library; `docs/` has a page per group; `ARCHITECTURE.md` gives the layout and says where a new part goes; `DECISIONS.md` lists the owner's decisions; `STATUS.md` says what isn't there yet.

## 2. Naming

| Context | Form |
|---|---|
| Project name, user-facing text | **Chrono Quick Library** |
| Project identifier, repository name | `chrono-quick-library` |
| Where a name must be one word, and the CMake target | `chrono_quick_library`, `chrono_quick` |
| Namespace in C++ | `chrono_quick` |
| Module in QML | `Chrono.Quick` |

Texts on the screen and documents are in American English. Names in the code say `colour`, as in the Chrono C++ library.

## 3. Technology

C++20, Qt 6.10 or later (Core, Gui, Qml, Quick, Svg, Network, Concurrent, on Linux DBus, on phones QuickDialogs2; for the tests Test and QuickTest), CMake with Ninja. Never Qt Widgets. Approved beside Qt: curl-impersonate 2.5.0, only for `CWebReader` and only when a program switches it on ([D-077](decisions/D-077.md)).

Build, and run all tests, which need no screen:

```bash
cmake -S . -B build -G Ninja && cmake --build build && ctest --test-dir build --output-on-failure
```

With `-DCHRONO_QUICK_FAST_BUILD=ON` the QML isn't compiled ahead: faster to build while working, never for a version. The tests of one group:

```bash
ctest --test-dir build -R test_settings --output-on-failure
```

The example, and the UI Theme Editor:

```bash
build/example/chrono_quick_example
```

```bash
build/ui-theme-editor/chrono-ui-theme-editor
```

| Test | What it tests |
|---|---|
| `test_every_control`, `test_dialogs`, `test_start` | Every control, every kind of dialog, the start of a program |
| `tests/windows/tst_<name>.qml` as `test_<name>` | The windows: `settings`, `shortcuts`, `files`, `exchange`, `updates`, `panels`, `formats`, `own_parts` |
| `test_colour_table`, `test_ui_theme_file`, `test_contrast`, `test_colours_in_code` | Colors, theme files of every version, readable texts, no color in the code |
| `test_update_check`, `test_program_restart`, `test_desktop_places`, `test_translations` | Parts without windows |
| `test_web_reader` | `CWebReader`, with each method that the build has |
| `test_web_browser`, `test_web_qt_first_...`, `test_web_the_browser_first_...` | The method Browser, only in a build with `-DCHRONO_QUICK_WEB_BROWSER=ON` |
| `test_ui_theme_editor` | The UI Theme Editor |
| `test_no_widgets`, `test_no_widgets_in_the_editor` | Nothing of Qt Widgets |

## 4. Golden rules

The rules of the library are in README.md, "Rules of the library".

## 5. Code conventions

Every C++, QML and CMake file shows its own version and version history right after its `#include` or `import` lines (or its `project()` line), newest entry first. Each file has the license at its top. Small files, each with one responsibility, and names spelled out in full.

## 6. Traps of Qt Quick

1. `left`, `right`, `top` and `bottom` can't be the names of properties of a control: Qt 6.10 refuses them.
2. A property that is set from a script loses the binding it had in QML. Give it back with `Qt.binding()`, or let the control's own functions change it.
3. A page that isn't shown says of everything on it that it isn't visible either.
4. A window declared inside another belongs to it: it closes with it and stays in front of it. One that must stand on its own says `transientParent: null`.
5. A window that refuses to close stops the end of the whole program.
6. A list whose model gets new rows loses its place and its chosen rows; `CRowKeeper` keeps them.
7. Without a graphics card Qt draws a `Shape` past the edge of a page that scrolls. Ticks and arrows are pictures for that reason.
8. An item of a layout with nothing visible in it still takes its share of the height.
9. Qt's layouts round each item up to a whole pixel: use `CExactRow` and `CExactColumn`.
10. The plugin of KDE can make a widget by itself, such as the menu of a tray icon, and that ends a program without Qt Widgets. So a program is also tried with the desktop's own plugin loaded, not only without a screen.
11. How a window stands and what its title bar has is tried under a real window manager. The test platform without a screen has none.
