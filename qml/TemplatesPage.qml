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
// TemplatesPage.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.151: Without a heading of its own: the settings window names the page
// v0.6.92: Exact sizes (D-069)
// v0.6.88: Initial release, out of CustomizePage.qml (D-066)

// Settings > Templates (D-027, D-066): those of the unlocked vault; the
// built-in ones can be copied, the person's own also changed and deleted.
// Kept in the vault at once.
CExactColumn {
    id: templatesPage
    objectName: "templatesPage"
    gap: 6 * CScale.factor

    // The widest row of the list decides whether the buttons of all of them go to a line of their own.
    readonly property real most: {
        let widest = 0
        for (const one of children) {
            if (one instanceof BreakingRow)
                widest = Math.max(widest, one.needs)
        }
        return widest
    }
    readonly property bool unlocked: VaultController.state === VaultController.Unlocked
    readonly property var templateList: VaultController.revision >= 0 ? VaultController.templates() : []

    CText {
        text: templatesPage.unlocked
              ? qsTr("The templates belong to the vault that is open. Changes here are kept in it at once.")
              : qsTr("Unlock a vault to change its templates.")
        wrapMode: Text.Wrap
        opacity: 0.8
        Layout.fillWidth: true
    }

    Repeater {
        model: templatesPage.unlocked ? templatesPage.templateList : []
        delegate: BreakingRow {
            id: templateRow
            required property var modelData
            most: templatesPage.most
            CText {
                text: templateRow.modelData.name
                textFormat: Text.PlainText
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            CText {
                text: templateRow.modelData.categoryName
                textFormat: Text.PlainText
                opacity: 0.7
            }
            buttons: [
                CButton {
                    text: qsTr("Copy…")
                    onClicked: templateEditor.edit(VaultController.copyOfTemplate(templateRow.modelData.id))
                },
                CButton {
                    visible: !templateRow.modelData.builtIn
                    text: qsTr("Edit…")
                    onClicked: templateEditor.edit(templateRow.modelData)
                },
                CButton {
                    visible: !templateRow.modelData.builtIn
                    text: qsTr("Delete")
                    onClicked: VaultController.deleteTemplate(templateRow.modelData.id)
                }
            ]
        }
    }
    CButton {
        objectName: "newTemplateButton"
        visible: templatesPage.unlocked
        text: qsTr("New template…")
        onClicked: templateEditor.edit({ id: "", name: "", categoryId: "misc", builtIn: false,
                                         fields: [{ role: "", label: qsTr("New field"), name: qsTr("New field"),
                                                    kind: "text" }] })
    }
    Item { Layout.fillHeight: true }

    TemplateEditor {
        id: templateEditor
        objectName: "templateEditor"
    }
}
