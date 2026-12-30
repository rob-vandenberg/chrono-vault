// SPDX-License-Identifier: AGPL-3.0-only
//
// CProgramRestart, the restart of every Chrono program.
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
#include <QStringList>

#include <functional>

// --- Version ------------------------------------------------------------
// c_program_restart.h 0.0.4

// --- Version history ----------------------------------------------------
// v0.0.4: A restart taken back when the program stays
// v0.0.2: Taken over from the library made with Qt Widgets


namespace chrono_quick {

// Starts the program again after it has ended (cpp-application-requirements.md, sections 11.5 and 12.2). A program asks
// for it and closes its windows; its main() calls run() last, when the event loop has ended and its windows and its
// settings are gone, so nothing writes a setting back.
class CProgramRestart
{
public:
    // Asks for a restart that first deletes `files` and then starts `program`: the program file that runs when it is
    // empty, the installed one after an update (CUpdater::installedProgramFile). Called while the QGuiApplication lives.
    static void ask(const QStringList &files = {}, const QString &program = {});
    static bool isAsked();
    // The program stays after all: a later end of it is an ordinary one.
    static void takeBack();
    // When asked for: deletes the files, skipping one that cannot be deleted, and starts the program again.
    // Returns whether it was started.
    static bool run();
    // Starts `program` once the process with number `process` is gone, or after 30 seconds. Returns whether the helper
    // that waits for it was started.
    static bool startAfter(qint64 process, const QString &program);
    // Another way to start the program than as a process of its own (the tests).
    static void setStarter(std::function<bool(const QString &program)> starter);
};

} // namespace chrono_quick
