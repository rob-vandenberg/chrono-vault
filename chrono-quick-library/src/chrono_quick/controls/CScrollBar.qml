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
// CScrollBar.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// A normal scroll bar: a track, an arrow at each end that keeps moving while held, and a handle. It shows whenever the content is
// larger than its view and never fades.
T.ScrollBar {
    id: control
    property int thickness: Math.round(14 * CScale.factor)
    implicitWidth: vertical ? thickness : 3 * thickness
    implicitHeight: vertical ? 3 * thickness : thickness
    topPadding: vertical ? thickness : 2
    bottomPadding: vertical ? thickness : 2
    leftPadding: vertical ? 2 : thickness
    rightPadding: vertical ? 2 : thickness
    visible: policy === T.ScrollBar.AlwaysOn || (policy === T.ScrollBar.AsNeeded && size < 0.9999)
    minimumSize: 0.08 // a handle long enough to see and grab
    stepSize: 0.05
    hoverEnabled: true
    contentItem: Rectangle {
        implicitWidth: control.thickness - 4
        implicitHeight: control.thickness - 4
        radius: Math.round(2 * CScale.factor)
        color: control.pressed || control.hovered ? control.CStyle.colours.scrollbarHandleHover : control.CStyle.colours.scrollbarHandle
    }
    background: Rectangle { color: control.CStyle.colours.scrollbarGroove }
    component Step: Item {
        id: step
        property bool towardsEnd: false
        width: control.thickness
        height: control.thickness
        CArrow {
            anchors.centerIn: parent
            width: control.thickness
            rotation: control.vertical ? (step.towardsEnd ? 0 : 180) : step.towardsEnd !== control.mirrored ? -90 : 90
            color: area.pressed ? control.CStyle.colours.scrollbarHandleHover : control.CStyle.colours.icon
        }
        MouseArea {
            id: area
            anchors.fill: parent
            function move() { step.towardsEnd ? control.increase() : control.decrease() }
            onPressed: { move(); again.interval = 400; again.start() }
            onReleased: again.stop()
            onCanceled: again.stop()
            Timer {
                id: again
                repeat: true
                onTriggered: { interval = 50; area.move() }
            }
        }
    }
    Step {}
    Step {
        towardsEnd: true
        x: control.vertical ? 0 : control.width - width
        y: control.vertical ? control.height - height : 0
    }
}
