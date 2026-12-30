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
// CTabButton.qml 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: Higher with larger text
// v0.0.2: Initial release

// One tab of a CTabBar.
T.TabButton {
    id: tab
    implicitWidth: implicitContentWidth + leftPadding + rightPadding
    implicitHeight: (28 + CScale.moreLine) * CScale.factor
    width: implicitWidth
    padding: 4 * CScale.factor
    horizontalPadding: 12 * CScale.factor
    spacing: 6 * CScale.factor
    hoverEnabled: true
    icon.width: Math.round(16 * CScale.factor)
    icon.height: Math.round(16 * CScale.factor)
    icon.color: CStyle.colours.icon
    Accessible.name: CMnemonics.plain(text)
    Accessible.role: Accessible.PageTab
    contentItem: CIconText {
        spacing: tab.spacing
        mirrored: tab.mirrored
        icon: tab.icon
        text: tab.text
        font: tab.font
        color: tab.enabled ? tab.CStyle.colours.text : tab.CStyle.colours.textDisabled
    }
    background: Rectangle {
        topLeftRadius: 4 * CScale.factor
        topRightRadius: 4 * CScale.factor
        color: tab.checked ? tab.CStyle.colours.selectedTab : tab.hovered && tab.enabled ? tab.CStyle.colours.hoverFill : tab.CStyle.colours.tab
        border.color: tab.visualFocus ? tab.CStyle.colours.focusRing : tab.CStyle.colours.groupBorder
        border.width: tab.visualFocus && tab.CStyle.colours.isHighContrast ? 2 : 1
        Rectangle {
            // The open tab and its page are one.
            visible: tab.checked
            x: 1
            width: parent.width - 2
            height: 2
            anchors.bottom: parent.bottom
            anchors.bottomMargin: -1
            color: parent.color
        }
    }
}
