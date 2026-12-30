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
import QtQuick.Templates as T

// --- Version ------------------------------------------------------------
// CBusyIndicator.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// A turning ring while the program works.
T.BusyIndicator {
    id: control
    implicitWidth: 28 * CScale.factor + leftPadding + rightPadding
    implicitHeight: 28 * CScale.factor + topPadding + bottomPadding
    padding: 6 * CScale.factor
    contentItem: Item {
        opacity: control.running ? 1 : 0
        Shape {
            id: ring
            anchors.fill: parent
            preferredRendererType: Shape.CurveRenderer
            ShapePath {
                strokeColor: control.CStyle.colours.sliderFill
                strokeWidth: 3 * CScale.factor
                fillColor: "transparent"
                capStyle: ShapePath.RoundCap
                PathAngleArc {
                    centerX: ring.width / 2; centerY: ring.height / 2
                    radiusX: ring.width / 2 - 2 * CScale.factor; radiusY: radiusX
                    startAngle: 0; sweepAngle: 270
                }
            }
            RotationAnimator on rotation {
                from: 0; to: 360; duration: 1000
                loops: Animation.Infinite
                running: control.running && control.visible
            }
        }
    }
}
