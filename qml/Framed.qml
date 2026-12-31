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
import QtQuick.Templates as T
import Chrono.Quick

// --- Version ------------------------------------------------------------
// Framed.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.151: Initial release

// A thin line around its contents.
T.Frame {
    padding: 1 + Math.round(12 * CScale.factor)
    implicitWidth: contentWidth + leftPadding + rightPadding
    implicitHeight: contentHeight + topPadding + bottomPadding
    background: Rectangle {
        color: "transparent"
        border.color: CStyle.colours.groupBorder
        radius: Math.round(2 * CScale.factor)
    }
}
