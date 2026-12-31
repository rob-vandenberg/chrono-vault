# Keyboard shortcuts and key pairs

A program names its commands once. The user changes their keys in the window Keyboard Shortcuts, the menus show them, and every key goes to one command only.

## The commands

In `main()`, after `CProgram::start()` and before the first window:

```cpp
#include "chrono_quick/sections_window/c_command_keys.h"
#include "chrono_quick/sections_window/c_shortcuts.h"

QList<chrono_quick::CShortcutProgram::Action> commands()
{
    return {{"save", QCoreApplication::translate("Commands", "File"), QCoreApplication::translate("Commands", "Save")},
            {"comment", QCoreApplication::translate("Commands", "Edit"), QCoreApplication::translate("Commands", "Comment Lines")}};
}

chrono_quick::CCommandKeys keys(commands, {{"save", {"Ctrl+S"}}, {"comment", {"Ctrl+K, Ctrl+C"}}}, &settings);
chrono_quick::CShortcuts::setProgram(&keys);
```

1. A command has an **id**, which is never shown and never changes, because the settings and exports hold it; the **heading** it stands under (one level: "Right-click menu: Tools" is a heading as any other); its **name**, in the words of the menu. The function gives them in the language that is in use, so it is called again after a change of language.
2. The second argument has the first keys, more than one if you want; a command that isn't in it has none. "Ctrl+K, Ctrl+C" is a pair: two keys in a row.
3. `CCommandKeys` keeps a command under `shortcuts/<id>`, only where its keys differ from the first ones. So a later version can give a command another first key, and it reaches every user who didn't change it.
4. **A sign in a first key is written without Shift**, whatever a keyboard needs for it: `"+"`, `"?"`, `"Ctrl+*"`, never `"Ctrl+Shift+*"`, which Qt never runs. Shift stands with letters and with keys such as F5: `"Ctrl+Shift+S"`. **A key the user types** with Shift and a sign is kept by the key without Shift, on the keyboard in use: Ctrl+Shift+8 on a US one. Both ways to write a press, `Ctrl++` and `Ctrl+Shift+=`, count as the same key. A kept or imported key such as Ctrl+Shift+* names what is typed: the key in use for it is worked out on the keyboard there is, and the settings keep the words. So another keyboard layout never changes what is kept, and a key that can't be used on it is there again on the other one.
5. `keys` lives until after the last window.

## In the windows

```qml
component Command: T.Action {                     // import QtQuick.Templates as T
    property string commandId
    readonly property var keys: { CShortcuts.revision; return CShortcuts.keys(commandId) }
    property string shownKeys: { CShortcuts.revision; return CShortcuts.shown(commandId) }
}
Command { id: saveAction; commandId: "save"; text: qsTr("&Save"); enabled: document.isChanged; onTriggered: document.save() }
Shortcut { sequences: saveAction.keys; enabled: saveAction.enabled; onActivated: saveAction.trigger() }

CMenuItem { action: saveAction }

CShortcutsWindow { id: shortcuts; transientParent: window; importExport: exchange }
```

1. Reading `CShortcuts.revision` in a binding makes it follow a change of a key.
2. `CShortcuts.keys(id)` are all keys, for the `Shortcut`; `CShortcuts.shown(id)` the first one, as the user reads it, for a menu or a tooltip.
3. Don't give the action a `shortcut` itself: then two things have the key, and Qt runs neither.
4. **A shortcut comes before a list.** `CTable`, `CTree` and a `ListView` use the arrows, Page Up, Page Down, Home, End, Enter, letters and, where more rows can be chosen, Ctrl+A. A `Shortcut` with such a key runs, and the list doesn't get it. Where both have a use for the key, switch the shortcut off while the list has the keyboard:
   `Shortcut { sequences: nextAction.keys; enabled: !files.activeFocus; onActivated: nextAction.trigger() }`. A text field that is typed in gets its letters and arrows first by itself.
5. A `Shortcut` works in its own window. For one that works in every window: `context: Qt.ApplicationShortcut`. One that works behind a dialog: [window blocker](window-blocker.md).

## What the user sees

