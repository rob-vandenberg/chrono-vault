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

// --- Version ------------------------------------------------------------
// CColourPicker.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 12 between its parts
// v0.0.14: Room for the place of the pointer with larger text
// v0.0.2: Initial release

// The colour picker: basic and custom colours, the field with hue and saturation and the strip with the value, the number fields, the new
// and the old colour, the HTML code with its alpha, and Pick Screen Color. Everything behind it waits while it is open, and every change
// is told at once (picked). Working with HSV the numbers entered are what counts; working with RGB, Hue, Sat and Val are calculated.
CDialog {
    id: picker
    // The colour it opens on, as {hue, saturation, value, alpha}; askFor() takes a plain colour.
    property var old: ({hue: 0, saturation: 0, value: 0, alpha: 255})
    property bool worksWithHsv: false
    property var hsv: old
    property color colour: CColourTools.colourOf(old)
    // The colour with its Hue, Sat and Val. Working with RGB, a colour that did not change keeps its numbers.
    readonly property var pickedHsv: worksWithHsv ? hsv : CColourTools.isSame(colour, CColourTools.colourOf(old)) ? old : CColourTools.hsvOf(colour)
    signal picked(color colour)
    property int nextCustom: 0
    title: qsTr("Choose color")
    isForgetting: true
    buttons: [{button: CStandardButton.Ok, enabled: !picking.isPicking}, {button: CStandardButton.Cancel, enabled: !picking.isPicking}]
    // As large as its contents.
    readonly property int fittedWidth: Math.max(1, Math.ceil(row.implicitWidth + 2 * edge))
    readonly property int fittedHeight: Math.max(1, Math.ceil(wantedHeight))
    width: fittedWidth
    height: fittedHeight
    minimumWidth: fittedWidth
    maximumWidth: fittedWidth
    minimumHeight: fittedHeight
    maximumHeight: fittedHeight
    firstItem: basic

    function askFor(colour) { askForHsv(CColourTools.hsvOf(colour)) }
    function askForHsv(numbers) {
        old = numbers
        basic.selected = -1
        custom.selected = -1
        setColour(CColourTools.colourOf(numbers))
        if (worksWithHsv)
            setHsv(numbers)
        open()
        // Opening on exactly a basic or a custom colour selects that cell.
        for (const grid of [basic, custom]) {
            const cell = grid.colours_.findIndex(each => CColourTools.isSameWithoutAlpha(each, colour))
            if (cell < 0)
                continue
            grid.current = cell
            grid.selected = cell
            if (grid === custom)
                nextCustom = cell
            grid.forceActiveFocus()
            return
        }
    }
    function setHsv(numbers) {
        hsv = numbers
        colour = CColourTools.colourOf(numbers)
        picked(colour)
    }
    function setColour(given) {
        const before = hsv
        colour = given
        const alpha = Math.round(given.a * 255)
        // The same red, green and blue, as when only the alpha changes: the numbers entered stay.
        if (worksWithHsv && CColourTools.isSameWithoutAlpha(given, CColourTools.colourOf(before)))
            hsv = Object.assign({}, before, {alpha: alpha})
        else if (worksWithHsv)
            hsv = CColourTools.hsvOf(given)
        else
            hsv = {hue: Math.max(0, given.hsvHue) * 360, saturation: given.hsvSaturation * 255, value: given.hsvValue * 255, alpha: alpha}
        picked(colour)
    }
    function changed(what, number) { setHsv(Object.assign({}, hsv, {[what]: number})) }
    function part(red, green, blue, alpha) {
        const now = colour
        setColour(Qt.rgba((red ?? Math.round(now.r * 255)) / 255, (green ?? Math.round(now.g * 255)) / 255,
                          (blue ?? Math.round(now.b * 255)) / 255, (alpha ?? Math.round(now.a * 255)) / 255))
    }
    function keepAlpha(given) { return CColourTools.withAlpha(given, Math.round(colour.a * 255)) }

    CScreenColourPicking {
        id: picking
        property var before: null
        onColourUnderPointer: (colour, place) => {
            where.text = qsTr("Cursor at %1, %2\nPress ESC to cancel").arg(place.x).arg(place.y)
            const at = field.mapFromGlobal(place)
            field.isCrossHidden = field.contains(at)
            picker.setColour(picker.keepAlpha(colour))
        }
        onFinished: taken => {
            if (!taken)
                picker.worksWithHsv ? picker.setHsv(picking.before.hsv) : picker.setColour(picking.before.colour)
            where.text = ""
            field.isCrossHidden = false
        }
    }
    component Number: CNumberField {
        required property int number
        property int most: 255
        signal entered(int value)
        from: 0
        to: most
        value: number
        onNumberChanged: value = number
        onValueModified: { entered(value); value = Qt.binding(() => number) }
    }
    component Label: CLabel {
        alignment: Qt.AlignRight
        Layout.fillWidth: true
    }

    CExactRow {
        id: row
        gap: 12 * CScale.factor
        CExactColumn {
            gap: 6 * CScale.factor
            Layout.fillHeight: true
            Label { text: qsTr("&Basic colors"); buddy: basic; alignment: Qt.AlignLeft }
            CColourGrid {
                id: basic
                colours_: CColourTools.basicColours
                Accessible.name: qsTr("Basic colors")
                onTaken: cell => { custom.selected = -1; picker.setColour(picker.keepAlpha(colours_[cell])) }
            }
            CButton {
                visible: picking.canReadScreen
                enabled: !picking.isPicking
                text: qsTr("&Pick Screen Color")
                Layout.fillWidth: true
                onClicked: {
                    picking.before = {colour: picker.colour, hsv: picker.hsv}
                    picking.start(picker)
                }
            }
            CText { id: where; Layout.preferredHeight: (34 + 2 * CScale.moreLine) * CScale.factor; Layout.fillWidth: true }
            Item { Layout.fillHeight: true; implicitWidth: 1 }
            Label { text: qsTr("&Custom colors"); buddy: custom; alignment: Qt.AlignLeft }
            CColourGrid {
                id: custom
                rows: 2
                takesDrops: true
                colours_: CColourTools.customColours
                Accessible.name: qsTr("Custom colors")
                onTaken: cell => { basic.selected = -1; picker.setColour(picker.keepAlpha(colours_[cell])) }
                onCurrentChosen: cell => picker.nextCustom = cell
                onDropped: (cell, colour) => CColourTools.setCustomColour(cell, colour)
            }
            CButton {
                text: qsTr("&Add to Custom Colors")
                enabled: !picking.isPicking
                Layout.fillWidth: true
                onClicked: {
                    CColourTools.setCustomColour(picker.nextCustom, picker.colour)
                    picker.nextCustom = (picker.nextCustom + 1) % 16
                }
            }
        }
        CExactColumn {
            gap: 12 * CScale.factor
            Layout.fillHeight: true
            CExactRow {
                gap: 12 * CScale.factor
                Item {
                    id: field
                    property bool isCrossHidden: false
                    implicitWidth: Math.round(220 * CScale.factor) + 2
                    implicitHeight: Math.round(200 * CScale.factor) + 2
                    Accessible.role: Accessible.Graphic
                    Accessible.name: qsTr("Hue and saturation")
                    Rectangle {
                        id: hues
                        anchors.fill: parent
                        anchors.margins: 1
                        clip: true
                        gradient: Gradient {
                            orientation: Gradient.Horizontal
                            GradientStop { position: 0; color: CColourTools.hues[0] }
                            GradientStop { position: 1 / 6; color: CColourTools.hues[1] }
                            GradientStop { position: 2 / 6; color: CColourTools.hues[2] }
                            GradientStop { position: 3 / 6; color: CColourTools.hues[3] }
                            GradientStop { position: 4 / 6; color: CColourTools.hues[4] }
                            GradientStop { position: 5 / 6; color: CColourTools.hues[5] }
                            GradientStop { position: 1; color: CColourTools.hues[6] }
                        }
                        Rectangle {
                            // Downwards less colour, to the grey of the same value.
                            anchors.fill: parent
                            readonly property color grey: Qt.hsva(0, 0, 200 / 255, 1)
                            gradient: Gradient {
                                GradientStop { position: 0; color: Qt.alpha(hues.children[0].grey, 0) }
                                GradientStop { position: 1; color: hues.children[0].grey }
                            }
                        }
                        Item {
                            visible: !field.isCrossHidden
                            x: (360 - picker.hsv.hue) * (hues.width - 1) / 360
                            y: (255 - picker.hsv.saturation) * (hues.height - 1) / 255
                            readonly property real thick: Math.round(2 * CScale.factor)
                            readonly property real half: Math.round(10 * CScale.factor)
                            Rectangle { x: -parent.half; y: -parent.thick / 2; width: 2 * parent.half; height: parent.thick; color: CColourTools.cross }
                            Rectangle { y: -parent.half; x: -parent.thick / 2; height: 2 * parent.half; width: parent.thick; color: CColourTools.cross }
                        }
                    }
                    CColourFrame {}
                    MouseArea {
                        anchors.fill: hues
                        preventStealing: true
                        function pick(mouse) {
                            const x = Math.max(0, Math.min(1, mouse.x / (width - 1))), y = Math.max(0, Math.min(1, mouse.y / (height - 1)))
                            picker.setHsv({hue: Math.min(359, Math.round(360 - x * 360)), saturation: Math.round(255 - y * 255),
                                           value: picker.hsv.value, alpha: picker.hsv.alpha})
                        }
                        onPressed: mouse => pick(mouse)
                        onPositionChanged: mouse => pick(mouse)
                    }
                }
                Item {
                    id: strip
                    implicitWidth: Math.round(26 * CScale.factor)
                    Layout.fillHeight: true
                    Accessible.role: Accessible.Graphic
                    Accessible.name: qsTr("Value")
                    Item {
                        width: Math.round(20 * CScale.factor)
                        height: parent.height
                        Rectangle {
                            id: values
                            anchors.fill: parent
                            anchors.margins: 1
                            gradient: Gradient {
                                GradientStop { position: 0; color: Qt.hsva(picker.hsv.hue / 360, picker.hsv.saturation / 255, 1, 1) }
                                GradientStop { position: 1; color: Qt.hsva(0, 0, 0, 1) }
                            }
                        }
                        CColourFrame {}
                    }
                    // Points at the value.
                    CArrow {
                        x: 18 * CScale.factor
                        y: 1 + (255 - picker.hsv.value) * (values.height - 1) / 255 - height / 2
                        rotation: 90
                        color: picker.CStyle.colours.text
                    }
                    MouseArea {
                        anchors.fill: parent
                        preventStealing: true
                        function pick(mouse) { picker.changed("value", Math.round(255 - Math.max(0, Math.min(1, (mouse.y - 1) / (values.height - 1))) * 255)) }
                        onPressed: mouse => pick(mouse)
                        onPositionChanged: mouse => pick(mouse)
                    }
                }
            }
            Item { Layout.fillHeight: true; implicitWidth: 1 }
            CExactRow {
                gap: 12 * CScale.factor
                Item {
                    id: preview
                    implicitWidth: 60 * CScale.factor
                    Layout.preferredWidth: implicitWidth
                    Layout.fillHeight: true
                    Accessible.role: Accessible.Graphic
                    Accessible.name: qsTr("New and old color")
                    CColourPatch { x: 1; y: 1; width: parent.width - 2; height: (parent.height - 2) / 2; square: 8 * CScale.factor; colour: picker.colour }
                    CColourPatch { id: oldHalf; x: 1; y: 1 + (parent.height - 2) / 2; width: parent.width - 2; height: (parent.height - 2) / 2; square: 8 * CScale.factor; colour: CColourTools.colourOf(picker.old) }
                    CColourFrame {}
                    HoverHandler { id: over; readonly property bool isOld: hovered && point.position.y >= oldHalf.y }
                    CToolTip { visible: over.isOld; text: qsTr("Click to go back to the old color") }
                    MouseArea {
                        anchors.fill: parent
                        property point from
                        property bool hasDragged: false
                        onPressed: mouse => { from = Qt.point(mouse.x, mouse.y); hasDragged = false }
                        onPositionChanged: mouse => {
                            if (hasDragged || Math.abs(mouse.x - from.x) + Math.abs(mouse.y - from.y) < Application.styleHints.startDragDistance)
                                return
                            hasDragged = true
                            CColourTools.drag(preview, picker.colour)
                        }
                        onReleased: mouse => {
                            if (hasDragged || from.y < oldHalf.y || mouse.y < oldHalf.y || !containsMouse)
                                return
                            picker.worksWithHsv ? picker.setHsv(picker.old) : picker.setColour(oldHalf.colour)
                        }
                    }
                    DropArea {
                        anchors.fill: parent
                        onEntered: drag => drag.accepted = drag.hasColor && drag.source !== preview
                        onDropped: drop => { if (drop.hasColor) { picker.setColour(picker.keepAlpha(drop.colorData)); drop.accept(Qt.CopyAction) } }
                    }
                }
                GridLayout {
                    columns: 4
                    columnSpacing: 6 * CScale.factor
                    rowSpacing: 6 * CScale.factor
                    Label { text: qsTr("Hu&e:"); buddy: hue }
                    Number { id: hue; most: 359; number: Math.round(picker.hsv.hue) % 360; Accessible.name: CMnemonics.plain(qsTr("Hu&e:")); onEntered: value => picker.changed("hue", value) }
                    Label { text: qsTr("&Red:"); buddy: red }
                    Number { id: red; number: Math.round(picker.colour.r * 255); Accessible.name: CMnemonics.plain(qsTr("&Red:")); onEntered: value => picker.part(value) }
                    Label { text: qsTr("&Sat:"); buddy: saturation }
                    Number { id: saturation; number: Math.round(picker.hsv.saturation); Accessible.name: CMnemonics.plain(qsTr("&Sat:")); onEntered: value => picker.changed("saturation", value) }
                    Label { text: qsTr("&Green:"); buddy: green }
                    Number { id: green; number: Math.round(picker.colour.g * 255); Accessible.name: CMnemonics.plain(qsTr("&Green:")); onEntered: value => picker.part(null, value) }
                    Label { text: qsTr("&Val:"); buddy: value }
                    Number { id: value; number: Math.round(picker.hsv.value); Accessible.name: CMnemonics.plain(qsTr("&Val:")); onEntered: value => picker.changed("value", value) }
                    Label { text: qsTr("Bl&ue:"); buddy: blue }
                    Number { id: blue; number: Math.round(picker.colour.b * 255); Accessible.name: CMnemonics.plain(qsTr("Bl&ue:")); onEntered: value => picker.part(null, null, value) }
                    Label { text: qsTr("A&lpha channel:"); buddy: alpha; Layout.columnSpan: 3 }
                    Number { id: alpha; number: Math.round(picker.colour.a * 255); Accessible.name: CMnemonics.plain(qsTr("A&lpha channel:")); onEntered: value => picker.part(null, null, null, value) }
                    Label { text: qsTr("&HTML:"); buddy: code }
                    CTextField {
                        id: code
                        Layout.columnSpan: 3
                        Layout.fillWidth: true
                        Accessible.name: CMnemonics.plain(qsTr("&HTML:"))
                        validator: RegularExpressionValidator { regularExpression: /\s*#?[0-9A-Fa-f]{0,8}\s*/ }
                        readonly property string own: CColourTools.code(picker.colour)
                        onOwnChanged: if (!isTyping) text = own
                        property bool isTyping: false
                        Component.onCompleted: text = own
                        onTextEdited: {
                            const typed = CColourTools.fromCode(text)
                            if (typed === undefined || CColourTools.isSame(typed, picker.colour))
                                return
                            isTyping = true
                            picker.setColour(typed)
                            isTyping = false
                        }
                        onActiveFocusChanged: if (!activeFocus) text = own
                        // Enter puts the code back and does not close the picker.
                        Keys.onReturnPressed: text = own
                        Keys.onEnterPressed: text = own
                    }
                }
            }
        }
    }
}
