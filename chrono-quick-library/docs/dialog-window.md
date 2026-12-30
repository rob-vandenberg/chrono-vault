# The main window and the dialog window

## The main window

`CWindow` (`src/chrono_quick/dialog/CWindow.qml`) is the main window of a program.

```qml
CWindow {
    id: window
    title: CProgram.name
    firstSize: Qt.size(900, 600)
    ColumnLayout { anchors.fill: parent; ... }
    Component.onCompleted: open()
}
```

1. `open()` shows it where and as large as it was left, also maximized. It is hidden until then. `placeKey` is the name it is kept under, `main-window` without it. `firstSize` is its size the first time, 1000 by 700 without it; `firstPlace` its place, the middle of the screen without it.
2. Its size does not follow the UI scaling: only what stands in it does. **A window of one fixed size**, such as a remote control, does follow it, and opens where it was left, at its fixed size:

   ```qml
   CWindow {
       readonly property size whole: Qt.size(CScale.whole(680 * CScale.factor), CScale.whole(688 * CScale.factor))
       firstSize: whole
       width: whole.width; minimumWidth: whole.width; maximumWidth: whole.width
       height: whole.height; minimumHeight: whole.height; maximumHeight: whole.height
   }
   ```

3. **Closing it** first closes the windows that belong to it. One that still asks something, such as a Preferences window with changes, keeps it open. A program with unsaved work asks in `onClosing`:

   ```qml
   onClosing: close => {
       if (document.isChanged) {
           close.accepted = false
           question.open()     // its answer closes the window with CWindowBlocker.close(window)
       }
   }
   ```

   With `closesOthersFirst: false` the program settles the other windows itself.
4. `showAgain()` brings it back after it was hidden, for example to a tray, in front and with the keyboard; maximized when it was. A minimized window needs one line before it, in C++, for example when a second start of the program calls the first:

   ```cpp
   window->setWindowStates(window->windowStates() & ~Qt::WindowMinimized);
   QMetaObject::invokeMethod(window, "showAgain");
   ```
5. **Without a kept place**: `placeKey: ""`. The window then opens in `firstSize`, and its size and place last as long as the window. A setting "Remember the window" is a binding: `placeKey: Settings.remembersWindow ? "main-window" : ""`.
6. **Full screen** is Qt's own; the size and place kept are never those of full screen. Remember what the window was, so that maximized comes back, and leave full screen before the window closes:

   ```qml
   property int before: Window.Windowed
   function toggleFullScreen() {
       if (visibility === Window.FullScreen)
           visibility = before
       else {
           before = visibility
           visibility = Window.FullScreen
       }
   }
   onClosing: if (visibility === Window.FullScreen) toggleFullScreen()
   ```

   Hide the menu bar and the other bars with `visible: window.visibility !== Window.FullScreen`.
7. **A view that must not be kept**, such as a small window without bars: switch `placeKey` off while it lasts, and give the window its size back before switching it on.

   ```qml
   property rect was
   function startSmall() { was = Qt.rect(x, y, width, height); placeKey = ""; width = 300; height = 200 }
   function endSmall() { x = was.x; y = was.y; width = was.width; height = was.height; placeKey = "main-window" }
   ```

8. **Starting minimized or in the tray**: leave `open()` out. The window has its size and place before it shows, so `showAgain()` shows it later as it was left. Minimized from the start, in C++: `window->setWindowStates(window->windowStates() | Qt::WindowMinimized); window->setVisible(true);`, which keeps "maximized".
9. The program ends when its last window closes, unless `QGuiApplication::setQuitOnLastWindowClosed(false)` says otherwise.

### More than one main window

A program with several main windows makes each one from the same QML file, and has one of everything else:

```qml
Item {                                         // the program's first QML file: no window, so it stays when one closes
    id: program
    property CWindow front: null               // the main window that was active last
    function openWindow(number) {
        const one = mainWindow.createObject(null, {placeKey: number === 1 ? "main-window" : "main-window-" + number})
        one.open()
        return one
    }
    Component { id: mainWindow; MainWindow { id: one; onActiveChanged: if (active) program.front = one } }
    CPreferencesWindow { id: preferences; transientParent: program.front }
    CUpdateSteps { window: program.front }
    Component.onCompleted: openWindow(1)
}
```

1. Each one has a `placeKey` of its own, so each keeps its own place.
2. Preferences, Keyboard Shortcuts, Import and Export, the About box and `CUpdateSteps` exist once. They belong to the main window that `transientParent` (or `window`) names: they open over it, and close with it. When another main window becomes the active one, they go over to that one and stay open. `importFiles(program.front)` and `exportFile(program.front)` get the window as well.
3. A program that closes a main window for good also destroys it (`one.destroy()`), after it has closed.
4. The program ends with the last main window, as with one.

## The dialog window

`CDialogWindow` (`src/chrono_quick/dialog/CDialogWindow.qml`) is a window with contents of the program's own that can be resized. It stands on top of the main window, never on top of another program, and has no minimize button, as far as [the desktop](#the-buttons-of-the-title-bar) allows. There are two kinds.

