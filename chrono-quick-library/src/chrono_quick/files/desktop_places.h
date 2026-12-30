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

#include <QList>
#include <QString>

// --- Version ------------------------------------------------------------
// desktop_places.h 0.0.4

// --- Version history ----------------------------------------------------
// v0.0.4: Initial release

namespace chrono_quick {

struct DesktopPlace
{
    QString name;
    QString path;
};

// The places the file manager of the desktop shows beside the folders, those the user added included; none on Windows, or where
// the desktop keeps no such list. No disk is asked whether a folder is there: a share that doesn't answer would hold the window.
QList<DesktopPlace> desktopPlaces();
// Those of one such file: only folders on this computer, a mounted cloud drive among them, not the hidden ones, each once.
QList<DesktopPlace> desktopPlacesIn(const QString& file);

} // namespace chrono_quick
