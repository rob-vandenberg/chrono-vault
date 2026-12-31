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
import QtQuick.Layouts
import Chrono.Quick

// --- Version ------------------------------------------------------------
// SpaceChoice.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 18 between the two choices
// v0.0.3: Initial release

// HSV or RGB.
CExactRow {
    id: choice
    property int space: 0
    signal chosen(int space)
    CText { text: "Color space:" }
    CRadioButton { text: "HSV"; checked: choice.space === 0; onClicked: { choice.chosen(0); checked = Qt.binding(() => choice.space === 0) } }
    CRadioButton { text: "RGB"; Layout.leftMargin: 12 * CScale.factor; checked: choice.space === 1; onClicked: { choice.chosen(1); checked = Qt.binding(() => choice.space === 1) } }
}
