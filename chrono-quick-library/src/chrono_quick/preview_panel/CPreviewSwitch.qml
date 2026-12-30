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

// --- Version ------------------------------------------------------------
// CPreviewSwitch.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// Opens and closes one or more preview panels of a window together: a round (i), a menu item and the handle bars of the panels.
QtObject {
    // Where it is kept: "<key>-open" and "<key>-width".
    property string key
    property bool isOpenAtFirst: false
    property bool isOpen: false
    // The width of the panel in lines of text, so that it grows with the UI scaling.
    property real lines: 16
    // How much wider the window stands because of an open panel.
    property real extra: 0
    // How much of its room an open panel took from the list instead.
    property real inward: 0
    function toggle() { isOpen = !isOpen }
    onIsOpenChanged: if (isRead) CFiles.keep(key + "-open", isOpen)
    onLinesChanged: if (isRead) CFiles.keep(key + "-width", lines)
    property bool isRead: false
    Component.onCompleted: {
        isOpen = CFiles.kept(key + "-open", isOpenAtFirst).toString() === "true"
        lines = Number(CFiles.kept(key + "-width", 16)) || 16
        isRead = true
    }
}
