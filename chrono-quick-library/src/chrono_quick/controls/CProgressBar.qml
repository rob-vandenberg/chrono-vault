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
// CProgressBar.qml 0.0.11

// --- Version history ----------------------------------------------------
// v0.0.11: Moving stripes while the end is not known (D-032)
// v0.0.2: Initial release

// How far something is; "indeterminate" while nobody knows: a full bar with stripes that move along it (D-032).
T.ProgressBar {
    id: control
    implicitWidth: 120 * CScale.factor
    implicitHeight: 12 * CScale.factor
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)
    background: Rectangle {
        radius: 2 * CScale.factor
        color: control.CStyle.colours.sliderGroove
        border.color: control.CStyle.colours.fieldBorder
    }
    contentItem: Item {
        clip: true
        Rectangle {
            x: control.mirrored ? parent.width - width : 0
            width: (control.indeterminate ? 1 : control.position) * parent.width
            height: parent.height
            radius: 2 * CScale.factor
            color: control.indeterminate ? control.CStyle.colours.selectionBackground : control.CStyle.colours.sliderFill
        }
        Item {
            id: stripes
            objectName: "stripes"
            visible: control.indeterminate
            anchors.fill: parent
            // From one stripe to the next; each takes two fifths of it, and leans as far as the bar is thick.
            readonly property real way: Math.max(height * 5 / 6, 5)
            property real run: 0
            // From right to left they lean and move to the other side.
            transform: [
                Matrix4x4 { matrix: Qt.matrix4x4(1, -1, 0, stripes.height, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1) },
                Scale { origin.x: stripes.width / 2; xScale: control.mirrored ? -1 : 1 }
            ]
            Repeater {
                model: stripes.visible ? Math.ceil((stripes.width + stripes.height) / stripes.way) + 2 : 0
                Rectangle {
                    required property int index
                    x: (index - 1 + stripes.run) * stripes.way - stripes.height
                    width: stripes.way * 2 / 5
                    height: stripes.height
                    antialiasing: true
                    color: control.CStyle.colours.busyStripe
                }
            }
            NumberAnimation on run {
                from: 0; to: 1; duration: 400
                loops: Animation.Infinite
                running: stripes.visible
            }
        }
    }
}
