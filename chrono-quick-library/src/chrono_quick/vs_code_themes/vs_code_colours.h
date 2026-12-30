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

#include "chrono_quick/vs_code_themes/vs_code_theme.h"

#include <QJsonValue>

#include <utility>

// --- Version ------------------------------------------------------------
// vs_code_colours.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

// The colors that VS Code shows with a theme: those of its file, and for each one that it lacks VS Code's own default for that kind of theme, which
// can follow another color as it is in this theme.
class VsCodeColours
{
public:
    explicit VsCodeColours(VsCodeTheme theme)
        : m_theme(std::move(theme))
    {
    }

    // Nothing where VS Code shows nothing. It can have an opacity.
    std::optional<QColor> color(const QString &name) const;
    // The first of these that gives a color. "=35% NAME": with that part of its opacity, for what VS Code draws as a frame and a Chrono program as a
    // background.
    std::optional<QColor> first(const QStringList &names) const;

private:
    std::optional<QColor> valueOf(const QJsonValue &rule) const;

    VsCodeTheme m_theme;
};

} // namespace chrono_quick
