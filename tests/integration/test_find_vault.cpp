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
#include "vault_contents.h"
#include "vault_controller.h"
#include "vault_file.h"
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
// test_find_vault.cpp 1.1.138

// --- Version history ----------------------------------------------------
// v1.1.138: A vault whose code is not known is found by its password; the open vault gone asks; Retry asks the server
// v1.1.136: Initial release: Not found, Find vault…, a vault gone from the server, Move synced first and keeping
//           its name, the working copies in folders of their own (D-086)

using namespace chrono_vault;
using State = VaultController::State;

namespace {

const crypto::KdfParameters quick{1024, 1, 1};
const QString vaultName = QStringLiteral("Home.chronovault");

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

bool addHere(VaultController& controller, const QString& title)
{
    QVariantMap item = controller.newLogin();
    item.insert(QStringLiteral("title"), title);
    return controller.saveItem(item) && QTest::qWaitFor([&controller]() { return controller.isIdle(); }, 10000);
}

QStringList titlesIn(const QString& file)
{
    const OpenResult opened = openVaultFile(file, "pass");
    QStringList titles;
    for (const Item& item : contentsFromJson(opened.contents).contents.items) {
        titles << item.title;
    }
    titles.sort();
    return titles;
}

QStringList titlesOfData(const QByteArray& data)
{
    QTemporaryDir folder;
    const QString file = folder.filePath(QStringLiteral("read.chronovault"));
    return saveVaultData(file, data) == SaveStatus::Saved ? titlesIn(file) : QStringList{QStringLiteral("(none)")};
}

bool madeWithItem(VaultController& controller, const QString& file, const QString& title = QStringLiteral("Mine"))
{
    controller.createVault(QUrl::fromLocalFile(file), QStringLiteral("pass"), QStringLiteral("pass"));
    return QTest::qWaitFor([&controller]() { return controller.state() == State::Unlocked; }, 10000) &&
           addHere(controller, title);
}

bool syncedNow(VaultController& controller)
{
    controller.syncNow();
    return QTest::qWaitFor(
        [&controller]() {
            return controller.isIdle() && controller.syncForTests() && !controller.syncForTests()->running();
        },
        10000);
}

bool proven(VaultController& controller, const QString& file)
{
    controller.askFor(file);
    controller.proveWithPassword(QStringLiteral("pass"));
    return QTest::qWaitFor([&controller]() { return !controller.askBusy(); }, 10000);
}

std::tuple<bool, QString, QString> foundAnswer(QSignalSpy& done)
{
    if (done.isEmpty() && !done.wait(10000)) {
        return {false, QStringLiteral("no answer"), QString()};
    }
    const QList<QVariant> last = done.takeLast();
    return {last.at(0).toBool(), last.at(1).toString(), last.at(2).toString()};
}

} // namespace

