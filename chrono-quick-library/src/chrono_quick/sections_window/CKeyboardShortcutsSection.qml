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
// CKeyboardShortcutsSection.qml 0.0.25

// --- Version history ----------------------------------------------------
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

    CKeyQuestion { id: question; over: section.window }
    component KeyButton: CButton {
        readonly property bool isLeftOutOfSearch: true
        padding: 0
        implicitWidth: section.side
        implicitHeight: section.side
        Layout.preferredWidth: section.side
        Layout.preferredHeight: section.side
    }
    component Rows: CExactColumn {
        id: rows
        property var actions: []
        gap: 6 * CScale.factor
        Layout.fillWidth: true
        Repeater {
            model: rows.actions
            CExactRow {
                id: row
                required property var modelData
                readonly property var keys: { CShortcuts.revision; return CShortcuts.keys(modelData.id) }
                gap: 18 * CScale.factor
                Layout.fillWidth: true
                KeyButton {
                    visible: section.isOwn
                    icon.source: CIcons.source("delete", section.CStyle.colours.isDark)
                    icon.color: "transparent"
                    Layout.alignment: Qt.AlignTop
                    Accessible.name: CShortcuts.ownTexts.remove ?? ""
                    CToolTip { visible: parent.hovered; text: CShortcuts.ownTexts.remove ?? "" }
                    onClicked: CShortcuts.removeOwn(row.modelData.id)
                }
                CText {
                    visible: !section.isOwn
                    text: row.modelData.name
                    textFormat: Text.PlainText
                    wrapMode: Text.Wrap
                    topPadding: (section.side - (17 + CScale.lineChange) * CScale.factor) / 2
                    Layout.fillWidth: true
                    Layout.alignment: Qt.AlignTop
                }
                CButton {
                    visible: section.isOwn
                    text: CMnemonics.escaped(row.modelData.name)
                    flat: true
                    Layout.alignment: Qt.AlignTop
                    CToolTip { visible: parent.hovered; text: CShortcuts.ownTexts.change ?? "" }
                    onClicked: CShortcuts.editOwn(row.modelData.id)
                }
                Item { visible: section.isOwn; implicitHeight: 1; Layout.fillWidth: true }
                CExactColumn {
                    gap: 6 * CScale.factor
                    Layout.alignment: Qt.AlignTop
                    CText {
                        visible: row.keys.length === 0
                        readonly property bool isLeftOutOfSearch: true
                        text: section.noKey
                        color: section.CStyle.colours.textSecondary
                        verticalAlignment: Text.AlignVCenter
                        Layout.preferredWidth: section.keysWidth + 24 * CScale.factor + section.side
                        Layout.preferredHeight: section.side
                    }
                    Repeater {
                        model: row.keys
                        CExactRow {
                            required property string modelData
                            required property int index
                            gap: 24 * CScale.factor
                            CText {
                                text: { CShortcuts.revision; return CShortcuts.text(parent.modelData) }
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignVCenter
                                Layout.preferredWidth: section.keysWidth
                                Layout.preferredHeight: section.side
                            }
                            KeyButton {
                                text: "\u00d7"
                                Accessible.name: qsTr("Remove %1 from %2").arg(CShortcuts.text(parent.modelData)).arg(row.modelData.name)
                                onClicked: { adding.forceActiveFocus(); CShortcuts.take(row.modelData.id, parent.index) }
                            }
                        }
                    }
                }
                KeyButton {
                    id: adding
                    text: "+"
                    Layout.leftMargin: -12 * CScale.factor
                    Layout.alignment: Qt.AlignTop
                    objectName: "add " + row.modelData.id
                    Accessible.name: qsTr("Add a key to %1").arg(row.modelData.name)
                    onClicked: question.ask(row.modelData.id)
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
