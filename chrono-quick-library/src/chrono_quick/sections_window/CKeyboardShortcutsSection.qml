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
// CKeyboardShortcutsSection.qml 0.0.27

// --- Version history ----------------------------------------------------
// v0.0.27: The keys stand below their names where larger text leaves the names no room beside them
// v0.0.25: The button for a command of the user stands below the rows, no longer over them
// v0.0.14: Its rows grow with larger text
// v0.0.10: The names of the keys follow the language
// v0.0.2: Initial release

// A page with commands and their keys: a button to remove each key and one to add a key. No key ever becomes ambiguous. "page" is one of
// CShortcuts.pages; without it every command stands in one list.
CSettingsSection {
    id: section
    property var page: ({title: qsTr("Keyboard shortcuts"), ids: [], isOwn: false, otherNames: []})
    readonly property bool isOwn: page.isOwn === true
    title: page.title
    alsoFoundBy: page.otherNames ?? []
    settings: CShortcuts
    canRestoreDefaults: CShortcuts.canRestoreDefaults
    restoreDefaultsTitle: qsTr("Restore Keyboard shortcuts")
    restoreDefaultsText: qsTr("This resets ALL keyboard shortcuts to their defaults, not just those on the current page.")
    // Read again when the actions change, not when only a key does: the rows keep the keyboard.
    property var groups: []
    property string known
    function look() {
        const now = CShortcuts.groups(page)
        const text = JSON.stringify(now)
        if (text === known)
            return
        known = text
        groups = now
    }
    onPageChanged: look()
    Connections { target: CShortcuts; function onChanged() { section.look() } }
    Component.onCompleted: look()

    // The keys stand under one another in the whole list.
    CText { id: sample; visible: false; readonly property bool isLeftOutOfSearch: true }
    readonly property real keysWidth: {
        CShortcuts.revision
        const widthOf = text => CWindowTools.widthOf(text, sample.font)
        let most = 0
        for (const group of groups) {
            for (const action of group.actions) {
                const keys = CShortcuts.keys(action.id)
                for (const key of keys)
                    most = Math.max(most, widthOf(CShortcuts.text(key)))
                if (keys.length === 0)
                    most = Math.max(most, widthOf(noKey))
            }
        }
        return Math.ceil((most + 1) * CScale.factor)
    }
    readonly property string noKey: qsTr("no key")
    readonly property real side: Math.round((24 + CScale.moreLine) * CScale.factor)

    // What the names need when they break between words only; a command of the user has a button that doesn't break, and one before it.
    readonly property real namesWidth: {
        const names = []
        for (const group of groups) {
            for (const action of group.actions)
                names.push(action.name)
        }
        if (!isOwn)
            return Math.ceil(CWindowTools.widthOfWords(names, sample.font) * CScale.factor)
        const widest = names.reduce((most, name) => Math.max(most, CWindowTools.widthOf(name, sample.font)), 0)
        return Math.ceil(side + (18 + widest + 10) * CScale.factor) + 4
    }
    // Inside a frame, as if the page always had its scroll bar: that comes and goes with the height of the rows.
    readonly property real rowWidth: width - 2 * (1 + Math.round(12 * CScale.factor)) - 18 * CScale.factor
    // Where larger text leaves the names too little room beside the keys, the keys stand below them.
    readonly property bool isStacked: rowWidth > 0 && rowWidth - keysWidth - 2 * side - (18 + 24 + 18 - 12) * CScale.factor < namesWidth

    CKeyQuestion { id: question; over: section.window }
    component KeyButton: CButton {
        readonly property bool isLeftOutOfSearch: true
        padding: 0
        implicitWidth: section.side
        implicitHeight: section.side
        Layout.preferredWidth: section.side
        Layout.preferredHeight: section.side
    }
    // The name of a command, or what changes and removes one of the user.
    component Name: CExactRow {
        id: name
        required property var action
        gap: 18 * CScale.factor
        Layout.fillWidth: true
        Layout.alignment: Qt.AlignTop
        KeyButton {
            visible: section.isOwn
            icon.source: CIcons.source("delete", section.CStyle.colours.isDark)
            icon.color: "transparent"
            Layout.alignment: Qt.AlignTop
            Accessible.name: CShortcuts.ownTexts.remove ?? ""
            CToolTip { visible: parent.hovered; text: CShortcuts.ownTexts.remove ?? "" }
            onClicked: CShortcuts.removeOwn(name.action.id)
        }
        CText {
            visible: !section.isOwn
            text: name.action.name
            textFormat: Text.PlainText
            wrapMode: Text.Wrap
            topPadding: section.isStacked ? 0 : (section.side - (17 + CScale.lineChange) * CScale.factor) / 2
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignTop
        }
        CButton {
            visible: section.isOwn
            text: CMnemonics.escaped(name.action.name)
            flat: true
            Layout.alignment: Qt.AlignTop
            CToolTip { visible: parent.hovered; text: CShortcuts.ownTexts.change ?? "" }
            onClicked: CShortcuts.editOwn(name.action.id)
        }
        Item { visible: section.isOwn; implicitHeight: 1; Layout.fillWidth: true }
    }
    component Rows: CExactColumn {
        id: rows
        property var actions: []
        // Keys below their name stand nearer to it than to the next name.
        gap: (section.isStacked ? 18 : 6) * CScale.factor
        Layout.fillWidth: true
        Repeater {
            model: rows.actions
            CExactColumn {
                id: command
                required property var modelData
                readonly property var keys: { CShortcuts.revision; return CShortcuts.keys(modelData.id) }
                gap: 6 * CScale.factor
                Layout.fillWidth: true
                Loader {
                    active: section.isStacked
                    visible: active
                    Layout.fillWidth: true
                    sourceComponent: Component { Name { action: command.modelData } }
                }
                CExactRow {
                    gap: 18 * CScale.factor
                    Layout.fillWidth: true
                    Name { visible: !section.isStacked; action: command.modelData }
                    CExactColumn {
                        gap: 6 * CScale.factor
                        Layout.fillWidth: section.isStacked
                        Layout.alignment: Qt.AlignTop
                        CText {
                            visible: command.keys.length === 0
                            readonly property bool isLeftOutOfSearch: true
                            text: section.noKey
                            color: section.CStyle.colours.textSecondary
                            verticalAlignment: Text.AlignVCenter
                            Layout.fillWidth: section.isStacked
                            Layout.preferredWidth: section.keysWidth + 24 * CScale.factor + section.side
                            Layout.preferredHeight: section.side
                        }
                        Repeater {
                            model: command.keys
                            CExactRow {
                                required property string modelData
                                required property int index
                                gap: 24 * CScale.factor
                                Layout.fillWidth: section.isStacked
                                CText {
                                    text: { CShortcuts.revision; return CShortcuts.text(parent.modelData) }
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignVCenter
                                    wrapMode: section.isStacked ? Text.Wrap : Text.NoWrap
                                    Layout.fillWidth: section.isStacked
                                    Layout.preferredWidth: section.keysWidth
                                    Layout.preferredHeight: section.isStacked ? Math.max(section.side, implicitHeight) : section.side
                                }
                                KeyButton {
                                    text: "\u00d7"
                                    Accessible.name: qsTr("Remove %1 from %2").arg(CShortcuts.text(parent.modelData)).arg(command.modelData.name)
                                    onClicked: { adding.forceActiveFocus(); CShortcuts.take(command.modelData.id, parent.index) }
                                }
                            }
                        }
                    }
                    KeyButton {
                        id: adding
                        text: "+"
                        Layout.leftMargin: -12 * CScale.factor
                        Layout.alignment: Qt.AlignTop
                        objectName: "add " + command.modelData.id
                        Accessible.name: qsTr("Add a key to %1").arg(command.modelData.name)
                        onClicked: question.ask(command.modelData.id)
                    }
                }
            }
        }
    }
    Repeater {
        // The only heading of a page with a name of its own would repeat it.
        model: section.isOwn || (section.groups.length === 1 && section.page.ids.length > 0) ? [] : section.groups
        CGroupBox {
            required property var modelData
            title: modelData.heading
            Layout.fillWidth: true
            Rows { width: parent.width; actions: parent.parent.modelData ? parent.parent.modelData.actions : [] }
        }
    }
    CGroupBox {
        id: only
        visible: section.isOwn || (section.groups.length === 1 && section.page.ids.length > 0)
        Layout.fillWidth: true
        // One item: a group doesn't put its items under one another.
        CExactColumn {
            width: parent.width
            gap: 6 * CScale.factor
            Rows { objectName: "rows"; visible: actions.length > 0; actions: section.groups.length > 0 && only.visible ? section.groups[0].actions : [] }
            CButton {
                objectName: "addOwn"
                visible: section.isOwn
                text: CShortcuts.ownTexts.add ?? ""
                onClicked: CShortcuts.editOwn("")
            }
        }
    }
}
