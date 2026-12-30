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
// PatchRow.qml 0.0.20

// --- Version history ----------------------------------------------------
// v0.0.20: The tick boxes stand in one line with those of the plain list
// v0.0.19: Initial release

// A row with several colours of an application: its name with those of its colours in the code, and below it the colours side by side, each with a tick box, a heading and its
// patch. Ticked: the colour is its own. Not ticked: it follows a base colour. What doesn't fit goes on the next line.
Item {
    id: row
    // {name, isFound, patches: [{heading, codes, key, isFound}]}
    required property var entry
    // The room around a colour for its frame. It stands outside the row, so that the tick boxes are in line with those of the other rows.
    readonly property real edge: 3 * CScale.factor
    readonly property bool isOwn: { ThemeEditor.revision; return entry.patches.some(patch => ThemeEditor.isOwn(patch.key)) }
    implicitHeight: name.y + name.height + 3 * CScale.factor + patches.height + 4 * CScale.factor
    Component.onCompleted: if (entry.isFound || entry.patches.some(patch => patch.isFound)) EditorWork.window.found(row)

    RowName {
        id: name
        objectName: "rowName"
        y: 6 * CScale.factor
        width: parent.width
        words: row.entry.name
        codes: row.entry.patches.map(patch => patch.codes).filter((code, index, all) => all.indexOf(code) === index).join(", ")
        isFound: row.entry.isFound
        follows: !row.isOwn
    }
    Flow {
        id: patches
        x: -row.edge
        y: name.y + name.height + 3 * CScale.factor
        width: parent.width + row.edge
        spacing: 6 * CScale.factor
        Repeater {
            model: row.entry.patches
            Item {
                id: patch
                objectName: "patch"
                required property var modelData
                readonly property var keys: [modelData.key]
                readonly property bool isOwn: { ThemeEditor.revision; return ThemeEditor.isOwn(modelData.key) }
                readonly property string label: "%1, %2".arg(row.entry.name).arg(modelData.heading)
                width: Math.min(patches.width, 24 * CScale.factor + Math.max(PickerWidths.colour, Math.ceil(heading.implicitWidth)) + 2 * row.edge)
                height: heading.y + heading.height + 3 * CScale.factor + (24 + CScale.moreLine) * CScale.factor + row.edge
                CTickBox {
                    objectName: "ownColours"
                    x: row.edge
                    y: row.edge + Math.round(((20 + CScale.moreLine) * CScale.factor - height) / 2)
                    verticalPadding: 0
                    checked: patch.isOwn
                    Accessible.name: patch.label
                    onToggled: { ThemeEditor.tick(patch.keys, checked); checked = Qt.binding(() => patch.isOwn) }
                }
                RowName {
                    id: heading
                    objectName: "heading"
                    x: row.edge + 24 * CScale.factor
                    y: row.edge
                    width: patch.width - x - row.edge
                    words: patch.modelData.heading
                    follows: !patch.isOwn
                }
                Item {
                    x: heading.x
                    y: heading.y + heading.height + 3 * CScale.factor
                    width: Math.min(PickerWidths.colour, heading.width)
                    height: (24 + CScale.moreLine) * CScale.factor
                    FollowPicker {
                        visible: !patch.isOwn
                        anchors.fill: parent
                        keys: patch.keys
                        Accessible.name: patch.label
                    }
                    Swatch {
                        visible: patch.isOwn
                        anchors.fill: parent
                        colourKey: patch.modelData.key
                        tip: "Choose the color"
                    }
                }
                Rectangle {
                    objectName: "patchFrame"
                    visible: patch.modelData.isFound
                    anchors.fill: parent
                    color: "transparent"
                    border.color: patch.isOwn ? patch.CStyle.colours.focusRing : patch.CStyle.colours.fieldBorder
                }
            }
        }
    }
}
