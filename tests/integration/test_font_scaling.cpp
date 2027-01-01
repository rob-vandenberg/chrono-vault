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

#include <functional>

#include "chrono_quick/program/c_program.h"

#include <QJSValue>
#include <QtQml/QQmlExtensionPlugin>

// --- Version ------------------------------------------------------------
// test_font_scaling.cpp 2.1.159

// --- Version history ----------------------------------------------------
// v2.1.159: Settings and Keyboard Shortcuts are 780 wide (library 0.0.29)
// v2.1.158: Generate goes below the password in a narrower window than before (D-094)
// v2.1.157: A longer name: the wider pane holds the old one (D-093)
// v2.0.156: Initial release

Q_IMPORT_QML_PLUGIN(ChronoVaultPlugin)

using chrono_quick::CProgram;

// Larger and smaller text (Settings > General > Font scaling): every text follows, what stands around it grows, and nothing leaves
// its window. At 0 the sizes are the ones Chrono Vault had before.
class TestFontScaling : public IntuitiveFixture
{
    Q_OBJECT

    static void scaleText(int points)
    {
        CProgram::instance()->setFontScaling(points);
        QTest::qWait(150); // what breaks to a next line does so after its layout
    }
    double heightOf(const char* name)
    {
        QQuickItem* one = part(name);
        return one ? one->height() : -1;
    }
    // Every text that shows: as wide as it needs, or broken to a next line, and inside its window.
    static void look(QQuickItem* item, double wide, QStringList& wrong)
    {
        if (!item->isVisible() || item->opacity() == 0) {
            return;
        }
        if (QByteArray(item->metaObject()->className()).startsWith("CText_") && !item->property("text").toString().isEmpty()) {
            const QRectF at = item->mapRectToScene(QRectF(0, 0, item->width(), item->height()));
            if (at.left() < -1 || at.right() > wide + 1) {
                wrong << QStringLiteral("%1 at %2..%3").arg(item->property("text").toString()).arg(at.left()).arg(at.right());
            }
            if (item->property("truncated").toBool()) {
                wrong << item->property("text").toString() + QStringLiteral(" is cut");
            }
        }
        for (QQuickItem* child : item->childItems()) {
            look(child, wide, wrong);
        }
    }
    static QString wrongIn(QQuickWindow* one)
    {
        QStringList wrong;
        look(one->contentItem(), one->width(), wrong);
        return wrong.join(QStringLiteral("; "));
    }
    static QString wrongIn(QQuickItem* one)
    {
        QStringList wrong;
        look(one, one->window()->width(), wrong);
        return wrong.join(QStringLiteral("; "));
    }

#ifdef CHRONO_VAULT_FONT_SIZES
    void nothingIsCut(int points)
    {
        const auto back = qScopeGuard([]() { scaleText(0); });
        QVariantMap login = controller->newLogin();
        login[QStringLiteral("title")] = QStringLiteral("Mail");
        QVariantList fields = login.value(QStringLiteral("fields")).toList();
        for (QVariant& one : fields) {
            QVariantMap field = one.toMap();
            const QString kind = field.value(QStringLiteral("kind")).toString();
            field[QStringLiteral("value")] = kind == QStringLiteral("totp") ? QStringLiteral("JBSWY3DPEHPK3PXP") : QStringLiteral("some words");
            one = field;
        }
        login[QStringLiteral("fields")] = fields;
        QVERIFY(controller->saveItem(login));
        QTRY_VERIFY(controller->isIdle());
        window->resize(960, 640);
        scaleText(points);
        QVERIFY2(wrongIn(window).isEmpty(), qPrintable(wrongIn(window)));
        // The names in the left column made anew, as after folding it out: they still fit.
        controller->setProperty("categoriesFolded", true);
        QTest::qWait(50);
        controller->setProperty("categoriesFolded", false);
        QTest::qWait(150);
        QVERIFY2(wrongIn(window).isEmpty(), qPrintable(wrongIn(window)));

        const QString id = login.value(QStringLiteral("id")).toString();
        for (int index = 0; index < 32; ++index) {
            if (idAt(index) == id) {
                list->setProperty("currentIndex", index);
                click(row(index));
            }
        }
        QTRY_VERIFY(part("fieldValue"));
        QTest::qWait(100);
        QVERIFY2(wrongIn(window).isEmpty(), qPrintable(wrongIn(window)));
        // A longer name goes on at a next line with larger text.
        login[QStringLiteral("title")] = QStringLiteral("My bank at the corner of the square");
        QVERIFY(controller->saveItem(login));
        QTRY_COMPARE(part("itemTitle")->property("text").toString(), QStringLiteral("My bank at the corner of the square"));
        QTest::qWait(100);
        QCOMPARE(wrongIn(part("itemTitle")).isEmpty(), points > 1 || points < 0);
        if (points > 1) {
            window->resize(760, 480); // the smallest window: the name can still be read
            QTest::qWait(150);
            QVERIFY(part("itemTitle")->width() > 150);
            QVERIFY2(wrongIn(part("itemTitle")).isEmpty(), qPrintable(wrongIn(part("itemTitle"))));
            window->resize(960, 640);
            QTest::qWait(100);
        }
        login[QStringLiteral("title")] = QStringLiteral("Mail");
        QVERIFY(controller->saveItem(login));
        QTRY_VERIFY(controller->isIdle());
        // Large text in this narrow column: the names stand above, so a one-time code stays on one line.
        QCOMPARE(part("fieldName")->mapToScene({}).x() == part("fieldValue")->mapToScene({}).x(), points > 1);
        for (QQuickItem* value : window->findChildren<QQuickItem*>(QStringLiteral("fieldValue"))) {
            QCOMPARE(value->property("lineCount").toInt(), 1);
        }

        QVERIFY(QMetaObject::invokeMethod(page, "newLogin"));
        QTRY_VERIFY(part("titleField"));
        QTest::qWait(150);
        QVERIFY2(wrongIn(window).isEmpty(), qPrintable(wrongIn(window)));
        QCOMPARE(part("fieldNameAbove") != nullptr, points > 1);
        QVERIFY(part("titleField")->width() > 150);
        // Beside each other where there is room.
        QCOMPARE(part("saveButton")->mapToScene({}).y(), part("cancelButton")->mapToScene({}).y());
        if (points > 1) {
            // In the smallest window too the password can be seen while it is typed.
            window->resize(760, 480);
            QTest::qWait(150);
            // The list gives way to the editor (D-094): only narrower than this has Generate no room beside the password.
            window->resize(620, 480);
            QTest::qWait(150);
            QTRY_VERIFY(part("generateBelow"));
            for (const char* name : {"addButton", "saveButton", "cancelButton"}) {
                QQuickItem* button = part(name);
                QVERIFY(button);
                QVERIFY2(button->width() >= button->implicitWidth() - 1, name);
                QVERIFY2(button->mapToScene({button->width(), 0}).x() <= window->width(), name);
            }
            int passwords = 0;
            const std::function<void(QQuickItem*)> measure = [&](QQuickItem* one) {
                if (one->isVisible() && QByteArray(one->metaObject()->className()).startsWith("PasswordField")) {
                    ++passwords;
                    QVERIFY2(one->width() >= 80, qPrintable(QString::number(one->width())));
                }
                for (QQuickItem* child : one->childItems()) {
                    measure(child);
                }
            };
            measure(window->contentItem());
            QCOMPARE(passwords, 1);
            window->resize(960, 640);
            QTest::qWait(100);
        }

        // The buttons that settle conflicts all stand inside their window.
        QQuickWindow* conflicts = dialog("syncConflictsWindow");
        if (points > 1) {
            // As small as it goes, and then the text becomes larger: its content scrolls inside it, never over its buttons.
            CProgram::instance()->setFontScaling(0);
            QVERIFY(QMetaObject::invokeMethod(conflicts, "open"));
            QVERIFY(comesUp(conflicts));
            QTest::qWait(100);
            conflicts->resize(conflicts->minimumWidth(), conflicts->minimumHeight());
            QTest::qWait(100);
            QVERIFY(!seen(conflicts->contentItem(), QStringLiteral("contentBar")));
            const QSize kept = conflicts->size();
            CProgram::instance()->setFontScaling(points);
            QTRY_VERIFY(seen(conflicts->contentItem(), QStringLiteral("contentBar")));
            QCOMPARE(conflicts->size(), kept);
            QVERIFY(QMetaObject::invokeMethod(conflicts, "close"));
            QTest::qWait(200);
            QVERIFY(QMetaObject::invokeMethod(conflicts, "open"));
            QVERIFY(comesUp(conflicts));
            QTest::qWait(200);
            QCOMPARE(conflicts->size(), kept);
            QTRY_VERIFY(seen(conflicts->contentItem(), QStringLiteral("contentBar")));
            if (const QString to = qEnvironmentVariable("FONT_PICTURE"); !to.isEmpty()) {
                conflicts->grabWindow().save(to + QString::number(points) + QStringLiteral(".png"));
            }
            QQuickItem* view = seen(conflicts->contentItem(), QStringLiteral("dialogContent"))->parentItem()->parentItem();
            QVERIFY(view->property("clip").toBool());
            QVERIFY(view->property("contentHeight").toReal() > view->height());
            QQuickItem* last = seen(conflicts->contentItem(), QStringLiteral("invertSelectionButton"));
            QVERIFY(last);
            QVERIFY(QMetaObject::invokeMethod(conflicts, "close"));
        }
        QVERIFY(QMetaObject::invokeMethod(conflicts, "open"));
        QVERIFY(comesUp(conflicts));
        conflicts->resize(800, 640);
        QTest::qWait(100);
        QVERIFY2(wrongIn(conflicts).isEmpty(), qPrintable(wrongIn(conflicts)));
        if (points <= 1) {
            // One row, whichever the UI scaling: rounding never sends the last button to a next one.
            for (const int scale : {90, 130, 100}) {
                chrono_quick::CProgram::instance()->setScale(scale);
                conflicts->resize(conflicts->minimumWidth() + 37, conflicts->height());
                QTest::qWait(100);
                const auto top = [conflicts](const char* name) {
                    return seen(conflicts->contentItem(), QString::fromLatin1(name))->mapToScene({}).y();
                };
                QCOMPARE(top("invertSelectionButton"), top("useLeftButton"));
            }
        }
        QVERIFY(QMetaObject::invokeMethod(conflicts, "close"));

        for (const char* show : {"showSecurity", "showCategories", "showTags"}) {
            QQuickWindow* settings = dialog("settingsWindow");
            QVERIFY(QMetaObject::invokeMethod(settings, show));
            QVERIFY(comesUp(settings));
            QTest::qWait(150);
            QVERIFY2(wrongIn(settings).isEmpty(), qPrintable(wrongIn(settings)));
        }
    }

private slots:
    // Is anything cut or outside its window? Short names: they name the vault, which shows in the sidebar.
#if CHRONO_VAULT_FONT_SIZES == 1
    void less_4() { nothingIsCut(-4); }
    void at_0() { nothingIsCut(0); }
#else
    void more_3() { nothingIsCut(3); }
    void more_8() { nothingIsCut(8); }
#endif
#else
private slots:
    void the_slider_works_at_once_and_is_kept_exported_and_reset()
    {
        QQuickWindow* settings = dialog("settingsWindow");
        QVERIFY(QMetaObject::invokeMethod(settings, "showWindow"));
        QVERIFY(comesUp(settings));
        const QSize before = settings->size();
        const double name = part("itemList")->property("height").toDouble();
        const double row3 = row(3)->height();
        scaleText(6);
        QVERIFY(row(3)->height() > row3 + 8);
        QVERIFY(part("itemList")->property("height").toDouble() < name); // the search field above it grew
        QCOMPARE(settings->size(), before); // a window that the person resizes keeps its size
        QVERIFY(settings->property("hasChanges").toBool());
        QVERIFY(QMetaObject::invokeMethod(settings, "accept"));
        QTRY_VERIFY(!settings->isVisible());
        QCOMPARE(SettingsFile().value(QStringLiteral("program/fontScaling")).toInt(), 6);

        QVariant all;
        QVERIFY(QMetaObject::invokeMethod(settings, "values", Q_RETURN_ARG(QVariant, all)));
        QVariantMap values = all.value<QJSValue>().toVariant().toMap();
        QCOMPARE(values.value(QStringLiteral("program/fontScaling")).toInt(), 6);
        values[QStringLiteral("program/fontScaling")] = -3;
        CProgram::instance()->use(values);
        QCOMPARE(CProgram::instance()->fontScaling(), -3);
        QTRY_VERIFY(row(3)->height() <= row3);
        CProgram::instance()->restoreDefaults();
        QCOMPARE(CProgram::instance()->fontScaling(), 0);
        QTRY_COMPARE(row(3)->height(), row3);
        CProgram::instance()->save();
    }

