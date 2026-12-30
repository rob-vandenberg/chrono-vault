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

#include "chrono_quick/program_restart/c_program_restart.h"

#include <QCoreApplication>
#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_program_restart.cpp 0.0.4

// --- Version history ----------------------------------------------------
// v0.0.4: A restart taken back
// v0.0.2: Taken over from the library made with Qt Widgets

using namespace chrono_quick;

class TestProgramRestart : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void withoutAskingNothingStarts();
    void theProgramThatRunsStartsAgainAfterItsFilesAreDeleted();
    void afterAnUpdateTheInstalledProgramStarts();
    void aFileThatIsMissingIsSkipped();
    void itStartsOnce();
    void takenBackNothingStarts();

private:
    QStringList m_started;
};

void TestProgramRestart::init()
{
    m_started.clear();
    CProgramRestart::setStarter([this](const QString &program) {
        m_started.append(program);
        return true;
    });
}

void TestProgramRestart::withoutAskingNothingStarts()
{
    QVERIFY(!CProgramRestart::isAsked());
    QVERIFY(!CProgramRestart::run());
    QVERIFY(m_started.isEmpty());
}

void TestProgramRestart::theProgramThatRunsStartsAgainAfterItsFilesAreDeleted()
{
    QTemporaryDir folder;
    const QString settings = folder.filePath(QStringLiteral("settings.ini"));
    QFile file(settings);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.close();
    CProgramRestart::ask({settings});
    QVERIFY(CProgramRestart::isAsked());
    QVERIFY(CProgramRestart::run());
    QVERIFY(!QFile::exists(settings));
    QCOMPARE(m_started, QStringList{QCoreApplication::applicationFilePath()});
}

void TestProgramRestart::takenBackNothingStarts()
{
    CProgramRestart::ask();
    CProgramRestart::takeBack();
    QVERIFY(!CProgramRestart::isAsked());
    QVERIFY(!CProgramRestart::run());
    QVERIFY(m_started.isEmpty());
}

void TestProgramRestart::afterAnUpdateTheInstalledProgramStarts()
{
    CProgramRestart::ask({}, QStringLiteral("/opt/example/bin/example"));
    QVERIFY(CProgramRestart::run());
    QCOMPARE(m_started, QStringList{QStringLiteral("/opt/example/bin/example")});
}

void TestProgramRestart::aFileThatIsMissingIsSkipped()
{
    QTemporaryDir folder;
    CProgramRestart::ask({folder.filePath(QStringLiteral("missing.ini"))});
    QVERIFY(CProgramRestart::run());
    QCOMPARE(m_started.size(), 1);
}

void TestProgramRestart::itStartsOnce()
{
    CProgramRestart::ask();
    QVERIFY(CProgramRestart::run());
    QVERIFY(!CProgramRestart::isAsked());
    QVERIFY(!CProgramRestart::run());
    QCOMPARE(m_started.size(), 1);
}

QTEST_GUILESS_MAIN(TestProgramRestart)

#include "test_program_restart.moc"
