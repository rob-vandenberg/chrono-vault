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
// CategoriesPage.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.151: Without a heading of its own: the settings window names the page
// v0.6.92: Exact sizes (D-069)
// v0.6.88: Initial release, out of CustomizePage.qml (D-066)

// Settings > Categories (D-027, D-056, D-066): those of the unlocked vault,
// shown or hidden, edited, reset or deleted. Kept in the vault at once.
CExactColumn {
    id: categoriesPage
    objectName: "categoriesPage"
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
    readonly property var categoryList: VaultController.revision >= 0 ? VaultController.categories() : []

    CText {
        text: categoriesPage.unlocked
              ? qsTr("The categories belong to the vault that is open. Changes here are kept in it at once.")
              : qsTr("Unlock a vault to change its categories.")
        wrapMode: Text.Wrap
        opacity: 0.8
        Layout.fillWidth: true
    }

    Repeater {
        model: categoriesPage.unlocked ? categoriesPage.categoryList : []
        delegate: BreakingRow {
            id: categoryRow
            required property var modelData
            most: categoriesPage.most
            Image {
                source: categoryRow.modelData.icon
                sourceSize: Qt.size(Math.round(20 * CScale.factor), Math.round(20 * CScale.factor))
            }
            CTickBox {
                objectName: "categoryShown_" + categoryRow.modelData.id
                text: CMnemonics.escaped(categoryRow.modelData.name)
                checked: !categoryRow.modelData.hidden
                onToggled: VaultController.setCategoryHidden(categoryRow.modelData.id, !checked)
                CToolTip { visible: parent.hovered; text: qsTr("Shown in the left column") }
                Layout.fillWidth: true
            }
            CText {
                text: qsTr("%n item(s)", "", categoryRow.modelData.count)
                opacity: 0.7
            }
            buttons: [
                CButton {
                    objectName: "categoryEdit_" + categoryRow.modelData.id
                    text: qsTr("Edit…")
                    onClicked: {
                        categoryEditor.active = true
                        categoryEditor.item.edit(categoryRow.modelData)
                    }
                },
                // Always on: a Reset of a category already as the program has it
                // changes nothing (the owner).
                CButton {
                    objectName: "categoryRemove_" + categoryRow.modelData.id
                    text: categoryRow.modelData.builtIn ? qsTr("Reset") : qsTr("Delete")
                    onClicked: categoryRow.modelData.builtIn ? VaultController.resetCategory(categoryRow.modelData.id)
                                                             : VaultController.deleteCategory(categoryRow.modelData.id)
                }
            ]
        }
    }
    CButton {
        objectName: "newCategoryButton"
        visible: categoriesPage.unlocked
        text: qsTr("New category…")
        onClicked: categoryDialog.ask("", "")
    }
    Item { Layout.fillHeight: true }

    // Made when first opened, so the window holds no hidden dialog before.
    Loader {
        id: categoryEditor
        active: false
        sourceComponent: CategoryEditor {}
    }

    // A new category of the person's own.
    DialogWindow {
        id: categoryDialog
        objectName: "categoryDialog"
        memoryName: "category"
        property string categoryId: ""
        title: qsTr("New category")
        standardButtons: CStandardButton.Ok | CStandardButton.Cancel
        function ask(id, name) {
            categoryId = id
            categoryName.text = name
            open()
            categoryName.forceActiveFocus()
            categoryName.selectAll()
        }
        CExactColumn {
            CText {
                text: qsTr("Name of the category:")
            }
            CTextField {
                id: categoryName
                objectName: "categoryNameField"
                Layout.preferredWidth: 320 * CScale.textGrowth * CScale.factor
                Layout.fillWidth: true
                onAccepted: categoryDialog.accept()
            }
        }
        onAccepted: VaultController.saveCategory(categoryId, categoryName.text)
    }
}
