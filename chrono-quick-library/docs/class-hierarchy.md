# Class hierarchy

Every class and QML type of the library, by what it is built on: an indented one inherits from the one above it. One that is added, renamed or removed changes this page in the same version. The names in C++ are in the namespace `chrono_quick`; the QML types are in the module `Chrono.Quick`. Those marked `*` are parts that the others are made of, not for a program.

## Windows (QML)

```
Window (Qt Quick)
├── CWindow                             a main window; remembers its place and size
└── CDialog                             what every window over another one shares: buttons, Esc and Enter, blocking, place
    ├── CDialogBox                      a box that tells or asks something
    │   └── CPartsDialog *              a tick box for each part to import or export
    ├── CDialogWindow                   a window that can be resized, beside the main window or blocking it
    │   ├── CAboutBox                   the About box
    │   └── CSectionsWindow             a window with sections at the left, and a search
    │       └── CSettingsWindow         what the two below share: OK, Apply, Cancel, unsaved changes, Import and Export
    │           ├── CPreferencesWindow  Preferences
    │           └── CShortcutsWindow    Keyboard Shortcuts
    ├── CFileDialog                     open, save, choose a folder
    └── CColourPicker                   choose a color
FileDialog, FolderDialog (Qt Quick Dialogs)
└── CPhoneFileWindow *, CPhoneFolderWindow *   the phone's own windows
```

## Pages of a window with sections (QML)

```
FocusScope
└── CSection                            a page
    └── CSettingsSection                a page with settings: hasChanges, save(), revert(), restoreDefaults()
        ├── CGeneralSection             General, with Check for updates
        ├── CRegionalFormatsSection     Regional Formats
        └── CKeyboardShortcutsSection   the shortcuts
```

## Controls (QML)

Each is made on the type of `QtQuick.Templates` that is named, which has the behavior and no look.

```
AbstractButton
├── Button          CButton, CIconButton
├── CheckBox        CTickBox
├── RadioButton     CRadioButton
├── Switch          CSwitch
├── TabButton       CTabButton
├── ItemDelegate    CListRow
├── MenuItem        CMenuItem
└── MenuBarItem     CMenuBarItem
Control
├── CTable                              a table with a header
├── CTree                               a tree
├── ComboBox        CDropDown
├── SpinBox         CNumberField
├── Slider          CSlider
├── ScrollBar       CScrollBar
├── ProgressBar     CProgressBar
├── BusyIndicator   CBusyIndicator
├── MenuBar         CMenuBar
├── MenuSeparator   CMenuSeparator
├── SplitView       CSplitView
├── TabBar          CTabBar
├── Pane            CTextArea
│                   CTextField
│                   └── CSearchField    a field to search, with a cross that empties it
├── ScrollView      CScrollView
└── GroupBox        CGroupBox
Popup
├── ToolTip         CToolTip
└── Menu            CMenu
                    └── CTextMenu       the menu of a field: Cut, Copy, Paste and what goes with them
Image               CIcon               an icon of the library or the program
Item
├── CText                               a text
├── CIconText                           an icon with a text beside it
│   └── CLabel                          the name of a field, with a letter for Alt
├── CPreviewPanel                       a list with its preview panel
├── CKeyQuestion                        asks for a new key
├── CImportExport                       the one import and export of a program
├── CUpdateSteps                        the boxes of the update
├── CArrow *                            the arrow of a dropdown or a submenu
└── CColourPatch *, CColourGrid *, CColourFrame *   parts of the color picker
ColumnLayout        CExactColumn        a column that is at every scale as large as at 100%, enlarged
RowLayout           CExactRow           a row that is so too
│                   └── CDialogButtons *   the buttons of a dialog
└── CScaleSlider                        the slider of the UI scaling and of the font scaling
Rectangle           CButtonPanel *, CFieldPanel *, CPopupPanel *, CTickMark *, CSplitHandle *
QtObject            CPreviewSwitch      whether a preview panel is open
```

## Objects for QML (C++)

