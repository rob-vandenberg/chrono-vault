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
#include "chrono_quick/look/library_look.h"

#include <QDirIterator>
#include <QFileInfo>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QTest>
#include <QtQml/QQmlExtensionPlugin>

// --- Version ------------------------------------------------------------
// test_every_control.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)

// Every QML type of the library can be made, without a warning.
class TestEveryControl : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase() { chrono_quick::useLibraryLook(); }

    void isMade_data()
    {
        QTest::addColumn<QString>("name");
        QDirIterator files(QStringLiteral(":/qt/qml/Chrono/Quick"), {QStringLiteral("C*.qml")}, QDir::Files);
        while (files.hasNext()) {
            const QString name = QFileInfo(files.next()).completeBaseName();
            QTest::newRow(qPrintable(name)) << name;
        }
    }

    void isMade()
    {
        QFETCH(QString, name);
        QQmlEngine engine;
        QStringList warnings;
        connect(&engine, &QQmlEngine::warnings, this, [&warnings](const QList<QQmlError>& errors) {
            for (const QQmlError& error : errors)
                warnings << error.toString();
        });
        QQmlComponent component(&engine);
        component.loadFromModule("Chrono.Quick", name);
        QVERIFY2(component.isReady(), qPrintable(component.errorString()));
        // One that needs something from its owner is only loaded here; its owner's test makes it.
        if (component.errorString().isEmpty() && !needsAnOwner(name)) {
            const std::unique_ptr<QObject> made(component.create());
            QVERIFY2(made != nullptr, qPrintable(component.errorString()));
            QCoreApplication::processEvents();
        }
        QVERIFY2(warnings.isEmpty(), qPrintable(warnings.join(QLatin1Char('\n'))));
    }

private:
    static bool needsAnOwner(const QString& name) { return name == QLatin1String("CTextMenu"); }
};

QTEST_MAIN(TestEveryControl)
#include "test_every_control.moc"
