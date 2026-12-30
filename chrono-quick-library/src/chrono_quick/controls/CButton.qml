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
// CButton.qml 0.0.4

// --- Version history ----------------------------------------------------
// v0.0.4: takesEnter
// v0.0.2: Initial release

// A button with a text, an icon, or both. A window with "dialogDesign" has buttons 28 high and at least 88 wide.
T.Button {
    id: control
    readonly property bool dialogLook: !flat && text !== "" && Window.window !== null && Window.window.dialogDesign === true
    property bool isDefault: false
    // Of a button with a background of its own.
    property color textColor: enabled ? CStyle.colours.buttonText : CStyle.colours.buttonTextDisabled
    // While false only a click or the space bar presses it: a button that deletes for good.
    property bool takesEnter: true
    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding)
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)
    padding: 4 * CScale.factor
    horizontalPadding: 2 + 5 * CScale.factor
    spacing: 6 * CScale.factor
    hoverEnabled: true
    icon.width: Math.round(16 * CScale.factor)
    icon.height: Math.round(16 * CScale.factor)
    icon.color: enabled ? CStyle.colours.icon : CStyle.colours.buttonTextDisabled
    Accessible.name: CMnemonics.plain(text)
    Keys.onReturnPressed: if (takesEnter) click()
    Keys.onEnterPressed: if (takesEnter) click()
    Shortcut {
        sequence: CMnemonics.keyOf(control.text)
        enabled: control.enabled && control.visible && sequence !== ""
        onActivated: { control.forceActiveFocus(Qt.ShortcutFocusReason); control.click() }
    }
    contentItem: CIconText {
        spacing: control.spacing
        mirrored: control.mirrored
        display: control.display
        icon: control.icon
        text: control.text
        font: control.font
        color: control.textColor
    }
    background: CButtonPanel {
        implicitWidth: (control.dialogLook ? 88 : control.text === "" ? 24 : 80) * CScale.factor
        implicitHeight: (control.dialogLook ? 28 : 24) * CScale.factor
        pressed: control.down || control.checked
        hovered: control.hovered
        focused: control.visualFocus
        highlighted: control.highlighted || control.isDefault
        visible: !control.flat || control.down || control.checked || control.highlighted || control.visualFocus
                 || (enabled && control.hovered)
    }
}
