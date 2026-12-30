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

#include "settings_files.h"
#include "start_for_tests.h"
#include "vault_contents.h"
#include "vault_controller.h"
#include "vault_file.h"

#include <QStandardPaths>
#include <QTemporaryDir>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_old_vault.cpp 2.0.156

// --- Version history ----------------------------------------------------
// v2.0.156: Initial release

using namespace chrono_vault;
using State = VaultController::State;

// A vault that version 1.2.150 made (tests/data/vault-1.2.150.bin): this version opens it, changes one item, saves it and opens it
// again, and everything else in it stays as it was.
class TestOldVault : public QObject
{
    Q_OBJECT

    QTemporaryDir folder;

    static VaultContents read(const QString& file)
    {
        const OpenResult opened = openVaultFile(file, "Correct horse 12");
        const ContentsResult contents = contentsFromJson(opened.contents);
        return contents.status == ContentsStatus::Read ? contents.contents : VaultContents();
    }

private slots:
    void initTestCase()
    {
        QStandardPaths::setTestModeEnabled(true);
        QCoreApplication::setOrganizationName(QStringLiteral("Chrono Vault Tests"));
        QCoreApplication::setApplicationName(QStringLiteral("TestOldVault"));
        SettingsFile().clear();
        VaultsFile().clear();
        startForTests();
    }
    void cleanupTestCase()
    {
        SettingsFile().clear();
        VaultsFile().clear();
    }

    void a_vault_of_1_2_150_is_opened_changed_saved_and_opened_again()
    {
        const QString file = folder.filePath(QStringLiteral("old.chronovault"));
        QVERIFY(QFile::copy(QStringLiteral(TEST_DATA "/vault-1.2.150.bin"), file));
        QVERIFY(QFile::setPermissions(file, QFile::ReadOwner | QFile::WriteOwner));
        const VaultContents before = read(file);
        QCOMPARE(before.items.size(), 4);
        QCOMPARE(before.items.constFirst().fields.at(1).value, QStringLiteral("n3w & secret"));
        QCOMPARE(before.items.constFirst().fields.at(1).history.size(), 2);
        QCOMPARE(before.items.constFirst().attachments.constFirst().data, QByteArray("\x00\x01\xff" "binary", 9));
        QCOMPARE(before.categories.constFirst().name, QStringLiteral("R&D"));

        const QString id = before.items.constFirst().id.toString(QUuid::WithoutBraces);
        QString used;
        {
            VaultController controller;
            controller.chooseVault(QUrl::fromLocalFile(file));
            controller.unlock(QStringLiteral("Correct horse 12"));
            QTRY_COMPARE(controller.state(), State::Unlocked);
            QTRY_VERIFY(controller.isIdle());
            QVariantMap item;
            for (const QString& one : {id, before.items.constFirst().id.toString()}) {
                if (item.value(QStringLiteral("title")).toString().isEmpty()) {
                    used = one;
                    item = controller.item(one);
                }
            }
            QCOMPARE(item.value(QStringLiteral("title")).toString(), QStringLiteral("Mail"));
            item[QStringLiteral("title")] = QStringLiteral("Mail at home");
            QVERIFY(controller.saveItem(item));
            QTRY_VERIFY(controller.isIdle());
            controller.lock();
            QTRY_COMPARE(controller.state(), State::Locked);
        }
        VaultContents after = read(file);
        QCOMPARE(after.items.size(), 4);
        for (Item& one : after.items) {
            if (one.id == before.items.constFirst().id) {
                QCOMPARE(one.title, QStringLiteral("Mail at home"));
                QVERIFY(one.modified > before.items.constFirst().modified);
                one.title = before.items.constFirst().title;
                one.modified = before.items.constFirst().modified;
            }
        }
        QCOMPARE(contentsToJson(after), contentsToJson(before));

        VaultController again;
        again.chooseVault(QUrl::fromLocalFile(file));
        again.unlock(QStringLiteral("Correct horse 12"));
        QTRY_COMPARE(again.state(), State::Unlocked);
        QCOMPARE(again.item(used).value(QStringLiteral("title")).toString(), QStringLiteral("Mail at home"));
    }
};

QTEST_MAIN(TestOldVault)
#include "test_old_vault.moc"
