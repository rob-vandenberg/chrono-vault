# The Preferences window

`CPreferencesWindow` (`src/chrono_quick/sections_window/CPreferencesWindow.qml`) is the window Preferences of a program: a [window with sections](sections-window.md) whose pages are `CSettingsSection`s, with Restore Defaults, Import, Export, OK, Apply and Cancel. What it shares with the Keyboard Shortcuts window is in `CSettingsWindow`, on which both are built.

```qml
CPreferencesWindow {
    id: preferences
    transientParent: window
    importExport: exchange
    CGeneralSection {}
    CSettingsSection {
        title: qsTr("Editor")
        settings: EditorSettings                 // the program's own object, see below
        CGroupBox {
            title: qsTr("Lines")
            Layout.fillWidth: true
            CTickBox { text: qsTr("Show line &numbers"); checked: EditorSettings.showsNumbers; onToggled: EditorSettings.showsNumbers = checked }
        }
    }
    CRegionalFormatsSection { groups: [CFormats.Date, CFormats.Time] }
}
```

`preferences.open()` shows it.

## The rules

1. **Every change is in use at once**, in the whole program. OK and Apply keep it. Cancel, Esc and the title bar put back what was not kept, after a question: save the changes, discard them, or stay.
2. **Restore Defaults** asks first, and restores the page that is open. It counts as a change: OK keeps it, Cancel puts it back.
3. When the settings can't be written, the window says which file.
4. A page keeps nothing itself: its settings do.

## A page of the program's own

`settings` is an object with these six things. `CProgram`, `CFormats` and `CShortcuts` have them; for a page of the program's own they are in a C++ class, or in a `QtObject`:

| Name | What it does |
|---|---|
| `hasChanges` | A property: something is in use that isn't kept |
| `save()` | Keeps what is in use |
| `revert()` | Puts back what was kept last, and in use |
| `restoreDefaults()` | Puts the defaults in use, without keeping them |
| `values()` | What is in use, by the names in the settings, for an export: `{"editor/numbers": true}` |
| `use(values)` | Puts values of that kind in use, those of an import too; a name it doesn't know, or a wrong value, it leaves alone |

```cpp
class EditorSettings : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(bool showsNumbers READ showsNumbers WRITE setShowsNumbers NOTIFY changed)
    Q_PROPERTY(bool hasChanges READ hasChanges NOTIFY changed)
public:
    bool showsNumbers() const { return m_inUse; }
    void setShowsNumbers(bool shows) { m_inUse = shows; emit changed(); }
    bool hasChanges() const { return m_inUse != m_kept; }
    Q_INVOKABLE void save() { chrono_quick::programSettings()->setValue(key, m_inUse); m_kept = m_inUse; emit changed(); }
    Q_INVOKABLE void revert() { setShowsNumbers(m_kept); }
    Q_INVOKABLE void restoreDefaults() { setShowsNumbers(true); }
    Q_INVOKABLE QVariantMap values() const { return {{key, m_inUse}}; }
    Q_INVOKABLE void use(const QVariantMap& values) { setShowsNumbers(values.value(key, m_inUse).toBool()); }
signals:
    void changed();
private:
    static inline const QString key = QStringLiteral("editor/numbers");
    bool m_kept = chrono_quick::programSettings()->value(key, true).toBool();   // chrono_quick/program/program_settings.h
    bool m_inUse = m_kept;
};
```

1. **What `values()` can hold** is what JSON can: a tick, a number, a text, a list, and a map of those, also a list of maps (`[{"name": "Pictures", "colour": "#3daee9", "endings": ["png", "jpg"], "isShown": true}]`). `use()` gets them back so, a list as a `QVariantList`. Give a color as text (`colour.name()`, with see-through `name(QColor::HexArgb)`), a time as ISO text and bytes as base64, and read them back from it. A `QSize` or another type of Qt is lost.
2. A page can also write these functions itself, in place of `settings`: `property bool hasChanges`, `function save()` and so on.
3. A page without a setting to restore has `canRestoreDefaults: false`. `restoreDefaultsTitle` and `restoreDefaultsText` are another question before Restore Defaults, for a page where more goes than its settings.
4. A page that doesn't go into an export has `isExported: false`. `exportNote()` and `importNote()` give a sentence the user must read then.
5. Settings that stand on no page but must be kept, put back and exported too, such as a sidebar that is open or not: the same kind of object in `parts` of the window.
6. Groups are `CGroupBox`es with `Layout.fillWidth: true`.
7. **A page that isn't about settings**, such as a list of accounts or tags that changes the program's data at once: a plain `CSection`, or a `CSettingsSection` with `canRestoreDefaults: false` and no `settings`. Restore Defaults is disabled while it is open, OK, Cancel and Export have nothing to do with it. What it changes can't be taken back with Cancel: let it ask before it deletes.

## The page General

`CGeneralSection` shows Language, User-interface theme, User-interface scaling, Font scaling, Check for updates and Factory reset, each only when the program has it (`hasLanguages` and `hasUpdater` in [`ProgramFacts`](../README.md#what-a-program-must-provide)). It works with `CProgram`: a program gives it nothing.

1. **Groups of the program** are written inside it, and stand above Factory reset:

   ```qml
   CGeneralSection {
       CGroupBox { title: qsTr("Start"); Layout.fillWidth: true; CTickBox { text: qsTr("Open the last file") } }
   }
   ```

   Their settings are not those of the page: hand them to the window in `parts`.
2. **The themes** stand in two columns: Light, Dark and Follow the system; High-contrast light, High-contrast dark and Custom, with Import Theme... beside it. Custom is disabled until there are colors for it.
3. **Font scaling** is a slider from −4 to +8 points for all text of the program ([font scaling](look-and-scaling.md#font-scaling)). A program that doesn't want it writes `CGeneralSection { hasFontScaling: false }`: then the group isn't there, and the program can still set `CProgram.fontScaling` itself.
4. **Factory reset** warns with `factoryResetText`, and offers an export first. Then it deletes every setting of the program and the file of the theme Custom, and asks for a [restart](restart.md). `CProgram.settingsDeleted` comes in between: a program that keeps more than its settings, such as a list of last files elsewhere, deletes it there. Say in `factoryResetText` what goes and what
   stays. A program with unsaved work asks about it in `mayReset: function(go)`, and calls `go()` when the reset may go on. `hasFactoryReset: false` leaves the group away.

## The page Regional Formats

[Regional formats](regional-formats.md).

## More of the window

1. `settleChanges(then, otherwise)` asks what to do with changes, and calls `then` when they are kept or put back, `otherwise` when the user wants to go on. A program that ends itself uses it. A main window that is closed asks it by itself.
2. `importExport` gives it the buttons Import and Export ([import and export](import-and-export.md)); without it they stay away.
3. Buttons of the program's own come after the window's: `pageButtons: [CButton { ... }]` puts them right of Restore Defaults, `listButtons` beside Import and Export, `rightButtons` after Cancel. One for a single page has `visible: preferences.shownSection === thatPage`.
4. `preferences.open(); preferences.open_(tags)` shows it on the page with the id `tags`.
5. Its place is kept under `preferences-window`. A program that kept it under another name sets `placeKey` to that.

On a phone: see [the sections window](sections-window.md). On Windows it is the same.
