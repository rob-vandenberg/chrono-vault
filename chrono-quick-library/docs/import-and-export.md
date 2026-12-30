# Import and export

One import and one export for every Chrono program (`src/chrono_quick/import_export/`). The user picks a file of any kind, the program looks what is in it, and the user ticks what comes in; or the user ticks what goes out, and it goes into one file. The files are the same as those of the Chrono C++ library.

## What a program gives

One `CImportExport` for all its windows and for its File menu:

```qml
CImportExport { id: exchange; preferences: preferences; shortcuts: shortcuts }

CPreferencesWindow { id: preferences; importExport: exchange; ... }
CShortcutsWindow { id: shortcuts; importExport: exchange; ... }

CMenuItem { text: qsTr("&Import..."); onTriggered: exchange.importFiles(window) }
CMenuItem { text: qsTr("&Export..."); onTriggered: exchange.exportFile(window) }
```

That is all for a program with settings, a UI theme and keyboard shortcuts: they come from the two windows, also while these are closed. A program without one of the windows leaves its line out.

1. `imported(parts)` comes after an import, with the numbers of the parts (`CImportExport.Settings`, `UiTheme`, `EditorThemes`, `Shortcuts`, `UserLanguages`).
2. `askBeforeShortcuts: function(answer)` lets a program ask something before the shortcuts of a file come in; it calls `answer(true)` or `answer(false)`.
3. `shortcutFilesFolder` is a folder with files of shortcuts that come with the program, for example those of another program: export files with only its shortcuts. Import in Keyboard Shortcuts opens it the first time, and later the folder last used there. An export never proposes it.

## What the user sees

The window where the files to import are chosen is called "Import from...", the one for saving an export "Export to...".

1. **Import.** The title bar names the file. The first line says what the file is, with a tick box below it for each part: Settings, User-interface theme, Editor themes, Keyboard shortcuts, User Defined Languages. A part shows only when the file holds it, this program has it, and it is meant for this program: settings, shortcuts and languages of the user are only for the program that made them, a UI theme
   is for every program, editor themes are for a program that has them. A line says what can't be used here. When nothing fits, only that message comes. Of several files, each has its own turn; Cancel ends the import.
2. **What is ticked at first.** From a menu everything. From a window only the part of that window; it waits there for Apply, and every other part that the user ticks counts at once. When a file holds only the part of that window, the box is skipped, except for the shortcuts: they replace keys in use, so it always shows. An import from a menu settles unsaved changes in a settings window first.
3. **Preview**, a tick box below the next one, from a menu only and when the file holds a theme this program can use. While it is ticked, all windows show the ticked themes. Nothing is kept before Import: Cancel, Esc and closing the box bring back what was there. The program remembers the choice.
4. **Activate theme after import**, below the parts, from a menu only, ticked each time. With it the imported themes are in use after Import. Without it they are only added: the UI theme becomes the colors of Custom, which show only when Custom is in use already.
5. **Export.** The same boxes, for the parts there are, then the window for saving with a name such as "Chrono Example 2026-12-25.json". When the file exists, a window says what it holds and what is exported: Overwrite, Merge, Rename or Cancel. Merge replaces the same parts and adds the others; everything else in the file stays, also that of other programs. Merge is there only for a file of a
   Chrono program that can be read, and is then what Enter does. Rename goes back to the window for saving. The old file stays whole when the new one can't be written.
6. **Import Theme...** on the page General takes a UI theme file or a theme for VS Code, shows its colors at once and chooses Custom; Apply keeps them, Cancel brings the former theme back.

## From a window of the program's own

`importFiles(window, part)` and `exportFile(window, part)` with a part are for a button in a window that is about that part alone, such as a theme editor: `importFiles(themeEditor, CImportExport.EditorThemes)`. The parts are `Settings`, `UiTheme`, `EditorThemes`, `Shortcuts` and `UserLanguages`. When the file holds only that part, it is taken without a box; when it holds more, only that part is ticked. Themes aren't activated then, and there is no
preview. `imported(parts)` tells the window that something came in. The windows Preferences and Keyboard Shortcuts call it so by themselves.

## The file

A JSON file; a program never reads or writes it itself. What a page of the program's own can put in it stands at [the Preferences window](preferences-window.md#a-page-of-the-programs-own). The settings, the shortcuts and the languages of the user stand under the name of their program (`name` in `ProgramFacts`: never change it), so one file can hold several programs; the UI theme is shared; the editor themes stand by their names. Files of every older version are read too. What a later version adds stays in the file when something is merged into it. A file larger than
100 MB is refused.

