// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono Quick library, shared by every Chrono program.
// Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU Affero General Public License version 3 as
// published by the Free Software Foundation.
//
// This program is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero
// General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.
import QtQuick

// --- Version ------------------------------------------------------------
// CImportExport.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// The one import and the one export of a program, from its File menu and from its windows: the user picks a file, the program looks what
// is in it, and the user ticks what comes in; or the user ticks what goes out, into one file. The program makes one, in its main window.
Item {
    id: exchange
    // The parts of a file.
    enum Part { Settings, UiTheme, EditorThemes, Shortcuts, UserLanguages }
    // The windows of the program that write and read their part; a program without one leaves it out.
    property var preferences: null
    property var shortcuts: null
    // The folder with shortcut files that come with the program: the import from the window Keyboard Shortcuts opens it as long as no other
    // folder was used there. An export never proposes it.
    property string shortcutFilesFolder
    // What an import asks before the shortcuts of a file come in: function(answer), where answer gets true or false.
    property var askBeforeShortcuts: null
    signal imported(var parts)
    visible: false

    readonly property string folderKey: "settings-window/last-used-folder"
    readonly property string shortcutsFolderKey: "shortcuts-window/last-used-folder"
    property var over: null
    // The part of the window that asks: it waits there for Apply. -1 from a menu: everything is ticked and counts at once.
    property int own: -1
    property var waiting: []
    property bool hasOwn: false
    property var file: ({})
    readonly property bool keepsOwnFolder: own === CImportExport.Shortcuts && shortcutFilesFolder !== ""

    // "own" is the part of the window that asks, over which the windows open; without it, from a menu.
    function importFiles(over, own) {
        exchange.over = over
        exchange.own = own ?? -1
        hasOwn = false
        const kept = CFiles.kept(shortcutsFolderKey, "")
        openWindow.folder = !keepsOwnFolder ? CFiles.lastFolder(folderKey)
                            : CFiles.isFolder(kept) ? kept : CFiles.isFolder(shortcutFilesFolder) ? shortcutFilesFolder : CFiles.lastFolder(folderKey)
        openWindow.ask()
    }
    function nextFile() {
        if (waiting.length === 0)
            return
        const path = waiting[0]
        waiting = waiting.slice(1)
        file = files.look(path, preferences !== null, shortcuts !== null)
        if (file.problem !== undefined) {
            tell(CDialogBox.Critical, qsTr("Import"), file.problem, nextFile)
        } else if (file.nothing !== undefined) {
            tell(CDialogBox.Information, qsTr("Import"), file.nothing, nextFile)
        } else if (own >= 0 && own !== CImportExport.Shortcuts && file.parts.length === 1 && file.parts[0].part === own && file.unusable === "") {
            // Only what this window is about: nothing to choose. Shortcuts always show the dialog: they replace keys in use.
            take([own], nextFile)
        } else {
            importWindow.title = qsTr("Import") + " - " + CFiles.nameOf(path)
            importWindow.sentence = qsTr("%1 You can import these parts:").arg(file.made)
            importWindow.below = file.unusable
            importWindow.parts = file.parts.map(each => ({part: each.part, name: each.name, isTicked: own < 0 || own === each.part}))
            // From a menu everything counts at once, so what comes in can be looked at first. A window shows its own part before Apply anyway.
            importWindow.themes = own < 0 ? file.themes : []
            importWindow.open()
        }
    }
    // What counts at once is saved with everything else in its window, so unsaved changes there are settled first.
    function take(parts, then) {
        const atOnce = part => parts.includes(part) && part !== own
        const settle = (window, needs, next) => needs && window && window.visible ? window.settleChanges(next) : next()
        settle(preferences, atOnce(CImportExport.Settings) || atOnce(CImportExport.UiTheme), () =>
            settle(shortcuts, atOnce(CImportExport.Shortcuts), () => {
                if (parts.includes(CImportExport.Shortcuts) && askBeforeShortcuts)
                    askBeforeShortcuts(goes => { if (goes) takeAll(parts, then) })
                else
                    takeAll(parts, then)
            }))
    }
    function takeAll(parts, then) {
        const failed = []
        let notes = []
        const activates = own < 0 && importWindow.isActivating
        const order = [CImportExport.UiTheme, CImportExport.EditorThemes, CImportExport.Settings, CImportExport.Shortcuts]
        // The themes come first: the settings choose among them, and have the last word about the one in use, unless the user activates the
        // themes. What waits for Apply comes on top of what counts at once.
        for (const waits of [false, true]) {
            for (const part of order) {
                if (!parts.includes(part) || (part === own) !== waits)
                    continue
                if (part === CImportExport.UiTheme) {
                    const problem = files.takeTheme(waits, own >= 0 || CProgram.theme === CProgram.Custom)
                    if (problem !== "")
                        failed.push(problem)
                } else if (part === CImportExport.EditorThemes) {
                    const answer = files.takeOwn(part)
                    notes = notes.concat(answer.notes)
                    failed.push(...answer.failed)
                } else {
                    notes = notes.concat(takeValues(part, waits, failed))
                }
            }
        }
        if (activates) {
            if (parts.includes(CImportExport.UiTheme) && CProgram.hasCustomTheme) {
                CProgram.theme = CProgram.Custom
                CProgram.save()
            }
            failed.push(...files.activateOwn())
        }
        // Last: they can bring colors for the theme that is in use then.
        if (parts.includes(CImportExport.UserLanguages)) {
            const answer = files.takeOwn(CImportExport.UserLanguages)
            notes = notes.concat(answer.notes)
            failed.push(...answer.failed)
        }
        if (parts.includes(own))
            hasOwn = true
        if (failed.length > 0)
            notes.unshift(qsTr("Not imported:") + "\n" + failed.join("\n"))
        imported(parts)
        if (notes.length > 0)
            tell(failed.length > 0 ? CDialogBox.Critical : CDialogBox.Information, qsTr("Import"), notes.join("\n\n"), then)
        else
            then()
    }
    function takeValues(part, waits, failed) {
        const window = part === CImportExport.Settings ? preferences : shortcuts
        const given = files.valuesIn(part)
        const before = window.values()
        window.use(given.values)
        let notes = given.notes.concat(window.importNotes())
        const skipped = given.skipped + files.countMissing(given.values, window.values()) - (window.importNoteSettings ?? 0)
        if (skipped > 0)
            notes.push(part === CImportExport.Settings ? qsTr("%n setting(s) in the file can't be used here and are skipped.", "", skipped)
                                                       : qsTr("%n shortcut(s) in the file can't be used here and are skipped.", "", skipped))
        if (waits)
            return notes
        window.save(false)
        const problem = files.settingsProblem(part)
        if (problem === "")
            return notes
        // The disk is full, for example.
        window.use(before)
        window.save(false)
        failed.push(problem)
        return []
    }

    function exportFile(over, own) {
        exchange.over = over
        exchange.own = own ?? -1
        const offered = files.collect(preferences ? preferences.values() : {}, shortcuts ? shortcuts.values() : {}).parts
        if (exchange.own >= 0 && offered.length === 1 && offered[0].part === exchange.own) {
            save([exchange.own])
            return
        }
        exportWindow.parts = offered.map(each => ({part: each.part, name: each.name, isTicked: exchange.own < 0 || exchange.own === each.part}))
        exportWindow.open()
    }
    property var exportNotes: []
    function save(parts) {
        exportNotes = files.choose(parts).concat(parts.includes(CImportExport.Settings) ? preferences.exportNotes() : [])
        const last = CFiles.lastFolder(folderKey)
        saveWindow.folder = shortcutFilesFolder !== "" && last === shortcutFilesFolder ? CFiles.documents() : last
        saveWindow.fileName = files.proposedName()
        existing.merges = false
        saveWindow.ask()
    }
    function tell(type, title, text, then) {
        message.type = type
        message.title = title
        message.text = text
        message.then = then ?? null
        message.open()
    }

    CExchange { id: files }
    CFileDialog {
        id: openWindow
        transientParent: exchange.over
        mode: CFileDialog.OpenSeveral
        title: qsTr("Import from...")
        placeKey: "settings-window/import-place"
        nameFilters: [qsTr("Settings, themes and shortcuts (*.json *.jsonc *.xml)"), qsTr("All files (*)")]
        onChosen: paths => {
            CFiles.keepFolder(exchange.keepsOwnFolder ? exchange.shortcutsFolderKey : exchange.folderKey, CFiles.above(paths[0]))
            exchange.waiting = paths
            exchange.nextFile()
        }
    }
    CPartsDialog {
        id: importWindow
        transientParent: exchange.over
        action: qsTr("Import")
        isPreviewing: CFiles.kept("settings-window/import-preview", false).toString() === "true"
        onPreviewAsked: parts => files.preview(parts)
        onFinished: button => {
            files.preview([])
            if (themes.length > 0)
                CFiles.keep("settings-window/import-preview", isPreviewing)
            if (button === CStandardButton.Ok)
                exchange.take(chosen, exchange.nextFile)
            else
                exchange.waiting = []
        }
    }
    CPartsDialog {
        id: exportWindow
        transientParent: exchange.over
        title: qsTr("Export")
        sentence: qsTr("Choose what you want to export:")
        action: qsTr("Export...")
        onFinished: button => { if (button === CStandardButton.Ok) exchange.save(chosen) }
    }
    CFileDialog {
        id: saveWindow
        transientParent: exchange.over
        mode: CFileDialog.Save
        title: qsTr("Export to...")
        placeKey: "settings-window/export-place"
        nameFilters: [qsTr("Export files (*.json)"), qsTr("All files (*)")]
        defaultSuffix: "json"
        overwriteQuestion: (path, answer) => {
            const there = files.present(path)
            existing.answer = answer
            existing.text = there.text
            existing.canMerge = there.canMerge
            existing.open()
        }
        onChosen: paths => {
            CFiles.keepFolder(exchange.folderKey, CFiles.above(paths[0]))
            const reason = files.write(paths[0], existing.merges)
            if (reason !== "")
                exchange.tell(CDialogBox.Critical, qsTr("Export"), qsTr("The file can't be written.\n\n%1: %2").arg(CFiles.shown(paths[0])).arg(reason))
            else if (exchange.exportNotes.length > 0)
                exchange.tell(CDialogBox.Information, qsTr("Export"), exchange.exportNotes.join("\n\n"))
        }
    }
    CDialogBox {
        id: existing
        property var answer: null
        property bool canMerge: false
        property bool merges: false
        readonly property string overwriteWord: qsTr("Overwrite")
        readonly property string mergeWord: qsTr("Merge")
        readonly property string renameWord: qsTr("Rename")
        transientParent: saveWindow
        type: CDialogBox.Generic
        title: qsTr("Export")
        boxWidth: 460
        buttons: canMerge ? [overwriteWord, mergeWord, renameWord, CStandardButton.Cancel] : [overwriteWord, renameWord, CStandardButton.Cancel]
        defaultButton: canMerge ? mergeWord : renameWord
        onFinished: button => {
            merges = button === mergeWord
            answer(button === overwriteWord || button === mergeWord ? "replace" : button === renameWord ? "stay" : "leave")
        }
    }
    CDialogBox {
        id: message
        property var then: null
        transientParent: exchange.over
        onFinished: {
            const next = then
            then = null
            if (next)
                next()
        }
    }
}
