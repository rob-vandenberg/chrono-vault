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
// CNumberField.qml 0.0.5

// --- Version history ----------------------------------------------------
// v0.0.5: After Enter it still follows the value it was given
// v0.0.2: Initial release

// A field for a number, with an arrow for more and one for less.
T.SpinBox {
    id: control
    implicitWidth: 120 * CScale.factor
    implicitHeight: Math.max(contentItem.implicitHeight + topPadding + bottomPadding, implicitBackgroundHeight)
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)
    padding: 4 * CScale.factor
    rightPadding: padding + (mirrored ? 0 : up.indicator.width)
    leftPadding: padding + (mirrored ? up.indicator.width : 0)
    editable: true
    wheelEnabled: false
    hoverEnabled: true
    validator: IntValidator {
        locale: control.locale.name
        bottom: Math.min(control.from, control.to)
        top: Math.max(control.from, control.to)
    }
    contentItem: FocusScope {
        z: 2
        property alias text: typed.text
        readonly property alias displayText: typed.displayText
        readonly property alias acceptableInput: typed.acceptableInput
        property alias cursorPosition: typed.cursorPosition
        implicitWidth: typed.implicitWidth * CScale.factor
        implicitHeight: typed.implicitHeight * CScale.factor
        TextInput {
            id: typed
            focus: true
            width: parent.width / CScale.factor
            height: parent.height / CScale.factor
            scale: CScale.factor
            transformOrigin: Item.TopLeft
            text: control.displayText
            font: control.font
            color: control.enabled ? control.CStyle.colours.fieldText : control.CStyle.colours.textDisabled
            selectionColor: control.CStyle.colours.selectionBackground
            selectedTextColor: control.CStyle.colours.selectionText
            verticalAlignment: Qt.AlignVCenter
            readOnly: !control.editable
            selectByMouse: true
            validator: control.validator
            inputMethodHints: control.inputMethodHints
            clip: true
            // Enter also presses the default button of a dialog, so the number that was typed counts before that.
            Keys.onPressed: event => {
                event.accepted = false
                if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter)
                    control.take()
            }
        }
    }
    // What was typed is its value from now on.
    function take() {
        if (!contentItem.acceptableInput)
            return
        const number = valueFromText(contentItem.text, locale)
        if (number === value)
            return
        // As one step of its own: "value = number" would end what it follows, such as the setting it shows.
        const step = stepSize
        stepSize = from <= to ? number - value : value - number
        increase()
        stepSize = step
        valueModified()
    }
    component Step: Rectangle {
        property bool isDown: false
        property bool isUp: false
        implicitWidth: Math.round(18 * CScale.factor)
        width: implicitWidth
        height: Math.floor(control.height / 2) - 1
        x: control.mirrored ? 1 : control.width - width - 1
        color: isDown ? control.CStyle.colours.buttonPressed : "transparent"
        CArrow {
            anchors.centerIn: parent
            rotation: parent.isUp ? 180 : 0
            size: 6 * CScale.factor
            color: parent.enabled ? control.CStyle.colours.icon : control.CStyle.colours.textDisabled
        }
    }
    up.indicator: Step { y: 1; isUp: true; isDown: control.up.pressed }
    down.indicator: Step { y: control.height - height - 1; isDown: control.down.pressed }
    background: CFieldPanel {
        implicitHeight: (control.Window.window !== null && control.Window.window.dialogDesign === true ? 28 : 24) * CScale.factor
        focused: control.activeFocus
    }
}
