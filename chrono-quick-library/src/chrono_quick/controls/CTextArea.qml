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
// CTextArea.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: Its scroll bars stand beside the text and beside each other
// v0.0.4: A text that wraps takes the width of its room
// v0.0.2: Initial release

// A field for several lines of text, which scrolls when the text is longer.
T.Pane {
    id: control
    property alias text: typed.text
    property alias placeholderText: typed.placeholderText
    property alias wrapMode: typed.wrapMode
    property alias readOnly: typed.readOnly
    property alias textFormat: typed.textFormat
    property alias cursorPosition: typed.cursorPosition
    property alias inputMethodHints: typed.inputMethodHints
    readonly property alias selectedText: typed.selectedText
    readonly property alias length: typed.length
    readonly property alias canPaste: typed.canPaste
    readonly property alias lineCount: typed.lineCount
    signal editingFinished()
    signal linkActivated(string link)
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

    // Text that wraps is as wide as its room: a width of its own would follow the lines, and the lines the width.
    implicitWidth: typed.wrapMode !== TextEdit.NoWrap ? implicitBackgroundWidth
                   : Math.max(implicitBackgroundWidth, typed.implicitWidth * CScale.factor + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight, typed.implicitHeight * CScale.factor + topPadding + bottomPadding)
    padding: 1
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)

    Flickable {
        id: view
        parent: control
        x: control.leftPadding + (control.mirrored && hasVertical ? bar.width : 0)
        y: control.topPadding
        // The scroll bars stand beside the text, never over it.
        width: control.availableWidth - (hasVertical ? bar.width : 0)
        height: control.availableHeight - (hasHorizontal ? lyingBar.height : 0)
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        contentWidth: typed.width * CScale.factor
        contentHeight: typed.height * CScale.factor
        // Seen a moment later: the height of the text follows its width, and the width the scroll bar.
        property bool hasVertical: false
        property bool hasHorizontal: false
        readonly property real wordsHeight: typed.implicitHeight * CScale.factor
        readonly property real wordsWidth: typed.wrapMode === TextEdit.NoWrap ? typed.implicitWidth * CScale.factor : 0
        function look() {
            // Each bar takes room of the other one.
            const wide = control.availableWidth + 1, high = control.availableHeight + 1
            hasHorizontal = wordsWidth > wide || (wordsWidth > wide - bar.width && wordsHeight > high)
            hasVertical = wordsHeight > high - (hasHorizontal ? lyingBar.height : 0)
        }
        onWordsHeightChanged: Qt.callLater(look)
        onWordsWidthChanged: Qt.callLater(look)
        Connections {
            target: control
            function onAvailableWidthChanged() { Qt.callLater(view.look) }
            function onAvailableHeightChanged() { Qt.callLater(view.look) }
        }
        T.ScrollBar.vertical: CScrollBar {
            id: bar
            parent: control
            policy: view.hasVertical ? T.ScrollBar.AlwaysOn : T.ScrollBar.AlwaysOff
            x: control.mirrored ? control.leftPadding : control.width - control.rightPadding - width
            y: control.topPadding
            height: view.height
        }
        T.ScrollBar.horizontal: CScrollBar {
            id: lyingBar
            parent: control
            policy: view.hasHorizontal ? T.ScrollBar.AlwaysOn : T.ScrollBar.AlwaysOff
            x: view.x
            y: control.height - control.bottomPadding - height
            width: view.width
        }
        function follow() {
            const at = typed.cursorRectangle
            const top = at.y * CScale.factor
            const bottom = (at.y + at.height) * CScale.factor
            if (top < contentY)
                contentY = Math.max(0, top)
            else if (bottom > contentY + height)
                contentY = bottom - height
            if (typed.wrapMode !== TextEdit.NoWrap)
                return
            const left = (at.x - typed.leftPadding) * CScale.factor
            const right = (at.x + at.width + typed.rightPadding) * CScale.factor
            if (left < contentX)
                contentX = Math.max(0, left)
            else if (right > contentX + width)
                contentX = right - width
        }
        T.TextArea {
            id: typed
            focus: true
            readonly property real room: view.width / CScale.factor
            width: wrapMode === TextEdit.NoWrap ? Math.max(room, implicitWidth) : room
            height: Math.max(view.height / CScale.factor, implicitHeight)
            scale: CScale.factor
            transformOrigin: Item.TopLeft
            padding: 6
            implicitWidth: contentWidth + leftPadding + rightPadding
            implicitHeight: contentHeight + topPadding + bottomPadding
            font: control.font
            color: enabled ? control.CStyle.colours.fieldText : control.CStyle.colours.textDisabled
            selectionColor: control.CStyle.colours.selectionBackground
            selectedTextColor: control.CStyle.colours.selectionText
            placeholderTextColor: control.CStyle.colours.textPlaceholder
            wrapMode: TextEdit.Wrap
            Accessible.name: control.Accessible.name
            T.ContextMenu.menu: CTextMenu { editor: typed }
            // The frame's own keys first: a text only read scrolls with them.
            Keys.forwardTo: [control]
            onCursorRectangleChanged: if (activeFocus) view.follow()
            onEditingFinished: control.editingFinished()
            onLinkActivated: link => control.linkActivated(link)
            Text {
                x: typed.leftPadding
                y: typed.topPadding
                width: typed.width - typed.leftPadding - typed.rightPadding
                text: typed.placeholderText
                font: typed.font
                color: typed.placeholderTextColor
                visible: !typed.length && !typed.preeditText
                wrapMode: Text.Wrap
                Accessible.ignored: true
            }
        }
    }
    background: CFieldPanel {
        implicitWidth: 120 * CScale.factor
        implicitHeight: 24 * CScale.factor
        focused: typed.activeFocus
    }
}
