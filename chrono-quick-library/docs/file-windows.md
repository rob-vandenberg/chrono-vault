# The windows for files and folders

`CFileDialog` (`src/chrono_quick/files/CFileDialog.qml`): the library's own windows to open files, to save a file and to choose a folder. They look and work the same in every program and on every desktop, scale with the program, and block it with [our own modal](window-blocker.md). On a phone the phone's own window comes.

```qml
CFileDialog {
    id: opening
    transientParent: window
    mode: CFileDialog.OpenSeveral                 // or Open, Save, Folder
    nameFilters: [qsTr("Images (*.png *.jpg)"), qsTr("All files (*)")]
    onAboutToOpen: folder = CFiles.lastFolder("images")
    onChosen: paths => {
        CFiles.keepFolder("images", shownFolder)
        paths.forEach(path => window.openFile(path))
    }
}

CMenuItem { text: qsTr("&Open..."); onTriggered: opening.ask() }
```

1. **`ask()`** shows it, never `open()`. `chosen(paths)` gives a list of full paths, also with one file. After Cancel nothing comes but `finished`. The window itself never reads or writes a file.
2. **Save**: `fileName` is the name it proposes, `defaultSuffix` is added to a name without an extension (`"txt"`, without the dot). A file that is there already is asked about before `chosen` comes. `overwriteQuestion: function(path, answer)` asks in a way of the program's own, and calls `answer` with `"replace"`, `"stay"` or `"leave"`. A name that Linux or Windows can't have is refused with a
   message, on every system.
3. **Folder**: gives the folder that is chosen, or the one that is open.
4. **What the user can do**: the places at the left are the home folder, the user's folders and the drives. A name, more names between double quotes, a full path, `~` and `..` can be typed. Backspace and Alt+Up go a folder up, Alt+Left and Alt+Right back and forward, F5 reads the folder again, Ctrl+H shows hidden files, Ctrl+L goes to the name. New Folder makes one. A click on a header sorts.
5. **The last folder**: `folder` is where it opens, the user's documents without it. `CFiles.lastFolder(key)` and `CFiles.keepFolder(key, folder)` remember one in the settings under a name of the program's choosing.
6. `actionText` is another word on the button. Items in `extra` stand between the list and the name, for example a `CDropDown` with encodings. `filter` is the number of the name filter in use, the first one at each `ask()`. To start with another, set it right after: `saving.ask(); saving.filter = 2`; `onFilterChanged` tells that the user chose another. The name that is being typed can't be read or changed from outside: a program that needs that tells the owner. `highlighted` is the path of the row that is chosen, for a preview there.
7. Its place and size are kept under `file-window`, for all of them together; `placeKey` gives one its own.

**`CFiles`** (`c_files.h`) helps QML with paths: `path(url)` and `url(path)`, `nameOf(path)`, `above(path)`, `exists(path)`, `isFolder(path)`, `shown(path)` as the system writes it, `isGoodName(name)` for a name that every system can have, `documents()`, `home()`; and `kept(key, otherwise)` and `keep(key, value)` for a small choice in the settings.

**`canBeFileName(name)`** (`chrono_quick/dialog/file_name.h`) is the C++ function for a name on this system only.

Not in it: files on the network that only a file manager can open, and the print window. On Windows the drives are among the places, the names Windows refuses are refused, and a name with a dot in front is no hidden file.
