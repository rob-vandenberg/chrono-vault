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

#include "chrono_quick/program_restart/c_program_restart.h"

#include <QCoreApplication>
#include <QFile>
#include <QProcess>

#include <utility>

// --- Version ------------------------------------------------------------
// c_program_restart.cpp 0.0.4

// --- Version history ----------------------------------------------------
// v0.0.4: A restart taken back when the program stays
// v0.0.2: Taken over from the library made with Qt Widgets


namespace chrono_quick {

namespace {

struct Asked {
    QString program;
    QStringList files;
};

Asked &asked()
{
    static Asked restart;
    return restart;
}

std::function<bool(const QString &)> &starterInUse()
{
    static std::function<bool(const QString &)> starter = [](const QString &program) { return CProgramRestart::startAfter(QCoreApplication::applicationPid(), program); };
    return starter;
}

} // namespace

void CProgramRestart::ask(const QStringList &files, const QString &program)
{
    asked() = {program.isEmpty() ? QCoreApplication::applicationFilePath() : program, files};
}

bool CProgramRestart::isAsked()
{
    return !asked().program.isEmpty();
}

void CProgramRestart::takeBack()
{
    asked() = {};
}

bool CProgramRestart::run()
{
    if (!isAsked())
        return false;
    const Asked restart = std::exchange(asked(), {});
    for (const QString &file : restart.files)
        QFile::remove(file);
    return starterInUse()(restart.program);
}

bool CProgramRestart::startAfter(qint64 process, const QString &program)
{
#ifdef Q_OS_WIN
    // Hidden, and with a quote in the path doubled (section 11.5 item 2.3).
    const QString path = QString(program).replace(QLatin1Char('\''), QLatin1String("''"));
    QProcess helper;
    helper.setProgram(QStringLiteral("powershell.exe"));
    helper.setArguments({QStringLiteral("-NoProfile"), QStringLiteral("-Command"),
                         QStringLiteral("Wait-Process -Id %1 -Timeout 30 -ErrorAction SilentlyContinue; Start-Process -FilePath '%2'")
                             .arg(QString::number(process), path)});
    helper.setCreateProcessArgumentsModifier([](QProcess::CreateProcessArguments *arguments) {
        constexpr unsigned long createNoWindow = 0x08000000;
        constexpr unsigned long createNewProcessGroup = 0x00000200;
        constexpr unsigned long createNewConsole = 0x00000010;
        arguments->flags = (arguments->flags & ~createNewConsole) | createNoWindow | createNewProcessGroup;
    });
    return helper.startDetached();
#elif QT_CONFIG(process)
    // Looks every 0.2 seconds, 150 times. Qt starts it in a session of its own.
    const QString wait = QStringLiteral("turn=0; while [ $turn -lt 150 ] && kill -0 \"$1\" 2>/dev/null; do sleep 0.2; turn=$((turn+1)); done; exec \"$2\"");
    return QProcess::startDetached(QStringLiteral("/bin/sh"), {QStringLiteral("-c"), wait, QStringLiteral("sh"), QString::number(process), program});
#else
    // A phone starts its programs itself.
    Q_UNUSED(process)
    Q_UNUSED(program)
    return false;
#endif
}

void CProgramRestart::setStarter(std::function<bool(const QString &program)> starter)
{
    starterInUse() = std::move(starter);
}

} // namespace chrono_quick
