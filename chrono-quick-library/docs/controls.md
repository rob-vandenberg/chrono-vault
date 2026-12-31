# The controls

Every control of a program is one of these, in `src/chrono_quick/controls/`. A program never uses one of `QtQuick.Controls`: that one has another look, another scaling, and other habits with the keyboard and the wheel. They are made on `QtQuick.Templates`, so each has the properties, signals and functions of the Qt control it stands for (its
page in Qt's documentation is right), and what this page adds. The colors, the UI scaling and the letter after "&" come by themselves.

```qml
CGroupBox {
    title: qsTr("Search")
    CExactColumn {
        CTickBox { text: qsTr("Match &case"); checked: search.matchesCase; onToggled: search.matchesCase = checked }
        CExactRow {
            CLabel { text: qsTr("&Lines:"); buddy: lines }
            CNumberField { id: lines; from: 1; to: 500; value: search.lines; onValueModified: search.lines = value }
        }
    }
}
```

## Texts

| Type | What it is | What to know |
|---|---|---|
| `CText` | A text, in place of `Text` and `Label` | `text`, `font`, `color`, `linkColor`, `textFormat`, `wrapMode`, `elide`, `maximumLineCount`, `horizontalAlignment`, `verticalAlignment`, the paddings, `truncated`, `lineCount`, `hoveredLink`, `linkActivated(link)`. Drawn at 100% and then enlarged, so its size is exact. An "&" is shown as it is |
| `CLabel` | The name of a field, beside or above it | Its letter after "&" brings the keyboard to `buddy` |
| `CIconText` | An icon with a text, for a control of your own | `icon.source`, `text`, `spacing`, `alignment` |
| `CIcon` | An icon by its name | `name`, `size` at 100%, `onDark` ([icons](look-and-scaling.md#icons)) |
| `CToolTip` | A tooltip, after 0.6 seconds, at most 400 wide | Inside the item it is of: `CToolTip { text: ...; visible: parent.hovered }`. A disabled control doesn't notice the mouse: to say why it is disabled, put it in an `Item` with a `HoverHandler { id: over }` and `CToolTip { text: ...; visible: over.hovered && !field.enabled }` |

## Buttons and choices

| Type | What to know |
|---|---|
| `CButton` | `text`, `icon.source`, `flat`, `checkable`. `isDefault` marks the button that Enter presses; a dialog does that itself. Enter and the space bar press the button that has the keyboard; with `takesEnter: false` only the space bar and a click do, for a button that deletes for good. `textColor` is for a warning on it. In a dialog it is 28 high and at least 88 wide, elsewhere 24 and 80 |
| `CIconButton` | A small round button: [icon button](icon-button.md) |
| `CTickBox` | A tick box; `tristate` with `checkState` for one that is partly on. It has no room around it, as `CRadioButton` and `CSwitch`: the layout gives the gap, 6 at 100% under one another. A click just beside it counts too |
| `CRadioButton` | Those with the same parent belong together. When each stands in a row of its own, give each the list of all of them: `group: [first, second]`, and a `ButtonGroup`. An arrow key goes to the nearest one in its direction and chooses it at once |
| `CSwitch` | On or off, with its text at the left and the switch at the right end |

## Fields

| Type | What to know |
|---|---|
| `CTextField` | `text`, `placeholderText`, `readOnly`, `echoMode`, `validator`, `maximumLength`; the signals `accepted()`, `textEdited()`, `editingFinished()`; `selectAll()`, `clear()`, `cut()`, `copy()`, `paste()`, `undo()`, `insert()`, `remove()`; more members, its keys and Tab: [below](#keys-and-tab-in-a-text-field). `isWrong` shows the text in the color of an alarm. A right-click has Cut, Copy, Paste and Select All; a password can't be cut or copied |
| `CSearchField` | A text field with a magnifier and a cross. Esc or the cross empties it, and that gives `textEdited()` too |
| `CTextArea` | A text of several lines with its own scroll bars: `text` (with `textChanged()`), `placeholderText`, `readOnly`, `wrapMode`, `textFormat`, `cursorPosition`, `selectedText`, `length`, `lineCount`; the signals `editingFinished()` and `linkActivated(link)`; `font` (`font.family: "Noto Sans Mono"` for one of equal widths, whose file the program adds); `clear()`, `selectAll()`, `select()`, `cut()`, `copy()`, `paste()`, `undo()`, `redo()`, `insert(position, words)`: at the cursor it is `insert(area.cursorPosition, words)`. Tab writes a tab; `Keys.onTabPressed: nextField.forceActiveFocus()` on it goes to another field instead. Not an editor for large files |
| `CNumberField` | Whole numbers; with decimals: [below](#a-number-with-decimals). `from`, `to`, `stepSize`, `value`, `valueModified()`. Two arrows, the arrow keys, and typing; a typed number counts at Enter or when the field is left. The wheel doesn't change it |
| `CDropDown` | `model`, `textRole`, `valueRole`, `currentIndex`, `currentValue`, `activated(index)`. As wide as its widest choice. The wheel doesn't change it. Its list opens inside the window ([pop-up placement](popup-placement.md)) |
| `CSlider` | `from`, `to`, `stepSize`, `value`, `moved()`. `tickEvery: 10` draws a tick mark at every 10; `largerTick: 100` a larger one at that value. The wheel doesn't change it |
| `CScaleSlider` | A `CSlider` with its value as a text at its right: `from`, `to`, `step`, `tickEvery`, `largerTick`, `value`, `words: value => value + "%"`; `textWidth` is the room for that text, by itself that of the widest value (`neededTextWidth`): sliders below each other get the same one; `chosen(value)` comes when the user lets go |

### A number with decimals

`CNumberField` counts in whole numbers, so a field with two decimals counts in hundredths:

```qml
CNumberField {
    from: 0
    to: 10000                                            // 0.00 to 100.00
    stepSize: 25                                         // 0.25
    value: Math.round(cut.seconds * 100)
    textFromValue: (value, locale) => Number(value / 100).toLocaleString(locale, "f", 2)
    valueFromText: (text, locale) => Math.round(Number.fromLocaleString(locale, text) * 100)
    validator: DoubleValidator { bottom: 0; top: 100; decimals: 2; notation: DoubleValidator.StandardNotation }
    onValueModified: cut.seconds = value / 100
}
```

### Keys and Tab in a text field

1. `CTextField` also has `horizontalAlignment`, `cursorPosition`, `selectedText`, `selectionStart`, `selectionEnd`, `length`, `displayText`, `acceptableInput`, `inputMethodHints`, `font`, `select(start, end)`, `deselect()` and `remove(start, end)`. Its colors are those of the theme, with `isWrong: true` for a text that can't be used.
2. **A key goes to the text first.** `Keys.onPressed` on a `CTextField` gets only what the text has no use for: Esc, F9, Up, Enter (after `accepted()`). A sign that must do something else than be typed is taken out again:

   ```qml
   CTextField {
       onTextEdited: if (text.includes("=")) {
           const at = cursorPosition
           text = text.replace("=", "")
           cursorPosition = at - 1
           calculate()
       }
       Keys.onPressed: event => { if (event.key === Qt.Key_F9) event.accepted = true }   // goes no further
   }
   ```

   In a `CTextArea` it is the other way round: `Keys` on it come before the typing.
3. **Tab** goes through the items in the order in which they are written in the QML file, whatever their place on the screen: write them in the order that Tab must have. `KeyNavigation.tab` works on a button, a tick box and a `CTextArea`, not on a `CTextField`.

### The wheel

The wheel never changes a field: over a page it scrolls the page, and a choice that changes in passing is one the user doesn't see.

### What a control shows

**Show what is kept, and tell what the user does**: bind `checked`, `value` or `currentIndex` to the setting, and write the setting in the signal of the user's own action (`toggled`, `valueModified`, `activated`, `moved`, `textEdited`). Never write to `value` of a control by script when it is bound: that ends the binding.

## Menus

```qml
CMenuBar {
    CMenu {
        title: qsTr("&View")
        CMenuItem { text: qsTr("&Sidebar"); checkable: true; checked: sidebar.isOpen; onTriggered: sidebar.isOpen = checked }
        CMenuSeparator {}
        CMenuItem { action: reloadAction }
        CMenu { title: qsTr("&Zoom"); CMenuItem { text: qsTr("&Larger") } }
    }
}
```

1. `CMenuBar` stands as the first item of the main window's layout. A `CMenu` in it is a menu, a `CMenu` in a menu a submenu. `CMenuItem` has a tick or an icon, its text, and its keys at the right.
2. The keys come from its action: `shownKeys` when the action has that property, so that they stay shown while the shortcut itself is off ([keyboard shortcuts](keyboard-shortcuts.md)). `level: 1` indents an item.
3. A context menu is a `CMenu` that is opened with `popup()`. Alt with a letter opens a menu of the bar; the bar does nothing with F10 or with Alt alone. For F10: `Shortcut { sequence: "F10"; onActivated: menuBar.itemAt(0).triggered() }` opens the first menu, and the arrows go on from there. A bar that is hidden is shown first (`menuBar.visible = true`).
4. An item whose text comes from elsewhere, such as a file name: `CMnemonics.escaped(name)`.

## Lists

| Type | What it is |
|---|---|
| `CListRow` | A row with an icon and a text, the delegate of a `ListView`. `highlighted` is the row with the keyboard, `isSelected` one that is chosen while the keyboard is elsewhere |
| `CTable` | A table with columns, sorting and more than one row chosen |
| `CTree` | A tree |
| `CScrollView` | A page that scrolls. `edge` is room around its content |
| `CScrollBar` | The scroll bar, for a `ListView` or `Flickable` of your own: `T.ScrollBar.vertical: CScrollBar {}` with `import QtQuick.Templates as T`. It is there when there is something to scroll. At 100% it takes 18 pixels: the painted bar of 14, with 2 empty on either side; its slider is 10 wide in the middle of the bar, and at least 32 long. Make the rows as much narrower as it is wide while it is there: `width: list.width - (bar.visible ? bar.width : 0)` |

### CTable

```qml
CTable {
    id: files
    columns: [{title: qsTr("Name"), role: "name"}, {title: qsTr("Size"), role: "size", width: 90, isRight: true}]
    model: fileModel               // a ListModel, or a QAbstractListModel with these roles
    iconRole: "icon"               // the name of an icon before the first column, such as "folder"
    isMultiple: true
    sortedBy: "name"
    textOf: row => fileModel.nameAt(row)
    emptyText: qsTr("This folder is empty")
    onSortAsked: role => fileModel.sortBy(role)
    onActivated: row => open(row)
    onMenuAsked: (row, at) => { menu.row = row; menu.popup(files, at) }
}
```

1. A column is never narrower than its head, whatever the language, until the user makes it so. A column without `width` takes the room that is left; several without one share it in equal parts, and go along with the size of the window. A column that the user made wider or narrower keeps its width. `widths` can be set at any time and counts at once: a program that wants fixed shares sets it when the size of the table changes. A column that the program leaves out of `columns` is hidden. `hasAlternateRows: true` gives every second row the color `fieldAlternateRow`. The user can move the line between two headers; `widths` holds what they became, by role, at 100% and text of 10 points, for a program that keeps them: `{name: 220, size: 90}`. They can be given at the start too. (Reading the widths that a `QHeaderView` kept: [README](../README.md#the-settings-the-library-keeps).)
2. The program sorts. The table only asks (`sortAsked(role)`), and shows the arrow of `sortedBy` and `isDescending`. `isSortable: false` for a table that can't be sorted.
3. `selected` holds the numbers of the chosen rows, `chosen()` says that they changed, `currentIndex` is the row with the keyboard. They go along when rows come, go or move in the model. With another `model` they are empty.
4. Keys: arrows, Page Up, Page Down, Home, End, Ctrl+A, Enter (`activated`), and typing the first letters, which needs `textOf(row)`. With `isMultiple` Ctrl and Shift choose more rows.
5. **From the program**: `select(row, 0)` chooses a row, makes it current and brings it into view; `selected = [2, 5]` chooses rows without moving; `clear()` chooses none. `view` is the `ListView` in it: `files.view.positionViewAtIndex(row, ListView.Center)` puts a row in the middle.
6. What it doesn't have, such as a color for one cell or a menu on its header, is in the [README](../README.md#what-the-library-doesnt-have), with what `CTree` doesn't have.
7. `menuAsked(row, at)` comes from a right-click, from a finger that is held, and from the menu key and Shift+F10, which ask for the menu of the row that has the keyboard, just below it. `row` is -1 below the last one.

### CTree

```qml
CTree {
    nodes: [{key: "fruit", text: qsTr("Fruit"), icon: "folder", isOpen: true,
             children: [{key: "apple", text: qsTr("Apple"), icon: "file"}]}]
    currentKey: "apple"
    onChosen: key => show(key)
}
```

1. A node has a `key` that no other has, a `text`, an `icon` by its name, `children`, and `isOpen` for how it starts. `current` is the chosen node.
2. `setOpen(key, isOpen)`, `select(key)`, and `goTo(key)`, which opens everything above it. The signals `chosen(key)`, `activated(key)` and `menuAsked(key, at)`, which comes from the same as in a table.
3. `rowPart` is a component that draws a row itself. It gets `node`, `isStrong` (chosen, and the tree has the keyboard) and `wordsColour`.
4. Giving it new `nodes`, for example while something is being searched, keeps by their keys what is open and what is chosen, and where it is scrolled to. All rows are made again from `nodes` each time: for thousands of rows use a `ListView` with a model in C++.

## Larger parts

1. `CGroupBox`: a title above a filled frame. Without a `title` only the frame.
2. `CTabBar` with a `CTabButton` for each tab; the page of `currentIndex` stands below it, for example in a `StackLayout`. The arrow keys, Home and End step over a tab that is disabled.
3. `CSplitView`: its items with a bar between them, that has a grip. `T.SplitView.preferredWidth` and `T.SplitView.fillWidth` on the items.
4. `CPreviewPanel`: [preview panel](preview-panel.md).
5. `CProgressBar` (`value`, or `indeterminate`: a full bar with stripes that move along it), `CBusyIndicator`. The bar shows no text: a `CText` stands beside it.
6. `CExactRow` and `CExactColumn`: a `RowLayout` and `ColumnLayout` that are at every scale exactly as large as at 100%, enlarged. `gap` (6 at 100%) takes the place of `spacing`.

## Parts for a control of your own

`CButtonPanel` (what a button stands on), `CFieldPanel` (what a field stands on), `CPopupPanel` (what a menu stands on), `CArrow`, `CTickMark`. Make a control of your own only for what no other program needs; else it belongs in the library, and the owner decides that.

1. A control of your own starts from a type of `QtQuick.Templates`, takes its colors from `CStyle.colours` and multiplies its sizes by `CScale.factor`.
2. A property can't be named `left`, `right`, `top` or `bottom`: Qt 6.10 refuses it.
3. Draw a mark as a picture, not as a `Shape`: without a graphics card a `Shape` is drawn past the edge of a page that scrolls.

## Changing how a control looks

1. The controls whose type in the [class overview](class-hierarchy.md) is one of `QtQuick.Templates` let a program replace `contentItem` and `background`, as in Qt: `CButton`, `CListRow`, `CMenuBar` and the others. Do it for a different content, not for another taste: a program looks like the other Chrono programs.
2. **A row with more in it**, such as two lines and a number, is a `CListRow` with a content of its own. It keeps its background and its states:

   ```qml
   CListRow {
       id: row
       width: ListView.view.width
       highlighted: isChosen && ListView.view.activeFocus
       isSelected: isChosen
       readonly property bool isChosen: ListView.isCurrentItem   // or: is in the program's own list of chosen rows
       readonly property color words: highlighted ? CStyle.colours.selectionText : CStyle.colours.listText
       contentItem: RowLayout {
           CIcon { name: "file"; size: 24 }
           CExactColumn {
               Layout.fillWidth: true
               gap: 2 * CScale.factor
               CText { text: name; color: row.words; font.bold: true; elide: Text.ElideRight; Layout.fillWidth: true }
               CText { text: details; color: row.highlighted ? row.words : CStyle.colours.textSecondary; elide: Text.ElideRight; Layout.fillWidth: true }
           }
           CText { text: count; color: row.words }
       }
   }
   ```

   Choosing more than one row with Ctrl and Shift is ready in `CTable` only; a `ListView` or `GridView` keeps its chosen rows itself. A card or a tile is made in the same way, in a `GridView`.
3. **A button inside a field**, such as the eye of a password: give the field room and lay the button over it.

   ```qml
   CTextField {
       id: password
       property bool isShown: false
       echoMode: isShown ? TextInput.Normal : TextInput.Password
       rightPadding: eye.width + 6 * CScale.factor
       CButton {
           id: eye
           parent: password      // over the field, not in its contents
           z: 1
           flat: true
           anchors { right: parent.right; rightMargin: 2 * CScale.factor; verticalCenter: parent.verticalCenter }
           height: parent.height - 4 * CScale.factor
           width: height
           focusPolicy: Qt.NoFocus
           icon.source: CIcons.source("search", CStyle.colours.isDark)
           onClicked: password.isShown = !password.isShown
       }
   }
   ```
4. `CText`, `CTextField` and `CTextArea` are built on another type than the one of Qt they stand for, so they have what the tables above name, and not every property of Qt's.
5. **A bar with menus and buttons** in one row: a `RowLayout` with the `CMenuBar` first, `background: Item {}` in it, and the buttons after it, on a `Rectangle` in the color `toolbarBackground`.
6. **An icon at each choice of a dropdown**; the closed dropdown shows the text alone:

   ```qml
   CDropDown {
       id: view
       textRole: "name"
       model: [{name: qsTr("Folder"), icon: "folder"}, {name: qsTr("File"), icon: "file"}]
       delegate: CMenuItem {
           required property var modelData
           required property int index
           width: ListView.view.width
           text: CMnemonics.escaped(modelData.name)
           icon.source: CIcons.source(modelData.icon, CStyle.colours.isDark)
           font.bold: view.currentIndex === index
           highlighted: view.highlightedIndex === index
           hoverEnabled: view.hoverEnabled
       }
   }
   ```
7. **A text below the icon**, for large buttons of a toolbar. `display: AbstractButton.TextUnderIcon` does nothing here; the button gets its contents from the program:

   ```qml
   CButton {
       id: compare
       flat: true
       text: qsTr("&Compare")
       contentItem: CExactColumn {
           gap: 2 * CScale.factor
           CIcon { name: "folder"; size: 24; Layout.alignment: Qt.AlignHCenter }
           CText {
               text: CMnemonics.plain(compare.text)
               color: compare.enabled ? CStyle.colours.buttonText : CStyle.colours.buttonTextDisabled
               Layout.alignment: Qt.AlignHCenter
           }
       }
   }
   ```

## Touch and Windows

A tap is a click, and a finger held on a row of `CTable` or `CTree` asks for the menu. The controls have the sizes of a program for a mouse. They have not been tried on a phone yet.
