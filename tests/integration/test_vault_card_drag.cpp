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

// --- Version ------------------------------------------------------------
// test_vault_card_drag.cpp 1.1.141

// --- Version history ----------------------------------------------------
// v1.1.141: Initial release: the vault cards' order by dragging, from the grip or anywhere on the card but its
//           three dots (the owner, D-087); moved from test_delete_vault_windows

Q_IMPORT_QML_PLUGIN(ChronoVaultPlugin)

// The vaults' order in Settings > Vaults, by dragging a card (D-087).
class TestVaultCardDrag : public IntuitiveFixture
{
    Q_OBJECT

    QQuickWindow* settings() const { return window->findChild<QQuickWindow*>(QStringLiteral("settingsWindow")); }
    QQuickItem* there(const QString& name) { return seen(settings()->contentItem(), name); }

private slots:
    // A vault dragged by its grip to another place in Settings > Vaults; Esc
    // during a drag puts it back (the owner, D-087).
    void a_vault_is_dragged_to_another_place()
    {
        const QString first = controller->vaultPath();
        const QString second = folder.filePath(QStringLiteral("Second.chronovault"));
        controller->createVault(QUrl::fromLocalFile(second), QStringLiteral("two"), QStringLiteral("two"), QUrl(), true);
        QTRY_VERIFY(controller->vaultPath() == second && controller->state() == State::Unlocked);
        QCOMPARE(controller->vaults(), (QStringList{first, second}));
        QMetaObject::invokeMethod(settings(), "showWindow");
        QTRY_VERIFY(settings()->isExposed());
        settings()->findChild<QObject*>(QStringLiteral("topics"))->setProperty("currentIndex", 2);
        const QString name = QFileInfo(first).completeBaseName();
        QTRY_VERIFY(there(QStringLiteral("vaultGrip_") + name) && there(QStringLiteral("vaultGrip_Second")));
        auto* view = qobject_cast<QQuickWindow*>(settings());
        QVERIFY(view);
        const auto drag = [&](QQuickItem* grip, QQuickItem* onto, bool escape) {
            const QPoint from = grip->mapToScene(QPointF(grip->width() / 2, grip->height() / 2)).toPoint();
            const QPoint to = onto->mapToScene(QPointF(onto->width() / 2, onto->height() / 2)).toPoint() + QPoint(0, 6);
            QTest::mousePress(view, Qt::LeftButton, {}, from);
            for (int step = 1; step <= 10; ++step) {
                QTest::mouseMove(view, from + (to - from) * step / 10);
                QTest::qWait(10);
            }
            if (escape) {
                QTest::keyClick(view, Qt::Key_Escape);
            }
            QTest::mouseRelease(view, Qt::LeftButton, {}, to);
        };
        // Esc during the drag: the order stays, and the window stays open.
        drag(there(QStringLiteral("vaultGrip_") + name), there(QStringLiteral("vaultGrip_Second")), true);
        QCOMPARE(controller->vaults(), (QStringList{first, second}));
        QVERIFY(view->isVisible());
        // Dropped on the second row's place: the first goes there.
        drag(there(QStringLiteral("vaultGrip_") + name), there(QStringLiteral("vaultGrip_Second")), false);
        QTRY_COMPARE(controller->vaults(), (QStringList{second, first}));
        QCOMPARE(controller->primaryVault(), first);
    }

    // The whole card can be dragged, not only its grip; the three dots keep
    // their menu and never start a drag (the owner, D-087).
    void a_vault_card_is_dragged_from_anywhere()
    {
        const QString first = controller->vaultPath();
        const QString second = folder.filePath(QStringLiteral("Card.chronovault"));
        controller->createVault(QUrl::fromLocalFile(second), QStringLiteral("two"), QStringLiteral("two"), QUrl(), true);
        QTRY_VERIFY(controller->vaultPath() == second && controller->state() == State::Unlocked);
        QTRY_VERIFY(controller->isIdle());
        QCOMPARE(controller->vaults(), (QStringList{first, second}));
        QMetaObject::invokeMethod(settings(), "showWindow");
        QTRY_VERIFY(settings()->isExposed());
        settings()->findChild<QObject*>(QStringLiteral("topics"))->setProperty("currentIndex", 2);
        const QString name = QFileInfo(first).completeBaseName();
        QTRY_VERIFY(there(QStringLiteral("vaultGrip_") + name) && there(QStringLiteral("vaultGrip_Card")));
        auto* view = qobject_cast<QQuickWindow*>(settings());
        QVERIFY(view);
        const auto centre = [](QQuickItem* item) {
            return item->mapToScene(QPointF(item->width() / 2, item->height() / 2)).toPoint();
        };
        const auto drag = [&](QPoint from, QPoint to) {
            QTest::mousePress(view, Qt::LeftButton, {}, from);
            for (int step = 1; step <= 10; ++step) {
                QTest::mouseMove(view, from + (to - from) * step / 10);
                QTest::qWait(10);
            }
            QTest::mouseRelease(view, Qt::LeftButton, {}, to);
        };
        // From the middle of the first card, well right of its grip, onto the second.
        const QPoint onCard = centre(there(QStringLiteral("vaultGrip_") + name)) + QPoint(200, 0);
        drag(onCard, centre(there(QStringLiteral("vaultGrip_Card"))) + QPoint(200, 6));
        QTRY_COMPARE(controller->vaults(), (QStringList{second, first}));
        // From the three dots: no drag, the order stays.
        QQuickItem* dots = there(QStringLiteral("vaultMenuButton_Card"));
        QVERIFY(dots);
        drag(centre(dots), centre(dots) + QPoint(0, 80));
        QTest::qWait(50);
        QCOMPARE(controller->vaults(), (QStringList{second, first}));
        // A click on the three dots still opens the menu.
        QObject* menu = dots->findChild<QObject*>(QStringLiteral("vaultMenu_Card"));
        QVERIFY(menu);
        if (menu->property("visible").toBool()) {
            QMetaObject::invokeMethod(menu, "close");
            QTRY_VERIFY(!menu->property("visible").toBool());
        }
        QTest::mouseClick(view, Qt::LeftButton, {}, centre(dots));
        QTRY_VERIFY(menu->property("visible").toBool());
        QMetaObject::invokeMethod(menu, "close");
        QTRY_VERIFY(!menu->property("visible").toBool());
        QCOMPARE(controller->vaults(), (QStringList{second, first}));
    }

};

QTEST_MAIN(TestVaultCardDrag)
#include "test_vault_card_drag.moc"
