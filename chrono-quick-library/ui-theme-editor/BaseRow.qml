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
import Chrono.Quick
import Chrono.UiThemeEditor

// --- Version ------------------------------------------------------------
// BaseRow.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: As high as its colors; the page gives the room between the rows
// v0.0.14: Follows the font scaling
// v0.0.3: Initial release

// A base colour, or a gradient of two: its name, its colours, and their codes, which can be selected.
Item {
    id: row
    required property var entry
    required property real nameWidth
    readonly property var keys: entry.background
    implicitHeight: (24 + CScale.moreLine) * CScale.factor
    Component.onCompleted: if (entry.isFound) EditorWork.window.found(row)
    RowName {
        anchors.verticalCenter: parent.verticalCenter
        width: row.nameWidth
        words: row.entry.name
        isFound: row.entry.isFound
    }
    Row {
        id: patches
        x: row.nameWidth + 6 * CScale.factor
        anchors.verticalCenter: parent.verticalCenter
        spacing: 6 * CScale.factor
        Repeater {
            model: row.keys
            Swatch { required property string modelData; colourKey: modelData }
        }
    }
    Row {
        x: patches.x + patches.width + 12 * CScale.factor
        anchors.verticalCenter: parent.verticalCenter
        spacing: 12 * CScale.factor
        Repeater {
            model: row.keys
            Item {
                id: code
                required property string modelData
                width: words.implicitWidth * CScale.factor
                height: words.implicitHeight * CScale.factor
                TextEdit {
                    id: words
                    text: { ThemeEditor.revision; return ThemeEditor.code(code.modelData) }
                    readOnly: true
                    selectByMouse: true
                    scale: CScale.factor
                    transformOrigin: Item.TopLeft
                    font: CScale.font
                    color: enabled ? code.CStyle.colours.text : code.CStyle.colours.textDisabled
                    selectionColor: code.CStyle.colours.selectionBackground
                    selectedTextColor: code.CStyle.colours.selectionText
                }
            }
        }
    }
}
