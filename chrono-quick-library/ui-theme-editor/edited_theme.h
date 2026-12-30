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

#include "chrono_quick/color_picker/hsv_colour.h"
#include "chrono_quick/look/colour_table.h"

#include <QHash>
#include <QString>
#include <QStringList>

#include <array>
#include <optional>

// --- Version ------------------------------------------------------------
// edited_theme.h 0.0.18

// --- Version history ----------------------------------------------------
// v0.0.18: The colours of applications in every theme, and the starting colours of an application
// v0.0.3: Taken over from the editor made with Qt Widgets

using chrono_quick::ColourSpace;
using chrono_quick::HsvColour;

// A theme in the UI Theme Editor: the library's colour table, and beside it the HSV numbers of every colour. The two
// always agree: a colour given as HSV numbers sets its RGB, a colour given as RGB gets the numbers of it.
class EditedTheme : public chrono_quick::ColourTable
{
public:
    explicit EditedTheme(const chrono_quick::ColourTable& table);

    HsvColour baseHsv(chrono_quick::BaseColour base) const;
    // Of the role's own colour, or of the base colour it follows.
    HsvColour roleHsv(chrono_quick::ColourRole role) const;

    void setBase(chrono_quick::BaseColour base, const HsvColour& colour);
    void setColour(chrono_quick::ColourRole role, const HsvColour& colour);
    // The role follows its base colour again.
    void clearColour(chrono_quick::ColourRole role);

    // The colours that only an application has (D-082), by the application and the name in its UI theme file. The numbers are those of its
    // own colour, or of the base colour it follows.
    HsvColour applicationHsv(const QString& application, const QString& name) const;
    void setApplicationColour(const QString& application, const QString& name, const HsvColour& colour);
    void setApplicationFollowed(const QString& application, const QString& name, chrono_quick::BaseColour base);
    // The base colour it follows; while it has its own colour, the one it followed last, at first the one that looks most like it.
    chrono_quick::BaseColour applicationFollowed(const QString& application, const QString& name) const;
    // As a file gives it.
    void takeApplicationColour(const QString& application, const QString& name, const chrono_quick::ApplicationColour& colour);

    // The colours of `starting` that this theme lacks. All of `names`, "application/name", stand in that order; those that only this theme has
    // come after them. The applications of `except` are left alone.
    void addStartingColours(const chrono_quick::ColourTable& starting, const QStringList& names, const QStringList& except);

    // Two themes that look the same differ when an entered number does.
    bool operator==(const EditedTheme& other) const = default;

private:
    std::array<HsvColour, chrono_quick::baseColourCount> m_baseHsv;
    std::array<std::optional<HsvColour>, chrono_quick::colourRoleCount> m_ownHsv;
    // By "application/name", as in the table.
    QHash<QString, HsvColour> m_applicationHsv;
    QHash<QString, chrono_quick::BaseColour> m_applicationFollowed;
};
