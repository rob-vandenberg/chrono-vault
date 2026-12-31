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
// CKeyQuestion.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 18 beside the icon
// v0.0.14: Grows with larger text
// v0.0.10: The names of the keys follow the language
// v0.0.2: Initial release

// Asks for a new key for an action, says what is in its way, asks before it takes the key from others, and gives it.
Item {
    id: asker
    property var over: null
    property string action
    signal given(string action)
    visible: false

    function ask(id) {
        action = id
        catcher.keys = ""
        box.open()
    }
    function assign(id, key) {
        action = id
        if (!CShortcuts.obstacle(id, key).canBeTaken)
            return
        const owners = CShortcuts.owners(id, key)
        if (owners.length > 0) {
            taking.key = key
            taking.owners = owners
            taking.open()
        } else {
            CShortcuts.give(id, key)
            given(id)
        }
    }

    CDialogBox {
        id: box
        transientParent: asker.over
        type: CDialogBox.Generic
        title: qsTr("Press the new key")
        isTextVisible: false
        text: qsTr("Press a key for \"%1\"").arg(CShortcuts.nameOf(asker.action))
        boxWidth: 452
        readonly property var obstacle: { CShortcuts.revision; return CShortcuts.obstacle(asker.action, catcher.keys) }
        buttons: [{button: CStandardButton.Ok, enabled: catcher.keys !== "" && obstacle.canBeTaken}, CStandardButton.Cancel]
        firstItem: shown
        onFinished: button => { if (button === CStandardButton.Ok) asker.assign(asker.action, catcher.keys) }

        CKeyCatcher {
            id: catcher
            window: box
            isCatching: box.visible
            onEntered: box.button(CStandardButton.Ok).click()
            onEscaped: box.pressEscape()
        }
        CText { text: box.text; textFormat: Text.PlainText; wrapMode: Text.Wrap; Layout.fillWidth: true }
        Rectangle {
            id: shown
            implicitHeight: Math.max(44 * CScale.factor, keysText.implicitHeight + 18 * CScale.factor)
            Layout.fillWidth: true
            Layout.preferredHeight: implicitHeight
            radius: 4 * CScale.factor
            color: box.CStyle.colours.fieldBackground
            border.color: activeFocus ? box.CStyle.colours.focusRing : box.CStyle.colours.fieldBorder
            border.width: activeFocus && box.CStyle.colours.isHighContrast ? 2 : 1
            Accessible.role: Accessible.StaticText
            Accessible.name: keysText.text
            Accessible.focusable: true
            CText {
                id: keysText
                anchors.centerIn: parent
                text: { CShortcuts.revision; return CShortcuts.text(catcher.keys) }
                textFormat: Text.PlainText
                font.pixelSize: 18 + CScale.morePixels
                color: box.CStyle.colours.fieldText
            }
        }
        CText { text: qsTr("You can also press two keys in a row."); wrapMode: Text.Wrap; Layout.fillWidth: true }
        CText {
            // Two lines always: the box stays as it is when a usual problem comes.
            text: box.obstacle.text
            textFormat: Text.PlainText
            font.bold: true
            wrapMode: Text.Wrap
            color: box.obstacle.canBeTaken ? box.CStyle.colours.keyFree : box.CStyle.colours.keyTaken
            Layout.fillWidth: true
            Layout.preferredHeight: Math.max(2 * (17 + CScale.moreLine) * CScale.factor, implicitHeight)
        }
    }
    CDialogBox {
        id: taking
        property string key
        property var owners: []
        readonly property bool isOneKey: owners.every(owner => owner.key === owners[0].key)
        readonly property bool isSame: owners.length > 0 && owners[0].key.split(", ").length === key.split(", ").length
        readonly property string ownersKey: owners.length > 0 ? CShortcuts.text(owners[0].key) : ""
        function quoted(name) {
            // Of a name without end the middle goes.
            const plain = name.replace(/\s+/g, " ").trim()
            return "\"" + (plain.length > 200 ? plain.slice(0, 100) + "…" + plain.slice(-100) : plain) + "\""
        }
        readonly property string has: owners.length === 0 ? ""
            : owners.length === 1 ? (isSame ? qsTr("This key has already been assigned to %1!") : qsTr("%1 has already been assigned to %2!").arg(ownersKey).replace("%2", "%1")).arg(quoted(owners[0].name))
            : !isOneKey ? qsTr("Multiple keys that start with %1 have been assigned to").arg(CShortcuts.text(key.split(", ")[0]))
            : isSame ? qsTr("This key has already been assigned to") : qsTr("%1 has already been assigned to").arg(ownersKey)
        readonly property string list: owners.length < 2 ? ""
            : owners.map(owner => isOneKey ? quoted(owner.name) : quoted(owner.name) + " (" + CShortcuts.text(owner.key) + ")").join("\n") + "!"
        readonly property string question: owners.length < 2 || isOneKey ? qsTr("Are you sure you want to re-assign it to %1?").arg(quoted(CShortcuts.nameOf(asker.action)))
            : qsTr("Are you sure you want to re-assign %1 to %2?").arg(CShortcuts.text(key)).arg(quoted(CShortcuts.nameOf(asker.action)))
        transientParent: asker.over
        type: CDialogBox.Warning
        title: qsTr("Keyboard shortcuts")
        text: [has, list, question].filter(part => part !== "").join("\n")
        isTextVisible: false
        boxWidth: 560
        buttons: [CStandardButton.Ok, CStandardButton.Cancel]
        defaultButton: CStandardButton.Cancel
        onFinished: button => {
            if (button !== CStandardButton.Ok)
                return
            CShortcuts.give(asker.action, key)
            asker.given(asker.action)
        }
        CExactRow {
            gap: 18 * CScale.factor
            Layout.fillWidth: true
            CIcon { name: "message-warning"; size: 32; Layout.preferredWidth: width; Layout.preferredHeight: height; Layout.alignment: Qt.AlignTop }
            CExactColumn {
                gap: 0
                Layout.fillWidth: true
                CText { text: taking.has; textFormat: Text.PlainText; wrapMode: Text.WrapAtWordBoundaryOrAnywhere; Layout.fillWidth: true }
                CScrollView {
                    id: scroll
                    visible: taking.list !== ""
                    contentWidth: availableWidth
                    contentHeight: names.implicitHeight
                    Layout.fillWidth: true
                    // Ten lines, and then it scrolls.
                    Layout.preferredHeight: Math.min(10 * (17 + CScale.moreLine) * CScale.factor, names.implicitHeight)
                    CText { id: names; width: scroll.availableWidth; text: taking.list; textFormat: Text.PlainText; wrapMode: Text.WrapAtWordBoundaryOrAnywhere }
                }
                CText { text: taking.question; textFormat: Text.PlainText; wrapMode: Text.WrapAtWordBoundaryOrAnywhere; Layout.fillWidth: true }
            }
        }
    }
}
