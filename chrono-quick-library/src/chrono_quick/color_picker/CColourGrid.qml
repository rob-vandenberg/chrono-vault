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

// --- Version ------------------------------------------------------------
// CColourGrid.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// Colours to choose from, column by column. A click or Space takes one; a colour can be dragged out of it, and with "takesDrops" into it.
Item {
    id: grid
    property var colours_: []
    property int rows: 6
    property bool takesDrops: false
    readonly property int columns: Math.ceil(colours_.length / rows)
    property int current: 0
    property int selected: -1
    signal taken(int cell)
    signal currentChosen(int cell)
    signal dropped(int cell, color colour)
    readonly property real cellWidth: Math.round(28 * CScale.factor)
    readonly property real cellHeight: Math.round(24 * CScale.factor)
    implicitWidth: columns * cellWidth
    implicitHeight: rows * cellHeight
    activeFocusOnTab: true
    Accessible.role: Accessible.Table
    Accessible.focusable: true
    function choose(cell) {
        if (cell === current)
            return
        current = cell
        currentChosen(cell)
    }
    // The arrow keys stop at the edges.
    Keys.onLeftPressed: if (current >= rows) choose(current - rows)
    Keys.onRightPressed: if (current < (columns - 1) * rows) choose(current + rows)
    Keys.onUpPressed: if (current % rows > 0) choose(current - 1)
    Keys.onDownPressed: if (current % rows < rows - 1) choose(current + 1)
    Keys.onSpacePressed: { selected = current; taken(current) }
    function cellAt(x, y) {
        const column = Math.floor(x / cellWidth), row = Math.floor(y / cellHeight)
        return column < 0 || row < 0 || column >= columns || row >= rows ? -1 : column * rows + row
    }
    Repeater {
        model: grid.colours_
        Item {
            id: cell
            required property color modelData
            required property int index
            x: Math.floor(index / grid.rows) * grid.cellWidth
            y: index % grid.rows * grid.cellHeight
            width: grid.cellWidth
            height: grid.cellHeight
            Accessible.role: Accessible.Cell
            Accessible.name: CColourTools.code(modelData)
            Item {
                anchors.fill: parent
                anchors.margins: Math.round(3 * CScale.factor)
                CColourPatch { anchors.fill: parent; anchors.margins: 1; colour: cell.modelData }
                CColourFrame {}
            }
            Rectangle {
                visible: cell.index === grid.current && grid.activeFocus
                anchors.fill: parent
                color: "transparent"
                radius: 2 * CScale.factor
                border.width: 2
                border.color: grid.CStyle.colours.focusRing
            }
        }
    }
    MouseArea {
        anchors.fill: parent
        property int pressedCell: -1
        property point from
        property bool hasDragged: false
        onPressed: mouse => {
            grid.forceActiveFocus(Qt.MouseFocusReason)
            pressedCell = grid.cellAt(mouse.x, mouse.y)
            from = Qt.point(mouse.x, mouse.y)
            hasDragged = false
            if (pressedCell >= 0) {
                if (pressedCell === grid.current)
                    grid.currentChosen(pressedCell)
                else
                    grid.choose(pressedCell)
            }
        }
        onPositionChanged: mouse => {
            if (pressedCell < 0 || hasDragged || Math.abs(mouse.x - from.x) + Math.abs(mouse.y - from.y) < Application.styleHints.startDragDistance)
                return
            hasDragged = true
            CColourTools.drag(grid, grid.colours_[pressedCell])
        }
        onReleased: {
            if (pressedCell >= 0 && !hasDragged) {
                grid.selected = grid.current
                grid.taken(grid.current)
            }
            pressedCell = -1
        }
    }
    DropArea {
        anchors.fill: parent
        enabled: grid.takesDrops
        onPositionChanged: drag => drag.accepted = drag.hasColor && grid.cellAt(drag.x, drag.y) >= 0
        onDropped: drop => {
            const cell = grid.cellAt(drop.x, drop.y)
            if (cell < 0 || !drop.hasColor)
                return
            grid.dropped(cell, drop.colorData)
            drop.accept(Qt.CopyAction)
        }
    }
}
