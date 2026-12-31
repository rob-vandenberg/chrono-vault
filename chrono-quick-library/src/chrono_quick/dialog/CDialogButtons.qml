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
// CDialogButtons.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 6 between two buttons
// v0.0.4: Buttons a program makes itself
// v0.0.2: Initial release

// The buttons of a dialog: a group at the left and one at the right, in the order of the lists. Each entry is a predefined button
// (CStandardButton.Ok), words of the program's own ("Skip This Update"), or both with more to say about it:
// {button: CStandardButton.Ok, text: qsTr("Import"), enabled: false, isDanger: true}.
CExactRow {
    id: row
    property var atLeft: []
    property var atRight: []
    property var defaultButton: null
    property var escapeButton: null
    // Buttons a program makes itself, right of those at the left and left of those at the right; they answer their own click.
    property alias ownAtLeft: ownLeft.data
    property alias ownAtRight: ownRight.data
    // The one of them that is the default button.
    property Item defaultItem: null
    readonly property bool hasOwn: ownLeft.children.length + ownRight.children.length > 0
    Binding { target: row.defaultItem; property: "isDefault"; value: true }
    gap: 6 * CScale.factor

    signal clicked(var button)

    // What tells a button from another: its standard button, else its words.
    function keyOf(entry) {
        if (typeof entry === "object" && entry !== null)
            return entry.button !== undefined ? entry.button : entry.text
        return entry
    }
    readonly property var all: atLeft.concat(atRight)
    readonly property var defaultKey: {
        if (defaultButton !== null)
            return keyOf(defaultButton)
        for (const entry of atRight.concat(atLeft)) {
            const key = keyOf(entry)
            if (typeof key === "number" && CStandardButton.accepts(key))
                return key
        }
        return atRight.length > 0 ? keyOf(atRight[0]) : null
    }
    // Cancel; else the only button; else the only one that rejects. Without one, Esc leaves the dialog open.
    readonly property var escapeKey: {
        if (escapeButton !== null)
            return keyOf(escapeButton)
        const keys = all.map(keyOf)
        if (keys.includes(CStandardButton.Cancel))
            return CStandardButton.Cancel
        if (keys.length === 1)
            return keys[0]
        const rejecting = keys.filter(key => typeof key === "number" && CStandardButton.rejects(key))
        return rejecting.length === 1 ? rejecting[0] : null
    }
    function button(key) : Item {
        key = keyOf(key)
        for (const group of [leftButtons, rightButtons]) {
            for (let index = 0; index < group.count; ++index) {
                const one = group.itemAt(index)
                if (one && one.key === key)
                    return one
            }
        }
        return null
    }
    // The widest button of a group: those of the lists and the program's own.
    function widest(group, own) {
        let most = 0
        for (const one of own.children) {
            if (one instanceof CButton && one.visible)
                most = Math.max(most, one.implicitWidth)
        }
        for (let index = 0; index < group.count; ++index) {
            const one = group.itemAt(index)
            if (one && one.visible)
                most = Math.max(most, one.implicitWidth)
        }
        return Math.ceil(most)
    }
    component Own: CExactRow {
        id: own
        required property Repeater group
        gap: row.gap
        // Never hidden itself: its buttons would say they are hidden too, and stay so. Empty, it takes back the gap beside it.
        readonly property bool isEmpty: !Array.from(children).some(one => one.visible)
        onChildrenChanged: {
            for (const one of children) {
                if (one instanceof CButton)
                    one.Layout.preferredWidth = Qt.binding(() => row.widest(own.group, own))
            }
        }
    }
    component Entry: CButton {
        required property var modelData
        readonly property var key: row.keyOf(modelData)
        readonly property bool hasMore: typeof modelData === "object" && modelData !== null
        readonly property string iconName: hasMore && modelData.icon !== undefined ? modelData.icon
                                           : typeof key === "number" ? CStandardButton.icon(key) : ""
        text: hasMore && modelData.text !== undefined ? modelData.text : typeof key === "number" ? CStandardButton.words(key) : key
        enabled: !hasMore || modelData.enabled !== false
        visible: !hasMore || modelData.visible !== false
        isDefault: row.defaultItem === null && key === row.defaultKey
        icon.source: iconName === "" ? "" : CIcons.source(iconName, CStyle.colours.isDark)
        icon.color: "transparent"
        onClicked: row.clicked(key)
        Binding {
            target: contentItem
            property: "color"
            value: CStyle.colours.textAlarm
            when: hasMore && modelData.isDanger === true && enabled
        }
    }
    Repeater {
        id: leftButtons
        model: row.atLeft
        Entry { Layout.preferredWidth: row.widest(leftButtons, ownLeft) }
    }
    Own { id: ownLeft; group: leftButtons; Layout.leftMargin: isEmpty ? -row.gap : 0 }
    Item { Layout.fillWidth: true }
    Own { id: ownRight; group: rightButtons; Layout.rightMargin: isEmpty ? -row.gap : 0 }
    Repeater {
        id: rightButtons
        model: row.atRight
        Entry { Layout.preferredWidth: row.widest(rightButtons, ownRight) }
    }
}
