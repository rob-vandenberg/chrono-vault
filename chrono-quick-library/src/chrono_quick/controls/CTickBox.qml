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
// CTickBox.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: No room around it, so what stands beside it is as far away as the window says; a click counts a little beside it too
// v0.0.2: Initial release

// A tick box with its text.
T.CheckBox {
    id: control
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
    Accessible.name: CMnemonics.plain(text)
    Shortcut {
        sequence: CMnemonics.keyOf(control.text)
        enabled: control.enabled && control.visible && sequence !== ""
        onActivated: { control.forceActiveFocus(Qt.ShortcutFocusReason); control.click() }
    }
    indicator: CTickMark {
        x: Math.round(control.text ? (control.mirrored ? control.width - width - control.rightPadding : control.leftPadding)
                                   : control.leftPadding + (control.availableWidth - width) / 2)
        y: Math.round(control.topPadding + (control.availableHeight - height) / 2)
        state: control.checkState
        focused: control.visualFocus
    }
    contentItem: Item {
        readonly property real room: control.indicator.width + (control.text === "" ? 0 : control.spacing)
        implicitWidth: (control.text === "" ? 0 : words.implicitWidth) + room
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
            color: control.enabled ? control.CStyle.colours.text : control.CStyle.colours.textDisabled
        }
    }
}
