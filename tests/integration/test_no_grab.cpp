// SPDX-License-Identifier: AGPL-3.0-only
//
// Chrono Vault, a password manager.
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

#include "chrono_quick/program/qt_arguments.h"

#include <QFile>
#include <QRegularExpression>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_no_grab.cpp 2.0.153

// --- Version history ----------------------------------------------------
// v2.0.153: What Qt gets on each system
// v2.0.152: Initial release

// Qt never takes the keyboard and mouse of the whole desktop for an open menu: it gets "-nograb" at every start.
class TestNoGrab : public QObject
{
    Q_OBJECT

private slots:
    void qt_gets_no_grab_beside_the_programs_own_options()
    {
        char program[] = "chrono-vault";
        char option[] = "--debug";
        char* values[] = {program, option, nullptr};
        chrono_quick::QtArguments given(2, values);
        QStringList words;
        for (int index = 0; index < given.count(); ++index) {
            words.append(QString::fromLocal8Bit(given.values()[index]));
        }
#ifdef Q_OS_WIN
        // The switch means nothing there: the arguments stay as they are.
        QCOMPARE(words.size(), 2);
#else
        QCOMPARE(words.size(), 3);
        QVERIFY(words.contains(QStringLiteral("-nograb")));
#endif
        QVERIFY(words.contains(QStringLiteral("--debug")));
    }

    void the_program_starts_qt_with_these_arguments()
    {
        QFile file(QStringLiteral(CHRONO_VAULT_SOURCE_DIR "/src/app/main.cpp"));
        QVERIFY(file.open(QIODevice::ReadOnly | QIODevice::Text));
        const QString code = QString::fromUtf8(file.readAll());
        QVERIFY(code.contains(QStringLiteral("chrono_quick::QtArguments given(argc, argv);")));
        static const QRegularExpression start(QStringLiteral(R"(Q(?:Gui|Core)?Application \w+\(([^;]*)\);)"));
        QStringList starts;
        for (auto each = start.globalMatch(code); each.hasNext();) {
            starts.append(each.next().captured(1));
        }
        QCOMPARE(starts, QStringList{QStringLiteral("given.count(), given.values()")});
    }
};

QTEST_APPLESS_MAIN(TestNoGrab)
#include "test_no_grab.moc"
