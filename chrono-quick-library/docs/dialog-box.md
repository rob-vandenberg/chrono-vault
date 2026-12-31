# The dialog box

`CDialogBox` (`src/chrono_quick/dialog/CDialogBox.qml`): a box that tells something or asks something, with an icon, a text, buttons and, where needed, a part of the program's own.

```qml
CDialogBox {
    id: question
    transientParent: window
    type: CDialogBox.Confirmation
    title: qsTr("Close")
    text: qsTr("Save the changes in %1?").arg(document.name)
    leftButtons: [CStandardButton.Discard]
    buttons: [CStandardButton.Save, CStandardButton.Cancel]
    onFinished: button => {
        if (button === CStandardButton.Save)
            document.save()
        else if (button === CStandardButton.Discard)
            document.close()
    }
}
```

`question.open()` shows it. **It doesn't hold up the code**: the lines after `open()` run at once, and what depends on the answer stands in `onFinished`.

1. **Types**: `Information`, `Confirmation`, `Success`, `Warning` and `Critical`, each with its icon, and `Generic`, without one.
2. **Buttons**: `buttons` stand at the right, `leftButtons` at the left, in the order of the list. One is:
   1. a standard button: `CStandardButton.` with `Ok`, `Save`, `SaveAll`, `Open`, `Yes`, `YesToAll`, `No`, `NoToAll`, `Abort`, `Retry`, `Ignore`, `Close`, `Cancel`, `Discard`, `Help`, `Apply`, `Reset` or `RestoreDefaults`. Its words are translated;
   2. a text of the program: `qsTr("Skip This Update")`;
   3. an object, when something about it differs: `{button: CStandardButton.Ok, text: qsTr("Import"), enabled: hasChoice, visible: true, icon: "ok", isDanger: false}`. `icon` is a name ([icons](look-and-scaling.md#icons)), `isDanger` gives the words the color of danger.

   Without `buttons` there is one, OK.
3. **The answer**: `finished(button)` comes after the box has closed, with the standard button, or with the text of a button of the program's own. `clickedButton` keeps it. `accepted()` or `rejected()` comes just before. `buttonClicked(button)` comes before it closes, and `mayClose`, a function that gets the button, can keep it open:

   ```qml
   mayClose: button => button !== CStandardButton.Ok || name.isGood()
   ```
4. **Enter** presses the default button: `defaultButton`, or else the first at the right that accepts (such as OK, Yes, Save), then the first at the left that accepts, else the first at the right. **Esc** and the close button in the title bar stand for the escape button: `escapeButton`, or else Cancel, the only button there is, or the only one that rejects. Without one, or while it is
   disabled, the box stays open. Left and right go from button to button. An underlined letter works with Alt.
5. **Ctrl+C** copies the title, the text and the buttons, unless words are selected in a field.
6. **A part of the program's own** is written inside the box, and stands below the text:

   ```qml
   CDialogBox {
       id: rename
       transientParent: window
       type: CDialogBox.Generic
       title: qsTr("Rename")
       text: qsTr("The new name:")
       buttons: [{button: CStandardButton.Ok, text: qsTr("Rename"), enabled: name.text !== ""}, CStandardButton.Cancel]
       CTextField { id: name; Layout.fillWidth: true }  // import QtQuick.Layouts
       onAboutToOpen: name.text = document.name
       onFinished: button => { if (button === CStandardButton.Ok) document.rename(name.text) }
   }
   ```

   The keyboard starts in the first field, or in `firstItem`. When the part says the text itself, `isTextVisible: false` hides the text, and Ctrl+C still copies it.
7. **Place and size**: centered on the main window at every opening; on the screen when that window is hidden or minimized. It is `boxWidth` wide (440 at 100%), wider when its buttons need that, and as high as its contents, also when they change. The user can't resize it.
8. **A button that Enter must never press**, such as one that deletes for good, is made by the program itself: it presses only with a click or the space bar, and Enter goes to Cancel.

   ```qml
   buttons: [CStandardButton.Cancel]
   ownAtRight: CButton { text: qsTr("Delete"); takesEnter: false; onClicked: box.finish(CStandardButton.Discard) }
   ```

   `ownAtLeft`, `ownAtRight`, `defaultItem` and `enterNeedsButton` are the same as in [the dialog window](dialog-window.md#a-window-with-fields). `finish(button)` closes the box with that answer.
9. **Spacing** at 100%: 12 around, 18 beside the icon, 6 between the parts and between the buttons, 24 above the buttons.
10. `text` is plain text: a file name with `<` is shown as it is. `textFormat: Text.StyledText` is for words of the program itself in bold.
11. `transientParent` is the window it belongs to. Set it always: the box stands on top of that window and closes with it. A box written inside a window has that window by itself.
12. Its close button in the title bar is there, minimize and maximize are not, as far as [the desktop](dialog-window.md#the-buttons-of-the-title-bar) allows.

It blocks the windows behind it with [our own modal](window-blocker.md), never with `modality`. While `isClosable` is `false`, for example while something is being installed, Esc and the close button do nothing.

When the user logs out or shuts down, the box closes and `finished(CStandardButton.Cancel)` comes, also in a box without Cancel: let no other answer than the one you mean do something that can't be undone.

On Windows and with touch nothing is different. Not tried on a phone yet.
