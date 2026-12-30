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
import Chrono.UiThemeEditor

// --- Version ------------------------------------------------------------
// EditorPreferences.qml 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Initial release

// The Preferences of the editor itself: General, with the group Color editor.
CPreferencesWindow {
    id: window
    readonly property alias general: general
    parts: [EditorSettings]
    CGeneralSection {
        id: general
        function restoreDefaults() { CProgram.restoreDefaults(); EditorSettings.restoreDefaults() }
        CGroupBox {
            title: "Color editor"
            Layout.fillWidth: true
            CExactColumn {
                CTickBox {
                    text: "Show code names"
                    checked: EditorSettings.showsCodeNames
                    onToggled: { EditorSettings.showsCodeNames = checked; checked = Qt.binding(() => EditorSettings.showsCodeNames) }
                }
                SpaceChoice { space: EditorSettings.colourSpace; onChosen: space => EditorSettings.colourSpace = space }
            }
        }
    }
}
