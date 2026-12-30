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
// CSettingsSection.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// A page with settings: groups (CGroupBox) of controls that take effect at once. The window saves them, puts them back or restores the
// defaults through "settings", an object with hasChanges, save(), revert(), restoreDefaults(), values() and use(values): CProgram,
// CFormats, CShortcuts, or one of the program's own. A page can also give these functions itself.
CSection {
    id: page
    property var settings: null
    property bool hasChanges: settings ? settings.hasChanges : false
    // Without a setting that can be changed, Restore Defaults is grey.
    property bool canRestoreDefaults: true
    // The question before Restore Defaults, for a page where more goes than its settings.
    property string restoreDefaultsTitle: ""
    property string restoreDefaultsText: ""
    // Whether Export writes it.
    property bool isExported: true

    function save() { if (settings) settings.save() }
    function revert() { if (settings) settings.revert() }
    function restoreDefaults() { if (settings) settings.restoreDefaults() }
    // For Export and Import: the values in use by their names. What use() does not take, the window tells the user.
    function values() { return settings ? settings.values() : ({}) }
    function use(values) { if (settings) settings.use(values) }
    // What the user has to know about an export and an import, as sentences; empty when there is nothing.
    function exportNote() { return "" }
    function importNote() { return "" }
}
