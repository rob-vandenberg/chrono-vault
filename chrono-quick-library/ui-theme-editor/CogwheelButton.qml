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
import QtQuick.Shapes
import Chrono.Quick

// --- Version ------------------------------------------------------------
// CogwheelButton.qml 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Initial release

// A cogwheel, for the editor's own Preferences.
CButton {
    id: button
    flat: true
    implicitWidth: 28 * CScale.factor
    implicitHeight: implicitWidth
    Accessible.name: "Preferences"
    Shape {
        id: wheel
        anchors.fill: parent
        preferredRendererType: Shape.CurveRenderer
        ShapePath {
            fillColor: button.CStyle.colours.icon
            strokeColor: "transparent"
            fillRule: ShapePath.OddEvenFill
            PathSvg { path: wheel.outline(wheel.width / 2, wheel.width * 0.36) }
        }
        // Eight teeth round a wheel with a hole.
        function outline(centre, outer) {
            const inner = outer * 0.76
            const at = (angle, far) => (centre + Math.cos(angle) * far).toFixed(2) + " " + (centre + Math.sin(angle) * far).toFixed(2)
            let path = ""
            for (let tooth = 0; tooth < 8; ++tooth) {
                const middle = tooth * Math.PI / 4
                const points = [[-0.24, inner], [-0.17, outer], [0.17, outer], [0.24, inner]]
                for (const [turn, far] of points)
                    path += (path === "" ? "M " : "L ") + at(middle + turn, far) + " "
            }
            const hole = outer * 0.32
            return path + "Z M %1 %2 a %3 %3 0 1 0 %4 0 a %3 %3 0 1 0 -%4 0 Z".arg(centre - hole).arg(centre).arg(hole).arg(2 * hole)
        }
    }
    CToolTip { visible: button.hovered; text: "Preferences" }
}
