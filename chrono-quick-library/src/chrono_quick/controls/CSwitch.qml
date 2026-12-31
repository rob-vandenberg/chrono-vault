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
// CSwitch.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: No room around it, so what stands beside it is as far away as the window says; a click counts a little beside it too
// v0.0.2: Initial release

// A rounded track with a round knob. Off: a grey track, the knob at the left; on: the accent colour, the knob at the right.
// Colour and place both say which.
T.Switch {
    id: control
    readonly property CColours colours: CStyle.colours
    implicitWidth: implicitContentWidth + leftPadding + rightPadding
    implicitHeight: Math.max(implicitContentHeight, implicitIndicatorHeight) + topPadding + bottomPadding
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)
    padding: 0
    // The room of the click reaches half the way to the next one below or above; it takes no place itself.
    containmentMask: Item {
        x: -6 * CScale.factor
        y: -3 * CScale.factor
        width: control.width - 2 * x
        height: control.height - 2 * y
    }
    spacing: 8 * CScale.factor
    Accessible.name: CMnemonics.plain(text)
    indicator: Rectangle {
        implicitWidth: Math.round(44 * CScale.factor)
        implicitHeight: Math.round(24 * CScale.factor)
        x: control.text ? (control.mirrored ? control.leftPadding : control.width - width - control.rightPadding)
                        : control.leftPadding + (control.availableWidth - width) / 2
        y: control.topPadding + (control.availableHeight - height) / 2
        radius: height / 2
        color: !control.enabled ? control.colours.sliderGrooveDisabled
               : control.checked ? control.colours.sliderFill : control.colours.sliderGroove
        border.width: control.visualFocus ? 2 : 1
        border.color: control.visualFocus ? control.colours.focusRing
                      : control.checked ? control.colours.sliderFill : control.colours.sliderHandleBorder
        Rectangle {
            readonly property int gap: Math.round(3 * CScale.factor)
            width: parent.height - 2 * gap
            height: width
            radius: width / 2
            y: gap
            // Never mirrored: on is always the knob at the right.
            x: control.checked ? parent.width - width - gap : gap
            color: !control.enabled ? control.colours.sliderHandleDisabled
                   : control.checked ? control.colours.selectionText : control.colours.sliderHandle
            border.color: control.checked ? "transparent" : control.colours.sliderHandleBorder
            Behavior on x { NumberAnimation { duration: 120 } }
        }
    }
    contentItem: Item {
        readonly property real room: control.text ? control.indicator.width + control.spacing : control.indicator.width
        implicitWidth: words.implicitWidth + room
        implicitHeight: words.implicitHeight
        CIconText {
            id: words
            x: control.mirrored ? parent.room : 0
            width: parent.width - parent.room
            height: parent.height
            alignment: Qt.AlignLeft
            mirrored: control.mirrored
            text: control.text
            font: control.font
            color: control.enabled ? control.colours.text : control.colours.textDisabled
        }
    }
}
