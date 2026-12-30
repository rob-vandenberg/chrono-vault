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

class QString;

// --- Version ------------------------------------------------------------
// file_name.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

// Whether a file of this system can have this name, as far as its characters and reserved names go; a "/" isn't looked for. On Windows a name with
// one of \ : * ? " < > |, that of a device such as NUL, and a dot or a space at the end can't be, and Windows says so in no clear way: "a:b" writes
// into a hidden part of the file "a".
bool canBeFileName(const QString& name);

}
