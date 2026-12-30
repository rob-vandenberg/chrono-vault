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

#include <string>
#include <vector>

// --- Version ------------------------------------------------------------
// qt_arguments.h 0.0.8

// --- Version history ----------------------------------------------------
// v0.0.8: Unchanged on Windows
// v0.0.2: Initial release

namespace chrono_quick {

// The arguments a program gives to QGuiApplication: its own, and -nograb. Without it Qt takes the keyboard and the mouse of the whole
// desktop on X11 while a menu or a dropdown is open. The program reads its own files and options from its original arguments, because
// Qt on Wayland doesn't know the switch and leaves it in.
// On Windows the switch means nothing: the arguments stay as they are, and QCoreApplication::arguments() gives file names with every letter.
//
//   chrono_quick::QtArguments arguments(argc, argv);
//   QGuiApplication application(arguments.count(), arguments.values());
class QtArguments
{
public:
    QtArguments(int argc, char* argv[]);

    // Qt keeps the reference and changes the number, so this object lives as long as the application.
    int& count() { return m_count; }
    char** values() { return m_values.data(); }

private:
    std::vector<std::string> m_words;
    std::vector<char*> m_values;
    int m_count = 0;
};

} // namespace chrono_quick
