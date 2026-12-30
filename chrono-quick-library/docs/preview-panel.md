# Preview panel

`CPreviewPanel` (`src/chrono_quick/preview_panel/CPreviewPanel.qml`) gives a list a preview panel at its right, which the user opens and closes.

```qml
CPreviewSwitch { id: details; key: "devices-preview" }

CPreviewPanel {
    anchors.fill: parent
    anchors.margins: 12 * CScale.factor
    anchors.rightMargin: 0                       // its handle bar stands in the margin of the window
    panelSwitch: details
    list: CTable { anchors.fill: parent; model: devices }
    panel: DeviceDetails { anchors.fill: parent; device: devices.current }
}

CIconButton { icon.source: CIcons.source("message-information", CStyle.colours.isDark); tip: qsTr("Details"); checkable: true; checked: details.isOpen; onToggled: details.toggle() }
CMenuItem { text: qsTr("Show &Details"); checkable: true; checked: details.isOpen; onTriggered: details.toggle() }
```

Give it the room of the list and the 12 pixels (at 100%) of the margin right of it.

1. **The bar** between the list and the panel is 8 pixels wide at 100%, in the role `splitter_bar`, with a grip in the role `splitter_grip`. Dragged all the way to the right, it closes the panel.
2. **The handle bar** in the margin of 12 pixels: a tab two lines of text high, in the middle of the list's height, in the role `preview_tab`. Its triangle, in the role `preview_tab_arrow`, points right while the panel is closed and left while it is open. A click opens and closes; it is never dragged.
3. **Outward**: the panel opens outward, so the window grows wider by the panel and the list keeps its width; where the screen has no room, the window moves left first, and only then the list gives. Closing makes the window narrower again by what the panel added. Dragging the bar keeps the window's width. A maximized window stays as it is, and the list gives. At the start the panel opens inside
   the size that was kept.
   **On Wayland** a program neither knows nor sets the place of its window, so there the panel always takes its room from the list.
4. **One switch**: `CPreviewSwitch` holds whether it is open. A button, a menu item and more than one panel can share it: they open and close together, and two panels on one switch (two tabs) share one widening of the window. `isOpen` and `toggle()` are for the program.
5. **On a page of a window with pages**: with `followsPage: true` the window is wider only while the page shows, and that width isn't in the size the window keeps. With `keepsWindowWidth: true` the panel never changes the width of its window: it takes its room from the list.
6. **Its own background**: the panel is painted in the role `preview_background`.
7. **Kept**: whether the panel is open, and its width in lines of text (so it scales with the program), under `<key>-open` and `<key>-width`. `isOpenAtFirst: true` opens it while nothing is kept, `lines` is its first width, 16.
8. `smallestPanel` is the smallest width of the panel at 100% and text of 10 points, 100 without it; dragged under half of that, it closes. The panel never takes more than half of the list.

The tests are in `tests/windows/tst_panels.qml`. It was made for a wide screen and a mouse, so a program for a phone shows details on a page of their own. On Windows it is the same.
