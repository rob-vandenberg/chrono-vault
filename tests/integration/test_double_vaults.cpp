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


#include "cloud_storage.h"
#include "settings_files.h"
#include "vault_controller.h"
#include "webdav_sync.h"
#include "webdav_test_server.h"

#include <QDir>
#include <QFile>
#include <QMutex>
#include <QSignalSpy>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_double_vaults.cpp 1.1.142

// --- Version history ----------------------------------------------------
// v1.1.142: Initial release: a vault on a server is in the list once per account and address; the doubles made by
//           1.1.141 and older are removed at start (D-088)

using namespace chrono_vault;
using State = VaultController::State;

namespace {

const crypto::KdfParameters quick{1024, 1, 1};
const QString vaultName = QStringLiteral("Home.chronovault");
const QString listKey = QStringLiteral("vaults/list");
const QString pendingKey = QStringLiteral("vaults/removingDoubles");

class MemoryStore : public SecretStore
{
public:
    bool keep(const QString& name, const QByteArray& secret) override
    {
        const QMutexLocker locker(&lock);
        kept.insert(name, secret);
        return true;
    }
    std::pair<Result, QByteArray> find(const QString& name) override
    {
        const QMutexLocker locker(&lock);
        return kept.contains(name) ? std::pair{Result::Done, kept.value(name)} : std::pair{Result::NoSecret, QByteArray()};
    }
    bool remove(const QString& name) override
    {
        const QMutexLocker locker(&lock);
        kept.remove(name);
        return true;
    }

private:
    QMutex lock;
    QHash<QString, QByteArray> kept;
};

std::unique_ptr<VaultController> device()
{
    auto controller = std::make_unique<VaultController>();
    controller->setKdfParameters(quick);
    controller->setSecretStoreForTests(std::make_unique<MemoryStore>());
    return controller;
}

bool connected(VaultController& controller, const WebDavTestServer& server)
{
    QSignalSpy answered(&controller, &VaultController::webDavConnected);
    controller.connectWebDav(server.folder().toString(), server.user, QStringLiteral("secret"), QString());
    return answered.wait(10000) && answered.constFirst().at(0).toBool();
}

// Opens the server's Home vault; gives whether it was taken and the message.
std::pair<bool, QString> opened(VaultController& controller)
{
    QSignalSpy done(&controller, &VaultController::webDavDone);
    controller.openWebDavVault(vaultName);
    if (done.isEmpty() && !done.wait(10000)) {
        return {false, QStringLiteral("no answer")};
    }
    return {done.constFirst().at(0).toBool(), done.constFirst().at(1).toString()};
}

// A local vault, its file put on the server as Home too.
bool madeOnServer(VaultController& controller, WebDavTestServer& server, const QString& local)
{
    controller.createVault(QUrl::fromLocalFile(local), QStringLiteral("pass"), QStringLiteral("pass"));
    if (!QTest::qWaitFor([&controller]() { return controller.state() == State::Unlocked; }, 10000)) {
        return false;
    }
    controller.lock();
    QFile file(local);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    server.setFile(vaultName, file.readAll());
    return true;
}

// The double 1.1.141 could make: the same vault on the server opened again,
// with a working copy of its own.
QString madeDouble(const QString& workingCopy, const QString& folderName)
{
    auto place = cloudPlaceOf(workingCopy);
    if (!place) {
        return {};
    }
    const QString folder = cloudDataFolder(place->kind) + QLatin1Char('/') + folderName;
    const QString copy = folder + QLatin1Char('/') + vaultName;
    const QString oldBase = cloudBasePath(*place);
    place->id = newCloudId();
    if (!QDir().mkpath(folder) || !QFile::copy(workingCopy, copy) || !QFile::copy(oldBase, cloudBasePath(*place))) {
        return {};
    }
    rememberCloudPlace(copy, *place);
    QStringList list = VaultsFile().value(listKey).toStringList();
    list.append(copy);
    VaultsFile().setValue(listKey, list);
    return copy;
}

} // namespace

