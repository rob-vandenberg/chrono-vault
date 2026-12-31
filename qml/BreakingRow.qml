// SPDX-License-Identifier: AGPL-3.0-only
//
// Chrono Vault, a password manager.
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
import Chrono.Quick

// --- Version ------------------------------------------------------------
// BreakingRow.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Initial release

// A row with buttons at its right. With larger text the buttons go to a line of their own where they don't fit beside the rest, and
// below each other where they don't fit there either; with "most" the rows of a list do that together. As long as the text isn't
// larger, all of it stands in one CExactRow, to the pixel as in a row that never breaks.
GridLayout {
    id: row
    default property alias content: plain.data
    property alias buttons: last.data
    // What belongs to the row and what to its buttons, in their order.
    property var contentItems: []
    property var buttonItems: []
    readonly property bool canBreak: CScale.textGrowth > 1
    property bool isPlaced: false
    function widthOf(items) {
        let sum = 0, count = 0
        for (const item of items) {
            if (item.visible) {
                sum += Math.ceil(item.implicitWidth)
                ++count
            }
        }
        return sum + Math.max(0, count - 1) * columnSpacing
    }
    function place() {
        if (!isPlaced)
            return
        for (const item of contentItems)
            item.parent = canBreak ? first : plain
        for (const item of buttonItems)
            item.parent = canBreak ? last : plain
    }
    Component.onCompleted: {
        contentItems = Array.from(plain.children)
        buttonItems = Array.from(last.children)
        isPlaced = true
        place()
    }
    onCanBreakChanged: place()

    readonly property real buttonsNeed: canBreak ? widthOf(buttonItems) : 0
    readonly property real needs: canBreak ? first.implicitWidth + buttonsNeed + columnSpacing : plain.measured[0]
    property real most: needs
    readonly property bool isTooWide: canBreak && width > 0 && most > width + 1
    readonly property bool areButtonsTooWide: canBreak && width > 0 && buttonsNeed > width + 1
    // Decided after the layout that gave the width, never in the middle of it.
    property bool isBroken: false
    property bool isStacked: false
    onIsTooWideChanged: Qt.callLater(settle)
    onAreButtonsTooWideChanged: Qt.callLater(settle)
    function settle() {
        isBroken = isTooWide
        isStacked = areButtonsTooWide
    }
    columns: isBroken || !canBreak ? 1 : 2
    columnSpacing: 6 * CScale.factor
    rowSpacing: 6 * CScale.factor
    Layout.fillWidth: true
    // As narrow as its room is, so it sees that it does not fit.
    Layout.minimumWidth: canBreak ? 0 : -1
    Layout.preferredWidth: canBreak ? -1 : plain.measured[0]
    Layout.preferredHeight: canBreak ? -1 : plain.measured[1]
    CExactRow {
        id: plain
        visible: !row.canBreak
        gap: row.columnSpacing
        Layout.fillWidth: true
        Layout.fillHeight: true
    }
    CExactRow {
        id: first
        visible: row.canBreak
        gap: row.columnSpacing
        Layout.fillWidth: true
    }
    GridLayout {
        id: last
        visible: row.canBreak
        columns: row.isStacked ? 1 : 99
        columnSpacing: row.columnSpacing
        rowSpacing: row.rowSpacing
        Layout.alignment: Qt.AlignRight
    }
}
