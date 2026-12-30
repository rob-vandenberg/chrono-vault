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
// SampleMessage.qml 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Initial release

// A message box in the colours that are edited. It blocks nothing, and only its title bar closes it: a click on a button shows its
// colours.
CDialogBox {
    readonly property bool isSample: true
    CStyle.colours: ThemeEditor.colours
    isBlocking: false
    title: "Sample message"
    mayClose: () => false
    // Hidden, so it doesn't stop the end of the program.
    onClosing: close => { finish(null); close.accepted = !visible }
}