class TestFindVault : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        QStandardPaths::setTestModeEnabled(true);
        QCoreApplication::setOrganizationName(QStringLiteral("Chrono Vault Tests"));
        QCoreApplication::setApplicationName(QStringLiteral("test_find_vault"));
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

    // A vault whose file is gone asks what now; Find vault… takes it where it
    // is now only when it is the same vault (the owner, D-086).
    void a_vault_not_found_is_found_again_by_its_code()
    {
        QTemporaryDir folder;
        const QString primary = folder.filePath(QStringLiteral("Primary.chronovault"));
        const QString other = folder.filePath(QStringLiteral("Other.chronovault"));
        const QString stranger = folder.filePath(QStringLiteral("Stranger.chronovault"));
        auto controller = device();
        QVERIFY(madeWithItem(*controller, primary));
        QVERIFY(madeWithItem(*controller, stranger, QStringLiteral("Not ours")));
        QVERIFY(madeWithItem(*controller, other));
        controller->lock();
        QVERIFY(QDir().mkpath(folder.filePath(QStringLiteral("elsewhere"))));
        const QString moved = folder.filePath(QStringLiteral("elsewhere/Other now.chronovault"));
        QVERIFY(QFile::rename(other, moved));

        QVERIFY(controller->isNotFound(other));
        QSignalSpy asked(controller.get(), &VaultController::vaultNotFound);
        controller->switchToVault(other);
        QCOMPARE(asked.size(), 1);
        QCOMPARE(asked.constFirst().at(0).toString(), other);
        controller->retryNotFound(other);
        QTRY_COMPARE(asked.size(), 2);

        QSignalSpy done(controller.get(), &VaultController::findDone);
        controller->findVault(other, QUrl::fromLocalFile(moved), QStringLiteral("wrong"));
        QVERIFY(!std::get<0>(foundAnswer(done)));
        controller->findVault(other, QUrl::fromLocalFile(stranger), QStringLiteral("pass"));
        const auto [another, why, nowhere] = foundAnswer(done);
        QVERIFY(!another);
        QVERIFY2(why.contains(QStringLiteral("in your list")), qPrintable(why));
        const QString copied = folder.filePath(QStringLiteral("elsewhere/Stranger copy.chronovault"));
        QVERIFY(QFile::copy(stranger, copied));
        controller->findVault(other, QUrl::fromLocalFile(copied), QStringLiteral("pass"));
        const auto [notSame, whyNot, none] = foundAnswer(done);
        QVERIFY(!notSame);
        QVERIFY2(whyNot.contains(QStringLiteral("another vault")), qPrintable(whyNot));

        controller->findVault(other, QUrl::fromLocalFile(moved), QStringLiteral("pass"));
        const auto [ok, problem, now] = foundAnswer(done);
        QVERIFY2(ok, qPrintable(problem));
        QCOMPARE(now, moved);
        QCOMPARE(controller->vaults(), (QStringList{primary, stranger, moved}));
        QVERIFY(!controller->isNotFound(moved));
        QVERIFY(controller->foundVaults().contains(moved));
        controller->switchToVault(moved);
        QCOMPARE(asked.size(), 2);
    }

    // A vault whose code is not known here is found by its password alone,
    // and the vault found gets a code when it has none (the owner, D-086).
    void a_vault_without_a_known_code_is_found_by_its_password()
    {
        QTemporaryDir folder;
        const QString primary = folder.filePath(QStringLiteral("Primary.chronovault"));
        const QString old = folder.filePath(QStringLiteral("Old.chronovault"));
        auto controller = device();
        QVERIFY(madeWithItem(*controller, primary));
        QVERIFY(madeWithItem(*controller, old));
        controller->lock();
        const OpenResult opened = openVaultFile(old, "pass");
        QCOMPARE(saveVaultFile(old, contentsToJson({}), opened.key), SaveStatus::Saved);
        VaultsFile().remove(QStringLiteral("vaults/codes"));
        const QString moved = folder.filePath(QStringLiteral("Old moved.chronovault"));
        QVERIFY(QFile::rename(old, moved));
        QSignalSpy done(controller.get(), &VaultController::findDone);
        controller->findVault(old, QUrl::fromLocalFile(moved), QStringLiteral("wrong"));
        QVERIFY(!std::get<0>(foundAnswer(done)));
        controller->findVault(old, QUrl::fromLocalFile(moved), QStringLiteral("pass"));
        const auto [ok, problem, now] = foundAnswer(done);
        QVERIFY2(ok, qPrintable(problem));
        QCOMPARE(now, moved);
        QCOMPARE(controller->vaults(), (QStringList{primary, moved}));
        QVERIFY(!contentsFromJson(openVaultFile(moved, "pass").contents).contents.vaultId.isNull());
    }

    // A vault renamed on the server by another device: the sync says so and
    // puts nothing back under the old name; Find vault… on the server takes
    // it, and what was changed here meanwhile goes there (the owner, D-086).
    void a_vault_gone_from_the_server_is_never_put_back()
    {
        WebDavTestServer server;
        QTemporaryDir folder;
        auto controller = device();
        QVERIFY(madeWithItem(*controller, folder.filePath(QStringLiteral("Primary.chronovault"))));
        QVERIFY(connected(*controller, server));
        controller->createWebDavVault(QStringLiteral("Home"), QStringLiteral("pass"), QStringLiteral("pass"));
        QTRY_VERIFY_WITH_TIMEOUT(controller->state() == State::Unlocked && controller->onWebDav(), 10000);
        const QString workingCopy = controller->vaultPath();
        QVERIFY(addHere(*controller, QStringLiteral("Both")));
        QVERIFY(syncedNow(*controller));
        QTRY_VERIFY_WITH_TIMEOUT(titlesOfData(server.fileData(vaultName)) == QStringList{QStringLiteral("Both")}, 10000);

        // Renamed there by another device.
        server.setFile(QStringLiteral("Moved.chronovault"), server.fileData(vaultName));
        server.files.remove(vaultName);
        QSignalSpy gone(controller.get(), &VaultController::vaultGone);
        controller->syncNow();
        QTRY_VERIFY_WITH_TIMEOUT(controller->syncProblem().contains(QStringLiteral("no longer")), 10000);
        // Asked at once; Retry asks the server and, still gone, asks again.
        QTRY_COMPARE_WITH_TIMEOUT(gone.size(), 1, 10000);
        QCOMPARE(gone.constFirst().at(0).toString(), workingCopy);
        controller->retryNotFound(workingCopy);
        QTRY_COMPARE_WITH_TIMEOUT(gone.size(), 2, 10000);
        QVERIFY(controller->isNotFound(workingCopy));
        QVERIFY(addHere(*controller, QStringLiteral("Here only")));
        QTest::qWait(300);
        QVERIFY(!server.files.contains(vaultName));
        QVERIFY(controller->isNotFound(workingCopy));
        QVERIFY(!controller->foundVaults().contains(workingCopy));

        controller->lock();
        QVERIFY(connected(*controller, server));
        QSignalSpy done(controller.get(), &VaultController::findDone);
        controller->findWebDavVault(workingCopy, QStringLiteral("Moved.chronovault"), QStringLiteral("pass"));
        const auto [ok, problem, now] = foundAnswer(done);
        QVERIFY2(ok, qPrintable(problem));
        QCOMPARE(QFileInfo(now).fileName(), QStringLiteral("Moved.chronovault"));
        QVERIFY(!controller->isNotFound(now));
        QCOMPARE(titlesIn(now), (QStringList{QStringLiteral("Both"), QStringLiteral("Here only")}));
        controller->switchToVault(now);
        QTRY_VERIFY_WITH_TIMEOUT(controller->state() == State::Locked, 10000);
        controller->unlock(QStringLiteral("pass"));
        QTRY_VERIFY_WITH_TIMEOUT(controller->state() == State::Unlocked, 10000);
        QVERIFY(syncedNow(*controller));
        QTRY_COMPARE_WITH_TIMEOUT(titlesOfData(server.fileData(QStringLiteral("Moved.chronovault"))),
                                  (QStringList{QStringLiteral("Both"), QStringLiteral("Here only")}), 10000);
        QVERIFY(!server.files.contains(vaultName));

        // Gone for a moment and back: Retry finds it there and syncs again.
        const QByteArray kept = server.fileData(QStringLiteral("Moved.chronovault"));
        server.files.remove(QStringLiteral("Moved.chronovault"));
        QSignalSpy goneAgain(controller.get(), &VaultController::vaultGone);
        controller->syncNow();
        QTRY_COMPARE_WITH_TIMEOUT(goneAgain.size(), 1, 10000);
        server.setFile(QStringLiteral("Moved.chronovault"), kept);
        controller->retryNotFound(now);
        QTRY_VERIFY_WITH_TIMEOUT(!controller->isNotFound(now), 10000);
        QTRY_VERIFY_WITH_TIMEOUT(controller->syncProblem().isEmpty(), 10000);
        QCOMPARE(goneAgain.size(), 1);

        // Its working copy deleted by hand: found on the server all the same.
        controller->lock();
        QTRY_VERIFY_WITH_TIMEOUT(controller->isIdle(), 10000);
        server.setFile(QStringLiteral("Again.chronovault"), server.fileData(QStringLiteral("Moved.chronovault")));
        server.files.remove(QStringLiteral("Moved.chronovault"));
        QVERIFY(QFile::remove(now));
        QVERIFY(connected(*controller, server));
        controller->findWebDavVault(now, QStringLiteral("Again.chronovault"), QStringLiteral("pass"));
        const auto [again, whyNot, there] = foundAnswer(done);
        QVERIFY2(again, qPrintable(whyNot));
        QCOMPARE(QFileInfo(there).fileName(), QStringLiteral("Again.chronovault"));
        QVERIFY(QFileInfo::exists(there));
        QVERIFY(!cloudPlaceOf(now));
    }

    // Move… is synced first and refused when that fails; a move keeps the
    // vault's own name (the owner, D-086).
    void a_move_is_synced_first_and_keeps_the_name()
    {
        WebDavTestServer server;
        QTemporaryDir folder;
        auto controller = device();
        QVERIFY(madeWithItem(*controller, folder.filePath(QStringLiteral("Primary.chronovault"))));
        QVERIFY(connected(*controller, server));
        controller->createWebDavVault(QStringLiteral("Home"), QStringLiteral("pass"), QStringLiteral("pass"));
        QTRY_VERIFY_WITH_TIMEOUT(controller->state() == State::Unlocked && controller->onWebDav(), 10000);
        const QString workingCopy = controller->vaultPath();
        QVERIFY(syncedNow(*controller));
        controller->lock();
        QTRY_VERIFY_WITH_TIMEOUT(controller->isIdle(), 10000);

        QSignalSpy ready(controller.get(), &VaultController::moveReady);
        QSignalSpy done(controller.get(), &VaultController::moveDone);
        server.refuseWith = 503;
        QVERIFY(proven(*controller, workingCopy));
        controller->prepareMove(workingCopy);
        QTRY_VERIFY_WITH_TIMEOUT(!done.isEmpty(), 10000);
        QVERIFY(!done.constLast().at(0).toBool());
        QVERIFY(done.constLast().at(1).toString().contains(QStringLiteral("synchronized first")));
        QVERIFY(ready.isEmpty());
        server.refuseWith = 0;
        QVERIFY(proven(*controller, workingCopy));
        controller->prepareMove(workingCopy);
        QTRY_COMPARE_WITH_TIMEOUT(ready.size(), 1, 10000);

        // To this computer, then back to the server: the name stays "Home".
        const QString here = folder.filePath(QStringLiteral("Home.chronovault"));
        controller->moveVaultTo(workingCopy, QUrl::fromLocalFile(here));
        QTRY_VERIFY_WITH_TIMEOUT(done.size() == 2, 10000);
        QVERIFY2(done.constLast().at(0).toBool(), qPrintable(done.constLast().at(1).toString()));
        QTRY_VERIFY_WITH_TIMEOUT(!server.files.contains(vaultName), 10000);
        QVERIFY(connected(*controller, server));
        controller->moveVaultToWebDav(here);
        QTRY_VERIFY_WITH_TIMEOUT(done.size() == 3, 10000);
        QVERIFY2(done.constLast().at(0).toBool(), qPrintable(done.constLast().at(1).toString()));
        QVERIFY(server.files.contains(vaultName));
        QCOMPARE(QFileInfo(controller->vaults().constLast()).fileName(), vaultName);
    }

    // A working copy that does not open with the password typed is never
    // dropped by Find vault…; a Find vault… broken off after its working
    // copy moved is finished at the next start (OR-15).
    void find_vault_never_drops_a_working_copy()
    {
        WebDavTestServer server;
        QTemporaryDir folder;
        QString workingCopy;
        const QString candidate = folder.filePath(QStringLiteral("Home here.chronovault"));
        {
            auto controller = device();
            QVERIFY(madeWithItem(*controller, folder.filePath(QStringLiteral("Primary.chronovault"))));
            QVERIFY(connected(*controller, server));
            controller->createWebDavVault(QStringLiteral("Home"), QStringLiteral("pass"), QStringLiteral("pass"));
            QTRY_VERIFY_WITH_TIMEOUT(controller->state() == State::Unlocked && controller->onWebDav(), 10000);
            workingCopy = controller->vaultPath();
            QVERIFY(syncedNow(*controller));
            controller->lock();
            QTRY_VERIFY_WITH_TIMEOUT(controller->isIdle(), 10000);
            QCOMPARE(saveVaultData(candidate, server.fileData(vaultName)), SaveStatus::Saved);
            QFile damaged(workingCopy);
            QVERIFY(damaged.open(QIODevice::WriteOnly));
            damaged.write("not a vault any more");
            damaged.close();
            QSignalSpy done(controller.get(), &VaultController::findDone);
            controller->findVault(workingCopy, QUrl::fromLocalFile(candidate), QStringLiteral("pass"));
            const auto [ok, problem, now] = foundAnswer(done);
            QVERIFY(!ok);
            QVERIFY2(problem.contains(QStringLiteral("Nothing was changed")), qPrintable(problem));
            QVERIFY(QFileInfo::exists(workingCopy));
            QVERIFY(controller->vaults().contains(workingCopy));
        }
        // Broken off after the working copy moved, its new place written.
        const QString to = QFileInfo(workingCopy).absolutePath() + QStringLiteral("/Moved.chronovault");
        auto place = cloudPlaceOf(workingCopy);
        QVERIFY(place);
        place->fileName = QStringLiteral("Moved.chronovault");
        rememberCloudPlace(to, *place);
        QVERIFY(QFile::rename(workingCopy, to));
        VaultsFile().setValue(QStringLiteral("vaults/relinking"), QStringList{workingCopy, to});
        auto controller = device();
        QCOMPARE(controller->vaults().constLast(), to);
        QCOMPARE(cloudPlaceOf(to)->fileName, QStringLiteral("Moved.chronovault"));
        QVERIFY(!cloudPlaceOf(workingCopy));
        QVERIFY(!VaultsFile().contains(QStringLiteral("vaults/relinking")));
    }

    // A working copy from before 1.1.136 goes into a folder of its own, under
    // the vault's own name, once; a move broken off is finished (OR-15.4).
    void old_working_copies_get_a_folder_of_their_own()
    {
        WebDavTestServer server;
        QTemporaryDir folder;
        QString workingCopy;
        {
            auto controller = device();
            QVERIFY(madeWithItem(*controller, folder.filePath(QStringLiteral("Primary.chronovault"))));
            QVERIFY(connected(*controller, server));
            controller->createWebDavVault(QStringLiteral("Home"), QStringLiteral("pass"), QStringLiteral("pass"));
            QTRY_VERIFY_WITH_TIMEOUT(controller->state() == State::Unlocked && controller->onWebDav(), 10000);
            workingCopy = controller->vaultPath();
            QVERIFY(syncedNow(*controller));
            controller->lock();
            QTRY_VERIFY_WITH_TIMEOUT(controller->isIdle(), 10000);
        }
        // As 1.1.135 kept it: in the storage's folder, with a number.
        const QString flat = webDavDataFolder() + QStringLiteral("/Home 2.chronovault");
        const auto moveRecord = [](const QString& from, const QString& to) {
            QVERIFY(QFile::rename(from, to));
            QStringList list = VaultsFile().value(QStringLiteral("vaults/list")).toStringList();
            list.replace(list.indexOf(from), to);
            VaultsFile().setValue(QStringLiteral("vaults/list"), list);
            const auto place = cloudPlaceOf(from);
            QVERIFY(place);
            rememberCloudPlace(to, *place);
            forgetCloudPlace(from);
        };
        moveRecord(workingCopy, flat);
        QDir().rmdir(QFileInfo(workingCopy).absolutePath());
        {
            auto controller = device();
            const QString now = controller->vaults().constLast();
            QCOMPARE(QFileInfo(now).fileName(), vaultName);
            QVERIFY(QFileInfo(now).absolutePath() != QDir(webDavDataFolder()).absolutePath());
            QVERIFY(QFileInfo::exists(now));
            QVERIFY(!QFileInfo::exists(flat));
            QVERIFY(cloudPlaceOf(now));
            QVERIFY(!cloudPlaceOf(flat));
            QVERIFY(titlesIn(now).isEmpty());
            workingCopy = now;
        }
        // Broken off after the file moved, before the list followed.
        moveRecord(workingCopy, flat);
        const QString target = QFileInfo(workingCopy).absolutePath() + QStringLiteral("/Home.chronovault");
        QVERIFY(QFile::rename(flat, target));
        VaultsFile().setValue(QStringLiteral("vaults/relinking"), QStringList{flat, target});
        {
            auto controller = device();
            QCOMPARE(controller->vaults().constLast(), target);
            QVERIFY(cloudPlaceOf(target));
            QVERIFY(!VaultsFile().contains(QStringLiteral("vaults/relinking")));
        }
    }
};

QTEST_MAIN(TestFindVault)
#include "test_find_vault.moc"
