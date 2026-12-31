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
import QtQuick.Layouts

// --- Version ------------------------------------------------------------
// CPartsDialog.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 6 between the tick boxes
// v0.0.11: Preview on the row of the buttons (D-047)
// v0.0.2: Initial release

// The window of Import and that of Export: a tick box for each part, and a button that does it, gray while nothing is ticked. With
// "themes", those of the parts that are themes, there is "Activate theme after import" below the parts and "Preview" beside the buttons.
CDialogBox {
    id: dialog
    // {part, name, isTicked}
    property var parts: []
    property var themes: []
    property string sentence
    property string below
    property string action
    property alias isActivating: activate.checked
    property alias isPreviewing: preview.checked
    property var ticked: []
    readonly property var chosen: parts.map(each => each.part).filter(part => ticked.includes(part))
    readonly property var chosenThemes: chosen.filter(part => themes.includes(part))
    signal previewAsked(var parts)
    boxWidth: 420
    type: CDialogBox.Generic
    isTextVisible: false
    text: [sentence].concat(parts.map(each => each.name)).join("\n")
    buttons: [{button: CStandardButton.Ok, text: action, enabled: chosen.length > 0}, CStandardButton.Cancel]
    onAboutToOpen: {
        ticked = parts.filter(each => each.isTicked).map(each => each.part)
        activate.checked = true
    }
    readonly property var toShow: visible && preview.checked ? chosenThemes : []
    onToShowChanged: if (themes.length > 0) previewAsked(toShow)

    CText { text: dialog.sentence; textFormat: Text.PlainText; wrapMode: Text.Wrap; Layout.fillWidth: true }
    CExactColumn {
        gap: 6 * CScale.factor
        Layout.fillWidth: true
        Repeater {
            model: dialog.parts
            CTickBox {
                required property var modelData
                text: modelData.name
                checked: dialog.ticked.includes(modelData.part)
                onClicked: {
                    const others = dialog.ticked.filter(part => part !== modelData.part)
                    dialog.ticked = checked ? others.concat([modelData.part]) : others
                    checked = Qt.binding(() => dialog.ticked.includes(modelData.part))
                }
            }
        }
        CTickBox {
            id: activate
            visible: dialog.themes.length > 0
            enabled: dialog.chosenThemes.length > 0
            text: qsTr("Activate theme after import")
        }
    }
    ownAtLeft: CTickBox {
        id: preview
        visible: dialog.themes.length > 0
        enabled: dialog.chosenThemes.length > 0
        text: qsTr("Preview")
    }
    CText { visible: text !== ""; text: dialog.below; textFormat: Text.PlainText; wrapMode: Text.Wrap; Layout.fillWidth: true }
}
