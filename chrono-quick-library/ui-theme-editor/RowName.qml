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
// RowName.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: The room for the frame stands outside the name
// v0.0.3: Initial release

// The name of a row, and after it the names of its colours in the code; when those are not shown, they stand in a tip that a click
// copies. A row that the click in a sample window found has a frame: blue when it has its own colours, grey when it follows.
Item {
    id: name
    property string words
    property string codes
    property bool isFound: false
    property bool follows: false
    readonly property bool showsCodes: EditorSettings.showsCodeNames
    implicitWidth: text.implicitWidth
    implicitHeight: text.implicitHeight + 2
    CText {
        id: text
        y: 1
        width: Math.min(implicitWidth, name.width)
        wrapMode: Text.Wrap
        text: name.showsCodes && name.codes !== "" ? "%1 (%2)".arg(name.words).arg(name.codes) : name.words
        color: !enabled ? name.CStyle.colours.textDisabled : name.follows ? name.CStyle.colours.textSecondary : name.CStyle.colours.text
    }
    Rectangle {
        visible: name.isFound
        x: -2
        width: text.width + 4
        height: name.height
        color: "transparent"
        border.color: name.follows ? name.CStyle.colours.fieldBorder : name.CStyle.colours.focusRing
    }
    HoverHandler {
        id: over
        enabled: !name.showsCodes && name.codes !== ""
        onHoveredChanged: hovered ? waiting.restart() : leaving.restart()
    }
    Timer { id: waiting; interval: 700; onTriggered: if (over.hovered) EditorWork.window.codeTip.showFor(name, name.codes) }
    Timer { id: leaving; interval: 200; onTriggered: if (!over.hovered) EditorWork.window.codeTip.leave(name) }
}
