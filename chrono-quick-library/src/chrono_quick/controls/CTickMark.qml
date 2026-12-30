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
import QtQuick.Controls.impl

// --- Version ------------------------------------------------------------
// CTickMark.qml 0.0.4

// --- Version history ----------------------------------------------------
// v0.0.4: A picture, which stays inside its page
// v0.0.2: Initial release

// The box of a tick box or a ticked menu item.
Rectangle {
    id: box
    property int state: Qt.Unchecked
    property bool focused: false
    readonly property CColours colours: CStyle.colours
    readonly property bool isOn: state !== Qt.Unchecked
    implicitWidth: Math.round(14 * CScale.factor)
    implicitHeight: implicitWidth
    radius: Math.max(1, Math.round(2 * CScale.factor))
    color: enabled ? (isOn ? colours.tickOnBackground : colours.tickOffBackground)
                   : isOn ? colours.tickOnDisabledBackground : colours.tickOffDisabledBackground
    border.width: focused && colours.isHighContrast ? 2 : 1
    border.color: focused ? colours.focusRing
                  : enabled ? (isOn ? colours.tickOnBorder : colours.tickOffBorder)
                            : isOn ? colours.tickOnDisabledBorder : colours.tickOffDisabledBorder
    readonly property color mark: enabled ? colours.tickOnMark : colours.tickOnDisabledMark
    // A picture, not a Shape: without a graphics card a Shape is drawn past the edge of a page that scrolls.
    ColorImage {
        anchors.fill: parent
        visible: box.state === Qt.Checked
        source: "qrc:/chrono_quick/marks/tick.svg"
        sourceSize: Qt.size(width, height)
        color: box.mark
    }
    Rectangle {
        anchors.centerIn: parent
        visible: box.state === Qt.PartiallyChecked
        width: Math.round(parent.width * 0.55)
        height: Math.max(2, Math.round(2 * CScale.factor))
        color: box.mark
    }
}
