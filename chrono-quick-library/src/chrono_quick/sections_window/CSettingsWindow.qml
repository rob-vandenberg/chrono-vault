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
import QtQuick.Layouts

// --- Version ------------------------------------------------------------
// CSettingsWindow.qml 0.0.29

// --- Version history ----------------------------------------------------
// v0.0.29: OK, Apply and Cancel are a little narrower where that keeps the buttons in one row
// v0.0.11: The buttons fit in the smallest window in every language
// v0.0.4: Enter is OK
// v0.0.2: Initial release

// A window with settings: sections of the program, and the buttons Restore Defaults, OK, Apply and Cancel with their rules. Every change
// takes effect at once; OK and Apply save, Cancel puts back what was not saved, after asking when there is something. Import and Export,
// below the sections, are those of the whole program (CImportExport). A program makes one of its two kinds: CPreferencesWindow or
// CShortcutsWindow.
CSectionsWindow {
    id: window
    // Enter is OK, except where a field or a button uses it itself.
    defaultItem: ok
    // Settings without a page, which go along with those of the pages: objects as "settings" of CSettingsSection.
    property var parts: []
    // The import and export of the program; without it the buttons stay away.
    property CImportExport importExport: null
    // CImportExport.Settings or CImportExport.Shortcuts.
    property int filePart: 0
    property string closeQuestion: qsTr("Save the changes?")
    property string importTip
    property string exportTip
    // Whatever page is open, Restore Defaults asks this one: for a window whose pages are restored together.
    property CSettingsSection restorer: null
    readonly property CSettingsSection restoring: restorer ? restorer : shownSection as CSettingsSection
    property alias restoreDefaultsButton: restore
    property alias okButton: ok
    property alias applyButton: apply
    property alias cancelButton: cancel

    function all() { return parts.concat(sections.filter(each => each instanceof CSettingsSection)) }
    readonly property bool hasChanges: {
        for (const each of parts)
            if (each.hasChanges)
                return true
        for (const each of sections)
            if (each.hasChanges === true)
                return true
        return false
    }
    // "tells": says it when the settings can't be written.
    function save(tells = true) {
        for (const each of all())
            each.save()
        const file = CProgram.settingsNotWritten()
        if (file !== "") {
            notWritten.file = file
            if (tells)
                notWritten.open()
        }
        return !hasChanges && file === ""
    }
    function revert() {
        // The pages first: one can still use what a part takes away, such as a theme.
        for (const each of all().reverse())
            each.revert()
    }
    function accept() {
        // A field still being typed in counts.
        ok.forceActiveFocus()
        if (save())
            finish(CStandardButton.Ok)
    }
    // Asks what to do with unsaved changes, does it, and goes on with "then"; with "otherwise" when the user wants to go on as it was.
    property var next: null
    property var otherwise: null
    function settleChanges(then, otherwise) {
        if (!hasChanges) {
            then()
            return
        }
        next = then
        window.otherwise = otherwise ?? null
        unsaved.open()
    }
    // Esc, Cancel and the title bar.
    function pressEscape() { settleChanges(() => finish(CStandardButton.Cancel)) }
    function closeWithoutAsking() { finish(null) }
    // Everything in use, saved or not, by its name.
    function values() {
        const values = {}
        for (const each of all()) {
            if (each.isExported !== false)
                Object.assign(values, each.values())
        }
        return values
    }
    function use(given) {
        for (const each of all())
            each.use(given)
    }
    function exportNotes() { return notes("exportNote") }
    function importNotes() { return notes("importNote") }
    function notes(which) { return all().map(each => each[which] ? each[which]() : "").filter(note => note !== "") }

    listButtons: [
        CButton {
            visible: window.importExport !== null
            text: qsTr("Import...")
            Layout.fillWidth: true
            onClicked: window.importExport.importFiles(window, window.filePart)
            CToolTip { visible: parent.hovered && text !== ""; text: window.importTip }
        },
        CButton {
            visible: window.importExport !== null
            text: qsTr("Export...")
            Layout.fillWidth: true
            onClicked: window.importExport.exportFile(window, window.filePart)
            CToolTip { visible: parent.hovered && text !== ""; text: window.exportTip }
        }
    ]
    pageButtons: [
        CButton {
            id: restore
            text: qsTr("Restore Defaults")
            enabled: window.restoring !== null && window.restoring.canRestoreDefaults
            onClicked: restoreQuestion.open()
        }
    ]
    // Equally wide, unless the row has no room for that in the smallest window: then each is as wide as its own words, and 88 at least. Where
    // that is too much as well, those with room around their words give up to 8 of it, if that keeps the row in one.
    readonly property real answersWidth: {
        // The same on every page: a program shows buttons of its own on some of them, in place of Restore Defaults.
        const others = Array.from(pageButtons).filter(each => each !== restore && each.implicitWidth > 0).map(each => CScale.whole(each.implicitWidth))
        const pages = Math.max(pageButtonsWidth, restore.implicitWidth, others.reduce((all, each) => all + Math.ceil(each) + 6 * CScale.factor, -6 * CScale.factor))
        const least = 88 * CScale.factor
        const same = Math.max(least, ok.implicitWidth, apply.implicitWidth, cancel.implicitWidth)
        // The distances in the row: 18 twice and 6 twice
        const room = leastWidth * CScale.factor - 2 * edge - leastList - (2 * 18 + 2 * 6) * CScale.factor
        // 16 to spare
        if (3 * same <= room - pages - 16 * CScale.factor)
            return same
        const own = [ok, apply, cancel].map(ownWidth)
        const needs = width => own.reduce((all, each) => all + Math.ceil(CScale.whole(Math.max(width, each))), 0)
        for (let width = least; width >= 80 * CScale.factor; --width) {
            if (needs(width) <= room - pages)
                return width
        }
        return least
    }
    function ownWidth(button) { return button.implicitContentWidth + button.leftPadding + button.rightPadding }
    rightButtons: [
        CButton {
            id: ok
            text: CStandardButton.words(CStandardButton.Ok)
            icon.source: CIcons.source("ok", window.CStyle.colours.isDark)
            icon.color: "transparent"
            Layout.preferredWidth: CScale.whole(Math.max(window.answersWidth, window.ownWidth(ok)))
            onClicked: window.accept()
        },
        CButton {
            id: apply
            text: CStandardButton.words(CStandardButton.Apply)
            enabled: window.hasChanges
            Layout.preferredWidth: CScale.whole(Math.max(window.answersWidth, window.ownWidth(apply)))
            onClicked: window.save()
        },
        CButton {
            id: cancel
            text: CStandardButton.words(CStandardButton.Cancel)
            icon.source: CIcons.source("cancel", window.CStyle.colours.isDark)
            icon.color: "transparent"
            Layout.preferredWidth: CScale.whole(Math.max(window.answersWidth, window.ownWidth(cancel)))
            onClicked: window.pressEscape()
        }
    ]
    CDialogBox {
        id: restoreQuestion
        transientParent: window
        type: CDialogBox.Generic
        title: window.restoring && window.restoring.restoreDefaultsTitle !== "" ? window.restoring.restoreDefaultsTitle : qsTr("Restore defaults")
        text: window.restoring && window.restoring.restoreDefaultsText !== "" ? window.restoring.restoreDefaultsText
                                                                               : qsTr("Restore the default values on this page?")
        leftButtons: [qsTr("Restore Defaults")]
        buttons: [CStandardButton.Cancel]
        defaultButton: CStandardButton.Cancel
        onFinished: button => { if (button === leftButtons[0]) window.restoring.restoreDefaults() }
    }
    CDialogBox {
        id: notWritten
        property string file
        transientParent: window
        type: CDialogBox.Critical
        title: window.title
        text: qsTr("The settings can't be saved in the file %1. They stay in use until the program ends.").arg(file)
    }
    CDialogBox {
        id: unsaved
        transientParent: window
        type: CDialogBox.Confirmation
        title: qsTr("Unsaved changes")
        text: window.closeQuestion
        leftButtons: [{text: qsTr("Discard"), icon: "delete"}]
        buttons: [{text: qsTr("Save"), icon: "ok"}, CStandardButton.Cancel]
        defaultButton: CStandardButton.Cancel
        onFinished: button => {
            const then = window.next
            const otherwise = window.otherwise
            window.next = null
            window.otherwise = null
            if (button === leftButtons[0].text) {
                window.revert()
                then()
            } else if (button === buttons[0].text && window.save()) {
                then()
            } else if (otherwise) {
                otherwise()
            }
        }
    }
}
