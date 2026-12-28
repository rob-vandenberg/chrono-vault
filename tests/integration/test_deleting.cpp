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
// test_deleting.cpp 1.2.149

// --- Version history ----------------------------------------------------
// v1.2.149: The copy button next to the three dots (D-039)
// v1.2.148: Initial release: Delete Permanently past the Trash, Empty Trash… in the sidebar, a field's copy button (D-089, D-039)

Q_IMPORT_QML_PLUGIN(ChronoVaultPlugin)

// Deleting for good, always after a question (D-089), and the copy button of every field (D-039).
class TestDeleting : public IntuitiveFixture
{
    Q_OBJECT

private slots:
    void shift_delete_deletes_the_selected_items_for_good_after_a_question()
    {
        const auto there = [this](const QString& id) { return controller->item(id).contains(QStringLiteral("id")); };
        QQuickWindow* lasting = dialog("foreverQuestion");
        click(row(1));
        click(row(3), Qt::ControlModifier);
        QTRY_COMPARE(chosen().size(), 2);
        const QStringList two = chosen();
        // Enter is No: nothing happens.
        key(Qt::Key_Delete, Qt::ShiftModifier);
        QVERIFY(comesUp(lasting));
        QTest::keyClick(lasting, Qt::Key_Return);
        QTRY_VERIFY(!lasting->isVisible());
        QVERIFY(there(two.at(0)) && there(two.at(1)));
        QCOMPARE(controller->trashedItems().size(), 0);
        // Yes: both gone, never in the Trash; the others stay.
        window->requestActivate();
        QTRY_COMPARE(QGuiApplication::focusWindow(), window);
        key(Qt::Key_Delete, Qt::ShiftModifier);
        QVERIFY(comesUp(lasting));
        QTest::keyClick(lasting, Qt::Key_Y);
        QTRY_VERIFY(!there(two.at(0)) && !there(two.at(1)));
        QCOMPARE(controller->trashedItems().size(), 0);
        QCOMPARE(controller->items()->rowCount(), 29);
        QTRY_VERIFY_WITH_TIMEOUT(controller->isIdle(), 10000);
        // While typing it is the text field's own key.
        click(part("searchField"));
        key(Qt::Key_Delete, Qt::ShiftModifier);
        QVERIFY(!lasting->isVisible());
        // What was asked about the Trash never takes an item restored meanwhile.
        const QString restored = idAt(0);
        QVERIFY(QMetaObject::invokeMethod(lasting, "ask", Q_ARG(QVariant, QStringList{restored}), Q_ARG(QVariant, QString()),
                                          Q_ARG(QVariant, false)));
        QVERIFY(QMetaObject::invokeMethod(lasting, "accept"));
        QTRY_VERIFY(!lasting->isVisible());
        QVERIFY(there(restored));
        // The same by the Delete key in the Trash.
        controller->placeItems({restored}, QStringLiteral("trashed"), true);
        controller->setFilter(QStringLiteral("trash"));
        window->requestActivate();
        QTRY_COMPARE(QGuiApplication::focusWindow(), window);
        QTRY_COMPARE(controller->items()->rowCount(), 1);
        QTRY_VERIFY(row(0));
        click(row(0));
        key(Qt::Key_Delete);
        QVERIFY(comesUp(lasting));
        controller->placeItems({restored}, QStringLiteral("trashed"), false);
        QVERIFY(QMetaObject::invokeMethod(lasting, "accept"));
        QTRY_VERIFY(!lasting->isVisible());
        QVERIFY(there(restored));
        QTRY_VERIFY_WITH_TIMEOUT(controller->isIdle(), 10000);
    }

