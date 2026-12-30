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

// --- Version ------------------------------------------------------------
// CodeNameTip.qml 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Initial release

// The names of the colours of a row in the code, right under its name; a click copies them.
Rectangle {
    id: tip
    property Item owner: null
    visible: owner !== null
    z: 1000
    width: words.width + 12 * CScale.factor
    height: words.height + 8 * CScale.factor
    color: CStyle.colours.tooltipBackground
    border.color: CStyle.colours.fieldBorder
    function showFor(name, codes) {
        words.text = codes
        const at = name.mapToItem(parent, 0, name.height - 1)
        x = Math.max(0, Math.min(at.x, parent.width - width))
        y = Math.min(at.y, parent.height - height)
        owner = name
    }
    function leave(name) { if (owner === name && !over.containsMouse) owner = null }
    CText { id: words; anchors.centerIn: parent; textFormat: Text.PlainText; color: tip.CStyle.colours.tooltipText }
    MouseArea {
        id: over
        anchors.fill: parent
        hoverEnabled: true
        onExited: tip.owner = null
        onClicked: { CClipboard.setText(words.text); tip.owner = null }
    }
}
