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

#pragma once

#include "chrono_quick/look/colour_table.h"

#include <QString>

#include <optional>

// --- Version ------------------------------------------------------------
// c_custom_ui_theme.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets


namespace chrono_quick {

// The colours of the theme Custom, one set: those that the user imported last. They are kept in a file of their own, beside the settings of
// the program. What is imported shows at once (chrono_quick::setCustomColours, and then the program's setTheme), and is kept with keep(); until then
// the former colours can be put back. A program has one of these, and makes it before it shows its first window.
class CCustomUiTheme
{
public:
    // Without a file: no colours, for a program that only shows its pages.
    CCustomUiTheme() = default;
    // Reads the file. `programName` goes into it.
    CCustomUiTheme(const QString &file, const QString &programName);

    const QString &file() const { return m_file; }
    // Whether there are colours to choose.
    bool isThere() const { return m_colours.has_value(); }
    // Whether they are others than those in the file.
    bool isNew() const { return m_isNew; }
    void use(const chrono_quick::ColourTable &colours);
    void putBack();
    // False when the file can't be written; the colours are still new then.
    bool keep();
    const std::optional<chrono_quick::ColourTable> &colours() const { return m_colours; }

    // The colours in use and whether they are new, to put them back after others were shown for a while.
    struct State {
        std::optional<chrono_quick::ColourTable> colours;
        bool isNew;
    };
    State state() const { return {m_colours, m_isNew}; }
    void setState(const State &state);
private:
    void setColours(const std::optional<chrono_quick::ColourTable> &colours);

    QString m_file;
    QString m_programName;
    std::optional<chrono_quick::ColourTable> m_kept;
    std::optional<chrono_quick::ColourTable> m_colours;  // in use
    bool m_isNew = false;
};

} // namespace chrono_quick
