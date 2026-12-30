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
// CListRow.qml 0.0.6

// --- Version history ----------------------------------------------------
// v0.0.6: An "&" in a name is shown; an icon alone stands in the middle
// v0.0.2: Initial release

// A row of a list with an icon and a text. "isSelected" fills it; the row that has the keyboard too ("highlighted") has the accent.
T.ItemDelegate {
    id: control
    property bool isSelected: false
    readonly property CColours colours: CStyle.colours
    implicitWidth: implicitContentWidth + leftPadding + rightPadding
    implicitHeight: Math.max(implicitContentHeight + topPadding + bottomPadding, 20 * CScale.factor)
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)
    padding: 6 * CScale.factor
    verticalPadding: 4 * CScale.factor
    spacing: 6 * CScale.factor
    hoverEnabled: true
    icon.width: Math.round(16 * CScale.factor)
    icon.height: Math.round(16 * CScale.factor)
    icon.color: highlighted ? colours.selectionText : colours.icon
    contentItem: CIconText {
        spacing: control.spacing
        mirrored: control.mirrored
        display: control.display
        alignment: control.display === T.AbstractButton.IconOnly ? Qt.AlignCenter : Qt.AlignLeft
        icon: control.icon
        // A name in a list, such as "R&D": the sign itself is shown.
        text: CMnemonics.escaped(control.text)
        font: control.font
        color: !control.enabled ? control.colours.textDisabled
               : control.highlighted ? control.colours.selectionText : control.colours.listText
    }
    background: Rectangle {
        color: control.highlighted ? control.colours.selectionBackground
               : control.isSelected ? (control.hovered ? control.colours.hoverFill : control.colours.selectedFill)
               : control.hovered ? control.colours.hoverFill : "transparent"
        border.width: control.highlighted && control.colours.isHighContrast ? 2 : 0
        border.color: control.colours.focusRing
    }
}
