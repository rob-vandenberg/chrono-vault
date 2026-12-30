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
// CLabel.qml 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: Follows the font scaling
// v0.0.2: Initial release

// The name of a field beside or above it: its letter after "&", pressed with Alt, brings the keyboard to the field ("buddy").
CIconText {
    id: label
    property Item buddy: null
    alignment: Qt.AlignLeft
    // It is no control, so no window gives it its font. In two parts: a program can add font.bold and it still follows.
    font.family: CScale.font.family
    font.pointSize: CScale.font.pointSize
    color: enabled ? CStyle.colours.text : CStyle.colours.textDisabled
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)
    Layout.alignment: Qt.AlignVCenter
    Accessible.role: Accessible.StaticText
    Accessible.name: CMnemonics.plain(text)
    Shortcut {
        sequence: CMnemonics.keyOf(label.text)
        enabled: label.buddy !== null && label.visible && sequence !== ""
        onActivated: label.buddy.forceActiveFocus(Qt.ShortcutFocusReason)
    }
}
