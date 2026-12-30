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
// CSlider.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// A slider, with a tick mark at every "tickEvery" and a larger one at "largerTick" when they are given.
T.Slider {
    id: control
    property real tickEvery: 0
    property real largerTick: NaN
    readonly property CColours colours: CStyle.colours
    readonly property real tickRoom: tickEvery > 0 ? 10 * CScale.factor : 0
    implicitWidth: (horizontal ? 160 : 17) * CScale.factor + leftPadding + rightPadding
    implicitHeight: (horizontal ? 17 * CScale.factor + tickRoom : 160 * CScale.factor) + topPadding + bottomPadding
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)
    wheelEnabled: false
    readonly property real thick: 17 * CScale.factor
    handle: Rectangle {
        x: control.leftPadding + (control.horizontal ? control.visualPosition * (control.availableWidth - width) : (control.thick - width) / 2)
        y: control.topPadding + (control.horizontal ? (control.thick - height) / 2 : control.visualPosition * (control.availableHeight - height))
        implicitWidth: Math.round(13 * CScale.factor)
        implicitHeight: implicitWidth
        radius: Math.round(2 * CScale.factor)
        color: !control.enabled ? control.colours.sliderHandleDisabled
               : control.pressed ? Qt.darker(control.colours.sliderHandle, 1.1) : control.colours.sliderHandle
        border.width: control.visualFocus && control.colours.isHighContrast ? 2 : 1
        border.color: control.visualFocus ? control.colours.focusRing
                      : control.enabled ? control.colours.sliderHandleBorder : control.colours.sliderHandleBorderDisabled
    }
    background: Item {
        Rectangle {
            id: groove
            x: control.leftPadding + (control.horizontal ? 0 : (control.thick - width) / 2)
            y: control.topPadding + (control.horizontal ? (control.thick - height) / 2 : 0)
            width: control.horizontal ? control.availableWidth : Math.round(5 * CScale.factor)
            height: control.horizontal ? Math.round(5 * CScale.factor) : control.availableHeight
            radius: Math.round(2 * CScale.factor)
            color: control.enabled ? control.colours.sliderGroove : control.colours.sliderGrooveDisabled
            Rectangle {
                x: control.horizontal && control.mirrored ? parent.width - width : 0
                width: control.horizontal ? control.position * parent.width : parent.width
                height: control.horizontal ? parent.height : control.position * parent.height
                y: control.horizontal ? 0 : parent.height - height
                radius: parent.radius
                color: control.enabled ? control.colours.sliderFill : control.colours.sliderFillDisabled
            }
        }
        // One loop draws every mark, the larger one too, so all stand exactly below the middle of the handle at their value.
        Repeater {
            model: control.tickEvery > 0 && control.horizontal ? Math.floor((control.to - control.from) / control.tickEvery + 0.001) + 1 : 0
            Rectangle {
                required property int index
                readonly property real value: control.from + index * control.tickEvery
                readonly property bool isLarger: Math.abs(value - control.largerTick) < 0.001
                readonly property real part: (value - control.from) / (control.to - control.from)
                readonly property real place: control.mirrored ? 1 - part : part
                width: isLarger ? Math.max(2, Math.round(2 * CScale.factor)) : 1
                height: (isLarger ? 8 : 5) * CScale.factor
                x: Math.round(control.leftPadding + control.handle.width / 2 + place * (control.availableWidth - control.handle.width) - width / 2)
                y: control.topPadding + control.thick + CScale.factor
                color: control.enabled ? (isLarger ? control.colours.sliderTickAlternate : control.colours.sliderTick)
                                       : isLarger ? control.colours.sliderTickAlternateDisabled : control.colours.sliderTickDisabled
            }
        }
    }
}
