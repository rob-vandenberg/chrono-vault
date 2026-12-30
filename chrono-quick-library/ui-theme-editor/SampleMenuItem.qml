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
// SampleMenuItem.qml 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Initial release

// An item of a sample menu, with an icon in the colours of the menu. It does nothing.
CMenuItem {
    id: item
    property string iconName
    icon.source: iconName === "" ? "" : CIcons.source(iconName, isLit || CStyle.colours.isDark)
    icon.color: "transparent"
}
