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
// ItemDetails.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.154: A date too long for its place wraps, in every language (D-091)
// v2.0.151: On the Chrono Quick Library
// v0.8.120: The history resized by the person (D-082)
// v0.8.119: A copy from a field's history is a use of the item (D-081)
// v0.6.100: Padlocks and Open in Settings > Vaults; round picture buttons (D-071)
// v0.6.92: Exact sizes (D-069)
// v0.6.86: What the audit says under a password (D-065)
// v0.5.82: Trash, Restore and Archive through the page, asked first (D-062)
// v0.5.78: Texts in dialogs wrap with the window (D-061)
// v0.5.76: A sync conflict settled in the Sync conflicts dialog, no longer on the item (D-060)
// v0.2.51: Its file dialogs as Chrono Viewer's (D-055)
// v0.2.46: The labels end 50 pixels further left (the owner)
// v0.2.45: The notes a merge left, with Use the other value, Delete Permanently and OK or Keep (D-054)
// v0.1.41: The cards on the theme's Base colour (D-051)
// v0.0.24: Item > Show Passwords shows every sensitive field (D-039)
// v0.0.17: As the reference program shows an item (D-033): every section its own card under its heading, every
//          field type, hidden values as dots, History in a field's menu, the note, Last Modified and Created,
//          Autosubmit Login, the Trash and the Archive
// v0.0.14: The icon of the item's category; the star that marks a favourite; the template under the title; the
//          tags; the attachments, each saved with Save as… (D-027, D-028, D-029)
// v0.0.9: Initial release (D-025)

