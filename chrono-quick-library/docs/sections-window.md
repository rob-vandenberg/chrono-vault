# The sections window

`CSectionsWindow` (`src/chrono_quick/sections_window/CSectionsWindow.qml`): a window with a list of sections at the left, the page of the chosen section at the right, a row of buttons below, and a search field above the list. It knows nothing of what its pages hold. It is a
[`CDialogWindow`](dialog-window.md) beside the main window: it can be resized and maximized, scales with the UI scaling, and keeps its size and place under its `placeKey`. For settings use the [Preferences window](preferences-window.md), which is built on it.

```qml
CSectionsWindow {
    id: overview
    transientParent: window
    title: qsTr("Overview")
    placeKey: "overview-window"
    CSection {
        id: general
        title: qsTr("General")
        CText { text: qsTr("The first page"); Layout.fillWidth: true }
    }
    CSection { title: qsTr("Details"); parentSection: general; CTickBox { text: qsTr("A choice") } }   // a sub-section
    CSection { title: qsTr("Services"); hasDividerAbove: true }                                         // a thin line above it
    rightButtons: [CButton { text: qsTr("Close"); onClicked: overview.pressEscape() }]
}
```

1. **A page** is a `CSection`: `title`, and its items, which stand below each other as in a `CExactColumn`. It scrolls when it is taller than its room, and follows the keyboard. `isFilling: true` is for a page that fills its room itself, such as a list with a scroll bar of its own. `isAvailable: false` takes it out of the list.
   `rowEnd` is a component at the right end of its row in the list. `show(item)` brings an item of the page into view.
2. **Order and sub-sections**: the pages stand in the list in the order they are written. Opening one that has sub-sections opens the first of them. A divider shows only while there is a section above and below it, so a search can hide it.
3. **The open page**: `currentSection` is its number, -1 while a search finds nothing; `shownSection` the page itself; `open_(details)` opens the page with the id `details`. `currentSection` can be set too.
   **Pages made while the program runs** come from an `Instantiator`, and the program sets `sections` itself:

   ```qml
   CSectionsWindow {
       id: themes
       CSection { id: general; title: qsTr("General") }
       Instantiator {
           id: made
           model: Languages.names
           delegate: CSection { required property string modelData; title: modelData }
           onObjectAdded: themes.gather(null)
           onObjectRemoved: (index, gone) => themes.gather(gone)
       }
       function gather(gone) {
           const all = [general]
           for (let i = 0; i < made.count; ++i) {
               const page = made.objectAt(i)
               if (page && page !== gone)
                   all.push(page)
           }
           sections = all
       }
   }
   ```

   A page that should be built only when it is opened holds a `Loader { active: ... }` that the program switches on.
4. **The search** leaves the sections in the list that hold the words in their name or on their page, opens the first, and marks the words on it. `alsoFoundBy: [...]` on a section are words that it is found by and that stand nowhere. `property bool isLeftOutOfSearch: true` on an item keeps its words out of it. `hasSearch: false` leaves the field away.
   A page with rows that are made when they are seen gives `finds: function(section, words)`, which says itself whether it has them.
5. **Keys**: F3 and Ctrl+F go to the search field, Page Up and Page Down to the section before or after; `searchKeys`, `previousKeys` and `nextKeys` hold them as texts. They work from everywhere in the window, but a dropdown, a number field, a list and a table keep Page Up and Page Down for themselves. `otherKeys` has more keys of the program, as [`CWindowKeys`](keyboard-shortcuts.md) takes
   them.
6. **Buttons**: `listButtons` below the list, `pageButtons` at the left below the page, `rightButtons` at the right. `abovePage` is a row above the page, level with the search field.
7. **A message** for the whole window: `message` stands above the buttons, `messageHint` is its tooltip.
8. **Sizes** at 100%: it is at least 780 wide and 420 high, and 600 high the first time, the same in every language. The list and the page stand 18 apart, a frame and the next heading 18, and the buttons 6. A page that needs more room gets a scroll bar. Larger text doesn't make it wider either: where its buttons have no room in one row, those at the right get a row of their own, and no button is cut. The list is 20 wider than its longest name or the buttons below it need, or `listShare` percent of the room, but never narrower than the buttons below it.
9. The list is painted in the role `sidebar_background`.
10. Anything that is not a `CSection` may stand in the window too, such as a dialog box that a page opens.

On a phone the list and the page don't fit beside each other: a layout for it is still to be made. On Windows it is the same.
