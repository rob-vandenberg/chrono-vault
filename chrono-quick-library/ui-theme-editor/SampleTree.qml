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
import Chrono.Quick

// --- Version ------------------------------------------------------------
// SampleTree.qml 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: Rows and columns grow with larger text
// v0.0.3: Initial release

// Groups with rows under them, in columns. Fixed: a showcase that nothing changes, with one blue row and a few grey ones. Otherwise its
// groups open and close and its rows have tick boxes. A click shows the colours of a row; it doesn't select it.
T.Control {
    id: tree
    property bool isFixed: true
    // {title, width}; the last one gets the rest.
    property var columns: []
    // {name, rows: [{texts, isGrey, isTicked, isChosen, isBlue}]}
    property var groups: []
    property var closed: ({})
    property var ticked: ({})
    property bool isOn: isFixed
    readonly property CColours colours: CStyle.colours
    readonly property real rowHeight: (22 + CScale.moreLine) * CScale.factor
    readonly property var rows: {
        const list = []
        groups.forEach((group, at) => {
            list.push({key: String(at), isGroup: true, texts: [group.name], isOpen: !closed[at], under: group.rows.map((row, index) => at + "/" + index)})
            if (!closed[at])
                group.rows.forEach((row, index) => list.push(Object.assign({key: at + "/" + index, isGroup: false}, row)))
        })
        return list
    }
    Component.onCompleted: {
        const all = {}
        groups.forEach((group, at) => group.rows.forEach((row, index) => { if (row.isTicked) all[at + "/" + index] = true }))
        ticked = all
    }
    function stateOf(row) {
        if (!row.isGroup)
            return ticked[row.key] ? Qt.Checked : Qt.Unchecked
        const on = row.under.filter(key => ticked[key]).length
        return on === 0 ? Qt.Unchecked : on === row.under.length ? Qt.Checked : Qt.PartiallyChecked
    }
    function tick(row) {
        const isOn = stateOf(row) !== Qt.Checked
        const now = Object.assign({}, ticked)
        for (const key of row.isGroup ? row.under : [row.key])
            now[key] = isOn
        ticked = now
    }
    function toggle(key) { closed = Object.assign({}, closed, {[key]: !closed[key]}) }
    focusPolicy: isFixed ? Qt.NoFocus : Qt.StrongFocus
    implicitWidth: 400 * CScale.factor
    implicitHeight: 200 * CScale.factor
    padding: 1
    background: Rectangle { color: tree.colours.listRowBackground; border.color: tree.activeFocus ? tree.colours.focusRing : tree.colours.listBorder }
    contentItem: Item {
        clip: true
        readonly property var sampleElement: ({name: "List row", roles: ["ListRowBackground", "ListText", "ListBorder", "FieldAlternateRow"], part: ["ListRowBackground"]})
        Rectangle {
            id: header
            width: parent.width
            height: (24 + CScale.moreLine) * CScale.factor
            z: 1
            readonly property var sampleElement: ({name: "Header", roles: ["HeaderText", "HeaderTop", "HeaderBottom", "HeaderBorder"], isWhole: true})
            gradient: Gradient { GradientStop { position: 0; color: tree.colours.headerTop } GradientStop { position: 1; color: tree.colours.headerBottom } }
            Rectangle { width: parent.width; height: 1; anchors.bottom: parent.bottom; color: tree.colours.headerBorder }
            // Opens or closes every group; in the fixed tree only the button itself changes.
            Rectangle {
                id: all
                width: height
                height: parent.height
                readonly property list<string> off: ["HeaderText", "HeaderTop", "HeaderBottom"]
                readonly property list<string> on: ["HeaderAlternateText", "HeaderAlternateTop", "HeaderAlternateBottom"]
                readonly property var sampleElement: ({name: "Expand and collapse button", roles: Array.from(off).concat(Array.from(on), ["HeaderBorder", "FocusRing"]),
                                                       part: Array.from(tree.isOn ? off : on), isWhole: true})
                gradient: Gradient {
                    GradientStop { position: 0; color: tree.isOn ? tree.colours.headerAlternateTop : tree.colours.headerTop }
                    GradientStop { position: 1; color: tree.isOn ? tree.colours.headerAlternateBottom : tree.colours.headerBottom }
                }
                Rectangle { width: 1; height: parent.height; anchors.right: parent.right; color: tree.colours.headerBorder }
                Rectangle { width: parent.width; height: 1; anchors.bottom: parent.bottom; color: tree.colours.headerBorder }
                Rectangle { visible: overAll.containsMouse; anchors.fill: parent; anchors.margins: 1.5; radius: 2; color: "transparent"; border.color: tree.colours.focusRing }
                Column {
                    anchors.centerIn: parent
                    spacing: 2 * CScale.factor
                    CArrow { rotation: 180; color: tree.isOn ? tree.colours.headerAlternateText : tree.colours.headerText }
                    CArrow { color: tree.isOn ? tree.colours.headerAlternateText : tree.colours.headerText }
                }
                MouseArea {
                    id: overAll
                    anchors.fill: parent
                    hoverEnabled: true
                    onClicked: {
                        tree.isOn = !tree.isOn
                        if (!tree.isFixed)
                            tree.closed = Object.fromEntries(tree.groups.map((group, index) => [index, tree.isOn]))
                    }
                }
                CToolTip { visible: overAll.containsMouse; text: "Expand or collapse every group" }
            }
            Row {
                x: all.width
                Repeater {
                    model: tree.columns
                    Item {
                        required property var modelData
                        required property int index
                        width: index === tree.columns.length - 1 ? header.width : modelData.width * CScale.textGrowth * CScale.factor - (index === 0 ? all.width : 0)
                        height: header.height
                        CText { x: 6 * CScale.factor; height: parent.height; verticalAlignment: Text.AlignVCenter; text: modelData.title; color: tree.colours.headerText }
                        CArrow { visible: index === 0 && tree.isFixed; anchors.right: parent.right; anchors.rightMargin: 8 * CScale.factor; anchors.verticalCenter: parent.verticalCenter; rotation: 180; color: tree.colours.headerText }
                        Rectangle { visible: index < tree.columns.length - 1; width: 1; height: parent.height; anchors.right: parent.right; color: tree.colours.headerBorder }
                    }
                }
            }
        }
        ListView {
            id: list
            y: header.height
            width: parent.width
            height: parent.height - y
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            model: tree.rows
            T.ScrollBar.vertical: CScrollBar { id: bar }
            delegate: Rectangle {
                id: row
                required property var modelData
                required property int index
                readonly property bool isGroup: modelData.isGroup
                readonly property bool isBlue: modelData.isBlue === true || modelData.isChosen === true && tree.activeFocus
                readonly property bool isChosen: modelData.isChosen === true || isBlue
                readonly property color wordsColour: isBlue ? tree.colours.selectionText : modelData.isGrey ? tree.colours.textSecondary : tree.colours.listText
                readonly property var sampleElement: ({
                    name: isGroup ? "Group row" : "List row", isWhole: true,
                    roles: ["ListRowBackground", "ListText", "ListBorder"].concat(isGroup ? ["GroupRowBackground"] : [], modelData.isGrey ? ["TextSecondary"] : [],
                           ["FieldAlternateRow", "HoverFill", "SelectedFill", "SelectionBackground", "SelectionText"],
                           tree.isFixed ? [] : ["TickOffBackground", "TickOffBorder", "TickOnMark", "TickOnBackground", "TickOnBorder"]),
                    part: isBlue ? ["SelectionBackground", "SelectionText"] : isChosen ? ["SelectedFill", "ListText"]
                          : [isGroup ? "GroupRowBackground" : index % 2 === 1 ? "FieldAlternateRow" : "ListRowBackground", modelData.isGrey ? "TextSecondary" : "ListText"]
                })
                width: list.width - (bar.visible ? bar.width : 0)
                height: tree.rowHeight
                color: isBlue ? tree.colours.selectionBackground : isChosen ? tree.colours.selectedFill : over.hovered ? tree.colours.hoverFill
                       : isGroup ? tree.colours.groupRowBackground : index % 2 === 1 ? tree.colours.fieldAlternateRow : tree.colours.listRowBackground
                HoverHandler { id: over }
                CArrow {
                    visible: row.isGroup
                    x: 6 * CScale.factor
                    anchors.verticalCenter: parent.verticalCenter
                    rotation: row.modelData.isOpen ? 0 : -90
                    color: row.wordsColour
                }
                CTickMark {
                    id: mark
                    visible: !tree.isFixed
                    x: (row.isGroup ? 20 : 36) * CScale.factor
                    anchors.verticalCenter: parent.verticalCenter
                    state: { tree.ticked; return tree.stateOf(row.modelData) }
                }
                Repeater {
                    model: row.modelData.texts
                    CText {
                        required property string modelData
                        required property int index
                        x: index === 0 ? tree.isFixed ? (row.isGroup ? 20 : 36) * CScale.factor : mark.x + mark.width + 6 * CScale.factor
                           : tree.columns.slice(0, index).reduce((all, column) => all + column.width, 0) * CScale.textGrowth * CScale.factor + 6 * CScale.factor
                        height: row.height
                        verticalAlignment: Text.AlignVCenter
                        text: modelData
                        font.bold: row.isGroup
                        color: row.wordsColour
                    }
                }
                MouseArea {
                    anchors.fill: parent
                    enabled: !tree.isFixed
                    onClicked: mouse => {
                        tree.forceActiveFocus(Qt.MouseFocusReason)
                        if (row.isGroup && mouse.x < mark.x)
                            tree.toggle(row.modelData.key)
                        else if (mouse.x >= mark.x && mouse.x < mark.x + mark.width)
                            tree.tick(row.modelData)
                    }
                }
            }
        }
    }
}
