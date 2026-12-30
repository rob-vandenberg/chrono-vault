# The About box

`CAboutBox` (`src/chrono_quick/about_box/CAboutBox.qml`): the program's icon, name and version, the copyright, the link to its repository, the license in a field of its own, Check for Update and Close.

```qml
CAboutBox { id: about; transientParent: window }

CMenuItem { text: qsTr("&About"); onTriggered: about.open() }
```

1. **All it shows comes from `ProgramFacts`** ([README](../README.md#what-a-program-must-provide)): `icon`, `name`, `version`, `firstReleaseYear`, `repository` and `licenseFile`. The copyright has the name of the owner of the Chrono programs and that year.
2. An empty `repository` leaves out the link line and Check for Update. `checksForUpdate: false` leaves out the button alone.
3. **Check for Update** shows its answer beside it: up to date, GitHub can't be reached, or not installed from a package. A menu item that opens the box and checks at once is `about.open(); CProgram.updater.checkNow()`: the answer shows in the box in the same way. An update that is found is shown by [`CUpdateSteps`](updates.md), which the main window has.
4. It is a [dialog window](dialog-window.md) that blocks the rest of the program: the first time 640 by 480 at 100%, its smallest size, centered on the main window; after that where and as large as the user left it, also after a restart, under `about-window`.
5. It has no place for more: a program that wants to show something else, such as its libraries, does that in a window of its own.

On Windows and with touch nothing is different. Not tried on a phone yet.
