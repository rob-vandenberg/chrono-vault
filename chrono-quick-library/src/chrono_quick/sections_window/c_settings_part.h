// SPDX-License-Identifier: AGPL-3.0-only
//
// CSettingsPart, what the Preferences window of every Chrono program saves, exports and imports as one.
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

#pragma once

#include <QString>

class QSettings;

// --- Version ------------------------------------------------------------
// c_settings_part.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets


namespace chrono_quick {

// Settings that the Preferences window saves, puts back, exports and imports as one: a page (CSettingsSection), or data of the program that
// has no page, such as its own files.
class CSettingsPart
{
public:
    virtual ~CSettingsPart() = default;

    // Whether anything differs from what was last saved.
    virtual bool hasChanges() const = 0;
    // Keeps the values in use as the saved ones. When that fails the part says so, and hasChanges() stays true.
    virtual void save() = 0;
    // Puts back the saved values, and the program shows them at once.
    virtual void revert() = 0;

    // For Export: writes the values in use, saved or not. What is no setting (the last search, the place of a window) stays out.
    virtual void write(QSettings &) const {}
    // After write(): what the file does not have and the user would expect in it, as a sentence in the language in use; empty when there is nothing.
    virtual QString exportNote() const { return {}; }
    // Whether Export writes it; false for what only the files of an older version have.
    virtual bool isExported() const { return true; }
    // For Import: puts the values in use, as when the user had chosen them; nothing is saved. A value that isn't there, or isn't allowed, is the
    // default. The window finds out by write() what was not taken, and tells the user how many.
    virtual void load(const QSettings &) {}
    // After load(): what the user has to know before he saves, as a sentence in the language in use; empty when there is nothing.
    virtual QString importNote() const { return {}; }
    // How many settings that note is about: the window doesn't count them as skipped.
    virtual int importNoteSettings() const { return 0; }
};

} // namespace chrono_quick
