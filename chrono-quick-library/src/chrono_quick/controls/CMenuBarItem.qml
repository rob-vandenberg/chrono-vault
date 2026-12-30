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
// CMenuBarItem.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// A name in the menu bar.
T.MenuBarItem {
    id: control
    enabled: menu === null || menu.enabled
    readonly property bool isLit: down || highlighted
    implicitWidth: implicitContentWidth + leftPadding + rightPadding
    implicitHeight: Math.max(implicitContentHeight + topPadding + bottomPadding, 20 * CScale.factor)
    padding: 6 * CScale.factor
    hoverEnabled: true
    Accessible.name: CMnemonics.plain(text)
    contentItem: CIconText {
        text: control.text
        font: control.font
        color: !control.enabled ? control.CStyle.colours.menuBarTextDisabled
               : control.isLit ? control.CStyle.colours.selectionText : control.CStyle.colours.menuBarText
    }
    background: Rectangle {
        color: control.CStyle.colours.selectionBackground
        visible: control.isLit
    }
}