    // As it was before there was a font scaling.
    void at_0_the_sizes_are_the_old_ones()
    {
        controller->lock();
        QTRY_VERIFY(part("unlockVaultBox"));
        QCOMPARE(heightOf("unlockVaultBox"), 58);
        scaleText(8);
        QVERIFY(heightOf("unlockVaultBox") > 66);
        scaleText(-4);
        QCOMPARE(heightOf("unlockVaultBox"), 58);
        scaleText(0);
        QCOMPARE(heightOf("unlockVaultBox"), 58);
        QVERIFY(!part("startScroll")->property("interactive").toBool());
        // Too high for its window: the password field, which has the keyboard, comes into view whichever changes, text or window.
        const auto typedInView = [this]() {
            QQuickItem* typed = window->activeFocusItem();
            QQuickItem* scroll = part("startScroll");
            const double top = typed ? typed->mapToItem(scroll, QPointF(0, 0)).y() : -1;
            return top >= 0 && top + typed->height() <= scroll->height() + 1;
        };
        window->resize(760, 480);
        scaleText(8);
        QVERIFY(part("startScroll")->property("interactive").toBool());
        QTRY_VERIFY(typedInView());
        window->resize(760, 700);
        QTest::qWait(100);
        window->resize(760, 440);
        QTRY_VERIFY(typedInView());
        window->resize(960, 640);
        scaleText(0);
    }

