# CWindowBlocker: a window that blocks the others

`CWindowBlocker` (`src/chrono_quick/dialog/c_window_blocker.h`): our own modal, without Qt's. Qt's modality and the desktop keep a drag away from a blocked window, so the program that drags never learns that it is refused. With ours the windows behind get everything, and the library decides.

1. While a window that blocks is open, the other windows of the program get no keyboard, no mouse and no touch, and no shortcut of theirs works. A click there brings the window in front back to the front. They go on repainting, and their timers run. A dialog opened from a dialog blocks everything behind it.
2. A blocked window can be moved by its title bar. Closing it is refused. A drop on it is refused.
3. When it closes, the window that had the keyboard before gets it back.
4. It stands above its own program, never above another.

[`CDialogBox`](dialog-box.md), and [`CDialogWindow`](dialog-window.md) with `isBlocking: true`, do this by themselves. Never set `modality` or `modal`. For a `Window` of your own that must block:

```qml
function open() { CWindowBlocker.begin(tool); tool.show() }   // it ends when the window hides or closes
```

5. `CWindowBlocker.current` is the window that waits for an answer now, or null. A program looks at it before it opens something by itself, such as a message from the network.
6. **One shortcut that goes on working** behind a dialog, such as that of Quit:

   ```qml
   Shortcut {
       property bool worksBehind: true
       sequences: quitAction.keys
       onActivated: CWindowBlocker.close(window)
   }
   ```

   Switch it off while the Keyboard Shortcuts window is open, where the user types keys to choose them.
7. **A program that closes a window by itself** while another may stand in front of it calls `CWindowBlocker.close(window)`: the window's own `close()` can count as the user's, which is refused for a blocked window. `CWindowBlocker.closeFrom(window)` closes the dialogs that block it, the last first, and gives `false` when one stays; windows that don't block stay open ([closed by the program](dialog-window.md#closed-by-the-program)). `Qt.quit()` closes the dialogs by itself.
8. When the user logs out or shuts down (`CWindowBlocker.isSessionEnding()`), no close is refused: every dialog closes with Cancel, and the main window gets its `closing`, so that the program can store what is being typed.
9. **Asking at log out.** The desktop waits while the signal `commitDataRequest` of `QGuiApplication` is answered, so a program can ask about unsaved work there, and stop the log out. This is the one place where C++ waits for the answer of a dialog:

   ```cpp
   int answerOf(QObject* question)   // a CDialogBox
   {
       QEventLoop loop;
       QObject::connect(question, SIGNAL(finished(QVariant)), &loop, SLOT(quit()));
       QMetaObject::invokeMethod(question, "open");
       loop.exec();
       return question->property("clickedButton").toInt();
   }

   QObject::connect(qApp, &QGuiApplication::commitDataRequest, qApp, [=](QSessionManager& manager) {
       if (!manager.allowsInteraction() || !document->isChanged())
           return document->storeForNextStart();
       if (answerOf(question) == CStandardButton::Cancel)
           manager.cancel();
       else
           manager.release();
   }, Qt::DirectConnection);
   ```

   Waiting this way works; a real log out was not tried with this library yet. Closing the box in its title bar counts as Cancel. Everywhere else what comes after the answer stands in `onFinished`.
10. The signals `closeRefused(window)` and `dropRefused(window, mimeData)` tell what was refused.

The answer to a drop has its own page: [drag and drop](drag-and-drop.md).

On a phone there is one window at a time, so there is nothing to click behind it. Its tests pass on Windows ([Windows](../README.md#windows)). On a phone it has not been tried yet.
