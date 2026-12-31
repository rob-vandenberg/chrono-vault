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
import QtQuick.Templates as T

// --- Version ------------------------------------------------------------
// CRadioButton.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: No room around it, so what stands beside it is as far away as the window says; a click counts a little beside it too
// v0.0.2: Initial release

// A radio button with its text.
T.RadioButton {
    id: control
    readonly property CColours colours: CStyle.colours
    implicitWidth: implicitContentWidth + leftPadding + rightPadding
    implicitHeight: Math.max(implicitContentHeight, implicitIndicatorHeight) + topPadding + bottomPadding
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)
    padding: 0
    // The room of the click reaches half the way to the next one below or above; it takes no place itself.
    containmentMask: Item {
        x: -6 * CScale.factor
        y: -3 * CScale.factor
        width: control.width - 2 * x
        height: control.height - 2 * y
    }
    spacing: 6 * CScale.factor
    hoverEnabled: true
    // The buttons the arrow keys go through; without a list those with the same parent.
    property var group: null
    Keys.onPressed: event => {
        const ways = {[Qt.Key_Up]: [0, -1], [Qt.Key_Down]: [0, 1], [Qt.Key_Left]: [-1, 0], [Qt.Key_Right]: [1, 0]}
        const way = ways[event.key]
        if (way === undefined || event.modifiers & ~Qt.KeypadModifier)
            return
        event.accepted = true
        // The nearest one that way.
        let nearest = null
        let least = Infinity
        for (const other of group ?? parent.children) {
            if (other === control || !(other instanceof T.RadioButton) || !other.enabled || !other.visible)
                continue
            const at = other.mapToItem(control, 0, 0)
            const along = at.x * way[0] + at.y * way[1]
            const aside = Math.abs(at.x * way[1]) + Math.abs(at.y * way[0])
            if (along >= control.height / 2 && along + 3 * aside < least) {
                nearest = other
                least = along + 3 * aside
            }
        }
        if (nearest) {
            nearest.forceActiveFocus(Qt.TabFocusReason)
            nearest.click()
        }
    }
    Accessible.name: CMnemonics.plain(text)
    Shortcut {
        sequence: CMnemonics.keyOf(control.text)
        enabled: control.enabled && control.visible && sequence !== ""
        onActivated: { control.forceActiveFocus(Qt.ShortcutFocusReason); control.click() }
    }
    indicator: Rectangle {
        x: Math.round(control.mirrored ? control.width - width - control.rightPadding : control.leftPadding)
        y: Math.round(control.topPadding + (control.availableHeight - height) / 2)
        implicitWidth: Math.round(14 * CScale.factor)
        implicitHeight: implicitWidth
        radius: width / 2
        color: control.enabled ? (control.checked ? control.colours.radioOnBackground : control.colours.radioOffBackground)
                               : control.checked ? control.colours.radioOnDisabledBackground : control.colours.radioOffDisabledBackground
        border.width: control.visualFocus && control.colours.isHighContrast ? 2 : 1
        border.color: control.visualFocus ? control.colours.focusRing
                      : control.enabled ? (control.checked ? control.colours.radioOnBorder : control.colours.radioOffBorder)
                                        : control.checked ? control.colours.radioOnDisabledBorder : control.colours.radioOffDisabledBorder
        Rectangle {
            anchors.centerIn: parent
            width: Math.round(parent.width / 2.32)
            height: width
            radius: width / 2
            color: control.enabled ? control.colours.radioOnMark : control.colours.radioOnDisabledMark
            visible: control.checked
        }
    }
    contentItem: Item {
        readonly property real room: control.indicator.width + control.spacing
        implicitWidth: words.implicitWidth + room
        implicitHeight: words.implicitHeight
        CIconText {
            id: words
            x: control.mirrored ? 0 : parent.room
            width: parent.width - parent.room
            height: parent.height
            alignment: Qt.AlignLeft
            mirrored: control.mirrored
            text: control.text
            font: control.font
            color: control.enabled ? control.colours.text : control.colours.textDisabled
        }
    }
}
