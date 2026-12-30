# Drag and drop

## Taking what is dropped

`CDropArea` (`src/chrono_quick/drag_and_drop/c_drop_area.h`) is an area on which files and other things can be dropped:

```qml
CDropArea {
    anchors.fill: parent
    onOver: (x, y, urls, formats) => { isTaking = urls.length > 0 && !document.isBusy }
    onTaken: (x, y, urls, text) => urls.forEach(url => window.openFile(CFiles.path(url)))
}
```

1. `over` comes on every move. The program sets `isTaking` in it: `false` shows the forbidden sign. `urls` are the files, `formats` the names of everything there is.
2. `taken` comes when it was dropped and `isTaking` was true.
3. `containsDrag` is true while something is over it, for a frame that shows where it goes.
4. `data(format)` gives what is dragged in a format of the program's own, in `over` and in `taken`.
5. A file name whose bytes are no UTF-8 can't be a text in Qt without a loss, also not in the windows for files. A program that takes such files reads the bytes itself: `data("text/uri-list")` gives them as the sender wrote them.
6. It says "copied" to the sender, never "moved", so a file manager deletes nothing.
7. It doesn't take the mouse from what stands under it, so it can lie over a whole window.
8. A window that is blocked refuses everything by itself ([window blocker](window-blocker.md)).

## Dragging something of the program itself

Something of the program, such as a tab, is dragged to another instance. The drag alone doesn't tell a refusal from a drop on the desktop. So the receiver also tells the sender over a local connection, whose name travels with the drag (`drop_answer.h`). The program that drags, in C++:

```cpp
#include "chrono_quick/drag_and_drop/drop_answer.h"

chrono_quick::CDropSender sender;
sender.attach(drag);  // the drag has its data already
drag->exec(Qt::MoveAction | Qt::CopyAction | chrono_quick::CDropSender::refusal, Qt::MoveAction);
switch (sender.result()) {
case chrono_quick::CDropSender::Result::Taken: break;    // only now it leaves
case chrono_quick::CDropSender::Result::Refused: break;  // it stays
case chrono_quick::CDropSender::Result::Nobody: break;   // the desktop, or a window of another program, whatever that did with it
}
```

What `exec()` reports says nothing: Wayland passes on no link action, so there a refusal comes back as a copy, and a program of someone else can report a copy as well. Only a window of our own programs refuses, and says so over the connection. Everything else is nobody.

`CDropArea` answers such a drag by itself. An item in C++ with drag events of its own answers so, whatever its reason to say no:

```cpp
void MyItem::dragEnterEvent(QDragEnterEvent* event) { chrono_quick::drop_answer::noticed(event->mimeData()); event->acceptProposedAction(); }
void MyItem::dragLeaveEvent(QDragLeaveEvent*) { chrono_quick::drop_answer::left(); }
void MyItem::dropEvent(QDropEvent* event)
{
    if (!mayTake(event)) {
        chrono_quick::drop_answer::refuse(event);  // in dragEnterEvent and dragMoveEvent too
        return;
    }
    event->setDropAction(Qt::MoveAction);
    event->accept();
    chrono_quick::drop_answer::take(event, [this] { keepIt(); });  // runs once the sender knows it
}
```

`keepIt()` never runs when the sender gave up waiting: so what is dragged is never lost, and never in two places. The connection is the same as in the Chrono C++ library.

## Tested before every push of a change here

Tests that send events to a window can't show what a system passes on between two programs. So a change in `drop_answer` or `CWindowBlocker` is pushed only after a drag with a real mouse between two running programs, on X11 and on Wayland, on closed test screens: onto a window that takes it; onto one that refuses it, blocked and by itself; onto the desktop; and onto a window of another program that ignores
it, that takes text, that copies everything and that moves everything. The last five are all "nobody".

On a phone programs drop nothing on each other this way; not tried there. On Windows a drop from a real file manager was not tried yet.