```
QObject
├── CProgram                singleton: what the program is, and its language, theme, scaling and updater
├── CScale                  singleton: the UI scaling and the font scaling
├── CIcons                  singleton: the icons
├── CMnemonics              singleton: the letters after "&"
├── CWindowTools            singleton: the room on a screen, the width of a text, the flags of a dialog
├── CClipboard              singleton: the clipboard
├── CStandardButton         singleton: the usual buttons, with their words and icons
├── CFiles                  singleton: paths, folders, small choices that are kept
├── CShortcuts              singleton: the keys of the program's commands
├── CFormats                singleton: dates, times and numbers in the user's formats
├── CColourTools            singleton: calculations for the color picker
├── CColours                the colors of a table, by the names of their roles
├── CUpdater                check, download, install, restart
├── CExchange               reads and writes the files of Import and Export
├── CWindowPlace            a window's size and place, kept
├── CWindowBlocker          singleton: our own modal: which windows are blocked
├── CWindowKeys             runs keys from everywhere in one window, pairs too
├── CWebReader              reads pages and files from the web, with Qt's network or as a browser
├── CWebTransfer            one request of it, while it runs
├── CPageSearch *           singleton: finds texts on the pages
├── CKeyCatcher             catches the key that the user presses for a command
├── CRowKeeper *            keeps the chosen rows of a list that gets new rows
└── CScreenColourPicking *  Pick Screen Color
QQuickAttachedPropertyPropagator
└── CStyle                  CStyle.colours: the colors of the window an item is in
QQuickItem
└── CDropArea               takes what is dropped on it
QAbstractListModel
└── CFolderModel *          the files of a folder
```

## C++ only

```
Stand-alone
├── CShortcutProgram                    what a program tells Keyboard Shortcuts
│   └── CCommandKeys                    the same for a program with a plain list of commands
├── CProgramParts                       what a program tells Import and Export
├── CSettingsPart                       settings that are saved, put back, exported and imported as one
├── CKeyboardLayout *                   which key of the keyboard in use gives a sign with Shift
├── CRegionalFormats                    formats for C++
├── ColourTable                         a theme's base colors and the roles made from them
├── CCustomUiTheme                      the colors of the theme Custom, and their file
├── CProgramRestart                     starts the program again
├── CPassingSettings                    settings that are only in memory
├── ExportFile                          the file of Import and Export
├── VsCodeColours                       every color VS Code shows with a theme
├── WebBrowserLibrary *                 the functions of curl-impersonate, loaded so that nobody else sees its names
├── WebReceiver *                       takes an answer from the web in, in memory or in a file
├── WebNameLookup *                     asks for the name of a website without anybody having to wait
├── WebEngine *                         one method of CWebReader, in a thread of its own
│   ├── WebQtEngine *                   Qt's own network
│   └── WebBrowserEngine *              curl-impersonate
└── QtArguments                         the arguments for Qt, on Linux with -nograb
QObject
├── CDropSender                         what became of something that was dragged away
└── ProgramScaleNotifier                tells that the scaling changed
QEvent
└── CKeyPairEvent *

Functions only (namespaces)
├── drop_answer                         the receiver's side of a drop
├── CUpdateCheck                        which release to offer; with Release, ReleaseFile and Offer
├── CSettingsFile                       the settings as a part of a file of Export
├── CWeb                                the methods and the problems of CWebReader, in QML too
├── WebCertificates *, WebProfiles *    the certificates of the system; the browsers
├── import_sentences *                  the sentences of the import
├── vs_code_theme, vs_code_ui_colours, vs_code_table *   themes for VS Code
└── functions of chrono_quick           loadUiTheme(), contrast(), canBeFileName(), programScaleFactor() and others, in the headers of their folders

Plain data (struct, enum)
├── ProgramFacts                        what a program tells CProgram
├── BaseColour, ColourRole, ApplicationColour, UiThemeEntry, TextOnBackgrounds
├── CImportedSettings, CFoundFile       what an import read
├── VsCodeTheme, VsCodeTokenRow
├── WebRequest, WebAnswer               what CWebReader is asked, and what came; in QML webAnswer
├── HsvColour, DesktopPlace
└── RoleRow *, BaseRow *                rows of the table for VS Code themes
```

The folder of each group is under `src/chrono_quick/`; its page in `docs/` describes it. The classes of the UI Theme Editor, a program of its own, are on [its page](ui-theme-editor.md).
