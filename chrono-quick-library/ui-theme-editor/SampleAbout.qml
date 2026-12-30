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
import Chrono.UiThemeEditor

// --- Version ------------------------------------------------------------
// SampleAbout.qml 0.0.15

// --- Version history ----------------------------------------------------
// v0.0.15: No longer stays in front of the other windows
// v0.0.3: Initial release

// The About box in the colours that are edited. It blocks nothing.
CAboutBox {
    readonly property bool isSample: true
    CStyle.colours: ThemeEditor.colours
    title: "Sample About window - UI Theme Editor"
    isBlocking: false
    // The buttons of a dialog, but no dialog: without a window it belongs to, that would stay in front of every window of the program.
    flags: Qt.Window | Qt.CustomizeWindowHint | Qt.WindowTitleHint | Qt.WindowSystemMenuHint | Qt.WindowCloseButtonHint | Qt.WindowMaximizeButtonHint
    checksForUpdate: false
}