1. `CShortcutsWindow` is a [settings window](preferences-window.md) with a list of the commands under their headings, their keys, and for each one a button to add a key and to remove one. The window of its own is the rule. `CKeyboardShortcutsSection {}` puts the list on a page of the Preferences window instead; its keys then go into an export as settings, without a part Keyboard shortcuts, and `CImportExport` gets no `shortcuts`. Where larger text leaves the names too little room beside the keys, the keys stand below the names, so no name breaks inside a word.
2. A key that is in use already is taken from the other command only after a question. A key that is the first of a pair is in the way of a single key, and the other way round.
3. **Keys that can't be chosen**: those that windows and fields need themselves, such as Esc, Enter, Tab, the space bar, the arrows, Delete, Backspace, a letter without Ctrl or Alt, F4 alone (Ctrl+F4 can be chosen), and what a field does with Ctrl (Ctrl+C, Ctrl+V, Ctrl+Z, ...). A program that needs one of them derives from `CCommandKeys` and answers itself:

   ```cpp
   bool isReserved(const QString& id, const QKeySequence& key) const override;
   ```

   and calls `load(settings)` at the end of its constructor, because the settings were read before its answer counted. A key that the user kept and that can't be chosen is left out when the settings are read; the other keys of that command stay. Its shortcut must then stand aside while a field has the keyboard.
4. The digits and signs of the number pad are keys of their own, never the same as those of the main row. They are written with "Num+": `"Num++"`, `"Num+-"`, `"Ctrl+Num+0"`. A command for both has both: `{"larger", {"Ctrl++", "Ctrl+Num++"}}`.

## A program with other needs

`CShortcutProgram` (`c_shortcut_program.h`) is the class behind it; `CCommandKeys` is a ready one for a program with one list. A program derives from it when it has:

1. several pages: `Action::subSection` is the page a command stands on;
2. commands the user makes: `ownSubSection()`, `editOwn()`, `removeOwn()`, `ownActions()`, `setOwnActions()`;
3. commands that may share a key, because only one of the two can be meant: `mayShareKey()`; or keys that are the same although written differently: `isSameKey()`;
4. keys that are kept in another way: `keys()`, `defaultKeys()`, `setKeys()`, `saveKeys()`, and `write()` and `load()` for export and import.

A program whose views each have keys of their own, for example:

```cpp
#include "chrono_quick/sections_window/c_shortcut_program.h"

class ViewKeys : public chrono_quick::CShortcutProgram
{
public:
    QList<Action> actions() const override
    {
        return {{.id = "text/find", .group = tr("Search"), .name = tr("Find"), .subSection = tr("Text view")},
                {.id = "hex/find", .group = tr("Search"), .name = tr("Find"), .subSection = tr("Hex view")}};
    }
    QList<QKeySequence> keys(const QString& id) const override { return m_keys.value(id, defaultKeys(id)); }
    QList<QKeySequence> defaultKeys(const QString& id) const override { return {QKeySequence("Ctrl+F")}; }
    void setKeys(const Keys& keys) override { m_keys.insert(keys); }          // in use at once; what isn't named keeps its keys
    void saveKeys() override { /* writes m_keys to the settings */ }
    bool mayShareKey(const QString& a, const QString& b) const override { return a.section('/', 0, 0) != b.section('/', 0, 0); }
    void write(QSettings& settings) const override { /* all keys, for an export */ }
    void load(const QSettings& settings) override { /* puts those of an import in use; what isn't there is the default */ }
private:
    static QString tr(const char* words) { return QCoreApplication::translate("ViewKeys", words); }
    Keys m_keys;                                                              // QHash<QString, QList<QKeySequence>>, by id
};
```

An `id` stands once in the whole program, so the same command of two views has two. An `Action` also has `isHidden`: on no page, but its key is in use. The other functions have an answer already; the header says what each one is for.

**Commands that the user makes**, such as texts of their own: `ownSubSection()` gives the page its buttons, and `editOwn()` opens a window of the program. It can't wait for the answer, so it keeps `done` and calls it when that window has closed, with `true` when something changed:

```cpp
void editOwn(const QString& id, const std::function<void(bool)>& done) override   // an empty id: a new one
{
    m_done = done;
    emit m_window->asked(id);              // m_window: a QObject of the program that its QML knows
}
void answered(bool isChanged) { if (m_done) std::exchange(m_done, nullptr)(isChanged); }
void removeOwn(const QString& id) override;                    // the question before it is the program's
QVariant ownActions() const override;                          // all of them, to put back at Cancel
void setOwnActions(const QVariant& actions) override;
QVariant defaultOwnActions() const override;                   // for Restore Defaults
bool hasOwnKeys(const QString& id) const override;             // true for these: there is no default key
```

