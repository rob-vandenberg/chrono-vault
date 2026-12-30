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
// CColourFrame.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// A frame round something that sits lower than the window: darker at the top and left, lighter at the bottom and right.
Item {
    id: frame
    readonly property color line: CStyle.colours.fieldBorder
    anchors.fill: parent
    Rectangle { width: parent.width; height: 1; color: Qt.darker(frame.line, 1.3) }
    Rectangle { width: 1; height: parent.height; color: Qt.darker(frame.line, 1.3) }
    Rectangle { y: parent.height - 1; width: parent.width; height: 1; color: Qt.lighter(frame.line, 1.15) }
    Rectangle { x: parent.width - 1; width: 1; height: parent.height; color: Qt.lighter(frame.line, 1.15) }
}
