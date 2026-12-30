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

#include <QString>

// --- Version ------------------------------------------------------------
// import_sentences.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

struct CFoundFile;

// What the import says about a file.
namespace import_sentences {

QString whatItIs(const CFoundFile& file);
// Which parts of the file this program can't use, because they are for another one; empty when there are none.
QString unusable(const CFoundFile& file, const QString& program, bool hasEditorThemes, bool hasUserLanguages);

} // namespace import_sentences

} // namespace chrono_quick
