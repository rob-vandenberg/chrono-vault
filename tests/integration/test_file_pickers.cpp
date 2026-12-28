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
#include "start_for_tests.h"
#include "vault_controller.h"

#include <QDir>
#include <QFileInfo>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QSignalSpy>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QtQml/QQmlExtensionPlugin>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_file_pickers.cpp 2.0.152

// --- Version history ----------------------------------------------------
// v2.0.152: The home folder of the test on Windows
// v2.0.151: With the windows of the Chrono Quick Library
// v0.6.94: The main window keeps its size, the others scale along (D-070)
// v0.3.64: A new vault's default folder, Documents/chrono-vault (D-058)
// v0.2.51: Initial release (D-055)

Q_IMPORT_QML_PLUGIN(ChronoVaultPlugin)

using namespace chrono_vault;

// The file windows (D-055): where a new vault goes, the filter, the file and a
// lock that closes them. The desktop's places are tested in the library.
class TestFilePickers : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        QStandardPaths::setTestModeEnabled(true);
        startForTests();
    }

    void a_new_vault_goes_to_documents_chrono_vault_by_default()
    {
        // A home folder of the test's own, so nothing is made in the real one.
        QTemporaryDir home;
        QVERIFY(home.isValid());
        const QByteArray realHome = qgetenv("HOME");
        qputenv("HOME", home.path().toUtf8());
        const QByteArray realProfile = qgetenv("USERPROFILE"); // where Windows looks
        qputenv("USERPROFILE", home.path().toUtf8());
        const QUrl folder = VaultController::vaultsFolder();
        qputenv("HOME", realHome);
        qputenv("USERPROFILE", realProfile);
        QVERIFY(folder.toLocalFile().endsWith(QStringLiteral("/chrono-vault")));
        QVERIFY(folder.toLocalFile().startsWith(home.path()));
        QVERIFY(QFileInfo(folder.toLocalFile()).isDir());
    }

    void a_file_typed_without_its_ending_gets_it()
    {
        QTemporaryDir folder;
        QVERIFY(folder.isValid());
        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData("import QtQuick\nimport ChronoVault\nFilePicker { saves: true; title: \"Save\"; memoryName: \"test\";"
                          " nameFilters: [\"Chrono Vault vaults (*.chronovault)\"]; defaultSuffix: \"chronovault\" }",
                          QUrl(QStringLiteral("qrc:/picker.qml")));
        const std::unique_ptr<QObject> picker(component.create());
        QVERIFY2(picker, qPrintable(component.errorString()));
        QSignalSpy accepted(picker.get(), SIGNAL(accepted()));
        QSignalSpy rejected(picker.get(), SIGNAL(rejected()));
        picker->setProperty("currentFolder", QUrl::fromLocalFile(folder.path()));
        QVERIFY(QMetaObject::invokeMethod(picker.get(), "open"));
        auto* dialog = qobject_cast<QQuickWindow*>(picker->property("dialog").value<QObject*>());
        QVERIFY(dialog);
        QTRY_VERIFY(dialog->isActive());
        answerFileWindow(dialog, folder.filePath(QStringLiteral("Mine")));
        QTRY_COMPARE(accepted.count(), 1);
        QCOMPARE(picker->property("selectedFile").toUrl(), QUrl::fromLocalFile(folder.filePath(QStringLiteral("Mine.chronovault"))));
        // An attachment can be called anything; what is proposed can be a file's name.
        const QList<std::pair<QString, QString>> names{{QStringLiteral("Scan: a/b 50%.pdf"), QStringLiteral("Scan_ a_b 50%.pdf")},
                                                       {QStringLiteral("aux.c"), QStringLiteral("_aux.c")},
                                                       {QStringLiteral("Letter to J. "), QStringLiteral("Letter to J")},
                                                       {QStringLiteral("..."), QStringLiteral("_")},
                                                       {QStringLiteral("Photo.jpg"), QStringLiteral("Photo.jpg")}};
        for (const auto& [name, proposed] : names) {
            QVERIFY(QMetaObject::invokeMethod(picker.get(), "propose", Q_ARG(QVariant, name)));
            QCOMPARE(picker->property("selectedFile").toUrl().toLocalFile().section(QLatin1Char('/'), -1), proposed);
        }

        QVERIFY(QMetaObject::invokeMethod(picker.get(), "open"));
        QTRY_VERIFY(dialog->isActive());
        QTest::keyClick(dialog, Qt::Key_Escape);
        QTRY_COMPARE(rejected.count(), 1);
        QCOMPARE(accepted.count(), 1);
    }
};

QTEST_MAIN(TestFilePickers)
#include "test_file_pickers.moc"
