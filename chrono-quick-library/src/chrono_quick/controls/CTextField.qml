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
// CTextField.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// A field for one line of text. It answers as the text itself does: its properties, signals and functions are those of the text in it.
T.Pane {
    id: control
    property alias text: typed.text
    property alias placeholderText: typed.placeholderText
    property alias horizontalAlignment: typed.horizontalAlignment
    property alias readOnly: typed.readOnly
    property alias inputMethodHints: typed.inputMethodHints
    property alias cursorPosition: typed.cursorPosition
    readonly property alias selectedText: typed.selectedText
    readonly property alias selectionStart: typed.selectionStart
    readonly property alias selectionEnd: typed.selectionEnd
    readonly property alias length: typed.length
    readonly property alias canPaste: typed.canPaste
    readonly property alias preeditText: typed.preeditText
    property alias echoMode: typed.echoMode
    property alias validator: typed.validator
    property alias maximumLength: typed.maximumLength
    readonly property alias displayText: typed.displayText
    readonly property alias acceptableInput: typed.acceptableInput
    property bool isWrong: false // its text in the colour of an alarm
    signal accepted()
    signal textEdited()
    signal editingFinished()
    function clear() { typed.clear() }
    function selectAll() { typed.selectAll() }
    function select(start: int, end: int) { typed.select(start, end) }
    function deselect() { typed.deselect() }
    function cut() { typed.cut() }
    function copy() { typed.copy() }
    function paste() { typed.paste() }
    function undo() { typed.undo() }
    function redo() { typed.redo() }
    function insert(position: int, words: string) { typed.insert(position, words) }
    function remove(start: int, end: int) { typed.remove(start, end) }

    implicitWidth: implicitBackgroundWidth
    implicitHeight: Math.max(implicitBackgroundHeight, typed.contentHeight * CScale.factor + topPadding + bottomPadding)
    padding: 4 * CScale.factor
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)

    T.TextField {
        id: typed
        // Under what a window lays over the field, such as the eye of a password.
        parent: control
        focus: true
        width: control.width / CScale.factor
        height: control.height / CScale.factor
        scale: CScale.factor
        transformOrigin: Item.TopLeft
        leftPadding: control.leftPadding / CScale.factor
        rightPadding: control.rightPadding / CScale.factor
        topPadding: control.topPadding / CScale.factor
        bottomPadding: control.bottomPadding / CScale.factor
        font: control.font
        color: !enabled ? control.CStyle.colours.textDisabled
               : control.isWrong ? control.CStyle.colours.textAlarm : control.CStyle.colours.fieldText
        selectionColor: control.CStyle.colours.selectionBackground
        selectedTextColor: control.CStyle.colours.selectionText
        placeholderTextColor: control.CStyle.colours.textPlaceholder
        verticalAlignment: TextInput.AlignVCenter
        Accessible.name: control.Accessible.name
        Accessible.description: control.Accessible.description
        T.ContextMenu.menu: CTextMenu { editor: typed }
        onAccepted: control.accepted()
        onTextEdited: control.textEdited()
        onEditingFinished: control.editingFinished()
        Text {
            x: typed.leftPadding
            width: typed.width - typed.leftPadding - typed.rightPadding
            height: typed.height
            text: typed.placeholderText
            font: typed.font
            color: typed.placeholderTextColor
            horizontalAlignment: typed.effectiveHorizontalAlignment
            verticalAlignment: Text.AlignVCenter
            visible: !typed.length && !typed.preeditText
            elide: Text.ElideRight
            Accessible.ignored: true
        }
    }
    background: CFieldPanel {
        implicitWidth: 120 * CScale.factor
        implicitHeight: (control.Window.window !== null && control.Window.window.dialogDesign === true ? 28 : 24) * CScale.factor
        focused: typed.activeFocus
    }
}
