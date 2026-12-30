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
// CSplitHandle.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// The bar between two parts of a window, with five round dots in its middle: the handle of a CSplitView.
Rectangle {
    id: bar
    property bool isVertical: false
    implicitWidth: 8 * CScale.factor
    implicitHeight: 8 * CScale.factor
    color: CStyle.colours.splitterBar
    Repeater {
        model: 5
        Rectangle {
            required property int index
            readonly property real side: Math.max(1.5, 2 * CScale.factor / 1.2)
            readonly property real away: (index - 2) * side * 2.5
            width: side
            height: side
            radius: side / 2
            x: (bar.width - side) / 2 + (bar.isVertical ? away : 0)
            y: (bar.height - side) / 2 + (bar.isVertical ? 0 : away)
            color: bar.CStyle.colours.splitterGrip
        }
    }
}
