# Look and scaling

Everything in `src/chrono_quick/look/`. `CProgram::start()` puts it in use ([README](../README.md#what-a-program-must-provide)); a program calls nothing else for it.

## Colors

1. **No color stands in a program's code.** Every item takes it from the UI theme in use, through the attached object `CStyle`:

   ```qml
   Rectangle {
       color: CStyle.colours.groupBackground
       border.color: CStyle.colours.groupBorder
       CText { text: qsTr("Ready"); color: CStyle.colours.textSecondary }
   }
   ```

   `CStyle.colours` is a `CColours`: a property for each of the 109 roles, with the name of the role in the UI theme file in another spelling (`focus_ring` is `focusRing`), and `isDark` and `isHighContrast`. A binding follows a change of theme at once.
   `CStyle.colours.foundWords` is the color behind words that a search found.
2. **The color table** (`colour_table.h`): `ColourTable` is the same as in the Chrono C++ library, with a dark (`ColourTable::dark()`), a light (`ColourTable::light()`) and two high contrast tables (`ColourTable::highContrastDark()`, `ColourTable::highContrastLight()`). They
   are read from the UI theme files `src/ui-themes/ui-theme-dark.json`, `ui-theme-light.json`, `ui-theme-high-contrast-dark.json` and `ui-theme-high-contrast-light.json`, which are built into the library.
   1. 27 base colors (`BaseColour`): shadow; the shades secluded, subdued, background, neutral, featured and highlight; the gradients of buttons and column headers; the lines line_soft, line and line_strong; text_disabled, text_muted, text, accent, link, visited, warning, critical, information, question and success.
   2. 109 roles (`ColourRole`): window, toolbar and tabs, settings group, text, selection and focus, button, icon button, field and list, list header, tooltip and menu, scroll bar, slider, radio buttons and tick boxes, icons, messages, keys, frames. A role follows a base color, or has a color of its own.
   3. `setBase(base, colour)` changes a base color and every role that follows it. `setColour(role, colour)` changes that role alone; an invalid color makes it follow its base color again. `setFollowed(role, base)` links a role to another base color, `followed(role)` gives the link.
   4. **To replace the built-in themes**: put files saved by the [UI Theme Editor](ui-theme-editor.md) in their place and raise the version. The two files `ui-theme-dark-4.0.71.json` and `ui-theme-light-4.0.71.json` never change: every UI theme file is read onto them, so older files keep their look.
3. **A program's own colors** come from UI theme files of its own, `src/ui-themes/ui-theme-dark.json` and `src/ui-themes/ui-theme-light.json` below its root folder, which it builds into its resources. In `main()`, before `CProgram::start()`:

   ```cpp
   #include "chrono_quick/look/ui_theme_file.h"

   chrono_quick::useApplicationColours(":/ui-themes/ui-theme-dark.json", ":/ui-themes/ui-theme-light.json");
   ```

   In the files each one is a color, or the name of the base color it follows:

   ```json
   {
       "ui-theme": {
           "theme": "dark",
           "applications": {
               "chrono-example": { "toolbar_red": "#ff7b7b", "toolbar_accent": "accent" }
           }
       }
   }
   ```

   In QML `CStyle.colours.ofApplication("chrono-example", "toolbar_red")` gives it. That is a function, so a binding needs something that changes with the theme. Put them in one file of the program:

   ```qml
   // OwnColours.qml
   pragma Singleton
   import QtQuick

   QtObject {
       function named(colours, name) {
           void colours.text // so that what uses it follows a change of theme
           return colours.ofApplication("chrono-example", name)
       }
       function toolbarRed(colours) { return named(colours, "toolbar_red") }
   }
   ```

   ```qml
   color: OwnColours.toolbarRed(CStyle.colours)
   ```

   (`set_source_files_properties(OwnColours.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)` before `qt_add_qml_module()`.) Both files name the same colors; a fault in them ends the program with a message. A UI theme of a user that names such a color wins. Two more files hold those for high contrast: `useApplicationColours(dark, light, highContrastDark,
   highContrastLight)`; without them those of dark and light count there.
4. **Colors of a window's own.** `CStyle.colours: someColours` on a window or an item holds for everything in it, its menus, lists and tooltips too, and a change of theme leaves it alone. `someColours` is a `CColours` made in C++ with a `ColourTable`; `setTable()` gives it other colors. A program that does this for its main window sets `isThemeOfAll = false` in `ProgramFacts`:
   the General page then speaks of the theme of the windows, not of the whole program.
5. In C++ (`chrono_quick/look/c_colours.h` and `colour_table.h`) `CColours::ofProgram()->table().colour(ColourRole::Text)` is a color of the program, for an item that paints itself; `CColours::ofProgram()->ofApplication("chrono-example", "toolbar_red")` is one of the program's own. It repaints on the signal `CColours::changed`.

### The names of the roles

The 109 roles as `CStyle.colours` names them. In a UI theme file the same names have an underscore: `list_row_background`.

| What it is for | Names |
|---|---|
| The window, its side list and its bars | `windowBackground`, `sidebarBackground`, `previewBackground`, `windowSeparator`, `splitterBar`, `splitterGrip`, `previewTab`, `previewTabArrow` |
| Toolbar and tabs | `toolbarBackground`, `tab`, `selectedTab` |
| A group with a title | `groupTitle`, `groupBackground`, `groupBorder` |
| Texts. `text` on the window, `fieldText` in a field, `listText` in a list, `textSecondary` for what matters less, `textAlarm` for what is wrong | `text`, `fieldText`, `listText`, `textPlaceholder`, `textSecondary`, `textDisabled`, `textAlarm`, `textLink`, `textVisited` |
| What is selected, and the line around what has the keyboard | `selectionBackground`, `selectionText`, `focusRing` |
| Button | `buttonTop`, `buttonBottom`, `buttonPressed`, `buttonPressedBottom`, `buttonDisabledTop`, `buttonDisabledBottom`, `buttonBorder`, `disabledBorder`, `buttonText`, `buttonTextDisabled` |
| Icon button | `iconButtonIcon`, `iconButtonBackground`, `iconButtonBorder`, `iconButtonActiveIcon`, `iconButtonActiveBackground`, `iconButtonActiveBorder`, `iconButtonHoverIcon`, `iconButtonHoverBackground`, `iconButtonHoverBorder` |
| Fields and lists. `selectedFill` is a selected row without the keyboard, `hoverFill` the row under the mouse | `fieldBackground`, `listRowBackground`, `fieldAlternateRow`, `fieldBorder`, `listBorder`, `groupRowBackground`, `selectedFill`, `hoverFill` |
| Header of a table | `headerText`, `headerTop`, `headerBottom`, `headerAlternateText`, `headerAlternateTop`, `headerAlternateBottom`, `headerBorder` |
| Tooltip and menu | `tooltipBackground`, `tooltipText`, `menuBarText`, `menuBarBackground`, `menuBarTextDisabled`, `menuText`, `menuBackground`, `menuTextDisabled` |
| Scroll bar | `scrollbarGroove`, `scrollbarHandle`, `scrollbarHandleHover` |
| Slider | `sliderGroove`, `sliderFill`, `sliderHandle`, `sliderHandleBorder`, `sliderTick`, `sliderTickAlternate`, `sliderGrooveDisabled`, `sliderFillDisabled`, `sliderHandleDisabled`, `sliderHandleBorderDisabled`, `sliderTickDisabled`, `sliderTickAlternateDisabled` |
| Radio button | `radioOffBackground`, `radioOffBorder`, `radioOnMark`, `radioOnBackground`, `radioOnBorder`, `radioOffDisabledBackground`, `radioOffDisabledBorder`, `radioOnDisabledMark`, `radioOnDisabledBackground`, `radioOnDisabledBorder` |
| Tick box | `tickOffBackground`, `tickOffBorder`, `tickOnMark`, `tickOnBackground`, `tickOnBorder`, `tickOffDisabledBackground`, `tickOffDisabledBorder`, `tickOnDisabledMark`, `tickOnDisabledBackground`, `tickOnDisabledBorder` |
| An icon of one color | `icon` |
| The words on a button that deletes; a key that is free, and one in use; the light and the dark side of a frame | `messageDanger`, `keyFree`, `keyTaken`, `frameLight`, `frameDark` |

A color that your program has now and that is none of these, such as green for good and amber for a warning, is a color of the program's own (point 3 above) that follows a base color: `"strong": "success"`, `"weak": "warning"`, `"broken": "critical"`. So it changes with every theme.

## The theme

1. The user chooses it on the [General page](preferences-window.md): Light, Dark, Follow the system, High-contrast light, High-contrast dark, and Custom, which is disabled until there are colors for it. `CProgram.theme` is the choice, Follow the system until the user makes one; with Follow the system the program follows the desktop when it switches. A system that doesn't say what it uses counts as light.
2. High contrast is for people who see little: every text has a contrast of at least 7:1 with what is behind it, every line and mark at least 3:1. The focus has a line of 2 pixels, and a selected row and an open tab have an outline. `tests/test_contrast.cpp` calculates it.
3. **Custom** shows the colors of an imported UI theme or VS Code theme ([import and export](import-and-export.md)). They stand in `<name of the settings file>-custom-theme.json` beside the settings, which `CCustomUiTheme` keeps.
4. `ui_theme_file.h`: `loadUiTheme(path, &problem)` reads a UI theme file, in JSON, or in the older XML and text formats; `saveUiTheme()` writes JSON. `useColours(table)` in `theme.h` shows any table.
5. `contrast.h`: `contrast(a, b)`, `textsOnBackgrounds()` (which text stands on which backgrounds) and `makeTextsReadable(table, least)`, which corrects the texts of a table from elsewhere.
6. **A theme for one run**, such as the option `--dark` of a program: `chrono_quick::useColours(ColourTable::dark())` after `CProgram::start()`. It isn't kept and is no change in Preferences; it lasts until the user chooses a theme, or the system changes its own while the program follows it.

## UI scaling

1. **The rule: a photocopier.** The program at a scale is the program at 100%, copied larger or smaller as a whole. What fits at 100% fits at every scale. Every window except the main window keeps its size at 100% and is shown at that size times the scale.
2. A size in QML is written at 100% and multiplied by `CScale.factor`: `width: 120 * CScale.factor`. That holds for sizes, margins, spacing, radii and icon sizes. Every gap is 6, 12, 18 or 24 at 100%, measured from the edge of the text or control as it is drawn: 12 around a window and inside a frame, 24 above the buttons at the bottom, 18 from a frame to the next heading, and 6 between controls and from a heading to its frame.
   1. A font size is not multiplied: `CText` and every control are drawn at the size of 100% and then enlarged, so 110% is exactly 110%. `font.pointSize: 12` is right at every scale.
   2. A line of 1 pixel stays 1 pixel.
   3. `CScale.px(size)` is a size in whole pixels, for what must stand on them, such as a picture. Qt's layouts round each item up to a whole pixel, which adds up: use `CExactRow` and `CExactColumn` ([controls](controls.md)) where rows must keep their proportion, and `CScale.whole(implicitWidth)` as the `Layout.preferredWidth` of a control of your own.
3. **A smaller scale than the user chose**, for a window that would not fit the screen: `setProgramScale(percent)` (`look/program_scale.h`) shows it and keeps nothing. `CProgram.scale` stays the choice of the user, also at a `save()`. Each choice of the user shows that choice again, so set the limit after it, and when the screen changes:

   ```cpp
   const auto limit = [] { chrono_quick::setProgramScale(std::min(CProgram::instance()->scale(), largestThatFits())); };
   QObject::connect(CProgram::instance(), &CProgram::changed, limit);
   limit();
   ```

4. The user sets it on the General page: 50% to 200%, in steps of 5. A program offers its own keys and menu items for it:

   ```qml
   CMenuItem { text: qsTr("&Larger"); onTriggered: CProgram.stepScale(1) }
   CMenuItem { text: qsTr("&Smaller"); onTriggered: CProgram.stepScale(-1) }
   CMenuItem { text: qsTr("&Normal Size"); onTriggered: CProgram.stepScale(0) }
   ```

   A step is kept at once.
5. In C++ (`program_scale.h`): `programScale()` is the percentage, `scaledSize(size)` a size at 100% at the scaling in use, `whenScaled(owner, apply)` runs `apply` now and at every change.

## Font scaling

UI scaling enlarges everything, like the enlarge button of a photocopier. Font scaling changes only the sizes of the fonts: **the window does not grow, but the elements that hold text do** (tables, lists, buttons, fields and so on), and the UI around them adapts to fit the text, just as it is fitted to 10 points.

1. **What it is**: all text of the program from 4 points smaller to 8 points larger than its 10 points, in whole points, while it runs. Icons, tick boxes and margins keep their size. It works beside the UI scaling. `CProgram.fontScaling` is the difference in points, -4 to 8 and 0 at the start; it is kept, put back and
   reset with the other settings of General. The user has a slider for it [on that page](preferences-window.md#the-page-general), unless the program leaves it out.
2. **Everything in a `CWindow`, a `CDialog` or a window built on them follows at once**, with menus, tooltips and lists that are open or open later. A plain `Window` doesn't follow. A text or control with a size of its own (`font.pointSize`, `font.pixelSize`) doesn't either: that takes its size from `CScale`.
3. **What `CScale` gives**, all as at a UI scaling of 100%, and all at 10 points without any effect:

   | Name | What | Example |
   |---|---|---|
   | `font` | The font of the program's text now. For what is no control, or measures text. `Application.font` doesn't tell when it changes: use this one | `font: CScale.font` |
   | `morePixels` | What a text with a size of its own gets on top, less than 0 for smaller text | `font.pixelSize: 15 + CScale.morePixels` |
   | `moreLine` | How much higher a line of text is, never less than 0. For the fixed height of a row | `height: (24 + CScale.moreLine) * CScale.factor` |
   | `lineChange` | The same, less than 0 for smaller text | |
   | `textGrowth` | How many times as wide the text is, never less than 1. For a fixed width that holds text | `width: 80 * CScale.textGrowth * CScale.factor` |

4. **The controls and windows of the library grow by themselves**: the rows of `CTable`, `CTree` and `CTabBar`, the columns with a `width` (also those the user made wider; what is kept is the width at 10 points), and the fields. The symbol of a `CIconButton` is an icon, so it keeps its size.
5. **Windows.** One that can be resized (`CWindow`, `CDialogWindow` and what is made from them) keeps its size, and what it is at least, when the size of the text changes: the user makes it larger. So a `minimumWidth` of the program's own doesn't follow the text either; let the contents wrap, scroll or go to a next row. A `CDialogWindow` without a
   size of its own opens fitted to the text it has then. The size a user gave a window stays. A `CDialogBox` can't be resized, so it always fits its text, also while it is open: its `boxWidth` is that of 10 points, and it is wider in proportion.
6. In C++ (`look/program_font.h`): `programFont()` is the font, `programTextSizes()` the numbers above, and `ProgramFontNotifier::instance()` has the signal `changed`, for an item that paints text itself.

## Fonts

The font is Noto Sans 10 point, more or less by the font scaling, from the files in the library, so a program looks the same on every computer; the font of the desktop isn't used. A program that needs another font, such as one for code, adds its file with `QFontDatabase::addApplicationFont()` and names it in `font.family`.

Signs that Noto Sans doesn't have, such as Japanese ones, come from the fonts of the computer. A program that brings a font for a computer without them adds it once, after `CProgram` is made and before the first window; it then holds for every control:

```cpp
const int id = QFontDatabase::addApplicationFont(fileOfTheFont);
QFont::insertSubstitution("Noto Sans", QFontDatabase::applicationFontFamilies(id).value(0));
```

## Icons

1. `CIcon { name: "folder"; size: 16 }` shows an icon by its name, its version for dark or for light by the colors it stands in. On a button: `icon.source: CIcons.source("folder", CStyle.colours.isDark)`.
2. The program's own are `:/art/icons-dark/<name>.svg` and `:/art/icons-light/<name>.svg`, drawn for a dark and for a light background. They come before the library's: a program that has one of the same name replaces it.
3. The library has: `cancel`, `close`, `delete`, `drive`, `file`, `folder`, `folder-new`, `folder-up`, `go-back`, `go-forward`, `message-critical`, `message-information`, `message-question`, `message-success`, `message-warning`, `ok`, `search`, `toolbar-more`, `view-detail`, `view-list`.
4. An icon that stands on a color other than that of the window says so: `CIcon { onDark: true }`.
5. A button colors its icon itself with `icon.color`. An icon with more than one color gets `icon.color: "transparent"`, which keeps those of the file, also while the button is disabled ([how to show that](icon-button.md)).
6. An icon of another program, on a button or a `CMenuItem`: `icon.source: "file:///usr/share/..."` for a file, `icon.name: "firefox"` for a name in the icon theme of the desktop, both with `icon.color: "transparent"`. A name that the theme doesn't have leaves no icon and no gap.

## Letters pressed with Alt

The letter after "&" in the text of a button, tick box, label or menu is pressed with Alt, and underlined while Alt is held. "&&" is a real "&". `CMnemonics.escaped(name)` makes it so for a name from elsewhere; lists and dropdowns show an "&" as it is by themselves. `CMnemonics.plain(text)` is the text without it.

## The place of a window

`CWindow`, `CDialogWindow` and `CFileDialog` keep size, place and "maximized" by themselves under their `placeKey` ([dialog window](dialog-window.md)). For a `Window` of your own, which doesn't follow the font scaling:

```qml
Window {
    id: tool
    CWindowPlace { id: place; window: tool; key: "tool-window"; first: Qt.size(400, 300) }
    function open() { place.restore(); place.show() }
}
```

A place is always whole on a screen that is there now. On Wayland a program can't choose the place of its windows, only the size. The program ends when its last window closes.

Windows and touch: nothing in this group is different there. Not tried on a phone yet.
