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
import QtQuick.Templates as T

// --- Version ------------------------------------------------------------
// CMenuItem.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// An entry of a menu: its tick or icon, its text, and its keys at the right. "level" indents it.
T.MenuItem {
    id: control
    property int level: 0
    // The keys as text; an action may give them itself as "shownKeys", so they stay shown while its shortcut stands aside.
    property string shownKeys: !action ? "" : typeof action.shownKeys === "string" ? action.shownKeys
                               : !action.shortcut ? "" : typeof action.shortcut === "string" ? action.shortcut : keySequence.nativeText
    readonly property bool isLit: down || highlighted
    readonly property color colour: !enabled ? CStyle.colours.menuTextDisabled : isLit ? CStyle.colours.selectionText : CStyle.colours.menuText
    Shortcut {
        id: keySequence
        enabled: false
        sequence: control.action && control.action.shortcut ? control.action.shortcut : ""
    }
    implicitWidth: implicitContentWidth + leftPadding + rightPadding
    implicitHeight: visible ? Math.max(implicitContentHeight + topPadding + bottomPadding, 20 * CScale.factor) : 0
    height: implicitHeight
    padding: 6 * CScale.factor
    verticalPadding: 4 * CScale.factor
    spacing: 6 * CScale.factor
    icon.width: Math.round(16 * CScale.factor)
    icon.height: Math.round(16 * CScale.factor)
    icon.color: colour
    Accessible.name: CMnemonics.plain(text)
    contentItem: Item {
        readonly property real before: (control.checkable ? control.indicator.width + control.spacing : 0) + control.level * 16 * CScale.factor
        readonly property real after: control.subMenu ? control.arrow.width + control.spacing : 0
        implicitWidth: before + label.implicitWidth + (keys.text !== "" ? 32 * CScale.factor + keys.implicitWidth : 0) + after
        implicitHeight: Math.max(label.implicitHeight, keys.implicitHeight)
        CIconText {
            id: label
            x: control.mirrored ? parent.width - width - parent.before : parent.before
            y: (parent.height - height) / 2
            width: Math.min(implicitWidth, parent.width - parent.before)
            spacing: control.spacing
            mirrored: control.mirrored
            display: control.display
            alignment: Qt.AlignLeft
            icon: control.icon
            text: control.text
            font: control.font
            color: control.colour
        }
        CText {
            id: keys
            x: control.mirrored ? parent.after : parent.width - width - parent.after
            y: (parent.height - height) / 2
            text: control.shownKeys
            font: control.font
            color: control.colour
        }
    }
    indicator: CTickMark {
        x: control.mirrored ? control.width - width - control.rightPadding : control.leftPadding
        y: Math.round((control.height - height) / 2)
        visible: control.checkable
        state: control.checked ? Qt.Checked : Qt.Unchecked
    }
    arrow: CArrow {
        x: control.mirrored ? control.leftPadding : control.width - width - control.rightPadding
        y: (control.height - height) / 2
        width: 10 * CScale.factor
        visible: control.subMenu !== null
        rotation: control.mirrored ? 90 : -90
        color: control.colour
    }
    background: Rectangle {
        color: control.CStyle.colours.selectionBackground
        visible: control.isLit && control.enabled
        border.width: control.CStyle.colours.isHighContrast ? 2 : 0
        border.color: control.CStyle.colours.focusRing
    }
}
