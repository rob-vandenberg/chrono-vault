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
#include "chrono_quick/program/program_settings.h"

// --- Version ------------------------------------------------------------
// program_settings.cpp 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: After a factory reset no window writes its place
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

QSettings*& inUse()
{
    static QSettings* settings = nullptr;
    return settings;
}
bool isDeleted = false;

} // namespace

void setProgramSettings(QSettings* settings)
{
    inUse() = settings;
    isDeleted = false;
}

QSettings* programSettings()
{
    return inUse();
}

void setSettingsDeleted()
{
    isDeleted = true;
}

bool areSettingsDeleted()
{
    return isDeleted;
}

} // namespace chrono_quick