## A program with editor themes, languages of the user, or files of other programs

It derives from `CProgramParts` (`c_program_parts.h`, which says what each function does) and hands it over once, before the first window:

```cpp
#include "chrono_quick/import_export/c_exchange.h"

class MyParts : public chrono_quick::CProgramParts
{
public:
    bool has(chrono_quick::FilePart part) const override;
    QStringList exportTo(chrono_quick::ExportFile& file, chrono_quick::FilePart part) override;
    QStringList take(chrono_quick::FilePart part, const chrono_quick::CFoundFile& file, QStringList& failed) override;
};

chrono_quick::CExchange::setParts(std::make_unique<MyParts>());
```

The other functions, as they are written in the class:

```cpp
void update(chrono_quick::ExportFile& file) const override;
void leaveOutDamaged(chrono_quick::ExportFile& file) const override;
std::optional<chrono_quick::CFoundFile> findOther(const QString& path, const QByteArray& content) const override;
QJsonObject editorThemeOf(const chrono_quick::VsCodeTheme& theme) const override;
bool canPreview(chrono_quick::FilePart part) const override;
void preview(const chrono_quick::CFoundFile& file, const QList<chrono_quick::FilePart>& parts) override;
void activate(QStringList& failed) override;
```

It holds only what the windows don't have: `FilePart::EditorThemes` and `FilePart::UserLanguages`. Settings, UI theme and shortcuts are the library's. The first three functions must be there; the others do nothing unless the program writes them.

| Function | What it does |
|---|---|
| `has(part)` | Whether the program has this part |
| `exportTo(file, part)` | Puts everything there is of the part in the file: `file.setEditorThemes(themes)`, `file.setUserLanguages(program, languages)`. Without anything in it the part isn't offered. Gives back what the user has to know, as sentences |
| `take(part, file, failed)` | Takes the part over from `file.content`: `editorThemes()`, `userLanguages(program)`. Gives back what the user has to know. What could not be done it adds to `failed`, and leaves it as it was |
| `activate(failed)` | Puts the themes in use that `take()` just took over, when the user wants that |
| `canPreview(part)`, `preview(file, parts)` | Shows these parts in all windows without keeping anything. A part that was shown and isn't among `parts` is as it was again; an empty list ends the preview |
| `update(file)` | Puts what an older version of the program wrote where it is now |
| `leaveOutDamaged(file)` | Takes away the parts that can't be used because they are damaged |
| `findOther(path, content)` | Recognizes a file of another program, and gives a `CFoundFile` for it (below) |
| `editorThemeOf(theme)` | The editor theme in a theme for VS Code, as a file of a Chrono program has it |

1. **The order**: the preview ends; then come the UI theme, the editor themes, the settings (which choose among the themes) and the shortcuts; then `activate()`, when the user wants the themes in use; the languages last, because they can bring colors for the theme that is in use then. `take()` comes once for each part that the user ticked, and isn't told which others there are, which window asked, or whether the themes will be activated: it only takes over. What has to follow from that belongs in `activate()`, or in `imported(parts)`, which has all parts.
2. **`CFoundFile`** has a `kind` (`OtherTheme`, `OtherShortcuts` or `OtherLanguages` for a file of another program), `content` (an `ExportFile` with what this program can use of it), `program` (the name of the other program: the box says "This is a theme for ..."), and `shortcuts`: a function that gives the shortcuts for this program as a `CImportedSettings`, called when they are used, because it depends on the
   shortcuts in use then.
3. **Asking something during an import**: `askBeforeShortcuts` is the one place for a question, before the shortcuts come in. It comes after the user ticked the shortcuts, and before the function `shortcuts` of the `CFoundFile` is called, so its answer can change what that function gives. It isn't told which file it is about: `findOther()` ran for that file just before, so the program notes there what it found. A question about names that exist already, or a chance to say no before the themes come in, isn't there: `take()` decides by itself, for example with another name, and says so in its sentences. A program that must ask tells the owner ([rule 5](../README.md#rules-of-the-library)).

## Themes for VS Code

`src/chrono_quick/vs_code_themes/` reads them: `vs_code_theme::in(path)`, with the themes they include; `VsCodeColours` gives every color that VS Code would show, also those that a theme leaves out; `vs_code_ui_colours::from(theme)` makes the color table of the windows. `CProgramParts::editorThemeOf()` makes an editor theme of one.

On a phone the windows for files are those of the system. Not tried there yet. On Windows it is the same as on Linux.
