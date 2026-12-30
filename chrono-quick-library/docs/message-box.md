# The message box

There is one kind of box in this library: [`CDialogBox`](dialog-box.md). A program that has a message box of its own, `QMessageBox`, or `CMessageBox` of the Chrono C++ library, uses it for all of them.

| In the program now | Here |
|---|---|
| `information()`, `warning()`, `critical()` | A `CDialogBox` with `type: CDialogBox.Information`, `CDialogBox.Warning` or `CDialogBox.Critical` |
| `question()` with Yes and No | `type: CDialogBox.Confirmation; buttons: [CStandardButton.Yes, CStandardButton.No]` |
| A tick box, such as "Don't ask again" | A `CTickBox` inside the `CDialogBox` |
| Detailed text | A `CTextArea` with `readOnly: true` inside it |
| The answer in the next line of the code | `onFinished: button => ...` |

One box can serve all messages of a window:

```qml
CDialogBox {
    id: message
    transientParent: window
    function tell(type, title, text) {
        message.type = type
        message.title = title
        message.text = text
        open()
    }
}
```

```qml
message.tell(CDialogBox.Warning, qsTr("Save"), qsTr("The file can't be saved."))
```

A box that is open already takes the new words: when two messages can come at once, use two boxes, or wait for `finished`.

A message from C++ goes to QML as a signal of the program's own class; the window that has the box shows it. On Windows and with touch nothing is different.
