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
// CIconButton.qml 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: Its symbol keeps its size with larger and smaller text
// v0.0.11: Reached with the keyboard it has the colors of hover, and so has one that is switched on under the mouse (D-033)
// v0.0.4: Its mark can have a color of its own
// v0.0.2: Initial release

// A small round button with an icon ("icon.source") or a symbol ("text"). "checkable" makes it one that is switched on and off.
T.Button {
    id: control
    property real size: 24
    // What it does, for its tooltip and a screen reader.
    property string tip: ""
    readonly property CColours colours: CStyle.colours
    readonly property bool isActive: enabled && (down || checked)
    // The mouse is on it, or it was reached with the keyboard.
    readonly property bool isHovered: enabled && (hovered || visualFocus)
    // Pressed it shows active alone; switched on with the mouse on it hover, with the border of active (D-033).
    readonly property bool showsActive: isActive && (down || !isHovered)
    property color mark: !enabled ? colours.textDisabled : showsActive ? colours.iconButtonActiveIcon
                                  : isHovered ? colours.iconButtonHoverIcon : colours.iconButtonIcon
    implicitWidth: Math.round(size * CScale.factor)
    implicitHeight: implicitWidth
    Layout.preferredWidth: implicitWidth
    Layout.preferredHeight: implicitHeight
    padding: 0
    // Its symbol is an icon: it keeps its size with larger and smaller text.
    font.pointSize: 10
    hoverEnabled: true
    icon.width: Math.round(size * 0.62 * CScale.factor)
    icon.height: Math.round(size * 0.62 * CScale.factor)
    icon.color: mark
    Accessible.name: tip !== "" ? tip : text
    Keys.onReturnPressed: click()
    Keys.onEnterPressed: click()
    contentItem: CIconText {
        icon: control.icon
        text: control.text
        font: control.font
        color: control.mark
    }
    background: Rectangle {
        radius: width / 2
        color: control.showsActive ? control.colours.iconButtonActiveBackground
               : control.isHovered ? control.colours.iconButtonHoverBackground : control.colours.iconButtonBackground
        border.width: 1
        border.color: control.isActive ? control.colours.iconButtonActiveBorder
                      : control.isHovered ? control.colours.iconButtonHoverBorder : control.colours.iconButtonBorder
    }
    CToolTip {
        text: control.tip
        visible: control.hovered && !control.down && control.tip !== ""
    }
}
