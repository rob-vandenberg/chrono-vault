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
// CShortcutsWindow.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// The window Keyboard Shortcuts of a program: a page for each part that the program divides its commands into. It opens on the page that
// was open last.
CSettingsWindow {
    id: window
    title: qsTr("%1 - Keyboard Shortcuts").arg(CProgram.name)
    placeKey: "shortcuts-window/place"
    filePart: 3
    closeQuestion: qsTr("Save the changes you made in Keyboard Shortcuts?")
    importTip: qsTr("Import keyboard shortcuts")
    exportTip: qsTr("Export all keyboard shortcuts to a file")
    readonly property string pageKey: "shortcuts-window/page"
    readonly property var shownPage: shownSection ? shownSection.page : null
    // While a search finds nothing the page of before it stays the last.
    property string lastPage: CFiles.kept(pageKey, "")
    onShownPageChanged: if (shownPage && visible) lastPage = nameOf(shownPage)
    // Names the page, whatever the language; a later version with other commands still knows it.
    function nameOf(page) { return page.isOwn ? "own" : page.ids[0] ?? "" }
    onFinished: CFiles.keep(pageKey, lastPage)
    onAboutToOpen: {
        const index = sections.findIndex(section => section.page.isOwn ? lastPage === "own" : section.page.ids.includes(lastPage))
        if (index >= 0)
            currentSection = index
    }
    Component { id: one; CKeyboardShortcutsSection {} }
    property int count: 0
    function makePages() {
        const pages = CShortcuts.pages
        if (pages.length === count) {
            pages.forEach((page, index) => { if (JSON.stringify(page) !== JSON.stringify(sections[index].page)) sections[index].page = page })
            return
        }
        const before = Array.from(sections)
        count = pages.length
        sections = pages.map(page => one.createObject(window.contentItem, {page: page}))
        for (const each of before)
            each.destroy()
    }
    Connections { target: CShortcuts; function onChanged() { window.makePages() } }
    Component.onCompleted: makePages()
}
