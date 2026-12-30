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

// --- Version ------------------------------------------------------------
// CButtonPanel.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// What a button, a dropdown or a column header stands on: the gradient of its state and its edge.
Rectangle {
    id: panel
    property bool pressed: false
    property bool hovered: false
    property bool focused: false
    property bool highlighted: false
    readonly property CColours colours: CStyle.colours
    readonly property color upper: !enabled ? colours.buttonDisabledTop : pressed ? colours.buttonPressed : colours.buttonTop
    readonly property color lower: !enabled ? colours.buttonDisabledBottom : pressed ? colours.buttonPressedBottom : colours.buttonBottom
    radius: 2 * CScale.factor
    border.width: focused && colours.isHighContrast ? 2 : 1
    border.color: !enabled ? colours.disabledBorder : focused || highlighted ? colours.focusRing : colours.buttonBorder
    gradient: Gradient {
        GradientStop { position: 0; color: panel.hovered && !panel.pressed && panel.enabled ? Qt.lighter(panel.upper, 1.06) : panel.upper }
        GradientStop { position: 1; color: panel.hovered && !panel.pressed && panel.enabled ? Qt.lighter(panel.lower, 1.06) : panel.lower }
    }
}
