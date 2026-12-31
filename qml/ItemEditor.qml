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
// ItemEditor.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.154: The names of fields follow a change of language (D-091)
// v2.0.151: On the Chrono Quick Library
// v1.0.133: Every field's name can be changed in Field Options, a template's field too (D-015 point 3)
// v0.8.121: Field Options as its mockup: the switch at the start of its column; Delete Field in the new red (D-082)
// v0.8.120: Field options and the questions in the one width (D-082)
// v0.7.111: Question dialogs fit their text (D-079)
// v0.6.100: Padlocks and Open in Settings > Vaults; round picture buttons (D-071)
// v0.6.92: Exact sizes (D-069)
// v0.5.82: Edit puts the keyboard in the title, Esc cancels, Ctrl+S saves (D-062)
// v0.5.78: Texts in dialogs wrap with the window (D-061)
// v0.3.62: Save closes the editor on the saved item (the owner)
// v0.2.59: The labels and fields 50 to the left, as the view (the owner)
// v0.2.51: Its file dialogs as Chrono Viewer's (D-055)
// v0.1.41: The item's own Notes box; the reference program's field types and names (D-051)
// v0.0.40: Add at the left, Save and Cancel at the right; a click on the icon opens the icon picker (D-050)
// v0.0.18: As the reference program's editor (D-034): Cancel, "Add ▾" and a blue Save at the top; the icon with a
//          pencil badge; the title across the width; one row per field with its label at the right, the drag
//          handle and a blue "…" under the mouse; Field Options; sections as headings
// v0.0.17: Every part of an item and its fields kept through an edit (D-033)
// v0.0.14: Every template; fields moved up and down and removed; a field of several lines; tags; attachments
// v0.0.9: The delete question reachable from the Item menu (D-025)
// v0.0.7: Text sizes follow the UI scaling (D-023)
// v0.0.5: Whoever waits for the editor hears when the person cancels
// v0.0.4: One font in every field; the eye inside the password fields; the item's icon
// v0.0.3: Initial release