// The chosen item, read-only (D-025, D-033): its header with the pencil, the
// star and "…", then its fields in framed cards, one per section, the
// label at the right in grey, the value beside it, a "…" menu at the end of
// each row. Empty, deleted and hidden fields are not shown.
Item {
    id: itemDetails
    objectName: "itemDetails"

    property string itemId: ""
    // Item > Show Passwords: every sensitive field as text (D-039).
    property bool revealAll: false
    // Read again whenever the vault's items change.
    property int refresh: 0
    readonly property var item: itemId !== "" && refresh >= 0 ? VaultController.item(itemId) : ({})
    // What a merge left on the item to settle (D-054).
    readonly property var mergeNotes: itemId !== "" && refresh >= 0 ? VaultController.mergeNotes(itemId) : []

    // The fields as cards: [{heading, rows: [field…]}]; a section without a
    // field to show is left out, as the reference program does (D-033).
    readonly property var cards: {
        const all = item.fields || []
        let result = [{ heading: "", rows: [] }]
        for (const field of all) {
            if (field.deleted || field.kind === "hidden")
                continue
            if (field.kind === "section") {
                result.push({ heading: field.name, rows: [] })
                continue
            }
            if (field.value === "")
                continue
            result[result.length - 1].rows.push(field)
        }
        return result.filter(function(card) { return card.rows.length > 0 })
    }
    // Larger text in a narrow column: a field's name stands above its value.
    readonly property bool namesAbove: CScale.textGrowth > 1 && width < 360 * CScale.textGrowth * CScale.factor
    // 50 to the left (the owner, 23 November 2026); wider for larger text, as far as the values keep most of the room.
    readonly property real labelWidth: Math.max(170 * CScale.factor, Math.min(170 * CScale.textGrowth * CScale.factor, width * 0.35))
    readonly property real rowHeight: (54 + CScale.moreLine) * CScale.factor
    // Card borders and the lines between rows: a faint shade of the text,
    // seen on a light and a dark page alike.
    readonly property color lineColour: Qt.rgba(CStyle.colours.text.r, CStyle.colours.text.g, CStyle.colours.text.b, 0.14)

    signal editRequested()
    signal trashRequested()
    signal restoreRequested()
    signal archiveRequested()
    signal conflictRequested(string itemId)
    signal itemRequested(string itemId)

    Connections {
        target: VaultController.items
        function onModelReset() { itemDetails.refresh++ }
    }

    // Larger text in a narrow window: the name goes below its icon and the buttons, where it has the whole width.
    readonly property bool isNameBelow: CScale.textGrowth > 1 && width < 270 * CScale.textGrowth * CScale.factor

    // One-time codes count down every second.
    property int tick: 0
    Timer {
        interval: 1000
        repeat: true
        running: itemDetails.visible && itemDetails.itemId !== ""
        onTriggered: itemDetails.tick++
    }

    CExactColumn {
        anchors.fill: parent
        gap: 0

        // The header: icon, title, and the pencil, the star and "…".
        CExactRow {
            gap: 6 * CScale.factor
            Layout.fillWidth: true
            Layout.margins: 12 * CScale.factor
            Image {
                source: itemDetails.item.icon ? "data:image/png;base64," + itemDetails.item.icon
                        : (itemDetails.item.defaultIcon || "")
                sourceSize: Qt.size(Math.round(40 * CScale.factor), Math.round(40 * CScale.factor))
                Layout.preferredWidth: Math.round(40 * CScale.factor)
                Layout.preferredHeight: Math.round(40 * CScale.factor)
                Layout.alignment: Qt.AlignTop
                Layout.rightMargin: 12 * CScale.factor // 18 to the title
            }
            CText {
                objectName: "itemTitle"
                visible: !itemDetails.isNameBelow
                text: itemDetails.item.title || ""
                textFormat: Text.PlainText
                font.bold: true
                font.pointSize: CScale.font.pointSize + 3
                wrapMode: CScale.textGrowth > 1 ? Text.Wrap : Text.NoWrap
                maximumLineCount: CScale.textGrowth > 1 ? 3 : 1
                elide: Text.ElideRight
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
            }
            Item { visible: itemDetails.isNameBelow; Layout.fillWidth: true }
            PictureButton {
                objectName: "editButton"
                visible: !itemDetails.item.trashed
                icon.source: "qrc:/icons/edit.svg"
                icon.color: CStyle.colours.buttonText
                onClicked: itemDetails.editRequested()
                CToolTip { visible: parent.hovered; text: qsTr("Edit") }
                Layout.alignment: Qt.AlignTop
            }
            PictureButton {
                objectName: "favouriteButton"
                icon.source: itemDetails.item.favourite ? "qrc:/icons/star-filled.svg" : "qrc:/icons/star.svg"
                icon.color: CStyle.colours.buttonText
                onClicked: VaultController.setFavourite(itemDetails.itemId, !itemDetails.item.favourite)
                CToolTip { visible: parent.hovered; text: itemDetails.item.favourite ? qsTr("Remove from Favorites") : qsTr("Add to Favorites") }
                Layout.alignment: Qt.AlignTop
            }
            PictureButton {
                objectName: "itemMenuButton"
                dots: true
                menuOpen: itemMenu.visible
                onClicked: itemMenu.popup(this, 0, height)
                Layout.alignment: Qt.AlignTop
                CMenu {
                    id: itemMenu
                    T.Action {
                        text: itemDetails.item.archived ? qsTr("Unarchive") : qsTr("Archive")
                        enabled: !itemDetails.item.trashed
                        onTriggered: itemDetails.archiveRequested()
                    }
                    T.Action {
                        text: itemDetails.item.trashed ? qsTr("Restore") : qsTr("Move to Trash")
                        onTriggered: itemDetails.item.trashed ? itemDetails.restoreRequested() : itemDetails.trashRequested()
                    }
                }
            }
        }
        CText {
            objectName: "itemTitle"
            visible: itemDetails.isNameBelow
            text: itemDetails.item.title || ""
            textFormat: Text.PlainText
            font.bold: true
            font.pointSize: CScale.font.pointSize + 3
            wrapMode: Text.Wrap
            maximumLineCount: 3
            elide: Text.ElideRight
            Layout.fillWidth: true
            Layout.leftMargin: 12 * CScale.factor
            Layout.rightMargin: 12 * CScale.factor
            Layout.bottomMargin: 12 * CScale.factor
        }
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 1
            color: CStyle.colours.fieldBorder
        }

        CScrollView {
            id: fieldsScroll
            Layout.fillWidth: true
            Layout.fillHeight: true
            contentWidth: availableWidth
            clip: true

            CExactColumn {
                width: fieldsScroll.availableWidth - 2 * 12 * CScale.factor
                x: 12 * CScale.factor
                gap: 12 * CScale.factor

                Item { Layout.preferredHeight: 0 }

                // In the Trash or the Archive: said, with the way out.
                CExactRow {
                    visible: itemDetails.item.trashed === true || itemDetails.item.archived === true
                    Layout.fillWidth: true
                    CText {
                        text: itemDetails.item.trashed ? qsTr("This item is in the Trash.") : qsTr("This item is archived.")
                        font.bold: true
                        Layout.fillWidth: true
                    }
                    CButton {
                        objectName: "restoreButton"
                        text: itemDetails.item.trashed ? qsTr("Restore") : qsTr("Unarchive")
                        onClicked: itemDetails.item.trashed ? itemDetails.restoreRequested() : itemDetails.archiveRequested()
                    }
                    CButton {
                        objectName: "deleteForeverButton"
                        visible: itemDetails.item.trashed === true
                        text: qsTr("Delete Permanently…")
                        onClicked: itemDetails.trashRequested()
                    }
                }

                // What a merge left to settle (D-054), settled in the Sync
                // conflicts dialog (D-060).
                Rectangle {
                    id: mergeNote
                    objectName: "mergeNote"
                    visible: itemDetails.mergeNotes.length > 0
                    Layout.fillWidth: true
                    implicitHeight: noteLayout.implicitHeight + 2 * (1 + 12 * CScale.factor)
                    radius: Math.round(6 * CScale.factor)
                    color: "transparent"
                    border.color: CStyle.colours.textAlarm
                    border.width: Math.max(1, Math.round(CScale.factor))
                    CExactRow {
                        id: noteLayout
                        anchors.fill: parent
                        anchors.margins: 1 + 12 * CScale.factor
                        gap: 6 * CScale.factor
                        CText {
                            Layout.fillWidth: true
                            wrapMode: Text.Wrap
                            text: qsTr("This item has a sync conflict.")
                        }
                        CButton {
                            objectName: "settleConflictButton"
                            text: qsTr("Settle…")
                            onClicked: itemDetails.conflictRequested(itemDetails.itemId)
                        }
                    }
                }

                // The tags, each a way to the items that carry it (D-028).
                Flow {
                    Layout.fillWidth: true
                    spacing: 6 * CScale.factor
                    visible: (itemDetails.item.tags || []).length > 0
                    Repeater {
                        model: itemDetails.item.tags || []
                        delegate: CButton {
                            required property string modelData
                            objectName: "detailsTag"
                            text: CMnemonics.escaped(modelData)
                            icon.source: "qrc:/icons/tag.svg"
                            icon.color: CStyle.colours.buttonText
                            flat: true
                            onClicked: VaultController.filter = "tag:" + modelData
                        }
                    }
                }

                // One card per section, its heading above it at the value column.
                Repeater {
                    model: itemDetails.cards
                    delegate: CExactColumn {
                        id: cardBlock
                        required property var modelData
                        gap: 6 * CScale.factor
                        Layout.fillWidth: true
                        CText {
                            objectName: "sectionHeading"
                            visible: cardBlock.modelData.heading !== ""
                            text: cardBlock.modelData.heading
                            textFormat: Text.PlainText
                            font.bold: true
                            opacity: 0.7
                            leftPadding: itemDetails.namesAbove ? 12 * CScale.factor : itemDetails.labelWidth + 24 * CScale.factor
                            Layout.topMargin: 6 * CScale.factor
                        }
                        Rectangle {
                            objectName: "fieldCard"
                            Layout.fillWidth: true
                            implicitHeight: rows.implicitHeight
                            color: CStyle.colours.fieldBackground // the theme's Base (the owner, D-051)
                            border.color: itemDetails.lineColour
                            radius: Math.round(6 * CScale.factor)
                            Column {
                                id: rows
                                width: parent.width
                                Repeater {
                                    model: cardBlock.modelData.rows
                                    delegate: FieldRow { details: itemDetails }
                                }
                            }
                        }
                    }
                }

                // The item's own note (D-033).
                Rectangle {
                    visible: (itemDetails.item.note || "") !== ""
                    Layout.fillWidth: true
                    implicitHeight: noteRow.implicitHeight
                    color: CStyle.colours.fieldBackground // the theme's Base (the owner, D-051)
                    border.color: itemDetails.lineColour
                    radius: Math.round(6 * CScale.factor)
                    FieldRow {
                        id: noteRow
                        details: itemDetails
                        modelData: ({ name: qsTr("Note"), kind: "multiline", value: itemDetails.item.note || "",
                                      sensitive: false, history: [] })
                        index: 0
                    }
                }

                // The attachments (D-029): saved only where the person chooses.
                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: attachmentRows.implicitHeight
                    visible: (itemDetails.item.attachments || []).length > 0
                    color: CStyle.colours.fieldBackground // the theme's Base (the owner, D-051)
                    border.color: itemDetails.lineColour
                    radius: Math.round(6 * CScale.factor)
                    Column {
                        id: attachmentRows
                        width: parent.width
                        Repeater {
                            model: itemDetails.item.attachments || []
                            delegate: Item {
                                id: attachmentRow
                                required property var modelData
                                required property int index
                                width: attachmentRows.width
                                implicitHeight: itemDetails.rowHeight
                                Rectangle {
                                    visible: attachmentRow.index > 0
                                    width: parent.width
                                    height: 1
                                    color: itemDetails.lineColour
                                }
                                CExactRow {
                                    anchors.fill: parent
                                    anchors.leftMargin: 12 * CScale.factor
                                    anchors.rightMargin: 12 * CScale.factor
                                    gap: 6 * CScale.factor
                                    Image {
                                        source: "qrc:/icons/attachment.svg"
                                        sourceSize: Qt.size(Math.round(16 * CScale.factor), Math.round(16 * CScale.factor))
                                    }
                                    CText {
                                        text: attachmentRow.modelData.name
                                        textFormat: Text.PlainText
                                        elide: Text.ElideMiddle
                                        Layout.fillWidth: true
                                    }
                                    CText {
                                        text: VaultController.sizeText(attachmentRow.modelData.size)
                                        opacity: 0.7
                                    }
                                    CButton {
                                        objectName: "saveAttachmentButton"
                                        text: qsTr("Save as…")
                                        onClicked: itemDetails.askWhereToSave(attachmentRow.modelData)
                                    }
                                }
                            }
                        }
                    }
                }

                // When it was changed and made, and Autosubmit Login (D-033).
                GridLayout {
                    columns: itemDetails.namesAbove ? 1 : 2
                    Layout.fillWidth: true
                    columnSpacing: 24 * CScale.factor
                    rowSpacing: 6 * CScale.factor
                    Layout.topMargin: 6 * CScale.factor
                    CText {
                        text: qsTr("Last Modified:")
                        opacity: 0.7
                        wrapMode: CScale.textGrowth > 1 ? Text.Wrap : Text.NoWrap
                        horizontalAlignment: itemDetails.namesAbove ? Text.AlignLeft : Text.AlignRight
                        Layout.preferredWidth: itemDetails.namesAbove ? CScale.whole(implicitWidth) : itemDetails.labelWidth
                    }
                    CText {
                        objectName: "lastModified"
                        text: itemDetails.item.modified || ""
                        opacity: 0.85
                        wrapMode: Text.Wrap
                        Layout.fillWidth: true
                    }
                    CText {
                        text: qsTr("Created:")
                        opacity: 0.7
                        wrapMode: CScale.textGrowth > 1 ? Text.Wrap : Text.NoWrap
                        horizontalAlignment: itemDetails.namesAbove ? Text.AlignLeft : Text.AlignRight
                        Layout.preferredWidth: itemDetails.namesAbove ? CScale.whole(implicitWidth) : itemDetails.labelWidth
                    }
                    CText {
                        text: itemDetails.item.created || ""
                        opacity: 0.85
                        wrapMode: Text.Wrap
                        Layout.fillWidth: true
                    }
                    Item { Layout.preferredWidth: itemDetails.labelWidth; visible: autoSubmitBox.visible && !itemDetails.namesAbove }
                    WrappingTickBox {
                        id: autoSubmitBox
                        objectName: "autoSubmitBox"
                        visible: itemDetails.item.categoryId === "login" && !itemDetails.item.trashed
                        text: qsTr("Autosubmit Login")
                        checked: itemDetails.item.autoSubmit === true
                        onToggled: {
                            let changed = VaultController.item(itemDetails.itemId)
                            changed.autoSubmit = checked
                            VaultController.saveItem(changed)
                        }
                    }
                }

                Item { Layout.preferredHeight: 0 }
            }
        }
    }

    function showHistory(field) {
        historyWindow.showFor(field)
    }

    // A field's earlier values, newest first (D-033).
    DialogWindow {
        id: historyWindow
        objectName: "historyWindow"
        memoryName: "fieldHistory"
        // A list of values: resized by the person (D-082).
        fitsContent: false
        property var field: ({})
        property bool revealed: false
        title: qsTr("History of “%1”").arg(field.name || "")
        standardButtons: CStandardButton.Close
        function showFor(chosen) {
            field = chosen
            revealed = false
            open()
        }
        ownAtLeft: CButton {
            visible: historyWindow.field.sensitive === true
            text: historyWindow.revealed ? qsTr("Hide") : qsTr("Show")
            onClicked: historyWindow.revealed = !historyWindow.revealed
        }
        CExactColumn {
            gap: 6 * CScale.factor
            Layout.preferredWidth: 460 * CScale.textGrowth * CScale.factor
            Layout.fillWidth: true
            Repeater {
                model: historyWindow.field.history || []
                delegate: CExactRow {
                    required property var modelData
                    Layout.fillWidth: true
                    CText {
                        text: historyWindow.field.sensitive && !historyWindow.revealed ? "••••••••" : modelData.value
                        textFormat: Text.PlainText
                        font.family: "Noto Sans Mono"
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }
                    CText {
                        text: modelData.changed
                        opacity: 0.7
                    }
                    CButton {
                        text: qsTr("Copy")
                        onClicked: {
                            VaultController.copyToClipboard(modelData.value)
                            VaultController.usedItem(itemDetails.itemId) // a use (D-081)
                        }
                    }
                }
            }
        }
    }

    // A web or email address as a link, its text escaped, never read as markup.
    function link(address, words) {
        const escape = function(text) {
            return String(text).replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;").replace(/"/g, "&quot;")
        }
        return "<a style=\"text-decoration:none\" href=\"" + escape(address) + "\">" + escape(words) + "</a>"
    }

    property var savingAttachment: ({})
    function askWhereToSave(attachment) {
        savingAttachment = attachment
        saveDialog.propose(attachment.name)
        saveDialog.open()
    }

    FilePicker {
        id: saveDialog
        memoryName: "ItemDetails.saveDialog"
        parentWindow: itemDetails
        title: qsTr("Save the attachment")
        saves: true
        onAccepted: VaultController.saveAttachment(itemDetails.itemId, itemDetails.savingAttachment.id, selectedFile)
    }
}
