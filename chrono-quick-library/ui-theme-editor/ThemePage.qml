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
import Chrono.UiThemeEditor

// --- Version ------------------------------------------------------------
// ThemePage.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: The spacing standard; the scroll bars stand beside the page, no longer over it
// v0.0.19: Rows with several colours of an application
// v0.0.18: The colours of an application in one plain list
// v0.0.14: Follows the font scaling, and scrolls sideways when larger text needs it
// v0.0.3: Initial release

// The rows of the group that is open, in boxes, with the names of the columns above them.
Flickable {
    id: view
    readonly property var page: ThemeEditor.page
    readonly property var boxes: page.boxes
    readonly property var allRows: boxes.reduce((rows, box) => box.isBase ? rows : rows.concat(box.rows), [])
    // The columns, at the same place in every box.
    readonly property var columns: {
        const wide = name => {
            const lists = allRows.map(row => row[name] ?? [])
            return lists.every(list => list.length === 0) ? 0
                   : Math.max(lists.some(list => list.length === 1) ? PickerWidths.colour : 0,
                              lists.some(list => list.length > 1) ? Math.max(PickerWidths.gradient, PickerWidths.patches) : 0)
        }
        const gap = 6 * CScale.factor
        const preview = allRows.some(row => row.behind !== undefined) ? Math.ceil((CWindowTools.widthOf("Sample text", CScale.font) + 16) * CScale.factor) : 0
        const places = {previewWidth: preview, foregroundWidth: wide("foreground"), backgroundWidth: wide("background"), borderWidth: wide("border")}
        places.foreground = 20 * CScale.factor + (preview > 0 ? preview + gap : 0)
        places.background = places.foreground + (places.foregroundWidth > 0 ? places.foregroundWidth + gap : 0)
        places.border = places.background + (places.backgroundWidth > 0 ? places.backgroundWidth + gap : 0)
        places.all = Math.max(places.border + places.borderWidth, allRows.some(row => row.patches !== undefined) ? PickerWidths.colour + 26 * CScale.factor : 0)
        return places
    }
    readonly property real baseNames: {
        let most = 0
        for (const box of boxes)
            if (box.isBase)
                for (const row of box.rows)
                    most = Math.max(most, CWindowTools.widthOf(row.name, CScale.font))
        return Math.ceil((most + 10) * CScale.factor)
    }
    // With larger text the codes of two colors can need more than the window has.
    readonly property real basesWidth: {
        const most = CScale.textGrowth > 1 ? boxes.reduce((most, box) => box.isBase ? Math.max(most, ...box.rows.map(row => row.background.length)) : most, 0) : 0
        return most === 0 ? 0 : baseNames + most * (56 + 6 + 12 + CWindowTools.widthOf("#dddddd", CScale.font)) * CScale.factor
    }
    readonly property bool isClicked: ThemeEditor.group < 0
    clip: true
    boundsBehavior: Flickable.StopAtBounds
    contentWidth: Math.max(width, Math.max(columns.all, basesWidth) + 2 * (Math.round(12 * CScale.factor) + 1) + 24 * CScale.factor)
    contentHeight: content.height + 24 * CScale.factor
    // The bars stand beside the page and each other: what holds the page leaves this room at its right and below it.
    readonly property real standingRoom: bar.visible ? bar.width : 0
    readonly property real lyingRoom: lyingBar.visible ? lyingBar.height : 0
    T.ScrollBar.vertical: CScrollBar { id: bar; parent: view.parent; x: view.x + view.width; y: view.y; height: view.height }
    T.ScrollBar.horizontal: CScrollBar { id: lyingBar; parent: view.parent; x: view.x; y: view.y + view.height; width: view.width }

    // The first row that the click found, scrolled into view once the page stands.
    property Item target: null
    function find(row) {
        if (target || isClicked)
            return
        target = row
        Qt.callLater(() => {
            if (!target)
                return
            const at = target.mapToItem(content, 0, 0).y
            contentY = Math.max(0, Math.min(at - height / 3, contentHeight - height))
        })
    }
    onPageChanged: { target = null; contentY = 0 }

    Column {
        id: content
        x: 12 * CScale.factor
        y: x
        width: view.contentWidth - 2 * x
        spacing: 18 * CScale.factor
        enabled: ThemeEditor.canChange
        CText { visible: view.page.title !== ""; text: view.page.title; font.bold: true }
        Repeater {
            model: view.boxes
            CGroupBox {
                id: box
                required property var modelData
                // One plain list: no frame and no title.
                readonly property bool isPlain: modelData.isPlain === true
                title: isPlain ? "" : modelData.name
                padding: isPlain ? 0 : 1 + Math.round(12 * CScale.factor)
                Component.onCompleted: background.visible = !isPlain
                width: content.width
                Column {
                    width: parent.width
                    // The other rows have their room above them.
                    spacing: box.modelData.isBase ? 6 * CScale.factor : 0
                    Item {
                        visible: !box.modelData.isBase && !box.isPlain && box.modelData.rows.length > 0
                        width: parent.width
                        height: visible ? (18 + CScale.moreLine) * CScale.factor : 0
                        Repeater {
                            model: ["foreground", "background", "border"]
                            CText {
                                required property string modelData
                                visible: box.modelData.rows.some(row => (row[modelData] ?? []).length > 0) && !box.modelData.isApplication && !ThemeEditor.editsApplication
                                x: view.columns[modelData]
                                width: view.columns[modelData + "Width"]
                                horizontalAlignment: Text.AlignHCenter
                                text: modelData.charAt(0).toUpperCase() + modelData.slice(1)
                            }
                        }
                    }
                    Repeater {
                        model: box.modelData.isBase ? box.modelData.rows : []
                        BaseRow { required property var modelData; entry: modelData; nameWidth: view.baseNames; width: parent.width }
                    }
                    Repeater {
                        model: box.modelData.isApplication ? box.modelData.rows.filter(row => row.patches !== undefined) : []
                        PatchRow { required property var modelData; entry: modelData; width: parent.width }
                    }
                    Repeater {
                        model: box.modelData.isBase ? [] : box.modelData.rows.filter(row => row.patches === undefined)
                        RoleRow { required property var modelData; entry: modelData; columns: view.columns; width: parent.width }
                    }
                }
            }
        }
    }
}
