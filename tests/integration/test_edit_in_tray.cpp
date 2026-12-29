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


#include "intuitive_fixture.h"

#include <QDir>

// --- Version ------------------------------------------------------------
// test_edit_in_tray.cpp 2.0.154

// --- Version history ----------------------------------------------------
// v2.0.154: Initial release (D-092)

// An edit that is not saved while the window is in the tray survives an end of the program that nothing tells of, as a
// logout on Wayland.
class TestEditInTray : public IntuitiveFixture
{
    Q_OBJECT

private:
    static QDir editsFolder()
    {
        return QDir(QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/chrono-vault/unsaved-edits"));
    }
    static QStringList edits() { return editsFolder().entryList({QStringLiteral("*.edit")}, QDir::Files); }
    // Item 00 with another title typed, and the window closed to the tray.
    QString editAndHide()
    {
        controller->setTrayAvailable(true);
        controller->setKeepInTray(true);
        controller->setLockWhenClosed(false);
        const QString id = idAt(0);
        QMetaObject::invokeMethod(page, "showItem", Q_ARG(QVariant, QVariant(id)));
        QMetaObject::invokeMethod(page, "editChosen");
        QObject* title = window->findChild<QObject*>(QStringLiteral("titleField"));
        QTest::qWait(100);
        type(QStringLiteral("Zebra"));
        typed = title->property("text").toString();
        window->close();
        return id;
    }
    // The program gone without a word, and started again.
    void startAgain()
    {
        const QString file = controller->vaultPath();
        engine.reset();
        engine = std::make_unique<QQmlApplicationEngine>();
        connect(engine.get(), &QQmlEngine::warnings, this, [this](const QList<QQmlError>& some) { problems += some; });
        engine->loadFromModule("ChronoVault", "Main");
        window = qobject_cast<QQuickWindow*>(engine->rootObjects().constFirst());
        showMainWindow(window, false, false);
        controller = engine->singletonInstance<VaultController*>("ChronoVault", "VaultController");
        QTRY_COMPARE(controller->state(), State::Locked);
        QCOMPARE(controller->vaultPath(), file);
        QVERIFY(!controller->hasKeptChanges());
        controller->unlock(QStringLiteral("pass"));
        QTRY_COMPARE(controller->state(), State::Unlocked);
        QTRY_VERIFY(controller->isIdle());
        page = window->findChild<QObject*>(QStringLiteral("vaultPage"));
    }
    QString titleOf(const QString& id) const { return controller->item(id).value(QStringLiteral("title")).toString(); }
    QString typed;

private slots:
    void init()
    {
        QDir folderOfEdits = editsFolder();
        for (const QString& one : edits()) {
            folderOfEdits.remove(one);
        }
        IntuitiveFixture::init();
    }

    void the_edit_is_there_after_the_next_unlock()
    {
        const QString id = editAndHide();
        QVERIFY(typed.contains(QStringLiteral("Zebra")));
        QCOMPARE(edits().size(), 1);
        QFile file(editsFolder().filePath(edits().constFirst()));
        QVERIFY(file.open(QIODevice::ReadOnly));
        const QByteArray bytes = file.readAll();
        file.close(); // Windows deletes no file that is open
        QVERIFY(!bytes.contains("Zebra"));
        QVERIFY(!bytes.contains("Item 0"));
        QCOMPARE(titleOf(id), QStringLiteral("Item 00"));
        startAgain();
        QCOMPARE(titleOf(id), typed);
        QCOMPARE(controller->items()->rowCount(), 31);
        QCOMPARE(controller->conflictCount(), 0);
        QTRY_COMPARE(edits().size(), 0);
        startAgain();
        QCOMPARE(titleOf(id), typed);
    }

    void the_window_shown_again_takes_it_away()
    {
        const QString id = editAndHide();
        QCOMPARE(edits().size(), 1);
        QMetaObject::invokeMethod(window, "showAgain");
        QTRY_VERIFY(window->isVisible());
        QCOMPARE(edits().size(), 0);
        QCOMPARE(titleOf(id), QStringLiteral("Item 00"));
        QVariant isUnsaved;
        QMetaObject::invokeMethod(page, "hasUnsavedEdit", Q_RETURN_ARG(QVariant, isUnsaved));
        QVERIFY(isUnsaved.toBool()); // still being edited, as it was left
    }

    void a_change_made_elsewhere_meanwhile_stays_too()
    {
        const QString id = editAndHide();
        const QString file = controller->vaultPath();
        engine.reset();
        const OpenResult opened = openVaultFile(file, "pass");
        VaultContents contents = contentsFromJson(opened.contents).contents;
        Item other;
        other.id = QUuid::createUuid();
        other.title = QStringLiteral("From elsewhere");
        other.created = other.modified = QDateTime::currentDateTimeUtc();
        contents.items.append(other);
        QCOMPARE(saveVaultFile(file, contentsToJson(contents), opened.key), SaveStatus::Saved);
        engine = std::make_unique<QQmlApplicationEngine>();
        engine->loadFromModule("ChronoVault", "Main");
        window = qobject_cast<QQuickWindow*>(engine->rootObjects().constFirst());
        controller = engine->singletonInstance<VaultController*>("ChronoVault", "VaultController");
        QTRY_COMPARE(controller->state(), State::Locked);
        controller->unlock(QStringLiteral("pass"));
        QTRY_COMPARE(controller->state(), State::Unlocked);
        QTRY_VERIFY(controller->isIdle());
        QCOMPARE(titleOf(id), typed);
        QCOMPARE(titleOf(other.id.toString(QUuid::WithoutBraces)), other.title);
        QCOMPARE(controller->items()->rowCount(), 32);
        QCOMPARE(controller->conflictCount(), 0);
    }

    // X11 and Windows tell of the logout: the edit is saved, and the file may be left behind.
    void an_edit_that_was_saved_as_well_is_not_taken_twice()
    {
        const QString id = editAndHide();
        const QString file = editsFolder().filePath(edits().constFirst());
        QVERIFY(QFile::copy(file, file + QStringLiteral(".kept")));
        emit controller->sessionEnding();
        QTRY_VERIFY(controller->isIdle());
        QTRY_COMPARE(edits().size(), 0);
        QVERIFY(QFile::rename(file + QStringLiteral(".kept"), file));
        const QVariantMap before = controller->item(id);
        startAgain();
        QCOMPARE(titleOf(id), typed);
        QCOMPARE(controller->conflictCount(), 0);
        QCOMPARE(controller->item(id).value(QStringLiteral("fields")), before.value(QStringLiteral("fields")));
        QTRY_COMPARE(edits().size(), 0);
    }

    void a_lock_saves_it_and_leaves_no_file()
    {
        editAndHide();
        QCOMPARE(edits().size(), 1);
        controller->lock();
        QTRY_VERIFY(controller->isIdle());
        QTRY_COMPARE(edits().size(), 0);
    }

    // The save at the lock fails, and the person chooses Discard: it doesn't come back.
    void a_discarded_change_does_not_come_back()
    {
#ifdef Q_OS_WIN
        QSKIP("A folder can't be made read-only this way on Windows");
#endif
        editAndHide();
        const QString place = QFileInfo(controller->vaultPath()).path();
        QVERIFY(QFile::setPermissions(place, QFileDevice::ReadOwner | QFileDevice::ExeOwner));
        controller->lock();
        QTRY_VERIFY(controller->hasKeptChanges());
        QVERIFY(QFile::setPermissions(place, QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner));
        QCOMPARE(edits().size(), 1);
        controller->closeVault();
        QTRY_VERIFY(!controller->hasKeptChanges());
        QCOMPARE(edits().size(), 0);
    }
};

QTEST_MAIN(TestEditInTray)
#include "test_edit_in_tray.moc"