// One item being changed (D-034): its icon and title, its fields one per
// row, its tags and attachments. Nothing is kept until Save.
Item {
    id: editor

    property string itemId: ""
    property bool isNote: false
    property string templateId: ""
    property string categoryId: ""
    property string defaultIcon: ""
    property bool favourite: false
    // What this editor does not change, kept as it was (D-033).
    property var kept: ({})
    // Files being read for this item; their answers come from the controller.
    property var waitingFor: []
    property bool isNew: false
    property string loadedNote
    property bool changed: false
    property string icon: ""   // the item's own icon, PNG in base64; empty for the category's

    // Esc is Cancel, Ctrl+S is Save (D-062).
    Keys.onEscapePressed: whenFree(close)
    Shortcut {
        sequences: [StandardKey.Save]
        enabled: editor.itemId !== "" && editor.visible && CScale.focusWindow === editor.Window.window && saveButton.enabled
        onActivated: saveButton.clicked()
    }

    property var afterAsking: null
    property var afterCancelling: null

    // Larger text in a narrow column: a field's name stands above it.
    readonly property bool namesAbove: CScale.textGrowth > 1 && width < 360 * CScale.textGrowth * CScale.factor
    // 50 to the left, as the view (the owner, 23 November 2026); wider for larger text, as the view.
    readonly property real labelWidth: Math.max(170 * CScale.factor, Math.min(170 * CScale.textGrowth * CScale.factor, width * 0.35))
    readonly property color lineColour: Qt.rgba(CStyle.colours.text.r, CStyle.colours.text.g, CStyle.colours.text.b, 0.14)
    // The reference program's field types, in the order its Field Options lists them.
    // The field types, with the reference program's names, in its order
    // (D-051).
    readonly property var kinds: [
        { kind: "text", name: qsTr("Text") },
        { kind: "password", name: qsTr("Password") },
        { kind: "pin", name: qsTr("PIN") },
        { kind: "numeric", name: qsTr("Numeric") },
        { kind: "date", name: qsTr("Date") },
        { kind: "email", name: qsTr("Email") },
        { kind: "url", name: qsTr("URL") },
        { kind: "phone", name: qsTr("Phone") },
        { kind: "username", name: qsTr("Username") },
        { kind: "totp", name: qsTr("One-time Code") },
        { kind: "multiline", name: qsTr("Multiline") },
        { kind: "ccName", name: qsTr("Cardholder Name") },
        { kind: "ccNumber", name: qsTr("Card Number") },
        { kind: "ccCvc", name: qsTr("CVC") },
        { kind: "ccPin", name: qsTr("Card PIN") },
        { kind: "ccExpiry", name: qsTr("Expiry Date") },
        { kind: "ccBankname", name: qsTr("Bank Name") },
        { kind: "ccTxnpassword", name: qsTr("Transaction Password") },
        { kind: "ccType", name: qsTr("Card Type") },
        { kind: "ccValidfrom", name: qsTr("Valid From") }
    ]

    // The kinds that hide their value from the start (D-051).
    function secretKind(kind) {
        return kind === "password" || kind === "ccPin" || kind === "pin" || kind === "ccTxnpassword"
    }

    signal closed(bool wasOpen)
    signal stored(string itemId)

    // Runs the action now, or, when there are changes not saved yet, after
    // asking whether to save them (OR-15). A file still being read holds it
    // up (D-029). When the person cancels, "abandoned" is run, if given.
    function whenFree(action, abandoned) {
        if (itemId !== "" && waitingFor.length > 0) {
            readingDialog.open()
            if (abandoned)
                abandoned()
            return
        }
        if (itemId !== "" && changed) {
            afterAsking = action
            afterCancelling = abandoned === undefined ? null : abandoned
            unsavedDialog.open()
        } else {
            action()
        }
    }

    function edit(map, isNewItem) {
        itemId = map.id
        isNote = map.isNote
        templateId = map.templateId
        categoryId = map.categoryId
        defaultIcon = map.defaultIcon
        favourite = map.favourite
        isNew = isNewItem
        titleField.text = map.title
        icon = map.icon
        waitingFor = []
        fieldsModel.clear()
        for (let field of map.fields)
            fieldsModel.append({ role: field.role, label: field.label, name: field.name,
                                 kind: field.kind, value: field.value, sensitive: field.sensitive === true,
                                 deleted: field.deleted === true, hiddenType: field.hiddenType || "",
                                 uid: field.uid || 0 })
        kept = { subtitle: map.subtitle || "", autoSubmit: map.autoSubmit === true, website: map.website || "" }
        loadedNote = map.note || ""
        noteArea.text = loadedNote
        tagsModel.clear()
        for (let tag of map.tags)
            tagsModel.append({ tag: tag })
        tagField.clear()
        attachmentsModel.clear()
        for (let attachment of map.attachments)
            attachmentsModel.append({ attachmentId: attachment.id, name: attachment.name, size: attachment.size })
        changed = false
        titleField.forceActiveFocus()
    }

    function close() {
        const wasOpen = itemId !== ""
        itemId = ""
        fieldsModel.clear()
        tagsModel.clear()
        attachmentsModel.clear()
        waitingFor = []
        tagField.clear()
        titleField.clear()
        changed = false
        closed(wasOpen)
    }

    // The item as it stands in the editor, for saveItem and setEditAside.
    function asItem() {
        let fields = []
        for (let index = 0; index < fieldsModel.count; ++index) {
            const field = fieldsModel.get(index)
            fields.push({ role: field.role, label: field.label, kind: field.kind, value: field.value,
                          sensitive: field.sensitive, deleted: field.deleted, hiddenType: field.hiddenType,
                          uid: field.uid })
        }
        // A tag typed but not yet added with Enter counts too.
        let tags = []
        for (let index = 0; index < tagsModel.count; ++index)
            tags.push(tagsModel.get(index).tag)
        if (tagField.text.trim() !== "")
            tags.push(tagField.text)
        let attachments = []
        for (let index = 0; index < attachmentsModel.count; ++index)
            attachments.push({ id: attachmentsModel.get(index).attachmentId })
        return { id: itemId, templateId: templateId, categoryId: categoryId,
                 title: titleField.text, fields: fields, icon: icon, tags: tags,
                 favourite: favourite, attachments: attachments, subtitle: kept.subtitle,
                 note: noteArea.text, autoSubmit: kept.autoSubmit, website: kept.website }
    }

    function store() {
        addTag()
        if (VaultController.saveItem(asItem())) {
            isNew = false
            changed = false
            titleField.text = VaultController.item(itemId).title
            stored(itemId)
        }
    }

    function addField(kind) {
        const isSection = kind === "section"
        fieldsModel.append({ role: "", label: isSection ? qsTr("New section") : qsTr("New field"),
                             name: isSection ? qsTr("New section") : qsTr("New field"), kind: kind, value: "",
                             sensitive: editor.secretKind(kind), deleted: false, hiddenType: "",
                             uid: 0 })
        changed = true
        return fieldsModel.count - 1
    }

    // Moves a field by this many places (D-034: the drag handle).
    function moveField(index, step) {
        const target = index + step
        if (step === 0 || target < 0 || target >= fieldsModel.count)
            return
        fieldsModel.move(index, target, 1)
        changed = true
    }

    // The tag typed in the tag field, kept once (D-028).
    function addTag() {
        const tag = tagField.text.split("/").map(function(part) { return part.trim() })
                            .filter(function(part) { return part !== "" }).join("/")
        tagField.clear()
        if (tag === "")
            return
        for (let index = 0; index < tagsModel.count; ++index) {
            if (tagsModel.get(index).tag === tag)
                return
        }
        tagsModel.append({ tag: tag })
        changed = true
    }

    function removeTag(index) {
        tagsModel.remove(index)
        changed = true
    }

    // A file the person picked: read off the window's thread (D-029).
    function addAttachment(file) {
        const requestId = VaultController.readAttachment(file)
        if (requestId !== "")
            waitingFor = waitingFor.concat([requestId])
    }

    function kindName(kind) {
        for (const one of kinds) {
            if (one.kind === kind)
                return one.name
        }
        return kind === "section" ? qsTr("Section") : kind
    }

    Connections {
        target: VaultController
        function onAttachmentRead(requestId, name, size, ok) {
            if (editor.waitingFor.indexOf(requestId) < 0)
                return
            editor.waitingFor = editor.waitingFor.filter(function(one) { return one !== requestId })
            if (ok) {
                attachmentsModel.append({ attachmentId: requestId, name: name, size: size })
                editor.changed = true
            }
        }
    }

    ListModel { id: fieldsModel }

    // The name of a template's field without a name of its own follows the language, also while the item is edited (D-091).
    Connections {
        target: VaultController
        function onLanguageChanged() {
            for (let index = 0; index < fieldsModel.count; ++index) {
                const field = fieldsModel.get(index)
                if (field.role !== "" && field.label === "")
                    fieldsModel.setProperty(index, "name", VaultController.fieldName(field.role))
            }
        }
    }
    ListModel { id: tagsModel }
    ListModel { id: attachmentsModel }

    CExactColumn {
        anchors.fill: parent
        visible: editor.itemId !== ""
        gap: 0

        // "Add ▾" at the left; the blue Save and Cancel at the right, 12
        // pixels between the buttons and the icon below (the owner, D-050).
        BreakingRow {
            columnSpacing: 6 * CScale.factor
            Layout.margins: 12 * CScale.factor
            CButton {
                objectName: "addButton"
                text: qsTr("Add") + "  ▾"
                onClicked: addMenu.popup(this, 0, height)
                CMenu {
                    id: addMenu
                    T.Action {
                        text: qsTr("Attachment")
                        onTriggered: attachmentDialog.open()
                    }
                    T.Action {
                        text: qsTr("Section")
                        onTriggered: fieldOptions.showForNew("section")
                    }
                    T.Action {
                        text: qsTr("Field")
                        onTriggered: fieldOptions.showForNew("text")
                    }
                }
            }
            Item { Layout.fillWidth: true }
            buttons: [
                CButton {
                    id: saveButton
                    objectName: "saveButton"
                    text: qsTr("Save")
                    isDefault: true
                    // Not while a file is still being read: it would be left out.
                    enabled: (editor.changed || editor.isNew) && editor.waitingFor.length === 0
                    // Stored, then the editor closes on the saved item (the owner, 0.3.62).
                    onClicked: {
                        editor.store()
                        if (!editor.changed && !editor.isNew)
                            editor.close()
                    }
                },
                CButton {
                    objectName: "cancelButton"
                    text: qsTr("Cancel")
                    // Cancel means: leave without keeping the changes.
                    // With changes not saved yet, asked first, never lost by one click
                    // (OR-15); without, the editor just closes.
                    onClicked: editor.whenFree(editor.close)
                }
            ]
        }

        // The icon with its pencil badge, and the title across the width.
        CExactRow {
            gap: 18 * CScale.factor
            Layout.fillWidth: true
            Layout.leftMargin: 12 * CScale.factor
            Layout.rightMargin: 12 * CScale.factor
            Layout.bottomMargin: 12 * CScale.factor
            // A click anywhere on the icon opens the icon picker (D-050).
            Item {
                objectName: "itemIcon"
                Layout.preferredWidth: 52 * CScale.factor
                Layout.preferredHeight: 52 * CScale.factor
                Image {
                    objectName: "itemIconImage"
                    anchors.fill: parent
                    source: editor.icon !== "" ? "data:image/png;base64," + editor.icon : editor.defaultIcon
                    sourceSize: Qt.size(width, height)
                }
                CButton {
                    flat: true
                    objectName: "iconBadge"
                    width: 22 * CScale.factor
                    height: width
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    anchors.margins: -4 * CScale.factor
                    icon.source: "qrc:/icons/edit.svg"
                    icon.color: CStyle.colours.buttonText
                    icon.width: Math.round(12 * CScale.factor)
                    icon.height: Math.round(12 * CScale.factor)
                    background: Rectangle {
                        radius: width / 2
                        color: CStyle.colours.windowBackground
                        border.color: editor.lineColour
                    }
                    onClicked: editor.chooseIcon()
                }
                MouseArea {
                    objectName: "itemIconArea"
                    anchors.fill: parent
                    z: -1 // the badge, on top, answers for itself
                    cursorShape: Qt.PointingHandCursor
                    hoverEnabled: true
                    onClicked: editor.chooseIcon()
                    CToolTip { visible: parent.containsMouse; text: qsTr("Change the icon") }
                }
            }
            CTextField {
                id: titleField
                objectName: "titleField"
                placeholderText: editor.isNote ? qsTr("Title of the note") : qsTr("Title, for example the site's name")
                Layout.fillWidth: true
                onTextEdited: editor.changed = true
            }
        }
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 1
            color: CStyle.colours.fieldBorder
        }

        CScrollView {
            id: scroller
            Layout.fillWidth: true
            Layout.fillHeight: true
            contentWidth: availableWidth
            clip: true

            CExactColumn {
                width: scroller.availableWidth - 2 * 12 * CScale.factor
                x: 12 * CScale.factor
                gap: 6 * CScale.factor

                Item { Layout.preferredHeight: 6 * CScale.factor }

                Column {
                    id: fieldColumn
                    Layout.fillWidth: true
                    spacing: 6 * CScale.factor

                    // The row whose top is nearest to y, for dragging.
                    function indexAt(y) {
                        let found = -1
                        for (let index = 0; index < fieldRows.count; ++index) {
                            const row = fieldRows.itemAt(index)
                            if (row && row.visible && y >= row.y)
                                found = index
                        }
                        return found
                    }

                    Repeater {
                        id: fieldRows
                        model: fieldsModel
                        delegate: Item {
                            id: fieldRow
                            required property int index
                            required property var model
                            readonly property bool isSection: model.kind === "section"
                            readonly property bool isSecret: model.kind === "password" || model.sensitive === true
                            // Shown under the mouse; always on a touch screen, which has no hover.
                            readonly property bool active: rowHover.hovered || dragArea.pressed || VaultController.touchScreen
                            // Kept but never shown, as in the reference program (D-033).
                            visible: !(model.deleted === true || model.kind === "hidden")
                            width: fieldColumn.width
                            height: visible ? Math.max((40 + CScale.moreLine) * CScale.factor,
                                                       fieldHeight + (nameAbove.visible ? nameAbove.implicitHeight : 0)
                                                       + belowHeight + 12 * CScale.factor) : 0
                            // The round button at the end may be higher than the field; the gaps are those between the fields (D-093).
                            readonly property real fieldHeight: line.implicitHeight > optionsButton.implicitHeight + 1 ? line.implicitHeight
                                                                : (28 + CScale.moreLine) * CScale.factor
                            // Larger text in a narrow window: Generate goes below, so the password keeps its room.
                            readonly property bool isGenerateBelow: editor.namesAbove && model.kind === "password"
                                                                    && width < 200 * CScale.factor + generateButton.implicitWidth * 1.5
                            readonly property real belowHeight: isGenerateBelow ? generateBelow.implicitHeight + 6 * CScale.factor : 0

                            HoverHandler { id: rowHover }
                            Rectangle {
                                anchors.fill: parent
                                radius: Math.round(4 * CScale.factor)
                                color: Qt.rgba(CStyle.colours.text.r, CStyle.colours.text.g, CStyle.colours.text.b, 0.06)
                                visible: fieldRow.active
                            }

                            CText {
                                id: nameAbove
                                objectName: "fieldNameAbove"
                                visible: editor.namesAbove && !fieldRow.isSection
                                y: 6 * CScale.factor
                                x: dragHandle.x + dragHandle.width + line.gap
                                width: parent.width - x
                                text: fieldRow.model.name
                                textFormat: Text.PlainText
                                wrapMode: Text.Wrap
                                opacity: 0.7
                            }
                            CExactRow {
                                id: line
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.verticalCenter: parent.verticalCenter
                                anchors.verticalCenterOffset: ((nameAbove.visible ? nameAbove.implicitHeight : 0) - fieldRow.belowHeight) / 2
                                gap: (editor.namesAbove ? 6 : 12) * CScale.factor

                                // The drag handle: drag it up or down to move the field.
                                CText {
                                    id: dragHandle
                                    objectName: "dragHandle"
                                    text: "≡"
                                    font.pointSize: 13 // a sign, as those of the buttons
                                    opacity: fieldRow.active ? 0.8 : 0
                                    Layout.leftMargin: 12 * CScale.factor
                                    MouseArea {
                                        id: dragArea
                                        anchors.fill: parent
                                        anchors.margins: -6 * CScale.factor
                                        cursorShape: Qt.SizeVerCursor
                                        onPositionChanged: function(mouse) {
                                            const point = mapToItem(fieldColumn, mouse.x, mouse.y)
                                            const target = fieldColumn.indexAt(point.y)
                                            if (target >= 0 && target !== fieldRow.index)
                                                editor.moveField(fieldRow.index, target - fieldRow.index)
                                        }
                                    }
                                }
                                CText {
                                    visible: !fieldRow.isSection && !editor.namesAbove
                                    text: fieldRow.model.name
                                    textFormat: Text.PlainText
                                    horizontalAlignment: Text.AlignRight
                                    opacity: 0.7
                                    elide: Text.ElideRight
                                    Layout.preferredWidth: editor.labelWidth - 30 * CScale.factor
                                    Layout.alignment: fieldRow.model.kind === "multiline" ? Qt.AlignTop : Qt.AlignVCenter
                                    Layout.topMargin: fieldRow.model.kind === "multiline" ? 8 * CScale.factor : 0
                                }
                                // A section's heading, bold, at the value column.
                                CText {
                                    objectName: "editorSectionHeading"
                                    visible: fieldRow.isSection
                                    text: fieldRow.model.label
                                    textFormat: Text.PlainText
                                    font.bold: true
                                    opacity: 0.7
                                    leftPadding: editor.namesAbove ? 0 : editor.labelWidth - 18 * CScale.factor
                                    Layout.fillWidth: true
                                    Layout.topMargin: 12 * CScale.factor
                                }
                                CTextField {
                                    visible: !fieldRow.isSection && !fieldRow.isSecret && fieldRow.model.kind !== "multiline"
                                    text: fieldRow.model.value
                                    font.family: fieldRow.model.kind === "totp" ? "Noto Sans Mono" : CScale.font.family
                                    placeholderText: fieldRow.model.kind === "totp" ? qsTr("Enter secret key") : ""
                                    Layout.fillWidth: true
                                    onTextEdited: {
                                        fieldsModel.setProperty(fieldRow.index, "value", text)
                                        editor.changed = true
                                    }
                                }
                                PasswordField {
                                    visible: !fieldRow.isSection && fieldRow.isSecret
                                    text: fieldRow.model.value
                                    Layout.fillWidth: true
                                    onTextEdited: {
                                        fieldsModel.setProperty(fieldRow.index, "value", text)
                                        editor.changed = true
                                    }
                                }
                                CTextArea {
                                    visible: !fieldRow.isSection && !fieldRow.isSecret && fieldRow.model.kind === "multiline"
                                    text: fieldRow.model.value
                                    wrapMode: TextEdit.Wrap
                                    Layout.fillWidth: true
                                    Layout.minimumHeight: (80 + 3 * CScale.moreLine) * CScale.factor
                                    onTextChanged: {
                                        if (text !== fieldRow.model.value) {
                                            fieldsModel.setProperty(fieldRow.index, "value", text)
                                            editor.changed = true
                                        }
                                    }
                                }
                                CButton {
                                    id: generateButton
                                    visible: fieldRow.model.kind === "password" && !fieldRow.isGenerateBelow
                                    text: qsTr("Generate")
                                    onClicked: generator.openFor(fieldRow.index)
                                }
                                // Field Options, in blue, under the mouse.
                                PictureButton {
                                    id: optionsButton
                                    objectName: "fieldOptionsButton"
                                    dots: true
                                    menuOpen: fieldOptions.visible && fieldOptions.fieldIndex === fieldRow.index
                                    mark: isActive ? colours.iconButtonActiveIcon : colours.sliderFill
                                    opacity: fieldRow.active ? 1 : 0
                                    Layout.alignment: fieldRow.model.kind === "multiline" ? Qt.AlignTop : Qt.AlignVCenter
                                    onClicked: fieldOptions.showFor(fieldRow.index, false)
                                }
                            }
                            CButton {
                                id: generateBelow
                                objectName: "generateBelow"
                                visible: fieldRow.isGenerateBelow
                                x: nameAbove.x
                                y: line.y + line.height + 6 * CScale.factor
                                text: generateButton.text
                                onClicked: generator.openFor(fieldRow.index)
                            }
                        }
                    }
                }

                // The item's own Notes: every item has exactly one, always
                // shown here, never deleted (the owner, D-051).
                CText {
                    text: qsTr("Notes")
                    opacity: 0.7
                    Layout.topMargin: 12 * CScale.factor
                }
                CTextArea {
                    id: noteArea
                    objectName: "noteArea"
                    Layout.fillWidth: true
                    Layout.preferredHeight: Math.max(implicitHeight, (120 + 5 * CScale.moreLine) * CScale.factor)
                    placeholderText: qsTr("Add Note")
                    wrapMode: TextEdit.Wrap
                    // Compared with the note that was loaded: pasted by the menu, the box has no keyboard at that moment.
                    onTextChanged: if (editor.itemId !== "" && text !== editor.loadedNote) editor.changed = true
                }

                // Tags (D-028).
                CText {
                    text: qsTr("Tags")
                    opacity: 0.7
                    Layout.topMargin: 12 * CScale.factor
                }
                Flow {
                    Layout.fillWidth: true
                    spacing: 6 * CScale.factor
                    visible: tagsModel.count > 0
                    Repeater {
                        model: tagsModel
                        delegate: CButton {
                            required property int index
                            required property string tag
                            objectName: "tagChip"
                            text: CMnemonics.escaped(tag) + "  ×"
                            flat: true
                            onClicked: editor.removeTag(index)
                            CToolTip { visible: parent.hovered; text: qsTr("Remove this tag") }
                        }
                    }
                }
                CTextField {
                    id: tagField
                    objectName: "tagField"
                    placeholderText: qsTr("Add a tag, for example Work/Servers, and press Enter")
                    Layout.fillWidth: true
                    onAccepted: editor.addTag()
                }

                // Attachments (D-029): kept inside the vault, sealed.
                CText {
                    visible: attachmentsModel.count > 0 || editor.waitingFor.length > 0
                    text: qsTr("Attachments")
                    opacity: 0.7
                    Layout.topMargin: 12 * CScale.factor
                }
                Repeater {
                    model: attachmentsModel
                    delegate: CExactRow {
                        required property int index
                        required property string name
                        required property double size
                        Layout.fillWidth: true
                        Image {
                            source: "qrc:/icons/attachment.svg"
                            sourceSize: Qt.size(Math.round(16 * CScale.factor), Math.round(16 * CScale.factor))
                        }
                        CText {
                            text: name
                            textFormat: Text.PlainText
                            elide: Text.ElideMiddle
                            Layout.fillWidth: true
                        }
                        CText {
                            text: VaultController.sizeText(size)
                            opacity: 0.7
                        }
                        CButton {
                            flat: true
                            text: qsTr("Remove")
                            onClicked: {
                                attachmentsModel.remove(index)
                                editor.changed = true
                            }
                        }
                    }
                }
                CText {
                    visible: editor.waitingFor.length > 0
                    text: qsTr("Reading the file…")
                    opacity: 0.7
                }

                Item { Layout.preferredHeight: 6 * CScale.factor }
            }
        }
    }

    // A field's options (D-034): its name, its type, whether it is hidden,
    // and Delete Field; a section has only its name.
    DialogWindow {
        id: fieldOptions
        objectName: "fieldOptions"
        memoryName: "fieldOptions"
        property int fieldIndex: -1
        property bool isSection: false
        property bool isNewField: false
        property bool changedBefore: false
        title: qsTr("Field Options")
        // A field added through "Add ▾": closed without Save, the editor is
        // as it was, unsaved changes and all.
        function showForNew(kind) {
            changedBefore = editor.changed
            showFor(editor.addField(kind), true)
        }
        standardButtons: CStandardButton.Save
        function showFor(index, isNewField) {
            const field = fieldsModel.get(index)
            fieldIndex = index
            fieldOptions.isNewField = isNewField
            isSection = field.kind === "section"
            // Every field's name can be changed, a template's too (D-015
            // point 3).
            nameField.text = field.name
            let chosen = 0
            for (let at = 0; at < editor.kinds.length; ++at) {
                if (editor.kinds[at].kind === field.kind)
                    chosen = at
            }
            typeBox.currentIndex = chosen
            sensitiveSwitch.checked = field.sensitive === true || field.kind === "password"
            open()
            nameField.forceActiveFocus()
            nameField.selectAll()
        }
        ownAtLeft: CButton {
            objectName: "deleteFieldButton"
            text: qsTr("Delete Field")
            textColor: CStyle.colours.textAlarm // red (the owner, D-082)
            onClicked: {
                fieldsModel.remove(fieldOptions.fieldIndex)
                editor.changed = true
                fieldOptions.isNewField = false
                // The field is gone: nothing of this window goes to the next one.
                fieldOptions.fieldIndex = -1
                fieldOptions.accept()
            }
        }
        onAccepted: {
            if (fieldIndex < 0 || fieldIndex >= fieldsModel.count)
                return
            const role = fieldsModel.get(fieldIndex).role
            if (role === "") {
                const name = nameField.text.trim() === "" ? (isSection ? qsTr("Section") : qsTr("Field"))
                                                           : nameField.text.trim()
                fieldsModel.setProperty(fieldIndex, "label", name)
                fieldsModel.setProperty(fieldIndex, "name", name)
            } else {
                // A template's field emptied or given its template's name
                // again follows the language once more (D-015 point 3).
                const templateName = VaultController.fieldName(role)
                const typed = nameField.text.trim()
                const own = typed === templateName ? "" : typed
                fieldsModel.setProperty(fieldIndex, "label", own)
                fieldsModel.setProperty(fieldIndex, "name", own === "" ? templateName : own)
            }
            if (!isSection) {
                const kind = editor.kinds[typeBox.currentIndex].kind
                fieldsModel.setProperty(fieldIndex, "kind", kind)
                fieldsModel.setProperty(fieldIndex, "sensitive", sensitiveSwitch.checked || kind === "password")
            }
            editor.changed = true
        }
        // Closed without Save: a field just added is not added after all.
        onRejected: {
            if (isNewField && fieldIndex >= 0 && fieldIndex < fieldsModel.count) {
                fieldsModel.remove(fieldIndex)
                editor.changed = changedBefore
            }
            isNewField = false
        }
        // 6 between rows, 12 between a label and its field, as every dialog
        // with labels at the left (the owner, D-093).
        GridLayout {
            columns: 2
            columnSpacing: 12 * CScale.factor
            rowSpacing: 6 * CScale.factor
            Layout.fillWidth: true
            CText { text: fieldOptions.isSection ? qsTr("Section Name") : qsTr("Field Name") }
            CTextField {
                id: nameField
                objectName: "fieldNameField"
                Layout.fillWidth: true
                onAccepted: fieldOptions.accept()
            }
            CText {
                visible: !fieldOptions.isSection
                text: qsTr("Field Type")
            }
            CDropDown {
                id: typeBox
                objectName: "fieldTypeBox"
                visible: !fieldOptions.isSection
                model: editor.kinds
                textRole: "name"
                Layout.fillWidth: true
                // A kind that hides its value starts hidden (D-051).
                onActivated: function(index) {
                    if (editor.secretKind(editor.kinds[index].kind))
                        sensitiveSwitch.checked = true
                }
            }
            CText {
                visible: !fieldOptions.isSection
                text: qsTr("Sensitive")
            }
            CSwitch {
                id: sensitiveSwitch
                objectName: "sensitiveSwitch"
                visible: !fieldOptions.isSection
                // At the start of its column (the owner, D-082).
                Layout.alignment: Qt.AlignLeft
            }
        }
    }

    // The icon picker (D-050): the chosen icon, or the category's.
    function chooseIcon() {
        iconPicker.start(editor.defaultIcon)
    }
    IconPicker {
        id: iconPicker
        onIconChosen: function(chosen) {
            if (chosen !== editor.icon) {
                editor.icon = chosen
                editor.changed = true
            }
        }
        onIconDeleted: function(deleted) {
            if (deleted === editor.icon) {
                editor.icon = ""
                editor.changed = true
            }
        }
    }

    FilePicker {
        id: attachmentDialog
        memoryName: "ItemEditor.attachmentDialog"
        parentWindow: editor
        title: qsTr("Add an attachment")
        onAccepted: editor.addAttachment(selectedFile)
    }

    GeneratorDialog {
        id: generator
        property int fieldIndex: -1
        function openFor(index) {
            fieldIndex = index
            open()
        }
        onUsePassword: function(password) {
            fieldsModel.setProperty(fieldIndex, "value", password)
            editor.changed = true
        }
    }

    DialogWindow {
        id: readingDialog
        fitsContent: true // only asks: as tall as its text (D-079)
        objectName: "readingDialog"
        memoryName: "readingAttachment"
        title: qsTr("A file is being read")
        standardButtons: CStandardButton.Ok
        CExactColumn {
            CText {
                text: qsTr("The file you added is still being read. Try again in a moment.")
                wrapMode: Text.Wrap
                Layout.fillWidth: true
            }
        }
    }

    DialogWindow {
        id: unsavedDialog
        fitsContent: true // only asks: as tall as its text (D-079)
        memoryName: "unsavedChanges"
        objectName: "unsavedDialog"
        title: qsTr("Save your changes?")
        standardButtons: CStandardButton.Save | CStandardButton.Discard | CStandardButton.Cancel
        CExactColumn {
            CText {
                text: qsTr("“%1” has changes that are not saved yet.").arg(titleField.text)
                wrapMode: Text.Wrap
                Layout.fillWidth: true
            }
        }
        onAccepted: {
            const action = editor.afterAsking
            const abandoned = editor.afterCancelling
            editor.afterAsking = null
            editor.afterCancelling = null
            editor.store()
            if (!editor.changed && action)
                action()
            else if (editor.changed && abandoned)
                abandoned()
        }
        onDiscarded: {
            const action = editor.afterAsking
            editor.afterAsking = null
            editor.afterCancelling = null
            editor.changed = false
            unsavedDialog.close()
            if (action)
                action()
        }
        onRejected: {
            const abandoned = editor.afterCancelling
            editor.afterAsking = null
            editor.afterCancelling = null
            if (abandoned)
                abandoned()
        }
    }
}