### A window beside the main window

The main window stays usable. The [Preferences window](preferences-window.md) and the Keyboard Shortcuts window are such windows. The [About box](about-box.md) and the [file windows](file-windows.md) remember their place too, and block the rest: `isBlocking: true` with `isForgetting: false`.

```qml
CDialogWindow {
    id: report
    transientParent: window
    title: qsTr("Report")
    placeKey: "report-window"
    firstSize: Qt.size(800, 600)
    CTextArea { readOnly: true; text: document.report; Layout.fillWidth: true; Layout.fillHeight: true }
}
```

1. **The first time** it opens centered on the main window, in `firstSize` at 100%, or by its contents without it; on the screen when that window is hidden or minimized. `firstPlace` gives another place.
2. **After that** it opens where and as large as it was left. With a `placeKey` that is kept for the next start too; without one it lasts as long as the window.
3. It has a maximize button.
4. `openQuietly()` shows it and leaves the keyboard where the user types.

### A window with fields

`isBlocking: true`: everything behind it waits ([our own modal](window-blocker.md)).

```qml
CDialogWindow {
    id: connection
    transientParent: window
    title: qsTr("Connection")
    isBlocking: true
    buttons: [CStandardButton.Ok, CStandardButton.Cancel]
    GridLayout {
        columns: 2
        CLabel { text: qsTr("&Server:"); buddy: server }
        CTextField { id: server; Layout.fillWidth: true }
    }
    mayClose: button => button !== CStandardButton.Ok || server.text !== ""
    onFinished: button => { if (button === CStandardButton.Ok) network.connectTo(server.text) }
}
```

5. It opens centered every time, in its first size, and remembers nothing. It has no maximize button.
6. **It is never smaller than what shows everything** (but larger text never makes an open window larger: the user does that), unless `smallestSize` (at 100%) says otherwise, and never larger than its screen. It gets no scroll bars of its own; a list in it has its own, and grows with the window when it has `Layout.fillHeight: true`.
7. **A message** is a `CText` with `wrapMode: Text.Wrap` and `Layout.fillWidth: true` as the last of the contents. Leave it visible while it is empty, so that the window doesn't jump when it comes.
8. **The buttons**, the answer, Enter and Esc are those of [the dialog box](dialog-box.md): `buttons`, `leftButtons`, `defaultButton`, `escapeButton`, `mayClose`, `finished(button)`. A window with buttons and no Cancel names one of them in `escapeButton`, or its title bar can't close it. A window without buttons is closed by Esc and by its title bar.
9. With `enterNeedsButton: true` Enter presses only the button that has the keyboard: for a window in which Enter does something else.
10. **Buttons the program makes itself** go in `ownAtLeft` and `ownAtRight`, beside those of the lists and as wide. `defaultItem` names the one of them that Enter presses.
11. The keyboard starts in the first field, or in `firstItem`.
12. `contentGap` is the room between the contents, 8 at 100%; `edge` that around it, 16; `aboveButtons` that above the buttons, 16.
13. `block()` lets a window that is open already block from now on, for example when work starts that must be finished.

### Closed by the program

Two functions close what was opened from a window, for example when the program locks itself: `CWindowBlocker.closeFrom(window)` the dialogs that block it, the last first, and `CWindowTools.closeAllOf(window)` all windows that belong to it, also those beside it. Call them in that order. Each closes as with Esc: `finished()` gets its escape button, or null in a window without buttons. One that Esc can't close stays, and one that asks something first, such as Preferences with changes, asks; then they give `false`. To close a window with settings without its question, call
`preferences.revert()`, which puts back what was not kept, and then `preferences.closeWithoutAsking()`; `finished(null)` comes. For any dialog `finish(button)` closes it at once with that answer, without `mayClose`.

What `CDialog` (`CDialog.qml`), the base of both, has more: `aboutToOpen()` before it shows, the place to fill its fields; `opened()`; `press(button)`, as if it was clicked; `button(which)`, the `CButton` itself.

A window that is written inside another belongs to it: it stands on top of it and closes with it. One that must stand on its own has `transientParent: null`.

## The buttons of the title bar

A dialog box and a window with fields ask the desktop for a close button only, a window beside the main window for maximize and close. The desktop decides. KWin, of KDE, ignores what a window asks for:

1. It gives a minimize button to every window of the usual types. Under KWin on X11 a dialog therefore has the type "utility" (`Qt::Tool`), which has none. Such a window isn't in Alt+Tab; the main window is.
2. On Wayland a program can't take the minimize button away.
3. It gives a maximize button to every window that can be resized.

`CWindowTools.dialogFlags(mayMaximize)` is the one place that chooses this.

Its tests pass on Windows ([Windows](../README.md#windows)); by hand, on a real desktop, it was not tried there yet. A phone shows one window at a time, over the whole screen; nothing was tried there either.
