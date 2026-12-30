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

#include "chrono_quick/look/c_colours.h"

#include "chrono_quick/look/contrast.h"
#include "chrono_quick/look/theme.h"

#include <QGuiApplication>

// --- Version ------------------------------------------------------------
// c_colours.cpp 0.0.11

// --- Version history ----------------------------------------------------
// v0.0.11: The stripes of a busy progress bar (D-032)
// v0.0.2: Initial release

namespace chrono_quick {

CColours::CColours(const ColourTable& table, QObject* parent) : QObject(parent), m_table(table) {}

CColours* CColours::ofProgram()
{
    // It lives as long as the process: a control may still ask for it while the program ends.
    static CColours* const colours = new CColours(coloursOf(Theme::System));
    return colours;
}

QColor CColours::foundWords() const
{
    // The text on it stays readable.
    constexpr float strength = 0.43F;
    QColor colour = m_table.base(BaseColour::Warning);
    colour.setAlphaF(strength);
    return colour;
}

QColor CColours::busyStripe() const
{
    constexpr double least = 1.28;
    constexpr double leastInHighContrast = 3;
    return standingOut(selectionBackground(), selectionText(), isHighContrast() ? leastInHighContrast : least);
}

void CColours::setTable(const ColourTable& table)
{
    if (table == m_table)
        return;
    m_table = table;
    emit changed();
}

QColor CColours::ofApplication(const QString& application, const QString& name) const
{
    return m_table.colour(application, name);
}

} // namespace chrono_quick
