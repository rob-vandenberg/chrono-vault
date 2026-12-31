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
// CTable.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 18 above the text of an empty table
// v0.0.14: Rows, head and given widths grow with larger text
// v0.0.11: The menu key and Shift+F10 ask for the menu of a row; a column is as wide as its head
// v0.0.2: Initial release

// A table: a header that sorts and whose columns can be made wider, and rows that are chosen with the mouse and the keys. Each column:
// {title, role, width (at 100% and text of 10 points; the first one without gets the rest), isRight (its texts stand at the right)}. The model has the roles;
// "iconRole" names the icon before the first column.
T.Control {
    id: table
    property var columns: []
    property alias model: list.model
    property alias count: list.count
    property alias currentIndex: list.currentIndex
    property alias view: list
    property string iconRole: ""
    // The rows that are chosen, by their numbers; with "isMultiple" there can be more than one.
    property bool isMultiple: false
    property var selected: []
    property bool isSortable: true
    property string sortedBy: ""
    property bool isDescending: false
    property bool hasAlternateRows: false
    // The text of a row, for finding it by typing: function(row).
    property var textOf: null
    property string emptyText: ""
    // Widths the user gave, by role, at 100% and text of 10 points.
    property var widths: ({})
    signal sortAsked(string role)
    signal activated(int row)
    signal chosen()
    signal menuAsked(int row, point at)
    focusPolicy: Qt.StrongFocus
    implicitWidth: 400 * CScale.factor
    implicitHeight: 200 * CScale.factor
    Accessible.role: Accessible.Table
    readonly property CColours colours: CStyle.colours
    readonly property real room: list.width - (bar.visible ? bar.width : 0)

    // A width that is given grows with the UI scaling and with larger text.
    readonly property real growth: CScale.factor * CScale.textGrowth
    // What the words of a column's head need, with the arrow of a sorted column.
    function headWidth(column, font = headFont) {
        void font.font // so that what uses it follows larger text
        return (Math.ceil(font.advanceWidth(column.title ?? "")) + 28) * CScale.factor
    }
    FontMetrics { id: headFont; font: measured.font }
    CText { id: measured; visible: false }
    function widthOf(column) {
        // Never narrower than its head, whatever the language, until the user makes it so.
        const given = each => widths[each.role] !== undefined ? widths[each.role] * growth
                              : each.width !== undefined ? Math.max(each.width * growth, headWidth(each)) : undefined
        const heads = each => Math.min(given(each), headWidth(each))
        let all = 0, words = 0, free = 0
        for (const each of columns) {
            if (given(each) === undefined) {
                ++free
                continue
            }
            all += given(each)
            words += heads(each)
        }
        // In a narrow window every column gives a part, so that none falls outside: first what its head doesn't need.
        const left = room - 90 * growth * free
        const fitted = each => all <= left ? given(each)
                               : words < left && all > words ? heads(each) + (given(each) - heads(each)) * (left - words) / (all - words)
                               : heads(each) * Math.max(0.2, left / words)
        if (given(column) !== undefined)
            return Math.floor(fitted(column))
        let taken = 0
        for (const each of columns)
            taken += given(each) !== undefined ? fitted(each) : 0
        return Math.floor((room - taken) / free)
    }
    readonly property bool hasFreeColumn: columns.some(each => (widths[each.role] ?? each.width) === undefined)
    // Moves the line right of a column: that column gets wider and the next one narrower. `before`: all widths when it was taken.
    function moveLine(at, before, by) {
        const next = at + 1 < columns.length ? at + 1 : -1
        const most = next < 0 ? Infinity : before[next] - 40 * CScale.factor
        by = Math.max(40 * CScale.factor - before[at], Math.min(most, by))
        const given = {}
        columns.forEach((each, index) => {
            if ((widths[each.role] ?? each.width) !== undefined)
                given[each.role] = (before[index] + (index === at ? by : index === next ? -by : 0)) / growth
        })
        widths = Object.assign({}, widths, given)
    }
    function isSelected(row) { return selected.includes(row) }
    function select(row, modifiers) {
        if (row < 0 || row >= count)
            return
        if (isMultiple && (modifiers & Qt.ShiftModifier)) {
            const from = Math.min(anchor, row), to = Math.max(anchor, row)
            selected = Array.from({length: to - from + 1}, (_, index) => from + index)
        } else if (isMultiple && (modifiers & Qt.ControlModifier)) {
            selected = isSelected(row) ? selected.filter(each => each !== row) : selected.concat([row])
            anchor = row
        } else {
            selected = [row]
            anchor = row
        }
        currentIndex = row
        list.positionViewAtIndex(row, ListView.Contain)
        chosen()
    }
    function clear() { selected = []; currentIndex = -1; anchor = 0; chosen() }
    property int anchor: 0
    property string typed
    // Another list has other rows.
    onModelChanged: if (selected.length > 0) clear()
    onSelectedChanged: keeper.keep(selected, currentIndex)
    onCurrentIndexChanged: keeper.keep(selected, currentIndex)
    CRowKeeper {
        id: keeper
        model: table.model
        onMoved: (rows, current) => {
            const isLess = rows.length !== table.selected.length
            table.selected = Array.from(rows)
            table.currentIndex = current
            table.anchor = Math.max(0, current)
            if (isLess)
                table.chosen()
        }
    }
    Timer { id: typing; interval: 1000; onTriggered: table.typed = "" }
    Keys.onPressed: event => {
        const page = Math.max(1, Math.floor(list.height / rowHeight) - 1)
        const moves = {[Qt.Key_Up]: -1, [Qt.Key_Down]: 1, [Qt.Key_PageUp]: -page, [Qt.Key_PageDown]: page, [Qt.Key_Home]: -count, [Qt.Key_End]: count}
        if (moves[event.key] !== undefined && !(event.modifiers & (Qt.AltModifier | Qt.ControlModifier))) {
            event.accepted = true
            select(Math.max(0, Math.min(count - 1, currentIndex + moves[event.key])), event.modifiers & Qt.ShiftModifier)
        } else if (event.key === Qt.Key_A && event.modifiers === Qt.ControlModifier && isMultiple) {
            event.accepted = true
            selected = Array.from({length: count}, (_, index) => index)
            chosen()
        } else if ((event.key === Qt.Key_Return || event.key === Qt.Key_Enter) && currentIndex >= 0) {
            event.accepted = true
            activated(currentIndex)
        } else if (event.key === Qt.Key_Menu || (event.key === Qt.Key_F10 && event.modifiers === Qt.ShiftModifier)) {
            // The menu of a right click, below the row that has the keyboard.
            event.accepted = true
            if (currentIndex < 0)
                return
            if (!isSelected(currentIndex))
                select(currentIndex, 0)
            list.positionViewAtIndex(currentIndex, ListView.Contain)
            menuAsked(currentIndex, list.mapToItem(table, 6 * CScale.factor, (currentIndex + 1) * rowHeight - list.contentY + list.originY))
        } else if (textOf && event.text.length === 1 && (event.text > " " || (event.text === " " && typed !== "")) && !(event.modifiers & (Qt.AltModifier | Qt.ControlModifier))) {
            event.accepted = true
            // The same letter again goes to the next row with it.
            const again = typed === event.text
            typed = again ? typed : typed + event.text
            typing.restart()
            const start = again ? currentIndex + 1 : Math.max(0, currentIndex)
            for (let step = 0; step < count; ++step) {
                const row = (start + step) % count
                if (textOf(row).toLocaleLowerCase().startsWith(typed.toLocaleLowerCase())) {
                    select(row, 0)
                    break
                }
            }
        }
    }
    readonly property real rowHeight: (24 + CScale.moreLine) * CScale.factor
    background: Rectangle {
        color: table.colours.listRowBackground
        radius: 2 * CScale.factor
        border.width: table.activeFocus && table.colours.isHighContrast ? 2 : 1
        border.color: table.activeFocus ? table.colours.focusRing : table.colours.listBorder
    }
    padding: 1
    contentItem: Item {
        Row {
            id: header
            z: 2
            width: parent.width
            height: table.rowHeight
            Repeater {
                model: table.columns
                T.AbstractButton {
                    id: head
                    required property var modelData
                    required property int index
                    readonly property bool isSorted: table.sortedBy !== "" && table.sortedBy === modelData.role
                    width: table.widthOf(modelData)
                    height: header.height
                    focusPolicy: Qt.NoFocus
                    text: modelData.title ?? ""
                    Accessible.role: Accessible.ColumnHeader
                    onClicked: if (table.isSortable) table.sortAsked(modelData.role)
                    background: Rectangle {
                        gradient: Gradient {
                            GradientStop { position: 0; color: table.colours.headerTop }
                            GradientStop { position: 1; color: table.colours.headerBottom }
                        }
                        Rectangle { width: parent.width; height: 1; anchors.bottom: parent.bottom; color: table.colours.headerBorder }
                        Rectangle { width: 1; height: parent.height; anchors.right: parent.right; color: table.colours.headerBorder }
                    }
                    contentItem: Item {
                        CText {
                            x: 6 * CScale.factor
                            width: parent.width - 2 * x - (head.isSorted ? 14 * CScale.factor : 0)
                            height: parent.height
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: head.modelData.isRight ? Text.AlignRight : Text.AlignLeft
                            text: head.text
                            color: table.colours.headerText
                            elide: Text.ElideRight
                        }
                        CArrow {
                            visible: head.isSorted
                            anchors.right: parent.right
                            anchors.verticalCenter: parent.verticalCenter
                            rotation: table.isDescending ? 0 : 180
                            color: table.colours.headerText
                        }
                    }
                    MouseArea {
                        width: 7 * CScale.factor
                        height: parent.height
                        x: parent.width - width / 2 - 1
                        cursorShape: Qt.SplitHCursor
                        preventStealing: true
                        // The right edge of the last one is that of the table, where a column takes what is left.
                        visible: head.index < table.columns.length - 1 || !table.hasFreeColumn
                        property real from: 0
                        property var before: []
                        onPressed: mouse => { from = mapToItem(table, mouse.x, 0).x; before = table.columns.map(each => table.widthOf(each)) }
                        onPositionChanged: mouse => table.moveLine(head.index, before, mapToItem(table, mouse.x, 0).x - from)
                    }
                }
            }
        }
        Rectangle {
            // The rest of the header, above the scroll bar.
            z: 1
            width: parent.width
            height: table.rowHeight
            gradient: Gradient {
                GradientStop { position: 0; color: table.colours.headerTop }
                GradientStop { position: 1; color: table.colours.headerBottom }
            }
            Rectangle { width: parent.width; height: 1; anchors.bottom: parent.bottom; color: table.colours.headerBorder }
        }
        ListView {
            id: list
            y: table.rowHeight
            width: parent.width
            height: parent.height - y
            clip: true
            currentIndex: -1
            boundsBehavior: Flickable.StopAtBounds
            highlightMoveDuration: 0
            keyNavigationEnabled: false
            T.ScrollBar.vertical: CScrollBar { id: bar }
            MouseArea {
                // Beside the rows: nothing is chosen.
                anchors.fill: parent
                z: -1
                onClicked: { table.forceActiveFocus(Qt.MouseFocusReason); table.clear() }
            }
            delegate: T.Control {
                id: row
                required property var model
                required property int index
                readonly property bool isChosen: table.isSelected(index)
                readonly property bool isStrong: isChosen && table.activeFocus
                readonly property color wordsColour: isStrong ? table.colours.selectionText : table.colours.listText
                width: table.room
                height: table.rowHeight
                focusPolicy: Qt.NoFocus
                hoverEnabled: true
                Accessible.role: Accessible.Row
                Accessible.name: valueOf(table.columns.length > 0 ? table.columns[0].role : "")
                Accessible.selected: isChosen
                function valueOf(role) { return role === "" ? "" : model[role] ?? model.modelData?.[role] ?? "" }
                background: Rectangle {
                    color: row.isStrong ? table.colours.selectionBackground : row.isChosen ? table.colours.selectedFill
                           : row.hovered ? table.colours.hoverFill
                           : table.hasAlternateRows && row.index % 2 === 1 ? table.colours.fieldAlternateRow : "transparent"
                }
                MouseArea {
                    anchors.fill: parent
                    acceptedButtons: Qt.LeftButton | Qt.RightButton
                    onClicked: mouse => {
                        table.forceActiveFocus(Qt.MouseFocusReason)
                        if (mouse.button === Qt.RightButton) {
                            if (!row.isChosen)
                                table.select(row.index, 0)
                            table.menuAsked(row.index, row.mapToItem(table, mouse.x, mouse.y))
                        } else {
                            table.select(row.index, mouse.modifiers)
                        }
                    }
                    onDoubleClicked: mouse => { if (mouse.button === Qt.LeftButton) table.activated(row.index) }
                    // A finger held on a row asks for its menu.
                    onPressAndHold: mouse => {
                        if (mouse.source === Qt.MouseEventNotSynthesized) {
                            // A slow click is a click.
                            mouse.accepted = false
                            return
                        }
                        table.forceActiveFocus(Qt.MouseFocusReason)
                        if (!row.isChosen)
                            table.select(row.index, 0)
                        table.menuAsked(row.index, row.mapToItem(table, mouse.x, mouse.y))
                    }
                }
                contentItem: Row {
                    Repeater {
                        model: table.columns
                        Item {
                            id: cell
                            required property var modelData
                            required property int index
                            readonly property real iconRoom: index === 0 && table.iconRole !== "" ? 22 * CScale.factor : 0
                            width: table.widthOf(modelData)
                            height: row.height
                            CIcon {
                                visible: cell.iconRoom > 0
                                name: visible ? row.valueOf(table.iconRole) : ""
                                onDark: row.isStrong ? true : table.colours.isDark
                                x: 6 * CScale.factor
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            CText {
                                x: 6 * CScale.factor + cell.iconRoom
                                width: Math.max(0, parent.width - x - 6 * CScale.factor)
                                height: parent.height
                                verticalAlignment: Text.AlignVCenter
                                horizontalAlignment: cell.modelData.isRight ? Text.AlignRight : Text.AlignLeft
                                text: row.valueOf(cell.modelData.role)
                                textFormat: Text.PlainText
                                color: row.wordsColour
                                elide: Text.ElideRight
                            }
                        }
                    }
                }
            }
        }
        CText {
            visible: list.count === 0 && text !== ""
            anchors.horizontalCenter: parent.horizontalCenter
            y: table.rowHeight + 18 * CScale.factor
            text: table.emptyText
            color: table.colours.textSecondary
        }
    }
}
