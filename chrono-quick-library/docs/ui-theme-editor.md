# UI Theme Editor

`chrono-ui-theme-editor` is a program of the library for making UI themes: the colors of every window of a Chrono program. Its themes work in every Chrono program, also in those with the Chrono C++ library, whose own editor reads and writes the same files. It opens three windows at once:

1. **A sample main window**, with what the main window of a Chrono program has: the menu bar with tick marks, separators, a submenu and disabled items, a right-click menu on the list, tooltips, a toolbar with buttons, a field with a placeholder, dropdowns (one disabled) and a search field, tabs with small round buttons beside them, a list with a header, group rows and selected rows, scroll bars, the
   preview panel, and a status bar with text, alarm text and a progress bar. A row of buttons, and the menu Dialogs, open five message boxes.
2. **A sample Preferences window**, with groups, buttons, fields, number fields, dropdowns, sliders with the larger tick mark, round buttons, tick boxes, switches, keyboard shortcut buttons in the colors of a key that can be taken and a key in use, the message colors, a list with tick boxes beside its preview panel, and below a divider the pages General, Regional Formats and Keyboard Shortcuts of the library.
   What is set there is kept nowhere, and changes nothing in the editor or on the computer.
3. **The editor**: the groups of colors at the left, the colors of the open group at the right. Every change shows at once in the samples. The editor itself keeps colors of its own, those of its Preferences, whatever is being edited.

## How to start it

It is built with the library:

```bash
cmake -S . -B build -G Ninja && cmake --build build
```

```bash
build/ui-theme-editor/chrono-ui-theme-editor
```

`cmake --install build --prefix ~/.local` puts it on the computer for you, and `sudo cmake --install build` for everybody: the program, and on Linux its entry and its icon in the menu of the desktop. On Windows give `--prefix` the folder it goes in; the files of Qt go with it, and the program file has the icon. Every form of it is made from `art/chrono-ui-theme-editor.svg`.

It starts on the side in use the last time, the first time on Dark; with `--light` on Light. `--picture <file> --window <name>` saves a picture of a window and ends; the names are `editor`, `main`, `preferences:<page>`, `about`, `message:<number>`, `group:<number>`, `picker`, `open` and `settings`.

At the first start the editor opens at the left of the screen, the sample Preferences window at the right, and the sample main window in front of it. Each window keeps its size and place. On Wayland the editor runs through Xwayland, because native Wayland lets no program place its own windows; a platform chosen with `QT_QPA_PLATFORM` is kept.

Its settings are in `chrono-quick-ui-theme-editor/chrono-quick-ui-theme-editor.ini` in the folder for settings of the user, apart from those of the other editor.

## The menus

An item that can do nothing now is disabled.

