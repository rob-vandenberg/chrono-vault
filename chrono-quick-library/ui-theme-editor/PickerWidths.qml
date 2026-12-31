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
pragma Singleton
import QtQuick
import Chrono.Quick
import Chrono.UiThemeEditor

// --- Version ------------------------------------------------------------
// PickerWidths.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 6 between the two colors of a gradient
// v0.0.14: Follows the font scaling
// v0.0.3: Initial release

// The base colours a row can follow, and how wide the dropdowns with them are: all the same, so that the columns stand in line.
QtObject {
    readonly property var colours: ThemeEditor.choices(false)
    readonly property var gradients: ThemeEditor.choices(true)
    readonly property real colour: widest(colours)
    readonly property real gradient: widest(gradients)
    readonly property real patches: 2 * 56 * CScale.factor + 6 * CScale.factor
    function widest(list) {
        let most = 0
        for (const each of list)
            most = Math.max(most, CWindowTools.widthOf(each.name, CScale.font))
        return Math.ceil((most + 58) * CScale.factor)
    }
}
