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
import QtQuick.Templates as T
import Chrono.Quick
import Chrono.UiThemeEditor

// --- Version ------------------------------------------------------------
// FollowPicker.qml 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Initial release

// The base colour a row follows, in place of a colour of its own: the list of them all, each with a patch in its colour. A gradient
// follows a gradient.
CDropDown {
    id: picker
    // The colours of the row, by their keys: one, or the top and the bottom of a gradient.
    property var keys: []
    readonly property bool isGradient: keys.length > 1
    readonly property var choices: isGradient ? PickerWidths.gradients : PickerWidths.colours
    readonly property string followed: { ThemeEditor.revision; return keys.length > 0 ? ThemeEditor.followed(keys[0]) : "" }
    function colourOf(key) { ThemeEditor.revision; return key === "" ? "transparent" : ThemeEditor.colour(key) }
    model: choices
    textRole: "name"
    implicitWidth: isGradient ? PickerWidths.gradient : PickerWidths.colour
    currentIndex: choices.findIndex(each => each.top === followed)
    onActivated: index => {
        ThemeEditor.follow(keys, choices[index].top)
        currentIndex = Qt.binding(() => choices.findIndex(each => each.top === followed))
    }
    contentItem: Item {
        implicitHeight: name.implicitHeight
        CColourPatch {
            id: patch
            x: 2 * CScale.factor
            anchors.verticalCenter: parent.verticalCenter
            width: 16 * CScale.factor
            height: width
            colour: picker.colourOf(picker.followed)
            second: picker.currentIndex >= 0 ? picker.colourOf(picker.choices[picker.currentIndex].bottom) : colour
            Rectangle { anchors.fill: parent; color: "transparent"; border.color: picker.CStyle.colours.fieldBorder }
        }
        CText {
            id: name
            x: patch.x + patch.width + 6 * CScale.factor
            width: parent.width - x
            height: parent.height
            text: picker.displayText
            color: picker.enabled ? picker.CStyle.colours.buttonText : picker.CStyle.colours.buttonTextDisabled
            verticalAlignment: Text.AlignVCenter
            elide: Text.ElideRight
        }
    }
    delegate: CMenuItem {
        id: row
        required property var modelData
        required property int index
        // The name of a group.
        readonly property bool isHeading: modelData.top === ""
        width: ListView.view.width
        text: modelData.name
        enabled: !isHeading
        font.bold: isHeading || picker.currentIndex === index
        highlighted: picker.highlightedIndex === index
        leftPadding: (isHeading ? 6 : 28) * CScale.factor
        CColourPatch {
            visible: !row.isHeading
            x: 6 * CScale.factor
            anchors.verticalCenter: parent.verticalCenter
            width: 16 * CScale.factor
            height: width
            colour: picker.colourOf(row.modelData.top)
            second: picker.colourOf(row.modelData.bottom)
            Rectangle { anchors.fill: parent; color: "transparent"; border.color: picker.CStyle.colours.fieldBorder }
        }
    }
}
