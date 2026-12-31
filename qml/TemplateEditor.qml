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
// TemplateEditor.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.151: On the Chrono Quick Library
// v0.8.121: The list of fields grows, Add a field right under it (D-082)
// v0.8.120: Resized by the person, its own size kept (D-082)
// v0.6.100: Padlocks and Open in Settings > Vaults; round picture buttons (D-071)
// v0.6.92: Exact sizes (D-069)
// v0.5.78: Its content follows the window's width (D-061)
// v0.0.14: Initial release (D-027)

// A template of the person's own (D-027): its name, its category, and its
// fields, each with a kind, added, removed and put in order. Items made from
// it before are not changed.
DialogWindow {
    id: templateEditor
    memoryName: "templateEditor"
    // Resized by the person, who finds it at that size again (D-082).
    fitsContent: false
    spareHeight: fieldScroll.Layout.preferredHeight - Math.min(fieldScroll.Layout.preferredHeight, (80 + 2 * CScale.moreLine) * CScale.factor)
    title: templateId === "" ? qsTr("New template") : qsTr("Edit template")
    standardButtons: CStandardButton.Save | CStandardButton.Cancel

    property string templateId: ""
    readonly property var kinds: [
        { kind: "text", name: qsTr("Text") },
        { kind: "password", name: qsTr("Password") },
        { kind: "multiline", name: qsTr("Several lines") },
        { kind: "url", name: qsTr("Web address") },
        { kind: "totp", name: qsTr("One-time code") }
    ]
    readonly property var categoryList: VaultController.revision >= 0 ? VaultController.categories() : []

    function kindIndex(kind) {
        for (let index = 0; index < kinds.length; ++index) {
            if (kinds[index].kind === kind)
                return index
        }
        return 0
    }

    function edit(map) {
        templateId = map.id
        nameField.text = map.name
        let chosen = 0
        for (let index = 0; index < categoryList.length; ++index) {
            if (categoryList[index].id === map.categoryId)
                chosen = index
        }
        categoryBox.currentIndex = chosen
        fieldsModel.clear()
        for (let field of map.fields)
            fieldsModel.append({ role: field.role, label: field.label, name: field.name, kind: field.kind })
        open()
        nameField.forceActiveFocus()
    }

    function moveField(index, step) {
        const target = index + step
        if (target >= 0 && target < fieldsModel.count)
            fieldsModel.move(index, target, 1)
    }

    function save() {
        let fields = []
        for (let index = 0; index < fieldsModel.count; ++index) {
            const field = fieldsModel.get(index)
            fields.push({ role: field.role, label: field.label, kind: field.kind })
        }
        const category = categoryList[categoryBox.currentIndex]
        return VaultController.saveTemplate({ id: templateId, name: nameField.text,
                                               categoryId: category ? category.id : "misc", fields: fields })
    }

    // Kept, or shown again when it could not be (no name): nothing typed is lost.
    onAccepted: {
        if (save() === "")
            open()
    }

    ListModel { id: fieldsModel }

    // Name and Category at the top; the list of fields takes all extra room,
    // "Add a field" right under it (the owner, D-082).
    CExactColumn {
        gap: 18 * CScale.factor
        Layout.preferredWidth: 520 * CScale.textGrowth * CScale.factor
        Layout.fillWidth: true
        Layout.fillHeight: true

        GridLayout {
            columns: 2
            columnSpacing: 12 * CScale.factor
            rowSpacing: 6 * CScale.factor
            Layout.fillWidth: true
            CText { text: qsTr("Name:") }
            CTextField {
                id: nameField
                objectName: "templateNameField"
                Layout.fillWidth: true
            }
            CText { text: qsTr("Category:") }
            CDropDown {
                id: categoryBox
                objectName: "templateCategoryBox"
                model: templateEditor.categoryList
                textRole: "name"
                Layout.fillWidth: true
            }
        }

        CExactColumn {
        gap: 6 * CScale.factor
        Layout.fillWidth: true
        Layout.fillHeight: true
        CText {
            text: qsTr("Fields")
            font.bold: true
        }
        CScrollView {
            id: fieldScroll
            Layout.fillWidth: true
            Layout.fillHeight: true
            // Opens as tall as its fields, within reason (D-082).
            Layout.preferredHeight: Math.min(Math.max(fieldColumn.implicitHeight + topPadding + bottomPadding, (80 + 2 * CScale.moreLine) * CScale.factor),
                                             (360 + 10 * CScale.moreLine) * CScale.factor)
            Layout.preferredWidth: fieldColumn.implicitWidth + leftPadding + rightPadding // never its own width, which the window would follow
            contentWidth: availableWidth
            clip: true
            edge: 1 + Math.round(12 * CScale.factor)
            background: Rectangle {
                color: CStyle.colours.fieldBackground
                border.color: CStyle.colours.fieldBorder
            }
            CExactColumn {
                id: fieldColumn
                width: fieldScroll.availableWidth
                Repeater {
                    model: fieldsModel
                    delegate: CExactRow {
                        id: fieldRow
                        required property int index
                        required property var model
                        Layout.fillWidth: true
                        gap: 6 * CScale.factor
                        CTextField {
                            visible: fieldRow.model.role === ""
                            text: fieldRow.model.label
                            placeholderText: qsTr("Name of the field")
                            Layout.fillWidth: true
                            onTextEdited: fieldsModel.setProperty(fieldRow.index, "label", text)
                        }
                        CText {
                            visible: fieldRow.model.role !== ""
                            text: fieldRow.model.name
                            Layout.fillWidth: true
                        }
                        CDropDown {
                            model: templateEditor.kinds
                            textRole: "name"
                            enabled: fieldRow.model.role === ""
                            currentIndex: templateEditor.kindIndex(fieldRow.model.kind)
                            onActivated: function(chosen) {
                                fieldsModel.setProperty(fieldRow.index, "kind", templateEditor.kinds[chosen].kind)
                            }
                        }
                        PictureButton {
                            text: "↑"
                            enabled: fieldRow.index > 0
                            onClicked: templateEditor.moveField(fieldRow.index, -1)
                        }
                        PictureButton {
                            text: "↓"
                            enabled: fieldRow.index < fieldsModel.count - 1
                            onClicked: templateEditor.moveField(fieldRow.index, 1)
                        }
                        PictureButton {
                            text: "×"
                            onClicked: fieldsModel.remove(fieldRow.index)
                            CToolTip { visible: parent.hovered; text: qsTr("Remove field") }
                        }
                    }
                }
            }
        }
        CButton {
            objectName: "templateAddFieldButton"
            text: qsTr("Add a field")
            flat: true
            textColor: CStyle.colours.textLink
            onClicked: fieldsModel.append({ role: "", label: qsTr("New field"), name: qsTr("New field"), kind: "text" })
        }
        }
    }
}
