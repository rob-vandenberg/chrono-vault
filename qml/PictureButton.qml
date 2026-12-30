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
import Chrono.Quick

// --- Version ------------------------------------------------------------
// PictureButton.qml 2.0.156

// --- Version history ----------------------------------------------------
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.151: The library's round button
// v0.6.100: Initial release (D-071)

// A round button that is only a picture or a sign, 32 pixels, lit while its
// menu is open.
CIconButton {
    id: pictureButton
    property bool menuOpen: false
    // Its menu's own button: the vertical dots, the same everywhere.
    property bool dots: false
    size: 32
    down: pressed || menuOpen
    text: dots ? "⋮" : ""
    // A sign is a picture too: larger text doesn't make it larger.
    font.pointSize: dots ? 15 : 10
}
