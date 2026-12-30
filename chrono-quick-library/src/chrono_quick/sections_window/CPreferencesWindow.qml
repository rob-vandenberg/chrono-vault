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
// CPreferencesWindow.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// The Preferences window of a program: its settings, with the page General first and the pages of the program after it.
CSettingsWindow {
    id: window
    title: qsTr("%1 - Preferences").arg(CProgram.name)
    placeKey: "preferences-window"
    closeQuestion: qsTr("Save the changes to the preferences?")
    importTip: qsTr("Import settings, themes and shortcuts from a file.")
    exportTip: qsTr("Export settings, themes and shortcuts to a file.")
}
