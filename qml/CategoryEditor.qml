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
// CategoryEditor.qml 2.0.151

// --- Version history ----------------------------------------------------
// v2.0.151: On the Chrono Quick Library
// v0.6.92: Exact sizes (D-069)
// v0.2.58: "Show in sidebar", under "Name:" and 4 pixels higher (the owner)
// v0.2.57: The icon at the left with a pen badge, the whole icon a button; the name beside it (the owner)
// v0.2.56: Initial release (D-056)

// Edit a category, built-in or the person's own (D-056): its name, its icon
// and whether it is shown in the left column. Opened from Settings >
// Categories and from a right-click on a category in the left column.
DialogWindow {
    id: categoryEditor
    objectName: "categoryEditor"
    memoryName: "categoryEditor"
    title: qsTr("Edit category")
    standardButtons: CStandardButton.Ok | CStandardButton.Cancel

    property string categoryId: ""
    // The icon to keep: PNG in base64, or "" for the program's own.
    property string icon: ""
    property url defaultIcon

    // category: a row of VaultController.categories().
    function edit(category) {
        categoryId = category.id
        nameField.text = category.name
        icon = category.ownIcon
        defaultIcon = category.defaultIcon
        shownBox.checked = !category.hidden
        open()
        nameField.forceActiveFocus()
        nameField.selectAll()
    }

    readonly property color lineColour: Qt.rgba(CStyle.colours.text.r, CStyle.colours.text.g, CStyle.colours.text.b, 0.14)

    // The icon at the left with a pen in a small circle, the whole icon a
    // button; the name to its right (the owner, as the item editor's).
    CExactColumn {
        gap: 12 * CScale.factor
        CExactRow {
            gap: 16 * CScale.factor
            Item {
                objectName: "categoryIcon"
                Layout.preferredWidth: 52 * CScale.factor
                Layout.preferredHeight: 52 * CScale.factor
                Image {
                    anchors.fill: parent
                    source: categoryEditor.icon !== "" ? "data:image/png;base64," + categoryEditor.icon
                                                       : categoryEditor.defaultIcon
                    sourceSize: Qt.size(width, height)
                    fillMode: Image.PreserveAspectFit
                }
                CButton {
                    flat: true
                    objectName: "categoryIconBadge"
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
                        border.color: categoryEditor.lineColour
                    }
                    onClicked: iconPicker.start(categoryEditor.defaultIcon)
                }
                MouseArea {
                    objectName: "categoryIconArea"
                    anchors.fill: parent
                    z: -1 // the badge, on top, answers for itself
                    cursorShape: Qt.PointingHandCursor
                    hoverEnabled: true
                    onClicked: iconPicker.start(categoryEditor.defaultIcon)
                    CToolTip { visible: parent.containsMouse; text: qsTr("Change the icon") }
                }
            }
            CText {
                text: qsTr("Name:")
                Layout.alignment: Qt.AlignVCenter
            }
            CTextField {
                id: nameField
                objectName: "categoryNameField"
                Layout.preferredWidth: 280 * CScale.factor
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignVCenter
                onAccepted: categoryEditor.accept()
            }
        }
        // Under "Name:", 4 pixels higher (the owner): past the icon and the
        // row's spacing.
        CTickBox {
            id: shownBox
            objectName: "categoryShownBox"
            text: qsTr("Show in sidebar")
            // Its own padding taken off, so its square stands under "Name:".
            Layout.leftMargin: (52 + 16) * CScale.factor - leftPadding
            Layout.topMargin: -4 * CScale.factor
        }
    }

    IconPicker {
        id: iconPicker
        objectName: "categoryIconPicker"
        onIconChosen: function(chosen) { categoryEditor.icon = chosen }
        onIconDeleted: function(deleted) {
            if (deleted === categoryEditor.icon)
                categoryEditor.icon = ""
        }
    }

    // Not kept (a name missing or taken): the dialog stays, the message says why.
    onAccepted: {
        if (!VaultController.editCategory(categoryId, nameField.text, icon, shownBox.checked))
            open()
    }
}
