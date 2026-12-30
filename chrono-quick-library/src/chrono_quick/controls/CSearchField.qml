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

// --- Version ------------------------------------------------------------
// CSearchField.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// A field to search in, with a magnifier, and a cross that empties it.
CTextField {
    id: control
    leftPadding: 24 * CScale.factor
    rightPadding: cross.visible ? 24 * CScale.factor : 4 * CScale.factor
    placeholderText: qsTr("Search")
    Accessible.name: placeholderText
    Keys.onEscapePressed: event => {
        if (text === "") {
            event.accepted = false
            return
        }
        clear()
        textEdited()
    }
    CIcon {
        parent: control
        name: "search"
        x: 5 * CScale.factor
        y: Math.round((control.height - height) / 2)
        z: 3
    }
    T.AbstractButton {
        id: cross
        parent: control
        z: 3
        x: control.width - width
        width: 24 * CScale.factor
        height: control.height
        visible: control.text !== ""
        focusPolicy: Qt.NoFocus
        Accessible.name: qsTr("Clear")
        onClicked: { control.clear(); control.textEdited(); control.forceActiveFocus() }
        contentItem: Item {
            CIcon { anchors.centerIn: parent; name: "close"; size: 12 }
        }
    }
}