    void the_trash_is_emptied_from_the_sidebar()
    {
        QObject* menu = window->findChild<QObject*>(QStringLiteral("trashMenu"));
        QObject* entry = window->findChild<QObject*>(QStringLiteral("emptyTrashAction"));
        QVERIFY(menu && entry);
        controller->setCategoriesFolded(true); // Trash inside the small test window
        const auto reachable = [this]() {
            QQuickItem* one = part("trashEntry");
            return one && one->mapToScene(QPointF(0, one->height())).y() < window->height();
        };
        QTRY_VERIFY(reachable());
        click(part("trashEntry"), {}, Qt::RightButton);
        QTRY_VERIFY(menu->property("opened").toBool());
        QVERIFY(!entry->property("enabled").toBool()); // nothing in it
        QMetaObject::invokeMethod(menu, "close");
        QTRY_VERIFY(!menu->property("visible").toBool());
        controller->placeItems({idAt(0), idAt(1)}, QStringLiteral("trashed"), true);
        click(part("trashEntry"), {}, Qt::RightButton);
        QTRY_VERIFY(menu->property("opened").toBool());
        QCOMPARE(controller->filter(), QString()); // the list shown stays
        QVERIFY(entry->property("enabled").toBool());
        QMetaObject::invokeMethod(entry, "trigger");
        QMetaObject::invokeMethod(menu, "close");
        QQuickWindow* lasting = dialog("foreverQuestion");
        QVERIFY(comesUp(lasting));
        QCOMPARE(controller->trashedItems().size(), 2);
        QTest::keyClick(lasting, Qt::Key_Y);
        QTRY_COMPARE(controller->trashedItems().size(), 0);
        QCOMPARE(controller->items()->rowCount(), 29);
        QTRY_VERIFY_WITH_TIMEOUT(controller->isIdle(), 10000);
    }

    void every_field_has_a_copy_button_under_the_mouse()
    {
        const QString secret = QStringLiteral("a very long secret value ").repeated(8);
        QVariantMap item = controller->newLogin();
        item.insert(QStringLiteral("title"), QStringLiteral("AAA"));
        item.insert(QStringLiteral("note"), QStringLiteral("the note"));
        item.insert(QStringLiteral("fields"),
                    QVariantList{QVariantMap{{"role", "username"}, {"label", "User"}, {"kind", "username"}, {"value", "rob"}},
                                 QVariantMap{{"role", "password"}, {"label", "Password"}, {"kind", "password"},
                                             {"value", secret}, {"sensitive", true}}});
        QVERIFY(controller->saveItem(item));
        QTRY_COMPARE(controller->items()->rowCount(), 32);
        click(row(0));
        QList<QQuickItem*> values;
        const std::function<void(QQuickItem*)> walk = [&](QQuickItem* one) {
            if (one->objectName() == QLatin1String("fieldValue") && one->isVisible()) {
                values.append(one);
            }
            for (QQuickItem* child : one->childItems()) {
                walk(child);
            }
        };
        QTRY_VERIFY((values.clear(), walk(window->contentItem()), values.size() == 3));
        controller->setSidebarCollapsed(true); // the rows' right end inside the small test window
        QTRY_VERIFY(values.at(0)->parentItem()->mapToScene(QPointF(values.at(0)->parentItem()->width(), 0)).x() < window->width());
        QTest::mouseMove(window, QPoint(1, 1));
        QTRY_VERIFY(!part("copyButton"));
        const QStringList wanted{QStringLiteral("rob"), secret, QStringLiteral("the note")};
        for (int at = 0; at < 3; ++at) {
            QQuickItem* value = values.at(at);
            QTest::mouseMove(window, value->mapToScene(QPointF(10, value->height() / 2)).toPoint());
            QQuickItem* button = nullptr;
            QTRY_VERIFY((button = seen(value->parentItem(), QStringLiteral("copyButton"))) != nullptr);
            QVERIFY(value->x() + value->width() <= button->x()); // never over the value
            // Directly left of the three dots, no gap where a ring would be.
            QQuickItem* dots = seen(value->parentItem(), QStringLiteral("rowMenuButton"));
            QVERIFY(dots);
            QCOMPARE(qRound(dots->x() - (button->x() + button->width())), 6);
            // It stays when the mouse goes to it, and a click copies all of it.
            // (Without a screen Qt leaves the hover of buttons off.)
            button->setProperty("hoverEnabled", true);
            QTest::mouseMove(window, button->mapToScene(QPointF(button->width() / 2, button->height() / 2)).toPoint());
            QTRY_VERIFY(button->property("hovered").toBool());
            QVERIFY(button->isVisible());
            click(button);
            QTRY_COMPARE(QGuiApplication::clipboard()->text(), wanted.at(at));
        }
        // The password was copied without being shown.
        QCOMPARE(values.at(1)->property("text").toString(), QStringLiteral("••••••••"));
        QTest::mouseMove(window, QPoint(1, 1));
        QTRY_VERIFY(!part("copyButton"));
        QTRY_VERIFY_WITH_TIMEOUT(controller->isIdle(), 10000);
    }
};

QTEST_MAIN(TestDeleting)
#include "test_deleting.moc"
