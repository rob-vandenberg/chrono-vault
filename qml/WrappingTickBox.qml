// SPDX-License-Identifier: AGPL-3.0-only
//
// Chrono Vault, a password manager.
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
// WrappingTickBox.qml 2.0.156

// --- Version history ----------------------------------------------------
// v2.0.156: Initial release

// A tick box of which larger text goes on at a next line where the room is too narrow.
CTickBox {
    id: box
    Layout.fillWidth: true
    Layout.maximumWidth: CScale.whole(implicitWidth)
    // Without larger text as wide as its words, like any tick box.
    Layout.minimumWidth: CScale.textGrowth > 1 ? 0 : CScale.whole(implicitWidth)
    contentItem: CText {
        leftPadding: box.indicator.width + box.spacing
        text: box.text
        font: box.font
        wrapMode: CScale.textGrowth > 1 ? Text.Wrap : Text.NoWrap
        verticalAlignment: Text.AlignVCenter
    }
}
