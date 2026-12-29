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


#include "vault_controller.h"

#include "crypto.h"

#include <QDataStream>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QStandardPaths>

// --- Version ------------------------------------------------------------
// vault_controller_aside.cpp 2.0.154

// --- Version history ----------------------------------------------------
// v2.0.154: Initial release: an edit in the tray survives a logout on Wayland (D-092)

// An item being edited while the main window is hidden in the tray. On Wayland nothing tells a hidden program that the
// person logs out: Qt ends it the moment the compositor is gone. So the edit is set aside on the disk when the window
// goes, sealed with the vault's own key, and taken in at the next unlock, as a change kept through a lock (OR-15).
// The file goes as soon as the window is shown again, or the edit is saved in the vault.

namespace chrono_vault {

namespace {

constexpr quint32 asideFormat = 1;

struct Aside {
    QString path;
    QByteArray stamp;
    QByteArray sealed;
    QByteArray baseSealed;
};

QString asideFolder()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/chrono-vault/unsaved-edits");
}

QString asideFileFor(const QUuid& vaultId)
{
    return asideFolder() + QLatin1Char('/') + vaultId.toString(QUuid::WithoutBraces) + QStringLiteral(".edit");
}

std::optional<Aside> readAside(const QString& name)
{
    QFile file(name);
    if (!file.open(QIODevice::ReadOnly)) {
        return std::nullopt;
    }
    QDataStream in(&file);
    in.setVersion(QDataStream::Qt_6_0);
    quint32 format = 0;
    Aside aside;
    in >> format;
    if (format != asideFormat) {
        return std::nullopt;
    }
    in >> aside.path >> aside.stamp >> aside.sealed >> aside.baseSealed;
    return in.status() == QDataStream::Ok ? std::optional(aside) : std::nullopt;
}

} // namespace

void VaultController::setEditAside(const QVariantMap& map)
{
    if (currentState != State::Unlocked || contents.vaultId.isNull()) {
        return;
    }
    const VaultContents before = contents;
    const bool isPut = putItem(map, false);
    QByteArray json = isPut ? contentsToJson(contents) : QByteArray();
    contents = before;
    if (!isPut) {
        return;
    }
    Aside aside{path, stamps->get(path), crypto::seal(key.key, json, QByteArrayLiteral("unsaved")), {}};
    crypto::wipe(json);
    json = contentsToJson(base);
    aside.baseSealed = crypto::seal(key.key, json, QByteArrayLiteral("unsaved base"));
    crypto::wipe(json);
    const QString name = asideFileFor(contents.vaultId);
    if (aside.sealed.isEmpty() || !QDir().mkpath(asideFolder())) {
        return;
    }
    QSaveFile file(name);
    if (!file.open(QIODevice::WriteOnly)) {
        return;
    }
    file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    QDataStream out(&file);
    out.setVersion(QDataStream::Qt_6_0);
    out << asideFormat << aside.path << aside.stamp << aside.sealed << aside.baseSealed;
    if (file.commit()) {
        asideFile = name;
        asideItem = map.value(QStringLiteral("id")).toString();
    }
}

void VaultController::dropEditAside()
{
    // Stored in the vault meanwhile: the file stays until that is on the disk.
    if (!asideFile.isEmpty() && !asideItem.isEmpty()) {
        QFile::remove(asideFile);
        asideFile.clear();
        asideItem.clear();
    }
}

void VaultController::discardEditAside()
{
    if (!asideFile.isEmpty()) {
        QFile::remove(asideFile);
    }
    asideFile.clear();
    asideItem.clear();
}

void VaultController::takeEditAside()
{
    if (!unsavedSealed.isEmpty() || contents.vaultId.isNull()) {
        return; // what was kept through the lock is newer
    }
    const QString name = asideFileFor(contents.vaultId);
    const auto aside = readAside(name);
    // A copy of the vault beside it has the same code: the edit is of the one it was made in.
    if (!aside || (aside->path != path && QFileInfo::exists(aside->path))) {
        return;
    }
    if (!crypto::open(key.key, aside->sealed, QByteArrayLiteral("unsaved"))) {
        return;
    }
    unsavedSealed = aside->sealed;
    unsavedBaseSealed = aside->baseSealed;
    unsavedPath = path;
    // Without a stamp it would be written over what the vault holds now; so it is merged.
    unsavedStamp = aside->stamp.isEmpty() ? QByteArrayLiteral("unknown") : aside->stamp;
    asideFile = name;
    asideItem.clear();
}

void VaultController::removeEditsAsideOf(const QString& vaultFile)
{
    const QDir folder(asideFolder());
    for (const QString& name : folder.entryList({QStringLiteral("*.edit")}, QDir::Files)) {
        const auto aside = readAside(folder.filePath(name));
        if (aside && aside->path == vaultFile) {
            QFile::remove(folder.filePath(name));
        }
    }
}

} // namespace chrono_vault
