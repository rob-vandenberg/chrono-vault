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

#include "cloud_sync.h"
#include "item_order.h"
#include "settings_files.h"
#include "vault_contents.h"
#include "vault_controller.h"
#include "vault_file.h"
#include "vault_merge.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QPointer>
#include <QTemporaryDir>
#include <QUuid>
#include <QtConcurrent/QtConcurrentRun>

// --- Version ------------------------------------------------------------
// vault_controller_relink.cpp 2.0.155

// --- Version history ----------------------------------------------------
// v2.0.155: A clearer sentence when the vault that was found can't be written
// v1.1.142: A vault on a server in the list once per account and address; the doubles removed at start (D-088)
// v1.1.138: A vault whose code is not known is found by its password and given a code; Retry asks the server (D-086)
// v1.1.137: The vaults' order (D-087)
// v1.1.136: Not found, Find vault…, Rename of the file, Move synced first, a folder per working copy (D-086)

namespace chrono_vault {
namespace {

const QString vaultSuffix = QStringLiteral(".chronovault");
const QString codesKey = QStringLiteral("vaults/codes");
const QString relinkingKey = QStringLiteral("vaults/relinking");
const QString removingDoublesKey = QStringLiteral("vaults/removingDoubles");
const QString goneKey = QStringLiteral("gone");

// What a vault found elsewhere holds, read with its password and keyfile.
struct Opened
{
    OpenStatus status = OpenStatus::CannotRead;
    bool readable = false;
    VaultContents contents;
    VaultKey key;
};

Opened openWithPassword(const QString& file, const QByteArray& password, const QByteArray& fingerprint)
{
    Opened opened;
    OpenResult result = openVaultFile(file, password, fingerprint);
    opened.status = result.status;
    if (result.status == OpenStatus::Opened) {
        ContentsResult read = contentsFromJson(result.contents);
        opened.readable = read.status == ContentsStatus::Read;
        opened.contents = std::move(read.contents);
        opened.key = result.key;
    }
    crypto::wipe(result.contents);
    return opened;
}

QString nameWithoutSuffix(const QString& fileName)
{
    return fileName.endsWith(vaultSuffix, Qt::CaseInsensitive) ? fileName.left(fileName.size() - vaultSuffix.size())
                                                                : fileName;
}

} // namespace

// --- Where a vault is, kept in step ----------------------------------------

void VaultController::relinkVault(const QString& from, const QString& to, bool withCloudPlace)
{
    // The list names the new place first: whatever happens after, the vault
    // is found there (OR-15).
    const qsizetype index = vaultList.indexOf(from);
    if (index >= 0) {
        vaultList[index] = to;
    } else if (!vaultList.contains(to)) {
        vaultList.append(to);
    }
    VaultsFile settings;
    settings.setValue(QStringLiteral("vaults/list"), vaultList);
    if (settings.value(QStringLiteral("vaults/primary")).toString() == from) {
        settings.setValue(QStringLiteral("vaults/primary"), to);
    }
    if (withCloudPlace) {
        if (const auto place = cloudPlaceOf(from)) {
            rememberCloudPlace(to, *place);
            forgetCloudPlace(from);
        }
    }
    foundList.removeAll(from);
    if (!foundList.contains(to) && !isGone(to)) {
        foundList.append(to);
    }
    carryVaultSettings(from, to);
    if (returnTo == from) {
        returnTo = to;
        emit returnChanged();
    }
    if (lastUsed == from) {
        lastUsed = to;
        settings.setValue(QStringLiteral("vault/lastPath"), to);
    }
    if (missingLast == from) {
        missingLast.clear();
    }
    if (path == from) {
        setPath(to);
    }
    ++vaultNamesCount; // every name shown follows (D-084)
    emit vaultNamesChanged();
    emit vaultsChanged();
    emit vaultsFoundChanged();
}

void VaultController::moveWorkingCopiesIntoFolders()
{
    // Once, from 1.1.136: each working copy in a folder of its own, under the
    // vault's own name, so it never needs a number (D-086). A move broken off
    // last time is finished first (OR-15.4).
    VaultsFile settings;
    const QStringList pending = settings.value(relinkingKey).toStringList();
    if (pending.size() == 2) {
        const QString& from = pending[0];
        const QString& to = pending[1];
        if (vaultList.contains(from) && QFileInfo::exists(to) && !QFileInfo::exists(from)) {
            // Moved already: the list follows. A Find vault… had its new
            // place written first; a move into a folder takes the old one.
            const bool ownPlace = cloudPlaceOf(to).has_value();
            relinkVault(from, to, !ownPlace);
            if (ownPlace) {
                forgetCloudPlace(from);
            }
        } else if (QFileInfo::exists(from) && !QFileInfo::exists(to)) {
            forgetCloudPlace(to); // broken off before the move: as it was
            QDir().rmdir(QFileInfo(to).absolutePath());
        }
    }
    settings.remove(relinkingKey);
    for (const QString& one : QStringList(vaultList)) {
        const auto place = cloudPlaceOf(one);
        if (!place || QFileInfo(one).absolutePath() != QDir(cloudDataFolder(place->kind)).absolutePath() ||
            !QFileInfo::exists(one)) {
            continue;
        }
        QString name = nameWithoutSuffix(place->fileName);
        if (name.isEmpty()) {
            name = QFileInfo(one).completeBaseName();
        }
        const QString to = newWorkingCopyPath(place->kind, name);
        settings.setValue(relinkingKey, QStringList{one, to});
        settings.sync();
        if (!QFile::rename(one, to)) {
            QDir().rmdir(QFileInfo(to).absolutePath());
            settings.remove(relinkingKey);
            continue;
        }
        relinkVault(one, to, true);
        settings.remove(relinkingKey);
        settings.sync();
    }
}

bool VaultController::cloudVaultListed(const CloudPlace& place) const
{
    const QString identity = cloudPlaceIdentity(place);
    return std::any_of(vaultList.cbegin(), vaultList.cend(), [&identity](const QString& one) {
        const auto listed = cloudPlaceOf(one);
        return listed && cloudPlaceIdentity(*listed) == identity;
    });
}

void VaultController::removeDoubleVaults()
{
    // A card removed last time but broken off before its files went: they go
    // now. One still in the list was never removed, and is looked at again.
    VaultsFile settings;
    for (const QString& pending : settings.value(removingDoublesKey).toStringList()) {
        const QStringList files = pending.split(QLatin1Char('\n'));
        if (files.size() == 2 && !vaultList.contains(files[0])) {
            removeWorkingCopy(files[0]);
            QFile::remove(files[1]);
        }
    }
    settings.remove(removingDoublesKey);

    // The same vault reached the same way twice, made by 1.1.141 and older
    // (the owner, D-088): the primary stays, else the one highest in the
    // list. A double goes only when everything in it is on the server: one
    // with a change not sent yet stays until it has synced (OR-15).
    const QString primary = primaryVault();
    QHash<QString, QString> kept; // identity -> the card that stays
    for (const QString& one : vaultList) {
        if (const auto place = cloudPlaceOf(one)) {
            const QString identity = cloudPlaceIdentity(*place);
            if (!kept.contains(identity) || one == primary) {
                kept.insert(identity, one);
            }
        }
    }
    QStringList doubles;
    QStringList pending;
    QStringList secretNames;
    QHash<QString, QString> keptFor; // a double -> the card that stays
    for (const QString& one : vaultList) {
        const auto place = cloudPlaceOf(one);
        if (!place) {
            continue;
        }
        const QString stays = kept.value(cloudPlaceIdentity(*place));
        if (stays == one || one == primary || vaultFileStamp(one) != place->syncedStamp) {
            continue;
        }
        doubles.append(one);
        keptFor.insert(one, stays);
        pending.append(one + QLatin1Char('\n') + cloudBasePath(*place));
        secretNames.append(place->secretName());
    }
    if (doubles.isEmpty()) {
        return;
    }
    // Written first, so a start broken off midway finishes it (OR-15.4).
    settings.setValue(removingDoublesKey, pending);
    settings.sync();
    for (const QString& one : doubles) {
        forgetCloudPlace(one);
        carryVaultSettings(one, QString());
        forgetOrderOf(one);
        vaultList.removeAll(one);
        if (lastUsed == one) {
            // The vault used last is still the same vault.
            lastUsed = keptFor.value(one);
            settings.setValue(QStringLiteral("vault/lastPath"), lastUsed);
        }
    }
    settings.setValue(QStringLiteral("vaults/list"), vaultList);
    settings.sync();
    for (const QString& files : pending) {
        const QStringList both = files.split(QLatin1Char('\n'));
        removeWorkingCopy(both[0]);
        QFile::remove(both[1]);
    }
    settings.remove(removingDoublesKey);
    // The server's passwords of the doubles go once the program runs, from
    // the store it has then, never on the window's thread (OR-5).
    QMetaObject::invokeMethod(
        this,
        [this, secretNames]() {
            if (const std::shared_ptr<SecretStore> store = secrets) {
                (void)QtConcurrent::run([store, secretNames]() {
                    for (const QString& name : secretNames) {
                        (void)store->remove(name);
                    }
                });
            }
        },
        Qt::QueuedConnection);
}

void VaultController::removeWorkingCopy(const QString& workingCopy)
{
    QFile::remove(workingCopy);
    // Its own folder goes with it once empty: only a folder of a working copy
    // in the program's data, never one of the person's.
    const QString folder = QFileInfo(workingCopy).absolutePath();
    const QString above = QFileInfo(folder).absolutePath();
    for (const QString& kind : {QStringLiteral("webdav"), QStringLiteral("googledrive")}) {
        if (above == QDir(cloudDataFolder(kind)).absolutePath()) {
            QDir().rmdir(folder);
            return;
        }
    }
}

// --- The order ---------------------------------------------------------------

void VaultController::moveVaultInList(int from, int to)
{
    if (from < 0 || to < 0 || from >= vaultList.size() || to >= vaultList.size() || from == to) {
        return;
    }
    VaultsFile settings;
    // With none made primary the first is the primary: it is written down
    // first, so a new order never changes it (D-030, D-087).
    if (settings.value(QStringLiteral("vaults/primary")).toString().isEmpty()) {
        settings.setValue(QStringLiteral("vaults/primary"), primaryVault());
    }
    vaultList.move(from, to);
    settings.setValue(QStringLiteral("vaults/list"), vaultList);
    emit vaultsChanged();
}

// --- Not found -------------------------------------------------------------

bool VaultController::isGone(const QString& vaultFile) const
{
    const auto place = cloudPlaceOf(vaultFile);
    return place && place->details.value(goneKey).toBool();
}

bool VaultController::isNotFound(const QString& vaultFile) const
{
    return vaultList.contains(vaultFile) && (isGone(vaultFile) || !QFileInfo::exists(vaultFile));
}

void VaultController::markGone(const QString& vaultFile)
{
    auto place = cloudPlaceOf(vaultFile);
    if (!place || place->details.value(goneKey).toBool()) {
        return;
    }
    // The server said the vault is no longer there: nothing goes up again
    // under its old name; the working copy stays, with every change (D-086).
    place->details.insert(goneKey, true);
    rememberCloudPlace(vaultFile, *place);
    foundList.removeAll(vaultFile);
    emit vaultsFoundChanged();
}

void VaultController::clearGone(const QString& vaultFile)
{
    auto place = cloudPlaceOf(vaultFile);
    if (!place || !place->details.contains(goneKey)) {
        return;
    }
    place->details.remove(goneKey);
    rememberCloudPlace(vaultFile, *place);
}

void VaultController::retryNotFound(const QString& vaultFile)
{
    if (!vaultList.contains(vaultFile)) {
        return;
    }
    const auto place = cloudPlaceOf(vaultFile);
    if (!place) {
        retryingVault = vaultFile;
        checkVaults();
        return;
    }
    // A vault on a server: the server is asked first; while it is still
    // gone, the same question comes again (the owner).
    QPointer<VaultController> self(this);
    const auto askAgain = [self, vaultFile]() {
        if (!self) {
            return;
        }
        if (vaultFile == self->path && self->currentState == State::Unlocked) {
            emit self->vaultGone(vaultFile);
        } else {
            emit self->vaultNotFound(vaultFile);
        }
    };
    withCloudSecret(*place, [self, vaultFile, place = *place, askAgain](std::optional<QString> secret) {
        if (!self) {
            return;
        }
        std::unique_ptr<CloudStorage> storage = secret ? makeCloudStorage(place, *secret) : nullptr;
        if (!storage) {
            askAgain();
            return;
        }
        CloudStorage* client = storage.release();
        client->setParent(self);
        client->tagOf(place.fileName, [self, client, vaultFile, askAgain](const CloudReply& answer) {
            client->deleteLater();
            if (!self) {
                return;
            }
            if (!answer.ok()) {
                askAgain();
                return;
            }
            self->clearGone(vaultFile);
            if (!self->foundList.contains(vaultFile)) {
                self->foundList.append(vaultFile);
                emit self->vaultsFoundChanged();
            }
            if (vaultFile == self->path && self->currentState == State::Unlocked) {
                self->syncTrouble.clear();
                self->startWebDav();
            } else {
                self->switchToVault(vaultFile);
            }
        });
    });
}

void VaultController::rememberVaultCode()
{
    if (path.isEmpty() || contents.vaultId.isNull()) {
        return;
    }
    VaultsFile settings;
    QVariantMap codes = settings.value(codesKey).toMap();
    const QString code = contents.vaultId.toString(QUuid::WithoutBraces);
    if (codes.value(path).toString() != code) {
        codes.insert(path, code);
        settings.setValue(codesKey, codes);
    }
}

// --- Synced first ----------------------------------------------------------

void VaultController::syncFirst(const QString& vaultFile, std::function<void(const QString&)> then)
{
    const auto place = cloudPlaceOf(vaultFile);
    if (!place) {
        then(QString());
        return;
    }
    if (isGone(vaultFile)) {
        then(tr("The vault is no longer on the server."));
        return;
    }
    if (askedFor != vaultFile || !proofKey.isValid()) {
        then(tr("Enter the vault's password first."));
        return;
    }
    VaultKey with = proofKey;
    with.key.detach();
    syncFirstWith(vaultFile, with, std::move(then));
    with.wipe();
}

void VaultController::syncFirstWith(const QString& vaultFile, const VaultKey& key, std::function<void(const QString&)> then)
{
    QPointer<VaultController> self(this);
    const auto place = cloudPlaceOf(vaultFile);
    if (!place) {
        then(QString());
        return;
    }
    VaultKey with = key;
    with.key.detach();
    withCloudSecret(*place, [self, vaultFile, place = *place, with, then](std::optional<QString> secret) mutable {
        if (!self) {
            with.wipe();
            return;
        }
        if (!secret) {
            with.wipe();
            then(tr("The server's password is not known on this device. Unlock the vault once so it is asked, then "
                    "try again."));
            return;
        }
        std::unique_ptr<CloudStorage> storage = makeCloudStorage(place, *secret);
        if (!storage) {
            with.wipe();
            then(tr("That storage is not in this version of Chrono Vault."));
            return;
        }
        auto* sync = new CloudSync(vaultFile, place, std::move(storage), with, &self->savePool, self);
        with.wipe();
        if (self->syncStepCheck) {
            sync->setStepCheckForTests(self->syncStepCheck);
        }
        const QString kind = place.kind;
        connect(sync, &CloudSync::finished, self,
                [self, sync, vaultFile, kind, then](SyncOutcome outcome, const QByteArray&, const QString&) {
                    sync->deleteLater();
                    if (outcome == SyncOutcome::Gone) {
                        self->markGone(vaultFile);
                    }
                    emit self->syncChanged();
                    then(outcome == SyncOutcome::Synced
                             ? QString()
                             : tr("The vault could not be synchronized first: %1. Nothing was changed.")
                                   .arg(syncOutcomeText(outcome, kind)));
                });
        sync->start();
    });
}

void VaultController::prepareMove(const QString& vaultFile)
{
    QPointer<VaultController> self(this);
    syncFirst(vaultFile, [self, vaultFile](const QString& problem) {
        if (!self) {
            return;
        }
        if (problem.isEmpty()) {
            emit self->moveReady(vaultFile);
        } else {
            emit self->moveDone(false, problem);
        }
    });
}

// --- Rename ----------------------------------------------------------------

void VaultController::renameVault(const QString& vaultFile, const QString& name)
{
    if (!vaultList.contains(vaultFile)) {
        return;
    }
    // The file itself, here or on the server, with its working copy (the
    // owner, D-084 as changed in 1.1.136).
    const QString clean = name.trimmed();
    if (const QString problem = webDavNameProblem(clean); !problem.isEmpty()) {
        emit moveDone(false, problem);
        return;
    }
    if (clean == fileNameOf(vaultFile)) {
        emit moveDone(true, QString());
        return;
    }
    QPointer<VaultController> self(this);
    syncFirst(vaultFile, [self, vaultFile, clean](const QString& problem) {
        if (!self) {
            return;
        }
        if (!problem.isEmpty()) {
            emit self->moveDone(false, problem);
            return;
        }
        const auto place = cloudPlaceOf(vaultFile);
        if (!place) {
            self->moveVaultTo(vaultFile,
                              QUrl::fromLocalFile(QFileInfo(vaultFile).absolutePath() + QLatin1Char('/') + clean +
                                                  vaultSuffix));
            return;
        }
        self->withCloudSecret(*place, [self, vaultFile, place = *place, clean](std::optional<QString> secret) {
            if (!self) {
                return;
            }
            if (!secret) {
                emit self->moveDone(false, tr("The server's password is not known on this device. Unlock the vault "
                                              "once so it is asked, then try again."));
                return;
            }
            self->moveVaultToCloud(vaultFile, place, *secret, {}, QString(), clean + vaultSuffix);
        });
    });
}

// --- Find vault… -----------------------------------------------------------

void VaultController::findVault(const QString& vaultFile, const QUrl& file, const QString& password)
{
    const QString candidate = file.isLocalFile() ? file.toLocalFile() : file.toString();
    if (!vaultList.contains(vaultFile)) {
        return;
    }
    if (vaultList.contains(candidate)) {
        emit findDone(false, tr("That vault is in your list already."), QString());
        return;
    }
    checkFound(vaultFile, candidate, QByteArray(), std::nullopt, QString(), password);
}

void VaultController::findWebDavVault(const QString& vaultFile, const QString& fileName, const QString& password)
{
    if (!connection || !connectedFiles.contains(fileName)) {
        emit findDone(false, tr("Connect to the WebDAV folder first."), QString());
        return;
    }
    WebDavPlace onServer;
    onServer.folder = connection->account().folder;
    onServer.user = connection->account().user;
    onServer.trustedCertificate = connection->account().trustedCertificate;
    CloudPlace target = onServer.toCloud();
    target.fileName = fileName;
    const QString secret = connection->account().password;
    WebDavClient* asking = connection.get();
    QPointer<VaultController> self(this);
    asking->get(fileName, {}, [self, asking, vaultFile, target, secret, password](const CloudReply& answer) {
        if (!self || self->connection.get() != asking) {
            return;
        }
        if (!answer.ok()) {
            emit self->findDone(false, cloudProblem(target.kind, answer), QString());
            return;
        }
        self->checkFound(vaultFile, QString(), answer.body, target, secret, password, answer.tag);
    });
}

void VaultController::findGoogleDriveVault(const QString& vaultFile, const QString& fileName, const QString& password)
{
    auto target = driveTarget();
    if (!target || !driveFiles.contains(fileName)) {
        emit findDone(false, tr("Sign in to Google Drive first."), QString());
        return;
    }
    target->fileName = fileName;
    const QString secret = googleToken;
    GoogleDriveStorage* asking = drive.get();
    QPointer<VaultController> self(this);
    asking->get(fileName, {}, [self, asking, vaultFile, target = *target, secret, password](const CloudReply& answer) {
        if (!self || self->drive.get() != asking) {
            return;
        }
        if (!answer.ok()) {
            emit self->findDone(false, cloudProblem(target.kind, answer), QString());
            return;
        }
        self->checkFound(vaultFile, QString(), answer.body, target, secret, password, answer.tag);
    });
}

void VaultController::checkFound(const QString& vaultFile, const QString& candidateFile, const QByteArray& candidateData,
                                  const std::optional<CloudPlace>& target, const QString& secret, const QString& password,
                                  const QByteArray& tag)
{
    const QString keyfileFile = keyfileOf(vaultFile);
    const QString known = VaultsFile().value(codesKey).toMap().value(vaultFile).toString();
    const auto oldPlace = cloudPlaceOf(vaultFile);
    const QString oldBase = oldPlace ? cloudBasePath(*oldPlace) : QString();
    QByteArray typed = password.toUtf8();
    QPointer<VaultController> self(this);
    // Keys are derived and vaults read off the window's thread (OR-5).
    (void)QtConcurrent::run(&unlockPool, [self, vaultFile, candidateFile, candidateData, target, secret, typed,
                                          keyfileFile, known, oldPlace, oldBase, tag]() mutable {
        std::optional<QByteArray> fingerprint = QByteArray();
        if (!keyfileFile.isEmpty()) {
            fingerprint = keyfileFingerprint(keyfileFile);
        }
        QString problem;
        Opened found;
        QTemporaryDir scratch;
        QString readFrom = candidateFile;
        if (!fingerprint) {
            problem = tr("The vault's keyfile could not be read.");
        } else if (readFrom.isEmpty()) {
            readFrom = scratch.filePath(QStringLiteral("found.chronovault"));
            if (!scratch.isValid() || saveVaultData(readFrom, candidateData) != SaveStatus::Saved) {
                problem = tr("This computer cannot keep the vault it found, or the disk is full.");
            }
        }
        if (problem.isEmpty()) {
            found = openWithPassword(readFrom, typed, *fingerprint);
            if (found.status != OpenStatus::Opened) {
                problem = openStatusText(found.status);
            } else if (!found.readable) {
                problem = tr("The vault opened, but what it holds is damaged. Nothing was changed.");
            }
        }
        // The code it had: kept on this computer, else in its working copy.
        QUuid had = QUuid::fromString(known);
        Opened mine;
        if (problem.isEmpty() && oldPlace && QFileInfo::exists(vaultFile)) {
            mine = openWithPassword(vaultFile, typed, *fingerprint);
            if (had.isNull() && mine.readable) {
                had = mine.contents.vaultId;
            }
        }
        crypto::wipe(typed);
        // Its code not known here (last opened before 1.1.135): the vault
        // found is taken by its password alone (the owner).
        if (problem.isEmpty() && !had.isNull() && found.contents.vaultId != had) {
            problem = tr("This is another vault. Nothing was changed.");
        }
        // A vault found here without a code gets one now (the owner); one on
        // a server gets it at its next sync (D-085).
        bool giveCode = problem.isEmpty() && !candidateFile.isEmpty() && found.contents.vaultId.isNull();
        if (giveCode) {
            found.contents.vaultId = QUuid::createUuid();
        }
        // A vault on a server found on this computer: what its working copy
        // holds that is not there yet is merged into it first (OR-15). A
        // working copy that does not open with this password is never
        // dropped: nothing changes.
        if (problem.isEmpty() && oldPlace && !target && QFileInfo::exists(vaultFile) && !mine.readable) {
            problem = tr("The changes kept on this computer do not open with that password, so they cannot go into "
                         "the vault found. Nothing was changed.");
        }
        if (problem.isEmpty() && oldPlace && !target && mine.readable) {
            OpenResult baseRead = openVaultFileWithKey(oldBase, mine.key);
            std::optional<VaultContents> base;
            if (baseRead.status == OpenStatus::Opened) {
                ContentsResult read = contentsFromJson(baseRead.contents);
                if (read.status == ContentsStatus::Read) {
                    base = std::move(read.contents);
                }
            }
            crypto::wipe(baseRead.contents);
            baseRead.key.wipe();
            const bool unsent = !base || contentsToJson(*base) != contentsToJson(mine.contents);
            if (unsent) {
                const MergeResult merged = mergeContents(base ? &*base : nullptr, mine.contents, found.contents,
                                                         QDateTime::currentDateTimeUtc(), thisDeviceId());
                QByteArray json = contentsToJson(merged.contents);
                if (saveVaultFile(candidateFile, json, found.key) != SaveStatus::Saved) {
                    problem = tr("The changes made here could not be written into the vault found. Nothing was "
                                 "changed.");
                }
                crypto::wipe(json);
                giveCode = false; // the merge carries it
            }
        }
        if (problem.isEmpty() && giveCode) {
            QByteArray json = contentsToJson(found.contents);
            if (saveVaultFile(candidateFile, json, found.key) != SaveStatus::Saved) {
                problem = tr("Chrono Vault can't write to the vault that was found, so it can't connect to it. "
                             "Nothing was changed.");
            }
            crypto::wipe(json);
        }
        mine.key.wipe();
        found.key.wipe();
        QMetaObject::invokeMethod(
            qApp,
            [self, vaultFile, candidateFile, candidateData, target, secret, problem, tag]() {
                if (!self) {
                    return;
                }
                if (!problem.isEmpty()) {
                    emit self->findDone(false, problem, QString());
                    return;
                }
                self->takeFound(vaultFile, candidateFile, candidateData, target, secret, tag);
            },
            Qt::QueuedConnection);
    });
}

void VaultController::takeFound(const QString& vaultFile, const QString& candidateFile, const QByteArray& candidateData,
                                const std::optional<CloudPlace>& target, const QString& secret, const QByteArray& tag)
{
    const auto oldPlace = cloudPlaceOf(vaultFile);
    if (!target) {
        // Found on this computer: the list points there; a working copy and
        // its base go, their changes merged into it already.
        relinkVault(vaultFile, candidateFile, false);
        if (oldPlace) {
            forgetCloudPlace(vaultFile);
            removeWorkingCopy(vaultFile);
            QFile::remove(cloudBasePath(*oldPlace));
        }
        emit findDone(true, QString(), candidateFile);
        return;
    }
    if (oldPlace && QFileInfo::exists(vaultFile)) {
        // Found on a server: the working copy stays with every change, and
        // syncs with the vault where it is now; its base stays its base.
        CloudPlace place = *target;
        place.id = oldPlace->id;
        place.tag.clear(); // read whole at the next sync and merged (D-054)
        place.syncedStamp = oldPlace->syncedStamp;
        place.lastSynced = oldPlace->lastSynced;
        const QString to = newWorkingCopyPath(place.kind, nameWithoutSuffix(place.fileName));
        // Broken off at any point, the next start finishes it (OR-15.4).
        VaultsFile settings;
        settings.setValue(relinkingKey, QStringList{vaultFile, to});
        settings.sync();
        rememberCloudPlace(to, place);
        if (!QFile::rename(vaultFile, to)) {
            forgetCloudPlace(to);
            settings.remove(relinkingKey);
            QDir().rmdir(QFileInfo(to).absolutePath());
            emit findDone(false, tr("This computer cannot move the vault's working copy. Nothing was changed."),
                          QString());
            return;
        }
        if (cloudBasePath(place) != cloudBasePath(*oldPlace)) {
            QDir().mkpath(QFileInfo(cloudBasePath(place)).absolutePath());
            QFile::rename(cloudBasePath(*oldPlace), cloudBasePath(place));
        }
        removeWorkingCopy(vaultFile); // its emptied folder
        forgetCloudPlace(vaultFile);
        keepCloudSecret(place, secret);
        relinkVault(vaultFile, to, false);
        settings.remove(relinkingKey);
        emit findDone(true, QString(), to);
        return;
    }
    // A vault from this computer, or one whose working copy is not here any
    // more, found on a server: a working copy here, as it is there.
    CloudPlace place = *target;
    place.id = newCloudId();
    place.tag = tag;
    place.syncedStamp = candidateData.left(52);
    place.lastSynced = QDateTime::currentDateTimeUtc();
    const QString to = newWorkingCopyPath(place.kind, nameWithoutSuffix(place.fileName));
    QPointer<VaultController> self(this);
    (void)QtConcurrent::run(&savePool, [self, vaultFile, candidateData, to, place, secret]() {
        const bool written = saveVaultData(to, candidateData) == SaveStatus::Saved &&
                             saveVaultData(cloudBasePath(place), candidateData) == SaveStatus::Saved;
        QMetaObject::invokeMethod(
            qApp,
            [self, vaultFile, to, place, secret, written]() {
                if (!self) {
                    return;
                }
                if (!written) {
                    self->removeWorkingCopy(to);
                    QFile::remove(cloudBasePath(place));
                    emit self->findDone(false, tr("This computer cannot write the vault's working copy, or the disk "
                                                  "is full. Nothing was changed."),
                                        QString());
                    return;
                }
                if (const auto before = cloudPlaceOf(vaultFile)) {
                    forgetCloudPlace(vaultFile);
                    QFile::remove(cloudBasePath(*before));
                }
                rememberCloudPlace(to, place);
                self->keepCloudSecret(place, secret);
                self->relinkVault(vaultFile, to, false);
                emit self->findDone(true, QString(), to);
            },
            Qt::QueuedConnection);
    });
}

} // namespace chrono_vault