    // A dialog of text grows with it, also while it is open.
    void a_dialog_grows_with_its_text()
    {
        QQuickWindow* one = dialog("deleteVaultWindow");
        QVERIFY(one);
        QVERIFY(QMetaObject::invokeMethod(one, "open"));
        QVERIFY(comesUp(one));
        QTest::qWait(300); // its texts break after the first layout
        const QSize before = one->size();
        scaleText(8);
        QTRY_VERIFY(one->width() > before.width() && one->height() > before.height());
        scaleText(0);
        QTRY_COMPARE(one->size(), before);
        QVERIFY(QMetaObject::invokeMethod(one, "reject"));
    }

    // An item that already shows: its names go above their values and back, and never stand over them.
    void an_open_item_follows_the_text()
    {
        window->resize(960, 640);
        QVariantMap login = controller->newLogin();
        login[QStringLiteral("title")] = QStringLiteral("Mail");
        QVariantList fields = login.value(QStringLiteral("fields")).toList();
        QVariantMap first = fields.constFirst().toMap();
        first[QStringLiteral("value")] = QStringLiteral("anna");
        fields[0] = first;
        login[QStringLiteral("fields")] = fields;
        QVERIFY(controller->saveItem(login));
        QTRY_VERIFY(controller->isIdle());
        for (int index = 0; index < controller->items()->rowCount(); ++index) {
            if (idAt(index) == login.value(QStringLiteral("id")).toString()) {
                list->setProperty("currentIndex", index);
                QTRY_VERIFY(row(index));
                click(row(index));
            }
        }
        QTRY_VERIFY(part("fieldValue"));
        const auto top = [this](const char* name) { return part(name)->mapToScene(QPointF(0, 0)).y(); };
        QTRY_VERIFY(qAbs(top("fieldName") - top("fieldValue")) < 2);
        const double before = top("fieldName");
        scaleText(8);
        QTRY_VERIFY(top("fieldName") + part("fieldName")->height() <= top("fieldValue") + 1);
        scaleText(0);
        QTRY_COMPARE(top("fieldName"), before);
        QVERIFY(qAbs(top("fieldName") - top("fieldValue")) < 2);
    }
    // How the bar looks at a width doesn't depend on how wide the window was before.
    void the_bar_is_the_same_from_both_sides()
    {
        CProgram::instance()->setLanguage(QStringLiteral("de"));
        scaleText(8);
        const auto back = qScopeGuard([]() { CProgram::instance()->setLanguage(QStringLiteral("en_US")); scaleText(0); });
        QTRY_COMPARE(part("generateButton")->property("text").toString(), QStringLiteral("Passwort erzeugen"));
        const auto look = [this](int from, int to) {
            window->resize(from, 640);
            QTest::qWait(60);
            window->resize(to, 640);
            QTest::qWait(60);
            return QList<int>{qRound(part("generateButton")->width()), qRound(part("newItemButton")->width())};
        };
        QSet<int> seenWidths;
        // Where the words just fit, and just don't; a pixel decides.
        window->resize(1400, 640);
        QTRY_VERIFY(part("generateButton")->width() > 100);
        const int fits = 1400 - qFloor(part("menuBar")->width() - part("menuBar")->implicitWidth());
        for (const int width : {fits - 100, fits - 2, fits - 1, fits, fits + 1, fits + 2, fits + 100}) {
            const QList<int> narrowed = look(1400, width), widened = look(760, width);
            QVERIFY2(narrowed == widened, qPrintable(QStringLiteral("at %1: %2 and %3").arg(width).arg(narrowed.first()).arg(widened.first())));
            seenWidths.insert(narrowed.first());
        }
        QCOMPARE(seenWidths.size(), 2); // with its words and without them
        window->resize(960, 640);
    }
#endif
#if defined(CHRONO_VAULT_FONT_SIZES) && CHRONO_VAULT_FONT_SIZES == 1
    // The menus keep their room in every language: the buttons beside them leave out their words first. A window that the person
    // resizes has one smallest size, whatever the size of the text.
    void the_menus_keep_their_room_and_the_windows_their_smallest_size()
    {
        window->resize(960, 640);
        CProgram::instance()->setLanguage(QStringLiteral("fr"));
        const auto back = qScopeGuard([]() { CProgram::instance()->setLanguage(QStringLiteral("en_US")); scaleText(0); });
        QTRY_COMPARE(part("generateButton")->property("text").toString(), QStringLiteral("Générer un mot de passe"));
        QTest::qWait(150); // the new words are laid out
        const double wide = part("generateButton")->width();
        const auto menusFit = [this]() { return part("menuBar")->width() >= part("menuBar")->implicitWidth() - 1; };
        QVERIFY(menusFit());
        scaleText(8);
        QTRY_VERIFY(menusFit());
        QVERIFY(part("generateButton")->width() < wide);
        for (const char* name : {"settingsWindow", "shortcutsWindow"}) {
            QQuickWindow* one = dialog(name);
            QVERIFY(QMetaObject::invokeMethod(one, "open"));
            QVERIFY(comesUp(one));
            QCOMPARE(one->minimumWidth(), 780);
            QCOMPARE(one->width(), 780);
            QVERIFY(QMetaObject::invokeMethod(one, "closeWithoutAsking"));
        }
        scaleText(0);
        QTRY_COMPARE(part("generateButton")->width(), wide);
    }

