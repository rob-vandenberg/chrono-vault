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
import QtQuick.Layouts

// --- Version ------------------------------------------------------------
// CScaleSlider.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 12 from the slider to its value
// v0.0.17: neededTextWidth and textWidth, for sliders that stand below each other
// v0.0.2: Initial release

// A scale: the slider as long as its row, and at its right edge its value as "words" writes it, always as wide as the widest value, so
// the slider keeps its length. Only the arrow keys move it; its value counts when it is released.
RowLayout {
    id: scale
    property real from: 50
    property real to: 200
    property real step: 5
    property real tickEvery: 25
    property real largerTick: NaN
    property real value: 100
    property var words: value => value + "%"
    property alias slider: slider
    // The room its own widest value needs, and the room it keeps for it. Sliders below each other are equally long with the same room.
    readonly property real neededTextWidth: Math.ceil(widest.advanceWidth * CScale.factor) + 1
    property real textWidth: neededTextWidth
    signal chosen(real value)
    spacing: 12 * CScale.factor
    onValueChanged: slider.value = value
    CSlider {
        id: slider
        from: scale.from
        to: scale.to
        stepSize: scale.step
        snapMode: T.Slider.SnapAlways
        tickEvery: scale.tickEvery
        largerTick: scale.largerTick
        Layout.fillWidth: true
        Component.onCompleted: value = scale.value
        onPressedChanged: if (!pressed && value !== scale.value) scale.chosen(value)
        onMoved: if (!pressed) scale.chosen(value)
        Keys.onPressed: event => {
            if ([Qt.Key_PageUp, Qt.Key_PageDown, Qt.Key_Home, Qt.Key_End].includes(event.key))
                event.accepted = false
        }
    }
    CText {
        id: shown
        text: scale.words(slider.value)
        horizontalAlignment: Text.AlignRight
        Layout.preferredWidth: scale.textWidth
        Layout.alignment: Qt.AlignTop
        TextMetrics { id: widest; font: shown.font; text: scale.words(scale.to) }
    }
}
