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
// CFieldPanel.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// What a text field stands on: its background, its edge, and the line of the focus.
Rectangle {
    property bool focused: false
    readonly property CColours colours: CStyle.colours
    radius: 2 * CScale.factor
    color: enabled ? colours.fieldBackground : colours.windowBackground
    border.width: focused && colours.isHighContrast ? 2 : 1
    border.color: focused ? colours.focusRing : enabled ? colours.fieldBorder : colours.disabledBorder
}
