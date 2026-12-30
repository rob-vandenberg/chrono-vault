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
// MoreButton.qml 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Initial release

// The round button with three dots, with a menu.
CIconButton {
    id: more
    readonly property bool opensMenu: true
    text: "\u205D"
    tip: "More"
    onClicked: menu.opened ? menu.close() : menu.open()
    CMenu {
        id: menu
        y: more.height
        x: Math.min(0, more.width - width)
        SampleMenuItem { text: "Export..." }
        SampleMenuItem { text: "Import..." }
    }
}
