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
// CScrollBar.qml 0.0.27

// --- Version history ----------------------------------------------------
// v0.0.27: The handle is 10 wide in the bar of 14, and 32 long at least
// v0.0.25: 14 wide with 2 empty on either side, a handle with round ends as wide as the bar, rounded corners, and arrows in the middle at every width
// v0.0.2: Initial release

// A normal scroll bar: a track, an arrow at each end that keeps moving while held, and a handle. It shows whenever the content is
// larger than its view and never fades.
T.ScrollBar {
    id: control
    property int thickness: Math.round(14 * CScale.factor)
    // The empty room on either side of the painted bar, where what lies behind it shows. There is none at its ends.
    readonly property int margin: Math.round(2 * CScale.factor)
    // What shows of the painted bar on either side of the handle, whatever width the bar was given.
    readonly property int inner: Math.round(2 * CScale.factor)
    implicitWidth: vertical ? thickness + 2 * margin : 3 * thickness
    implicitHeight: vertical ? 3 * thickness : thickness + 2 * margin
    topPadding: vertical ? thickness : margin + inner
    bottomPadding: topPadding
    leftPadding: vertical ? margin + inner : thickness
    rightPadding: leftPadding
    visible: policy === T.ScrollBar.AlwaysOn || (policy === T.ScrollBar.AsNeeded && size < 0.9999)
    // A handle long enough to see and grab, 32 at least. In a bar too short for that it leaves room to move, or it could not be dragged to
    // the end.
    readonly property real track: Math.max(1, vertical ? availableHeight : availableWidth)
    minimumSize: Math.max(0.08, Math.min(32 * CScale.factor / track, Math.max(0.5, 1 - 8 * CScale.factor / track)))
    stepSize: 0.05
    hoverEnabled: true
    contentItem: Rectangle {
        implicitWidth: control.thickness - 2 * control.inner
        implicitHeight: implicitWidth
        radius: Math.min(width, height) / 2
        color: control.pressed || control.hovered ? control.CStyle.colours.scrollbarHandleHover : control.CStyle.colours.scrollbarHandle
    }
    topInset: vertical ? 0 : margin
    bottomInset: topInset
    leftInset: vertical ? margin : 0
    rightInset: leftInset
    background: Rectangle {
        radius: 4 * CScale.factor
        color: control.CStyle.colours.scrollbarGroove
    }
    component Step: Item {
        id: step
        property bool towardsEnd: false
        // As wide as the painted bar, whatever width the bar was given.
        readonly property real across: (control.vertical ? control.width : control.height) - 2 * control.margin
        width: control.vertical ? across : control.thickness
        height: control.vertical ? control.thickness : across
        CArrow {
            id: arrow
            x: (step.width - width) / 2
            y: (step.height - height) / 2
            width: step.across
            // An odd size in an even width, or the other way round, can't stand in the middle.
            size: Math.round(7 * CScale.factor) + (Math.round(7 * CScale.factor) + Math.round(step.across)) % 2
            // Not "rotation": that turns an odd width round a point half a pixel beside its middle.
            transform: Rotation {
                origin.x: arrow.width / 2
                origin.y: arrow.height / 2
                angle: control.vertical ? (step.towardsEnd ? 0 : 180) : step.towardsEnd !== control.mirrored ? -90 : 90
            }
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
    Step {
        x: control.vertical ? control.margin : 0
        y: control.vertical ? 0 : control.margin
    }
    Step {
        towardsEnd: true
        x: control.vertical ? control.margin : control.width - width
        y: control.vertical ? control.height - height : control.margin
    }
}
