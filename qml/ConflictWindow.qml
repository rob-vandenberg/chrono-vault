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
import QtQuick.Templates as T
import Chrono.Quick

// --- Version ------------------------------------------------------------
// ConflictWindow.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.154: Wide enough for its buttons in every language (D-091)
// v2.0.151: On the Chrono Quick Library
// v0.8.121: Enter applies once Apply can be used and the keyboard is on no button (D-082)
// v0.8.120: Resized by the person; its buttons alike (D-082)
// v0.6.100: Padlocks and Open in Settings > Vaults; round picture buttons (D-071)
// v0.6.94: The main window keeps its size, the others scale along (D-070)
// v0.6.92: Exact sizes (D-069)
// v0.5.82: The normal scroll bar, Enter applies; the split button with 5 pixels free at its sides (D-062)
// v0.5.81: As Chrono Mail's: every field, the choices in the second accent, a split, Retry sync, Keep here only and Keep both chosen and applied (D-061)
// v0.5.78: The sides "Vault" and "Import", or "This device" and "Other device"; every kind of difference; the header's choices in line with the rows' (D-061)
// v0.5.77: A conflict from an import reads "Imported" (D-060)
// v0.5.76: Initial release (D-060)

// One item's conflict, as Chrono Mail's (D-060, D-061): every field of the
// item with its two sides, the vault and the import or this device and the
// other device. What is the same is plain; what differs is outlined, a choice
// in front of each side. The header's choices take one side for every row.
// Nothing is chosen beforehand: Apply waits until every row is chosen or
// split, or a whole way is chosen. An item deleted on one side is chosen as a
// whole, with the header's choices.
DialogWindow {
    id: conflictWindow
    objectName: "conflictWindow"
    memoryName: "conflict"
    // Resized by the person, who finds it at that size again (D-082).
    fitsContent: false
    // It keeps its size itself, only when the person changed it.
    isForgetting: true
    firstWidth: 720 * CScale.factor
    firstHeight: 440 * CScale.factor

    property string itemId: ""
    property var conflict: ({})
    // What is to be chosen, and every field of the item in its order.
    readonly property var rows: conflict.rows || []
    readonly property var allRows: conflict.allRows || []
    readonly property string kind: conflict.kind || ""
    // Each row's choice by its index: "left" or "right".
    property var chosen: ({})
    // The rows split into both values, in the order they were split, and the
    // choice each had before.
    property var split: []
    property var beforeSplit: ({})
    // "keep" (Keep here only), "retry" (Retry sync) or "both" (Keep both).
    property string way: ""
    // The side of an item deleted on one side.
    property string wholeSide: ""
    property bool reveal: false
    // The size it opened with: another at closing is the person's.
    property size openedSize: Qt.size(0, 0)
    readonly property int openRows: 11

    // Chrono Mail's second accent: what differs in a sync conflict.
    readonly property color accent: OwnColours.difference(CStyle.colours)
    readonly property int line: Math.max(2, Math.round(2 * CScale.factor))
    readonly property real innerSide: 4 * CScale.factor
    readonly property real innerTop: 2 * CScale.factor
    readonly property int circleSize: Math.round(14 * CScale.factor)
    readonly property real circleGap: 6 * CScale.factor
    // Where the text beside a circle begins.
    readonly property int textLeft: line + innerSide + circleSize + circleGap

    readonly property var openChoices: rows.filter(function(row) { return split.indexOf(row.index) < 0 })
    readonly property bool ready: {
        if (way !== "")
            return true
        if (rows.length === 0)
            return wholeSide !== ""
        return openChoices.every(function(row) { return chosen[row.index] !== undefined })
    }
    readonly property bool anyHidden: allRows.some(function(row) { return row.leftHidden || row.rightHidden })

    function allAre(side) {
        if (rows.length === 0)
            return wholeSide === side
        return way === "" && openChoices.length > 0
                && openChoices.every(function(row) { return chosen[row.index] === side })
    }
    function choose(index, side) {
        const next = Object.assign({}, chosen)
        next[index] = side
        chosen = next
        way = "" // the fields decide again
    }
    function chooseAll(side) {
        way = ""
        if (rows.length === 0) {
            wholeSide = side
            return
        }
        const next = {}
        for (let i = 0; i < openChoices.length; ++i)
            next[openChoices[i].index] = side
        chosen = next
    }
    // A way that settles the item as a whole: every split joined again, no
    // circle on. Apply carries it out.
    function chooseWay(one) {
        split = []
        beforeSplit = ({})
        chosen = ({})
        wholeSide = ""
        way = one
    }
    function splitRow(index) {
        if (split.indexOf(index) >= 0)
            return
        const before = Object.assign({}, beforeSplit)
        before[index] = chosen[index]
        beforeSplit = before
        const next = Object.assign({}, chosen)
        delete next[index]
        chosen = next
        split = split.concat([index])
        way = ""
    }
    function joinLast() {
        if (split.length === 0)
            return
        const index = split[split.length - 1]
        split = split.slice(0, -1)
        if (beforeSplit[index] !== undefined) {
            const next = Object.assign({}, chosen)
            next[index] = beforeSplit[index]
            chosen = next
        }
    }
    function clearChoices() {
        chosen = ({})
        split = []
        beforeSplit = ({})
        way = ""
        wholeSide = ""
    }
    function showItem(id) {
        itemId = id
        conflict = VaultController.conflictOf(id)
        clearChoices()
        reveal = false
        openedSize = Qt.size(0, 0)
        open()
        fitting = true
        fitWidth()
        Qt.callLater(fitHeight)
    }
    // The rows have their final widths once a frame was drawn: only then is
    // their height known.
    property bool fitting: false
    onFrameSwapped: {
        if (!fitting)
            return
        fitting = false
        fitHeight()
        Qt.callLater(function() { conflictWindow.openedSize = Qt.size(conflictWindow.width, conflictWindow.height) })
    }
    // As wide and tall as the person made it last, within the screen; until
    // then as tall as its first 11 fields.
    function given() {
        const parts = VaultController.windowValue("conflict/given").split(",")
        // Given at the UI scaling of that time, the third part (D-070).
        const by = parts.length === 3 ? CScale.factor / parseFloat(parts[2]) : 1
        const size = parts.length >= 2 ? Qt.size(parseInt(parts[0]) * by, parseInt(parts[1]) * by) : Qt.size(0, 0)
        return size.width > 0 && size.height > 0 ? size : null
    }
    function fitWidth() {
        const room = CWindowTools.roomFor(conflictWindow)
        const kept = given()
        const wanted = kept ? kept.width : 720 * CScale.factor
        width = Math.max(minimumWidth, Math.min(wanted, room.width))
    }
    function fitHeight() {
        choices.ensurePolished()
        const room = CWindowTools.roomFor(conflictWindow).height
        const kept = given()
        const wanted = kept ? kept.height : minimumHeight - fields.smallest + Math.max(fields.smallest, heightOf(openRows))
        height = Math.max(Math.min(minimumHeight, room), Math.min(wanted, room))
    }
    // The table's height down to the end of this many fields.
    function heightOf(count) {
        const last = Math.min(count, allRows.length) - 1
        let end = choices.implicitHeight
        if (last >= 0 && last < allRows.length - 1) {
            end = 0
            for (const column of [names, lefts, rights]) {
                const cell = column.itemAt(last)
                if (cell)
                    end = Math.max(end, cell.y + cell.height)
            }
        }
        return Math.ceil(end)
    }
    function apply() {
        if (!ready)
            return
        if (way === "retry") {
            VaultController.retryConflicts([itemId])
        } else if (way !== "") {
            VaultController.settleConflicts([itemId], way)
        } else if (rows.length === 0) {
            VaultController.settleConflicts([itemId], wholeSide)
        } else {
            const choices = []
            for (let i = 0; i < rows.length; ++i)
                choices[rows[i].index] = split.indexOf(rows[i].index) >= 0 ? "both" : chosen[rows[i].index]
            for (let j = 0; j < choices.length; ++j) {
                if (choices[j] === undefined)
                    choices[j] = ""
            }
            VaultController.settleConflict(itemId, choices)
        }
        accept()
    }
    function shown_(text, hidden) {
        return hidden && !reveal ? "••••••••" : text
    }

    title: qsTr("Sync conflict: %1").arg(conflict.name || "")
    standardButtons: CStandardButton.Cancel
    defaultItem: applyButton
    // Enter applies once Apply can be used, the keyboard on no button (P1, D-082).
    enterNeedsButton: false
    minimumWidth: Math.max(Math.round(560 * CScale.factor), Math.min(screenRoom.width, Math.ceil(leastWithButtons)))

    onVisibleChanged: {
        if (!visible && openedSize.width > 0 && (width !== openedSize.width || height !== openedSize.height))
            VaultController.keepWindowValue("conflict/given", width + "," + height + "," + CScale.factor)
    }

    ownAtLeft: [
        CButton {
            objectName: "conflictRetryButton"
            text: qsTr("Retry sync")
            enabled: conflictWindow.conflict.canRetry === true
            onClicked: conflictWindow.chooseWay("retry")
        },
        CButton {
            objectName: "conflictKeepHereButton"
            text: qsTr("Keep here only")
            enabled: conflictWindow.conflict.canKeepHere === true
            onClicked: conflictWindow.chooseWay("keep")
        },
        CButton {
            objectName: "conflictKeepBothButton"
            text: qsTr("Keep both")
            enabled: conflictWindow.conflict.canKeepBoth === true
            icon.source: "qrc:/icons/keep-both.svg"
            icon.width: Math.round(16 * CScale.factor)
            icon.height: Math.round(16 * CScale.factor)
            icon.color: enabled ? CStyle.colours.buttonText : CStyle.colours.buttonTextDisabled
            onClicked: conflictWindow.chooseWay("both")
        }
    ]
    ownAtRight: [
        CButton {
            id: applyButton
            objectName: "conflictApplyButton"
            text: qsTr("Apply")
            enabled: conflictWindow.ready
            onClicked: conflictWindow.apply()
        }
    ]

    Shortcut {
        sequences: [StandardKey.Undo]
        enabled: CScale.focusWindow === conflictWindow
        onActivated: conflictWindow.joinLast()
    }

    // A settled or vanished conflict (a sync, a lock) closes the window; one
    // that changed meanwhile is shown anew, with nothing chosen.
    Connections {
        target: VaultController
        function onRevisionChanged() {
            if (!conflictWindow.visible)
                return
            const now = VaultController.conflictOf(conflictWindow.itemId)
            if (now.itemId === undefined) {
                conflictWindow.reject()
            } else if (JSON.stringify(now) !== JSON.stringify(conflictWindow.conflict)) {
                conflictWindow.conflict = now
                conflictWindow.clearChoices()
            }
        }
    }

    // A choice with its circle in the second accent; its text whole.
    component Choice: CRadioButton {
        id: choice
        autoExclusive: false
        // Shown as the window's choice only: a click never ticks it itself.
        checkable: false
        padding: 0
        spacing: conflictWindow.circleGap
        indicator: Rectangle {
            x: choice.leftPadding
            // In the middle of the text's first line.
            y: choice.topPadding + Math.round((lineHeight.height * CScale.factor - height) / 2)
            implicitWidth: conflictWindow.circleSize
            implicitHeight: implicitWidth
            radius: width / 2
            color: "transparent"
            border.width: conflictWindow.line
            border.color: conflictWindow.accent
            Rectangle {
                anchors.centerIn: parent
                width: Math.round(parent.width * 0.5)
                height: width
                radius: width / 2
                color: conflictWindow.accent
                visible: choice.checked
            }
            Rectangle {
                anchors.fill: parent
                anchors.margins: -conflictWindow.line
                radius: width / 2
                color: "transparent"
                border.width: choice.visualFocus ? 1 : 0
                border.color: CStyle.colours.selectionBackground
            }
        }
        contentItem: CText {
            leftPadding: conflictWindow.circleSize + choice.spacing
            text: choice.text
            font: choice.font
            textFormat: Text.PlainText
            wrapMode: Text.Wrap
        }
        FontMetrics { id: lineHeight; font: choice.font }
    }

    // One side of one field: outlined with its choice, plain, or both values.
    component Cell: Item {
        id: cell
        required property var row
        required property string side
        readonly property bool isSplit: conflictWindow.split.indexOf(row.index) >= 0
        readonly property bool choosing: row.differs && !isSplit
        implicitWidth: 120 * CScale.factor
        implicitHeight: choosing ? outline.height : texts.height
        Rectangle {
            id: outline
            visible: cell.choosing
            width: cell.width
            height: option.implicitHeight + 2 * (conflictWindow.line + conflictWindow.innerTop)
            color: "transparent"
            radius: Math.round(4 * CScale.factor)
            border.width: conflictWindow.line
            border.color: conflictWindow.accent
            Choice {
                id: option
                objectName: (cell.side === "left" ? "conflictLeft_" : "conflictRight_") + cell.row.index
                x: conflictWindow.line + conflictWindow.innerSide
                y: conflictWindow.line + conflictWindow.innerTop
                width: parent.width - 2 * x
                text: conflictWindow.shown_(cell.side === "left" ? cell.row.left : cell.row.right,
                                            cell.side === "left" ? cell.row.leftHidden : cell.row.rightHidden)
                checked: conflictWindow.way === "" && conflictWindow.chosen[cell.row.index] === cell.side
                onClicked: conflictWindow.choose(cell.row.index, cell.side)
            }
        }
        Column {
            id: texts
            visible: !cell.choosing
            width: cell.width
            spacing: choices.rowSpacing
            Repeater {
                model: cell.isSplit
                       ? [{ text: cell.row.first, hidden: cell.row.leftHidden },
                          { text: cell.row.second, hidden: cell.row.rightHidden }]
                       : [{ text: cell.side === "left" ? cell.row.left : cell.row.right,
                            hidden: cell.side === "left" ? cell.row.leftHidden : cell.row.rightHidden }]
                delegate: CText {
                    required property var modelData
                    width: texts.width
                    leftPadding: conflictWindow.textLeft
                    rightPadding: conflictWindow.line + conflictWindow.innerSide
                    topPadding: conflictWindow.line + conflictWindow.innerTop
                    bottomPadding: topPadding
                    text: conflictWindow.shown_(modelData.text, modelData.hidden)
                    textFormat: Text.PlainText
                    wrapMode: Text.Wrap
                }
            }
        }
    }

    CExactColumn {
        id: contentLayout
        gap: 6 * CScale.factor
        Layout.fillWidth: true
        Layout.fillHeight: true

        GridLayout {
            columns: 2
            columnSpacing: 12 * CScale.factor
            rowSpacing: 6 * CScale.factor
            Layout.fillWidth: true
            CText { text: qsTr("What") }
            CText { text: conflictWindow.conflict.what || ""; textFormat: Text.PlainText; wrapMode: Text.Wrap; Layout.fillWidth: true }
            CText { text: qsTr("Where") }
            CText { text: conflictWindow.conflict.where || ""; textFormat: Text.PlainText; wrapMode: Text.Wrap; Layout.fillWidth: true }
            CText { text: qsTr("Why") }
            CText {
                objectName: "conflictWhy"
                text: conflictWindow.kind === "deletedThere" ? qsTr("Deleted on the other device, changed here")
                      : conflictWindow.kind === "deletedHere" ? qsTr("Deleted here, changed on the other device")
                      : conflictWindow.kind === "imported" ? qsTr("Differs from an import")
                      : conflictWindow.conflict.source === "mixed"
                        ? qsTr("Changed on two devices, and differs from an import")
                        : qsTr("Changed on two devices")
                wrapMode: Text.Wrap
                Layout.fillWidth: true
            }
            CText { text: qsTr("Found") }
            CText { objectName: "conflictFound"; text: conflictWindow.conflict.found || "" }
        }

        CTickBox {
            objectName: "conflictRevealBox"
            visible: conflictWindow.anyHidden
            text: qsTr("Show hidden values")
            checked: conflictWindow.reveal
            onToggled: conflictWindow.reveal = checked
        }

        CScrollView {
            id: fields
            objectName: "conflictFields"
            // The header and about three rows.
            readonly property real smallest: (130 + 4 * CScale.moreLine) * CScale.factor
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredHeight: smallest
            // What its fields need, never what it has: the window would follow itself.
            Layout.preferredWidth: choices.implicitWidth + rightPadding
            contentWidth: availableWidth
            contentHeight: choices.implicitHeight
            clip: true
            // The normal scroll bar (D-049), in room of its own beside the
            // rows, so no outline lies under it.
            rightPadding: fieldsBar.width + 6 * CScale.factor
            T.ScrollBar.vertical: CScrollBar {
                id: fieldsBar
                objectName: "conflictScrollBar"
                parent: fields
                x: fields.mirrored ? 0 : fields.width - width
                y: fields.topPadding
                height: fields.availableHeight
                orientation: Qt.Vertical
            }

            GridLayout {
                id: choices
                width: fields.availableWidth
                columns: 4
                columnSpacing: 12 * CScale.factor
                rowSpacing: 6 * CScale.factor

                CText {
                    text: qsTr("Field")
                    font.bold: true
                    Layout.row: 0
                    Layout.column: 0
                }
                // The header's choices stand where the rows' do.
                Choice {
                    objectName: "conflictAllLeft"
                    text: conflictWindow.conflict.leftName || ""
                    font.bold: true
                    checked: conflictWindow.allAre("left")
                    onClicked: conflictWindow.chooseAll("left")
                    Layout.row: 0
                    Layout.column: 1
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    Layout.leftMargin: conflictWindow.line + conflictWindow.innerSide
                }
                Choice {
                    objectName: "conflictAllRight"
                    text: conflictWindow.conflict.rightName || ""
                    font.bold: true
                    checked: conflictWindow.allAre("right")
                    onClicked: conflictWindow.chooseAll("right")
                    Layout.row: 0
                    Layout.column: 2
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    Layout.leftMargin: conflictWindow.line + conflictWindow.innerSide
                }

                Repeater {
                    id: names
                    model: conflictWindow.allRows
                    delegate: Column {
                        id: nameCell
                        required property var modelData
                        required property int index
                        Layout.row: index + 1
                        Layout.column: 0
                        Layout.alignment: Qt.AlignTop
                        Layout.maximumWidth: 200 * CScale.textGrowth * CScale.factor
                        spacing: choices.rowSpacing
                        Repeater {
                            model: conflictWindow.split.indexOf(nameCell.modelData.index) >= 0 ? 2 : 1
                            delegate: CText {
                                width: Math.min(implicitWidth, 200 * CScale.textGrowth * CScale.factor)
                                topPadding: conflictWindow.line + conflictWindow.innerTop
                                bottomPadding: topPadding
                                text: nameCell.modelData.label
                                textFormat: Text.PlainText
                                wrapMode: Text.Wrap
                            }
                        }
                    }
                }
                Repeater {
                    id: lefts
                    model: conflictWindow.allRows
                    delegate: Cell {
                        required property var modelData
                        required property int index
                        row: modelData
                        side: "left"
                        Layout.row: index + 1
                        Layout.column: 1
                        Layout.fillWidth: true
                        Layout.preferredWidth: 1
                        Layout.alignment: Qt.AlignTop
                    }
                }
                Repeater {
                    id: rights
                    model: conflictWindow.allRows
                    delegate: Cell {
                        required property var modelData
                        required property int index
                        row: modelData
                        side: "right"
                        Layout.row: index + 1
                        Layout.column: 2
                        Layout.fillWidth: true
                        Layout.preferredWidth: 1
                        Layout.alignment: Qt.AlignTop
                    }
                }
                Repeater {
                    model: conflictWindow.allRows
                    delegate: PictureButton {
                        required property var modelData
                        required property int index
                        objectName: "conflictSplit_" + modelData.index
                        visible: modelData.canSplit
                        enabled: conflictWindow.split.indexOf(modelData.index) < 0
                        Layout.row: index + 1
                        Layout.column: 3
                        Layout.alignment: Qt.AlignTop
                        icon.source: "qrc:/icons/split.svg"
                        icon.width: Math.round(20 * CScale.factor)
                        icon.height: Math.round(20 * CScale.factor)
                        icon.color: enabled ? CStyle.colours.buttonText : CStyle.colours.buttonTextDisabled
                        Accessible.name: qsTr("Keep both")
                        CToolTip { visible: parent.hovered; text: qsTr("Keep both") }
                        onClicked: conflictWindow.splitRow(modelData.index)
                    }
                }
            }
        }
    }
}
