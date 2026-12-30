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
// Swatch.qml 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Initial release

// A button in the colour of its key; a click opens the colour picker.
CButton {
    id: swatch
    required property string colourKey
    property string tip: "Choose the color"
    implicitWidth: 56 * CScale.factor
    implicitHeight: 24 * CScale.factor
    Accessible.name: ThemeEditor.nameOf(colourKey)
    onClicked: EditorWork.window.choose(colourKey)
    CColourPatch {
        anchors.fill: parent
        anchors.leftMargin: 6 * CScale.factor
        anchors.rightMargin: anchors.leftMargin
        anchors.topMargin: 5 * CScale.factor
        anchors.bottomMargin: anchors.topMargin
        opacity: swatch.enabled ? 1 : 0.5
        colour: { ThemeEditor.revision; return ThemeEditor.colour(swatch.colourKey) }
    }
    CToolTip { visible: swatch.hovered && !swatch.down; text: swatch.tip }
}