| Menu | Items |
|---|---|
| File | Open... (Ctrl+O), Load library theme, Load application theme..., Save (Ctrl+S), Save as... (Ctrl+Shift+S), Factory reset, Quit (Ctrl+Q) |
| Edit | Undo (Ctrl+Z), Redo (Ctrl+Y or Ctrl+Shift+Z), Tick all (Ctrl+A), Untick all (Ctrl+Shift+A), Reset defaults, Preferences |
| View | Main window, Preferences window, the windows of a program that [gave them](#the-windows-of-a-program), and always last About box |
| Help | About... (F1) |

**View**, and the buttons **Main window**, **Preferences window** and **About box**, bring back a sample window that was closed or minimized, or bring it to the front. The buttons stand in the same order as the menu. No sample window stays in front of the others. The cogwheel opens the Preferences of the editor. Closing the editor closes the program; with changes not saved it asks first, about each side.

## The windows of a program

A program that opens the editor itself can add its own windows to it, such as one that shows [its own colors](#the-colors-of-an-application). Each gets a button and an entry in the menu **View**, between **Preferences window** and **About box**, in the order in which they are given. Both show the window again when it was closed or minimized, and bring it to the front. A click in such a window [finds its colors](#click-to-find-a-color), as in the sample windows. Without them the editor has none of this.

The program adds the editor in its `CMakeLists.txt`, below the line for the library, and links its two targets. `EXCLUDE_FROM_ALL` leaves out the editor as a program of its own:

```cmake
add_subdirectory(chrono-quick-library)
add_subdirectory(chrono-quick-library/ui-theme-editor EXCLUDE_FROM_ALL)
target_link_libraries(chrono-example PRIVATE chrono_ui_theme_editor_parts chrono_ui_theme_editor_partsplugin)
```

In C++ it does what the editor's own `main.cpp` does: `Q_IMPORT_QML_PLUGIN(Chrono_UiThemeEditorPlugin)`, `choosePlatform()` before the `QGuiApplication` (native Wayland lets no program place its windows or bring one to the front by itself), `CProgram::start(...)`, then a `ThemeEditor` that is given to `ThemeEditor::use()`, an `EditorSettings` and a `ClickToFind`, and `engine.loadFromModule("Chrono.UiThemeEditor", "EditorWindow")`.

The property `ownWindows` of `EditorWindow` is a list with a name and a window for each. In QML:

```qml
EditorWindow {
    ownWindows: [{name: "Example window", window: exampleWindow}]
}
```

From C++, also after the editor was loaded:

```cpp
QVariantMap entry{{"name", "Example window"}, {"window", QVariant::fromValue<QObject*>(exampleWindow)}};
engine.rootObjects().constFirst()->setProperty("ownWindows", QVariantList{entry});
```

1. Set the whole list again to change it. The name is shown as it is, a `&` included.
2. The window can be a `CWindow`, or any other window of Qt Quick. The editor doesn't open it by itself and doesn't own it; the button of a window that is gone does nothing.
3. A window that must not stay in front of the others is no dialog: a `CWindow`, or a `CDialogWindow` with `flags: Qt.Window`. When it stands inside another window in QML, it also needs `transientParent: null`.

## The colors of an application

An application can have colors that only it has, in the section `applications` of a UI theme file. When a theme with such a section is opened, the list at the left gets an entry with the name of the application below **Frames**; with sections for two applications it gets two. Its page is one plain list of the colors, in the order of the file.
Every row works as all others: a color of its own, or a base color that it follows. **Save**, **Undo**, **Reset defaults** and **Tick all** work for them too, and the library's colors stay editable. This needs no program of the application: any theme file will do.

An application that opens the editor itself also shows its colors with every theme, and in a window of its own. Step by step:

1. **Its colors in two UI theme files**, one dark and one light, that come with the application. Both name the same colors. The order of the dark one is the order in the editor:

   ```json
   {
       "ui-theme": {
           "theme": "dark",
           "applications": {
               "chrono-example": {
                   "needle": "#ff0000",
                   "gauge_blue": "#102030",
                   "dial": "accent"
               }
           }
       }
   }
   ```

   `chrono-example` becomes "Chrono Example" in the list, and `gauge_blue` the row "Gauge blue". The same files serve the application itself, through [`useApplicationColours()`](look-and-scaling.md).
2. **Hand them over** in C++, after the `ThemeEditor` is made and before the window of the editor is loaded. The files can be in the resources of the program or on disk. The answer is empty, or says in words what is wrong with them. One that starts with `Warning: ` is about [the rows](#several-colors-in-one-row), and the files are used; any other means that they are refused:

   ```cpp
   ThemeEditor editor(&settings);
   ThemeEditor::use(&editor);
   if (const QString problem = editor.useApplicationThemes(":/ui-themes/ui-theme-dark.json", ":/ui-themes/ui-theme-light.json"); !problem.isEmpty())
       qWarning("%s", qPrintable(problem));
   ```

   The section is then there with every theme, the library theme too. A color that the open theme lacks shows the value of these files. That alone is no change; the next save writes it into the theme with all others. The page shows only the colors in these files. A theme can still hold colors of an older version of the application: those are not shown, since they do nothing in it, and a click doesn't find them. They stay in the theme, and every save writes them with their values unchanged, after the others. The same theme opened without the application shows them all.
3. **A window that shows them**, given to the editor in [`ownWindows`](#the-windows-of-a-program). It takes all its colors from `ThemeEditor.colours`, so every change shows in it at once. `ofApplication()` is a function, so its binding reads `ThemeEditor.revision`:

   ```qml
   import QtQuick
   import Chrono.Quick
   import Chrono.UiThemeEditor

   CWindow {
       title: "Example window"
       placeKey: "example-window"
       CStyle.colours: ThemeEditor.colours
       Rectangle {
           width: 100
           height: 100
           color: { ThemeEditor.revision; return ThemeEditor.colours.ofApplication("chrono-example", "gauge_blue") }
           property var applicationColours: "gauge_blue"
       }
   }
   ```

4. **Each element names its colors** in a property `applicationColours`: one name, or a list as `["needle", "dial"]`. A click on it shows those rows, with a frame, under the title "Clicked item" without a name. The name is that of the file; `"chrono-example/needle"` when two applications have the same one.
   1. The texts and pictures in an element belong to it. A control in it that names nothing, such as a button, is an element of its own.
   2. An element without the property, or with a name that the theme doesn't know, shows the colors of the library that it uses.
   3. The window keeps working as it does: a button that is clicked does what it does.

### Several colors in one row

Colors that belong together can stand side by side in one row, such as those of a meter that is green, orange or red. An application without rows has the plain list.

1. **Describe the rows** in the application's own dark theme file, in the part `application-rows` beside `applications`. The dark file counts for both sides. Rows and colors keep the order of the file, and the names and headings are shown as they stand there:

   ```json
   "application-rows": {
       "chrono-example": [
           {"name": "Load", "colors": [
               {"heading": "up to 60%", "color": "load_low"},
               {"heading": "61 to 80%", "color": "load_medium"},
               {"heading": "above 80%", "color": "load_high"}
           ]}
       ]
   }
   ```

   Each `color` is a name from `applications`. One color may stand in several rows: a change in one of them shows in all. Each color has its own tick box, so one can have its own color while the next follows a base color. The rows come first on the page, then the colors that are in no row. What doesn't fit goes on the next line.
2. **Read the answer** of `useApplicationThemes()`. There are three kinds:
   1. Empty: all is well.
   2. It starts with `Warning: `: the files are used, but something in the rows was left out. Each mistake has its own line: a color that the application doesn't have, a row without colors left, a second row with the same name, or something that isn't in the form above. A color that is in no row any more stands in the plain list.
   3. Anything else: the files are refused, for the reason it gives, and the editor has none of their colors.
3. **Name the row** on an element of the application's window, in `applicationRow`. A click on the element shows exactly that row. When two applications have a row with the same name, it is the row of the application that opened the editor; `"chrono-example/Load"` names one exactly. An element that names colors in `applicationColours` shows every row that has one of them, whole.
4. **Say which color it has now**, when it changes, in `applicationColourNow`. It is read at the moment of the click, and that color gets the frame. Without it, or when that color isn't in what the click shows, the frame is around what was named: the row's name, or the colors.

   ```qml
   Rectangle {
       property int load: 70
       readonly property string applicationRow: "Load"
       readonly property string applicationColourNow: load <= 60 ? "load_low" : load <= 80 ? "load_medium" : "load_high"
       width: 100
       height: 20
       color: { ThemeEditor.revision; return ThemeEditor.colours.ofApplication("chrono-example", applicationColourNow) }
   }
   ```

   `applicationRow` counts before `applicationColours` when an element has both. `applicationColourNow` alone works as the name of that color.

**Save** and **Save as...** write the colors, not the rows. A file that has rows keeps them, letter by letter, when it is saved over. A theme file with rows that is opened with **Open...** shows them too; mistakes in those rows are left out without a message.

## Click to find a color

Click any element of a sample window, or of [a window of a program](#the-windows-of-a-program): the editor shows every color that element uses, in one view, "Clicked item: " with what was clicked. The part that was clicked has a frame, and the groups that hold the colors are bold in the list. A click on a group shows that group again. The click still does what it always does: a button opens its message box, a tab switches.

1. One click on a row of a list, tree or table shows every color a row can have: its background, text, hover, selected and selection, and the tick box where it has one. A tab shows Tab and Tab selected. A click in a menu, on the menu bar or in the opened list of a dropdown shows the colors of all menus. A round button shows all nine of its colors.
2. The sample message boxes and the sample About box block nothing: the editor and the samples stay usable, and a click in a box shows its colors. Their buttons, Esc and Enter leave the box open; the close button of the title bar closes it. The title bar is drawn by the desktop, so a click there finds nothing.
3. What is open in a sample window stays open while you work in the editor: a menu with its submenu, the right-click menu, the list of a dropdown. So a change shows in it at once.
4. The rows of the sample main window are a fixed showcase: the same rows are always focused and selected, whatever is clicked.

## How to make and save a UI theme

1. Choose **Dark** or **Light** at the top. Each keeps its own colors, its own file and its own Undo.
2. **Base colors** come first: the 27 colors the theme is made of, in the groups Shades, Gradients, Lines, Text, Messages, Links and Accent. Click one to choose another; every role that follows it changes too.
3. **The other groups hold roles**: what an element on screen is painted with. In the order of the list: Window; Settings group; Text; Links; Selection and focus; Buttons; Icon buttons; Fields; Lists; Menus and tooltips; Scroll bars; Sliders; Radio buttons, checkboxes; Keys; Frames. Each element has a box, and each of its states a row, with its colors under **Foreground**, **Background** and **Border**.
   1. A row that is not ticked follows base colors, each chosen in a dropdown. A gradient follows a gradient, and nothing else does.
   2. A row that is ticked has colors of its own: click a patch to choose one.
4. **The color picker** ([its page](color-picker.md)) shows every change at once in the editor and the samples. Cancel puts the old color back.
5. **Save** writes the theme to its file. The first time it asks for one, as **Save as...** does: a `.json` file. **Open...** also reads an `.xml` file or an older `.ini` file; such a file is never written over: saving makes a `.json` file. Another theme takes the place of one with changes only after a question.
6. **Reset defaults** goes back to the theme as it was opened or saved last. **Load library theme** puts the built-in theme of this side in place of the one shown; it belongs to no file then.
7. **Undo and Redo** go through the changes since the theme was opened. **Tick all** and **Untick all** are for every row of the view that is shown, each as one step.

The title bar names the file of the theme.

## Dark and light at the next start

The editor remembers the last dark and the last light theme file that was opened or saved, and the side in use. It starts with that file. A side that never had a file shows the Open window at the first switch to it; a file that is gone or can't be read is told first. Cancel gives the built-in theme. Factory reset forgets the files.

## The theme of an application

**File > Load application theme...** opens the colors that only one application has. Choose the root folder of the application. Its two UI theme files always stand in the same place below it:

```
src/ui-themes/ui-theme-dark.json
src/ui-themes/ui-theme-light.json
```

1. Both are loaded, and Dark and Light switch between them. The list at the left gets an entry with the name of the application, with a row for each of its colors in the order of the file, which works as every other row. [Several colors in one row](#several-colors-in-one-row) are as the dark file describes them, for both.
2. The library's own colors are shown, but can't be changed here; neither can those of another application that opened the editor.
3. **Save** writes both files, and of each only the values that changed; all other text in them stays as it is. **Save as...** is disabled.
4. **Load library theme** and **Open...** end it.
5. When one of the two files isn't there or is damaged, a message says so, and the theme on screen stays.

Files for high contrast are not opened this way.

## HSV or RGB

Preferences of the editor (Edit > Preferences) has, besides the theme, the scaling and Factory reset, the group **Color editor**: **Show code names** (the names of the roles in the code after those of the rows; without them a tooltip shows them, which a click copies), and the **color space**:

1. **HSV**, the first setting: the hue, saturation and value entered for a color are kept, and red, green and blue are calculated from them. So they are the same after saving and opening again.
2. **RGB**: red, green and blue are kept, and hue, saturation and value are calculated. They can come back different for a dark color.
3. The windows Open and Save as have the same choice: which table of the file counts, and what the file says it was saved in. Both tables are always written. The editor asks when a file was saved in the other one.

## The UI theme file

A UI theme file is a JSON file. Its UI theme is in a section of its own, so the same file can hold other sections, such as an editor theme, which a save keeps:

```json
{
    "ui-theme": {
        "applications": {
            "chrono-example": {
                "found": "success",
                "toolbar_red": "#ff7b7b"
            }
        },
        "base": {
            "accent": "#3daee9",
            "secluded": "#1a1c1f"
        },
        "color-space": "hsv",
        "follow": {
            "tab": "neutral"
        },
        "own": {
            "focus_ring": "#ff0000",
            "icon_button_hover_background": "#aabbcc80"
        },
        "hsv": {
            "base": {
                "accent": "200.6, 188.2, 233",
                "secluded": "216, 41, 31"
            },
            "own": {
                "focus_ring": "0, 255, 255"
            },
            "applications": {
                "chrono-example": {
                    "toolbar_red": "0, 132, 255"
                }
            }
        },
        "program": "Chrono UI Theme Editor",
        "theme": "dark",
        "version": "7.0.84"
    }
}
```

1. `program` and `version` name the program that saved it; `theme` says dark or light.
2. `base` holds the base colors, `own` the colors that roles were given alone, `follow` the base color that each role follows. A save writes every one; a role left out has the standard one, and a base color left out is that of the built-in theme of 4.0.71, whatever the built-in themes are now.
3. `applications` holds [the colors that only one application has](#the-colors-of-an-application), each a color or the base color it follows. A save keeps their order. `application-rows` beside it, in the file of an application itself, puts [several colors in one row](#several-colors-in-one-row).
4. A color is `#rrggbb`, or `#rrggbbaa` with its opacity last.
5. `hsv` and `color-space` are for the UI Theme Editor alone; the library leaves them alone, and they may be missing. Hue is 0 to 359, saturation and value 0 to 255, with the opacity as a fourth number when the color is partly see-through. The numbers of an application's color count only when they give the color that `applications` has, so a color changed there by hand is the one that is shown.
6. A file written by hand names `secluded` too, so that its shades are read with the names of today.
7. Files of every older version are read, and keep their look: from before 4.0.71, 4.0.69, 4.0.62, 4.0.52 and 4.0.51 of the Chrono C++ library, which had other shades and other roles. The file itself changes only when it is saved. How each one is read stands in `src/chrono_quick/look/ui_theme_file.h`.
8. Names the library doesn't know are left alone, so a file from a later version still loads. A damaged file or a wrong value is refused with a message, and the theme on screen stays as it was.

Two other formats are read, never written; the content of a file says which it is, not its name. XML, where `<ui-theme>` may also be the outermost element:

```xml
<chrono-themes>
    <ui-theme program="Chrono UI Theme Editor" version="4.0.69" theme="dark">
        <base name="accent" colour="#3daee9"/>
        <base name="secluded" colour="#1a1c1f"/>
        <own name="focus_ring" colour="#ff0000"/>
        <follow name="tab" base="neutral"/>
        <group name="chrono-example/found" colour="#00ff00"/>
    </ui-theme>
</chrono-themes>
```

And the `.ini` files saved before 3.1.50: a section `[ui-theme]` with lines as `base.accent = #3daee9`.

The library's own themes are such files, in `src/ui-themes/` ([look and scaling](look-and-scaling.md)).

## Its files

The editor is in `ui-theme-editor/`, a program of its own built from the library's parts:

| File | What it is |
|---|---|
| `EditorWindow.qml` | The editor, its menus, questions and file windows |
| `ThemePage.qml`, `BaseRow.qml`, `RoleRow.qml`, `RowName.qml`, `FollowPicker.qml`, `Swatch.qml` | The colors of the open group |
| `EditorPreferences.qml`, `SpaceChoice.qml`, `CodeNameTip.qml`, `CogwheelButton.qml` | Its Preferences and small parts |
| `SampleMainWindow.qml`, `SamplePreferencesWindow.qml`, `SampleAbout.qml`, `SampleMessage.qml`, `SampleTree.qml`, `SampleDetails.qml`, `SampleMenuItem.qml` | The samples |
| `theme_editor` | `ThemeEditor`: the theme that is edited, for the windows |
| `edited_theme`, `hsv_table_file` | A theme with its HSV numbers, and those in a file |
| `role_layout`, `colour_names` | The groups, boxes and rows, and their names |
| `click_to_find`, `element_roles` | What a click in a sample finds. An item that a sample draws itself names its colors in `sampleElement`, an item of a program in `applicationColours`, `applicationRow` and `applicationColourNow` |
| `application_theme`, `application_rows`, `last_themes`, `editor_settings`, `qt_platform` | The theme of an application, its rows of several colors, the files remembered, the settings, Xwayland |

`tests/test_ui_theme_editor.cpp` tests it, `tests/test_application_colours.cpp` the colors of an application, `tests/test_application_rows.cpp` its rows of several colors, and `tests/test_window_order.cpp` which window is in front, with a real window manager. It is in English only, looks for no updates, and is not a program for a phone. It builds and starts on Windows too.
