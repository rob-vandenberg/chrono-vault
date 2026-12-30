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

// --- Version ------------------------------------------------------------
// CTree.qml 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: Rows grow with larger text
// v0.0.11: The menu key and Shift+F10 ask for the menu of a row
// v0.0.2: Initial release

// A tree: rows with rows under them that open and close. Each node is {key, text, icon, children, isOpen}; "key" tells it from every
// other, and without one its place in the tree does. A node can have more, which the program finds back in "current".
T.Control {
    id: tree
    property var nodes: []
    // Whether a row is open, by its key; what isn't here is as its node says.
    property var opened: ({})
    property string currentKey: ""
    readonly property var current: { const row = rows.find(row => row.key === currentKey); return row ? row.node : null }
    // What the tree shows now: {key, node, depth, isOpen, hasChildren}.
    readonly property var rows: {
        const list = []
        const add = (nodes, depth, above) => nodes.forEach((node, index) => {
            const key = node.key ?? above + "/" + index
            const has = (node.children ?? []).length > 0
            const isOpen = has && (opened[key] ?? node.isOpen === true)
            list.push({key: key, node: node, depth: depth, isOpen: isOpen, hasChildren: has})
            if (isOpen)
                add(node.children, depth + 1, key)
        })
        add(nodes, 0, "")
        return list
    }
    // A row can draw itself: a component that gets "node", "isStrong" (selected, with the keyboard) and "wordsColour".
    property Component rowPart: null
    property alias view: list
    signal chosen(string key)
    signal activated(string key)
    signal menuAsked(string key, point at)
    focusPolicy: Qt.StrongFocus
    implicitWidth: 200 * CScale.factor
    implicitHeight: 200 * CScale.factor
    Accessible.role: Accessible.Tree
    readonly property CColours colours: CStyle.colours

    function setOpen(key, isOpen) {
        const showed = rows.some(row => row.key === currentKey)
        opened = Object.assign({}, opened, {[key]: isOpen})
        // The row it closed over is no longer there to go on from.
        if (showed && !rows.some(row => row.key === currentKey))
            select(key)
    }
    function select(key) {
        currentKey = key
        list.positionViewAtIndex(rows.findIndex(row => row.key === key), ListView.Contain)
        chosen(key)
    }
    // Opens every row above it, and selects it.
    function goTo(key) {
        const find = (nodes, above, path) => {
            for (let index = 0; index < nodes.length; ++index) {
                const own = nodes[index].key ?? path + "/" + index
                if (own === key)
                    return above
                const found = find(nodes[index].children ?? [], above.concat([own]), own)
                if (found)
                    return found
            }
            return null
        }
        const above = find(nodes, [], "")
        if (!above)
            return
        const now = Object.assign({}, opened)
        for (const each of above)
            now[each] = true
        opened = now
        select(key)
    }
    Keys.onPressed: event => {
        if (event.modifiers & (Qt.AltModifier | Qt.ControlModifier))
            return
        const at = rows.findIndex(row => row.key === currentKey)
        const row = rows[at]
        const page = Math.max(1, Math.floor(list.height / rowHeight) - 1)
        const go = to => { if (rows.length > 0) select(rows[Math.max(0, Math.min(rows.length - 1, to))].key) }
        const outward = mirrored ? Qt.Key_Left : Qt.Key_Right
        const inward = mirrored ? Qt.Key_Right : Qt.Key_Left
        event.accepted = true
        if (event.key === Qt.Key_Up)
            go(at - 1)
        else if (event.key === Qt.Key_Down)
            go(at + 1)
        else if (event.key === Qt.Key_PageUp)
            go(at - page)
        else if (event.key === Qt.Key_PageDown)
            go(at + page)
        else if (event.key === Qt.Key_Home)
            go(0)
        else if (event.key === Qt.Key_End)
            go(rows.length - 1)
        else if (event.key === outward && row) {
            if (row.hasChildren && !row.isOpen)
                setOpen(row.key, true)
            else if (row.isOpen)
                go(at + 1)
        } else if (event.key === inward && row) {
            if (row.isOpen) {
                setOpen(row.key, false)
            } else {
                for (let above = at - 1; above >= 0; --above) {
                    if (rows[above].depth < row.depth) {
                        go(above)
                        break
                    }
                }
            }
        } else if ((event.key === Qt.Key_Return || event.key === Qt.Key_Enter) && row)
            activated(row.key)
        else if (event.key === Qt.Key_Menu || (event.key === Qt.Key_F10 && event.modifiers === Qt.ShiftModifier)) {
            // The menu of a right click, below the row that has the keyboard.
            if (row) {
                select(row.key)
                menuAsked(row.key, list.mapToItem(tree, (20 + row.depth * 16) * CScale.factor, (at + 1) * rowHeight - list.contentY + list.originY))
            }
        } else
            event.accepted = false
    }
    readonly property real rowHeight: (22 + CScale.moreLine) * CScale.factor
    padding: 1
    background: Rectangle {
        color: tree.colours.listRowBackground
        radius: 2 * CScale.factor
        border.width: tree.activeFocus && tree.colours.isHighContrast ? 2 : 1
        border.color: tree.activeFocus ? tree.colours.focusRing : tree.colours.listBorder
    }
    contentItem: ListView {
        id: list
        clip: true
        // One entry for each row that shows; a row reads its own from tree.rows. So the list stays where it was scrolled to, and the row
        // that is clicked stays, when others come or go.
        model: ListModel { id: places }
        function fit() {
            const more = tree.rows.length - places.count
            if (more < 0)
                places.remove(tree.rows.length, -more)
            for (let index = 0; index < more; ++index)
                places.append({place: 0})
        }
        Component.onCompleted: fit()
        Connections { target: tree; function onRowsChanged() { list.fit() } }
        currentIndex: tree.rows.findIndex(row => row.key === tree.currentKey)
        highlightFollowsCurrentItem: false
        boundsBehavior: Flickable.StopAtBounds
        highlightMoveDuration: 0
        keyNavigationEnabled: false
        T.ScrollBar.vertical: CScrollBar { id: bar }
        delegate: T.AbstractButton {
            id: row
            required property int index
            readonly property var modelData: tree.rows[index] ?? {key: "", node: {}, depth: 0, isOpen: false, hasChildren: false}
            readonly property var node: modelData.node
            readonly property bool isChosen: modelData.key === tree.currentKey
            readonly property bool isStrong: isChosen && tree.activeFocus
            readonly property color wordsColour: isStrong ? tree.colours.selectionText : tree.colours.listText
            width: list.width - (bar.visible ? bar.width : 0)
            height: tree.rowHeight
            focusPolicy: Qt.NoFocus
            hoverEnabled: true
            text: node.text ?? ""
            Accessible.role: Accessible.TreeItem
            Accessible.name: text
            Accessible.selected: isChosen
            background: Rectangle {
                color: row.isStrong ? tree.colours.selectionBackground : row.isChosen ? tree.colours.selectedFill
                       : row.hovered ? tree.colours.hoverFill : "transparent"
            }
            MouseArea {
                anchors.fill: parent
                acceptedButtons: Qt.LeftButton | Qt.RightButton
                onClicked: mouse => {
                    tree.forceActiveFocus(Qt.MouseFocusReason)
                    if (mouse.button === Qt.LeftButton && row.modelData.hasChildren && mouse.x < arrow.x + arrow.width) {
                        if (mouse.x >= arrow.x)
                            tree.setOpen(row.modelData.key, !row.modelData.isOpen)
                        return
                    }
                    tree.select(row.modelData.key)
                    if (mouse.button === Qt.RightButton)
                        tree.menuAsked(row.modelData.key, row.mapToItem(tree, mouse.x, mouse.y))
                }
                // A finger held on a row asks for its menu.
                onPressAndHold: mouse => {
                    if (mouse.source === Qt.MouseEventNotSynthesized) {
                        // A slow click is a click.
                        mouse.accepted = false
                        return
                    }
                    tree.forceActiveFocus(Qt.MouseFocusReason)
                    tree.select(row.modelData.key)
                    tree.menuAsked(row.modelData.key, row.mapToItem(tree, mouse.x, mouse.y))
                }
                onDoubleClicked: mouse => {
                    if (mouse.button !== Qt.LeftButton || mouse.x < arrow.x + arrow.width)
                        return
                    if (row.modelData.hasChildren)
                        tree.setOpen(row.modelData.key, !row.modelData.isOpen)
                    tree.activated(row.modelData.key)
                }
            }
            contentItem: Item {
                Item {
                    id: arrow
                    x: (4 + row.modelData.depth * 16) * CScale.factor
                    width: 16 * CScale.factor
                    height: parent.height
                    CArrow {
                        visible: row.modelData.hasChildren
                        anchors.centerIn: parent
                        rotation: row.modelData.isOpen ? 0 : tree.mirrored ? 90 : -90
                        color: row.wordsColour
                    }
                }
                CIcon {
                    id: icon
                    visible: name !== ""
                    name: row.node.icon ?? ""
                    onDark: row.isStrong || tree.colours.isDark
                    x: arrow.x + arrow.width + 2 * CScale.factor
                    anchors.verticalCenter: parent.verticalCenter
                }
                Loader {
                    x: arrow.x + arrow.width + (icon.visible ? 22 : 4) * CScale.factor
                    width: Math.max(0, parent.width - x - 4 * CScale.factor)
                    height: parent.height
                    readonly property var node: row.node
                    readonly property bool isStrong: row.isStrong
                    readonly property color wordsColour: row.wordsColour
                    sourceComponent: tree.rowPart ?? words
                }
            }
        }
    }
    Component {
        id: words
        CText {
            text: parent.node.text ?? ""
            textFormat: Text.PlainText
            color: parent.wordsColour
            elide: Text.ElideRight
            verticalAlignment: Text.AlignVCenter
        }
    }
}