class TestDoubleVaults : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        QStandardPaths::setTestModeEnabled(true);
        QCoreApplication::setOrganizationName(QStringLiteral("Chrono Vault Tests"));
        QCoreApplication::setApplicationName(QStringLiteral("test_double_vaults"));
    }
    void init()
    {
        SettingsFile().clear();
        VaultsFile().clear();
        QDir(webDavDataFolder()).removeRecursively();
    }
    void cleanup() { init(); }
    void cleanupTestCase()
    {
        init();
        QFile::remove(SettingsFile().fileName());
        QFile::remove(VaultsFile().fileName());
    }

    // The same account and address once only; the same file reached another
    // way is another card (the owner, D-088).
    void the_same_vault_is_opened_once_another_way_is_allowed()
    {
        WebDavTestServer server;
        QTemporaryDir folder;
        const QString local = folder.filePath(vaultName);
        auto controller = device();
        QVERIFY(madeOnServer(*controller, server, local));
        QVERIFY(connected(*controller, server));
        QCOMPARE(opened(*controller), std::make_pair(true, QString()));
        QCOMPARE(controller->vaults().size(), 2); // the local file and the server's
        QVERIFY(cloudPlaceOf(controller->vaults().constLast()));

        const auto again = opened(*controller);
        QCOMPARE(again.first, false);
        QCOMPARE(again.second, QStringLiteral("That vault is already in your list."));
        QCOMPARE(controller->vaults().size(), 2);
        QCOMPARE(QDir(webDavDataFolder()).entryList(QDir::Dirs | QDir::NoDotAndDotDot).size(), 1);

        // Another account on the same server is another way in.
        const CloudPlace listed = *cloudPlaceOf(controller->vaults().constLast());
        CloudPlace other = listed;
        other.id = newCloudId();
        other.details.insert(QStringLiteral("folder"), listed.details.value(QStringLiteral("folder")).toString() +
                                                           QLatin1Char('/'));
        QCOMPARE(cloudPlaceIdentity(other), cloudPlaceIdentity(listed)); // a slash more is the same folder
        other.details.insert(QStringLiteral("user"), QStringLiteral("someone else"));
        QVERIFY(cloudPlaceIdentity(other) != cloudPlaceIdentity(listed));
    }

    // A double goes at start, with its working copy, its base and its folder;
    // the vault used last is still the same vault.
    void the_doubles_become_one_at_start()
    {
        WebDavTestServer server;
        QTemporaryDir folder;
        QString kept;
        {
            auto controller = device();
            QVERIFY(madeOnServer(*controller, server, folder.filePath(vaultName)));
            QVERIFY(connected(*controller, server));
            QCOMPARE(opened(*controller).first, true);
            kept = controller->vaults().constLast();
            QTRY_VERIFY_WITH_TIMEOUT(controller->isIdle(), 10000);
        }
        const QString first = madeDouble(kept, QStringLiteral("aaaaaaaaaaaaaaaa"));
        const QString second = madeDouble(kept, QStringLiteral("bbbbbbbbbbbbbbbb"));
        QVERIFY(!first.isEmpty() && !second.isEmpty());
        const QString firstBase = cloudBasePath(*cloudPlaceOf(first));
        VaultsFile().setValue(QStringLiteral("vault/lastPath"), second);
        {
            auto controller = device();
            QCOMPARE(controller->vaults().size(), 2);
            QCOMPARE(controller->vaults().constLast(), kept);
            QVERIFY(!cloudPlaceOf(first) && !cloudPlaceOf(second));
            QVERIFY(!QFileInfo::exists(first) && !QFileInfo::exists(second));
            QVERIFY(!QFileInfo::exists(QFileInfo(first).absolutePath()));
            QVERIFY(!QFileInfo::exists(firstBase));
            QVERIFY(QFileInfo::exists(kept));
            QCOMPARE(VaultsFile().value(QStringLiteral("vault/lastPath")).toString(), kept);
            QVERIFY(!VaultsFile().contains(pendingKey));
        }
    }

    // The primary stays, also when it is lower in the list; a double with a
    // change not on the server yet stays until it has synced (OR-15).
    void the_primary_and_a_double_with_unsent_changes_stay()
    {
        WebDavTestServer server;
        QTemporaryDir folder;
        QString first;
        {
            auto controller = device();
            QVERIFY(madeOnServer(*controller, server, folder.filePath(vaultName)));
            QVERIFY(connected(*controller, server));
            QCOMPARE(opened(*controller).first, true);
            first = controller->vaults().constLast();
            QTRY_VERIFY_WITH_TIMEOUT(controller->isIdle(), 10000);
        }
        const QString primary = madeDouble(first, QStringLiteral("cccccccccccccccc"));
        const QString unsent = madeDouble(first, QStringLiteral("dddddddddddddddd"));
        QVERIFY(!primary.isEmpty() && !unsent.isEmpty());
        VaultsFile().setValue(QStringLiteral("vaults/primary"), primary);
        auto place = *cloudPlaceOf(unsent);
        place.syncedStamp = QByteArrayLiteral("a stamp from before the last change");
        rememberCloudPlace(unsent, place);
        {
            auto controller = device();
            QVERIFY(!controller->vaults().contains(first));
            QVERIFY(!QFileInfo::exists(first));
            QVERIFY(controller->vaults().contains(primary));
            QVERIFY(controller->vaults().contains(unsent));
            QVERIFY(QFileInfo::exists(unsent) && cloudPlaceOf(unsent));
        }
    }

    // Broken off after the list was written, before the files went: the next
    // start removes them. One still in the list was never removed and stays.
    void a_removal_broken_off_is_finished_at_start()
    {
        WebDavTestServer server;
        QTemporaryDir folder;
        QString kept;
        {
            auto controller = device();
            QVERIFY(madeOnServer(*controller, server, folder.filePath(vaultName)));
            QVERIFY(connected(*controller, server));
            QCOMPARE(opened(*controller).first, true);
            kept = controller->vaults().constLast();
            QTRY_VERIFY_WITH_TIMEOUT(controller->isIdle(), 10000);
        }
        const QString removed = madeDouble(kept, QStringLiteral("eeeeeeeeeeeeeeee"));
        QVERIFY(!removed.isEmpty());
        const QString removedBase = cloudBasePath(*cloudPlaceOf(removed));
        forgetCloudPlace(removed);
        QStringList list = VaultsFile().value(listKey).toStringList();
        list.removeAll(removed);
        VaultsFile().setValue(listKey, list);
        const QString keptBase = cloudBasePath(*cloudPlaceOf(kept));
        VaultsFile().setValue(pendingKey, QStringList{removed + QLatin1Char('\n') + removedBase,
                                                      kept + QLatin1Char('\n') + keptBase});
        {
            auto controller = device();
            QVERIFY(!QFileInfo::exists(removed) && !QFileInfo::exists(removedBase));
            QVERIFY(QFileInfo::exists(kept) && QFileInfo::exists(keptBase));
            QVERIFY(controller->vaults().contains(kept));
            QVERIFY(!VaultsFile().contains(pendingKey));
        }
    }
};

QTEST_MAIN(TestDoubleVaults)
#include "test_double_vaults.moc"