In QML the signal opens a `CDialogWindow` with `transientParent: shortcuts` (the `CShortcutsWindow`), and its `onFinished` leads to `answered()`.

When something other than the window changes keys or commands, call `CShortcuts::instance()->tellChanged()`.

`unknown(keys)` comes when the second key made no pair, `end()` stops the waiting, and `isWaiting` tells whether it waits. In C++ `CWindowKeys` also has `isPair()`, `firstOf()`, `isNumberPadKey()`, `pressed()`, `isKey()`, `isSamePress()`, `corrected()` and `isReserved()`: whether a window with sections, its fields or typing need the key.

## Asking for a key in a window of the program's own

1. `CKeyQuestion { id: question; over: textsWindow }` asks for one key: `question.ask(id)` lets the user press it and settles what is in its way, and `given(id)` comes after it. It works on the one `CShortcutProgram` that was handed in, and the key is in use at once. For a new command the program makes the command first, then asks.
2. **Whether a key is free**, without a question: `CShortcuts.obstacle(id, "Ctrl+J")` gives `kind` (`CShortcuts.None` when it is free), `text`, the sentence for the user, and `canBeTaken`. An empty `id` stands for a command that isn't there yet; reserved keys are looked at only for a command that is there, in C++ `CWindowKeys::isReserved(key)` tells it for any. `CShortcuts.owners(id, key)` gives the `name` and `key` of those that have it.
3. **A key as the user reads it**: `CShortcuts.text("Ctrl+K, Ctrl+C")`.
4. A window that keeps its changes until OK has a question of its own: a `CDialogBox` with a `CKeyCatcher { window: box; isCatching: box.visible; onEntered: ...; onEscaped: ... }` in it, whose `keys` is what was pressed, and the three functions above. The program looks at its own changes itself.

## What an export holds

`write(settings)` fills an empty `QSettings`, and what stands in it goes into the part Keyboard shortcuts of the file, each key of the `QSettings` as a name; `load(settings)` gets it back. So a program with a format of its own keeps it, and reads its older files: a value can be a map or a list.

```cpp
void write(QSettings& settings) const override
{
    settings.setValue("Shortcuts", keysByName);      // QVariantMap: {"File/Save": ["Ctrl+S"]}
    settings.setValue("Custom texts", texts);        // QVariantList of QVariantMap
}
void load(const QSettings& settings) override
{
    const QVariantMap keysByName = settings.value("Shortcuts").toMap();
    // A list of texts comes back as a QVariantList: toStringList() reads both.
}
```

What `values()` of `CCommandKeys` writes is `shortcuts/<id>` for each command.

## A key that is held

A `Shortcut` runs again and again while its key is held; `autoRepeat: false` lets it run once. An item that must tell the first press from the repeats, for smaller steps for example, takes the key itself. In QML `Keys.onPressed: event => ...` has `event.isAutoRepeat`. In C++ this says whether a key belongs to a command:

```cpp
#include "chrono_quick/sections_window/c_shortcuts.h"
#include "chrono_quick/sections_window/c_window_keys.h"

bool isKeyOf(const QString& id, const QKeyEvent& press)
{
    const QKeySequence pressed(chrono_quick::CWindowKeys::pressed(press));
    const QStringList keys = chrono_quick::CShortcuts::instance()->keys(id);
    return std::any_of(keys.begin(), keys.end(), [&](const QString& key) {
        return chrono_quick::CWindowKeys::isSamePress(QKeySequence::fromString(key, QKeySequence::PortableText), pressed);
    });
}
```

Such a command gets no `Shortcut`, or that one runs first.

## CWindowKeys

`Shortcut` is enough for most programs, pairs too. `CWindowKeys` runs keys from everywhere in one window, also from a field that uses the key itself, and says that it waits for the second key:

```qml
CWindowKeys {
    window: editorWindow
    keys: [{keys: "Ctrl+K, Ctrl+C", run: () => editor.comment()}, {keys: "PgDown", run: () => pages.next(), isPage: true}]
    isFieldFirst: true                              // a field that uses the key gets it first
    onWaiting: first => status.text = qsTr("Waiting for the second key")
    onEnded: status.text = ""
}
```

After the first key it waits, without a limit, and the next key goes to nothing else; Esc, a click or another window ends it. Before a pair runs, the item with the keyboard gets a `CKeyPairEvent`, and may take the keys for its own use.

With touch there are no shortcuts; a program must have every command in a menu too. Its tests pass on Windows ([Windows](../README.md#windows)).