    // Too narrow while Settings is open: the buttons of the rows go below them, all together.
    void the_rows_of_a_list_break_together()
    {
        QQuickWindow* settings = dialog("settingsWindow");
        QVERIFY(QMetaObject::invokeMethod(settings, "showCategories"));
        QVERIFY(comesUp(settings));
        const auto top = [settings](const char* name) {
            QQuickItem* one = seen(settings->contentItem(), QString::fromLatin1(name));
            return one ? one->mapToScene(QPointF(0, one->height() / 2)).y() : -1;
        };
        QVERIFY(qAbs(top("categoryShown_login") - top("categoryEdit_login")) < 3);
        // A long name makes every row need more than there is.
        const QString id = controller->saveCategory(QString(), QStringLiteral("Papers of the house and the garden"));
        scaleText(8);
        QTRY_VERIFY(top("categoryEdit_login") > top("categoryShown_login") + 20);
        QVERIFY(top("categoryEdit_note") > top("categoryShown_note") + 20);
        QVERIFY2(wrongIn(settings).isEmpty(), qPrintable(wrongIn(settings)));
        scaleText(0);
        QTRY_VERIFY(qAbs(top("categoryShown_login") - top("categoryEdit_login")) < 3);
        QVERIFY(controller->deleteCategory(id));
    }
#endif
};

QTEST_MAIN(TestFontScaling)
#include "test_font_scaling.moc"
