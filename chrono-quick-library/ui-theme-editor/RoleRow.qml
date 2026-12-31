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
// RoleRow.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: The spacing standard
// v0.0.14: Rows grow with larger text
// v0.0.3: Initial release

// A row of the editor: on its first line a tick box and its name, on its second a sample of a text and its colours. Ticked: the row has
// colours of its own. Not ticked: it follows base colours.
Item {
    id: row
    // {name, codes, isFound, hasGap, foreground, background, border, behind}
    required property var entry
    // Where the columns stand, for all rows of the page: {preview, foreground, background, border}.
    required property var columns
    readonly property var keys: (entry.foreground ?? []).concat(entry.background ?? [], entry.border ?? [])
    readonly property bool isOwn: { ThemeEditor.revision; return keys.some(key => ThemeEditor.isOwn(key)) }
    readonly property real above: (entry.hasGap ? 18 : 6) * CScale.factor
    implicitHeight: above + first.height + 6 * CScale.factor + (24 + CScale.moreLine) * CScale.factor
    Component.onCompleted: if (entry.isFound) EditorWork.window.found(row)

    Item {
        id: first
        y: row.above
        width: parent.width
        height: Math.max(tick.height, name.height)
        CTickBox {
            id: tick
            objectName: "ownColours"
            y: Math.round(((20 + CScale.moreLine) * CScale.factor - height) / 2)
            checked: row.isOwn
            Accessible.name: row.entry.name
            onToggled: { ThemeEditor.tick(row.keys, checked); checked = Qt.binding(() => row.isOwn) }
        }
        RowName {
            id: name
            x: 20 * CScale.factor
            width: parent.width - x
            words: row.entry.name
            codes: row.entry.codes ?? ""
            isFound: row.entry.isFound === true
            follows: !row.isOwn
        }
    }
    Rectangle {
        visible: row.entry.behind !== undefined
        x: 20 * CScale.factor
        y: first.y + first.height + 6 * CScale.factor
        width: row.columns.previewWidth
        height: (24 + CScale.moreLine) * CScale.factor
        color: { ThemeEditor.revision; return row.entry.behind ? ThemeEditor.colour(row.entry.behind) : "transparent" }
        CText {
            anchors.centerIn: parent
            text: "Sample text"
            color: { ThemeEditor.revision; return row.keys.length > 0 ? ThemeEditor.colour(row.keys[0]) : "transparent" }
        }
    }
    Repeater {
        model: ["foreground", "background", "border"]
        Item {
            id: place
            required property string modelData
            readonly property var keys: row.entry[modelData] ?? []
            visible: keys.length > 0
            x: row.columns[modelData]
            y: first.y + first.height + 6 * CScale.factor
            width: row.columns[modelData + "Width"]
            height: (24 + CScale.moreLine) * CScale.factor
            FollowPicker {
                visible: !row.isOwn && place.visible
                anchors.fill: parent
                keys: place.keys
                Accessible.name: row.entry.name + ", " + place.modelData
            }
            Row {
                visible: row.isOwn
                spacing: 6 * CScale.factor
                Repeater {
                    model: place.keys
                    Swatch {
                        required property string modelData
                        required property int index
                        colourKey: modelData
                        width: (place.width - (place.keys.length - 1) * 6 * CScale.factor) / place.keys.length
                        height: place.height
                        tip: place.keys.length === 1 ? place.modelData.charAt(0).toUpperCase() + place.modelData.slice(1) + " color"
                             : index === 0 ? "Top color" : "Bottom color"
                    }
                }
            }
        }
    }
}
