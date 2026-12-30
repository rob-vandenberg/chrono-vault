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
// CColourPatch.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// A colour, or a gradient of two, on the squares that show how see-through it is.
Item {
    id: patch
    property color colour
    property color second: colour
    property real square: 6 * CScale.factor
    implicitWidth: 16 * CScale.factor
    implicitHeight: 16 * CScale.factor
    clip: true
    Loader {
        active: patch.colour.a < 1 || patch.second.a < 1
        anchors.fill: parent
        sourceComponent: Rectangle {
            color: CColourTools.chequerLight
            Grid {
                columns: Math.ceil(patch.width / patch.square)
                Repeater {
                    model: parent.columns * Math.ceil(patch.height / patch.square)
                    Rectangle {
                        required property int index
                        width: patch.square
                        height: patch.square
                        color: (index % parent.columns + Math.floor(index / parent.columns)) % 2 === 1 ? CColourTools.chequerDark : "transparent"
                    }
                }
            }
        }
    }
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0; color: patch.colour }
            GradientStop { position: 1; color: patch.second }
        }
    }
}
