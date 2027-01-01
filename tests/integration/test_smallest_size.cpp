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

#include "chrono_quick/program/c_program.h"

#include <QCursor>
#include <QDir>
#include <QFile>
#include <QScreen>
#include <QtQml/QQmlExtensionPlugin>

// --- Version ------------------------------------------------------------
// test_smallest_size.cpp 2.1.159

// --- Version history ----------------------------------------------------
// v2.1.159: Waits for the layout of the line above the list, whatever the computer does besides
// v2.1.158: Initial release

Q_IMPORT_QML_PLUGIN(ChronoVaultPlugin)

using chrono_quick::CProgram;

// The smallest size of the main window, and its splitters (D-094), on a screen of 1920 by 1040 with one of 1000 by 700 beside it.
class TestSmallestSize : public IntuitiveFixture
{
    Q_OBJECT

    static void scaleTo(int percent)
    {
        CProgram::instance()->setScale(percent);
        QTest::qWait(150);
    }
    // The program again, with what the settings hold now, and the vault open.
    void startAgain(int percent, const QSizeF& size, const QPoint& position)
    {
        const QString file = controller->vaultPath();
        engine.reset(); // which keeps its own place
        SettingsFile().setValue(QStringLiteral("windows/main-size"), size);
        SettingsFile().setValue(QStringLiteral("windows/main-position"), position);
        CProgram::instance()->setScale(percent);
        engine = std::make_unique<QQmlApplicationEngine>();
        connect(engine.get(), &QQmlEngine::warnings, this, [this](const QList<QQmlError>& some) { problems += some; });
        engine->loadFromModule("ChronoVault", "Main");
        window = qobject_cast<QQuickWindow*>(engine->rootObjects().constFirst());
        showMainWindow(window, false, false);
        controller = engine->singletonInstance<VaultController*>("ChronoVault", "VaultController");
        controller->chooseVault(QUrl::fromLocalFile(file));
        controller->unlock(QStringLiteral("pass"));
        QTRY_COMPARE(controller->state(), State::Unlocked);
        page = window->findChild<QObject*>(QStringLiteral("vaultPage"));
        list = window->findChild<QQuickItem*>(QStringLiteral("itemList"));
        window->requestActivate();
        QTRY_VERIFY(row(3));
        QTest::qWait(150);
    }
    void edit()
    {
        QVERIFY(QMetaObject::invokeMethod(page, "newLogin"));
        QTRY_VERIFY(part("saveButton"));
        QTest::qWait(100);
    }
    double widthOf(const char* name)
    {
        const QQuickItem* one = part(name);
        return one ? one->width() : -1;
    }
    double rightOf(const QQuickItem* one) const { return one->mapToScene(QPointF(one->width(), 0)).x(); }
    // Every field and button of the editor stands whole in its part of the window.
    QStringList outside()
    {
        QStringList wrong;
        const QQuickItem* editor = part("itemEditor");
        const double left = editor->mapToScene(QPointF(0, 0)).x();
        const double right = std::min<double>(rightOf(editor), window->width());
        QList<QQuickItem*> all = editor->childItems();
        while (!all.isEmpty()) {
            QQuickItem* one = all.takeFirst();
            if (!one->isVisible()) {
                continue;
            }
            const bool isControl = one->inherits("QQuickAbstractButton") || one->inherits("QQuickTextInput") || one->inherits("QQuickTextArea");
            if (isControl && (one->mapToScene(QPointF(0, 0)).x() < left - 1 || rightOf(one) > right + 1 || one->width() < 15 * CProgram::instance()->scale() / 100.0)) {
                wrong.append(QStringLiteral("%1 %2 ends at %3 of %4").arg(QString::fromLatin1(one->metaObject()->className()), one->property("text").toString()).arg(rightOf(one)).arg(right));
            }
            all += one->childItems();
        }
        return wrong;
    }
    void drag(int from, int to)
    {
        constexpr int y = 300;
        const auto moveTo = [&](int x) {
            QCursor::setPos(window->mapToGlobal(QPoint(x, y)));
            QTest::mouseMove(window, QPoint(x, y));
            QTest::qWait(30);
        };
        QCursor::setPos(window->mapToGlobal(QPoint(from, y)));
        QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, QPoint(from, y));
        moveTo((from + to) / 2);
        moveTo(to);
        QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, QPoint(to, y));
        QTest::qWait(60);
    }
    int listSplitter() { return qRound(rightOf(part("listColumn"))) + 1; }

private slots:
    void cleanup()
    {
        CProgram::instance()->setScale(100);
        CProgram::instance()->setFontScaling(0);
        CProgram::instance()->setLanguage(QStringLiteral("en_US"));
        IntuitiveFixture::cleanup();
    }

#if defined(CHRONO_VAULT_LANGUAGES)
    // What the editor needs, it has in every language.
    void every_language()
    {
        edit();
        const auto look = [this](const QString& what) {
            QTest::qWait(20);
            window->resize(window->minimumSize());
            QTest::qWait(40);
            QVERIFY2(outside().isEmpty(), qPrintable(what + outside().join(QStringLiteral("; "))));
            // Above the list, what it is sorted by stays inside the list too.
            for (int by = 0; by < 6; ++by) {
                controller->setProperty("sortBy", by);
                const QQuickItem* button = part("sortButton");
                const auto* words = button->property("contentItem").value<QQuickItem*>();
                // Once it is laid out, which takes longer on a busy computer
                QTRY_VERIFY2(rightOf(button) <= rightOf(part("listColumn")) && !words->property("truncated").toBool() && words->width() >= words->property("contentWidth").toDouble() - 1,
                         qPrintable(what + button->property("text").toString()));
            }
        };
        CProgram::instance()->setScale(130);
        for (const char* language : {"da", "en_GB", "es", "fr", "it", "nl", "nb", "pt_PT", "fi", "sv", "ja", "en_US", "de"}) {
            CProgram::instance()->setLanguage(QString::fromLatin1(language));
            look(QString::fromLatin1(language) + QStringLiteral(": "));
        }
        for (const int percent : {100, 90}) {
            CProgram::instance()->setScale(percent);
            look(QStringLiteral("de %1: ").arg(percent));
        }
        CProgram::instance()->setFontScaling(8);
        look(QStringLiteral("de 90, +8: "));
    }
#elif !defined(CHRONO_VAULT_SPLITTERS)
    // At another UI scaling a window that is too small grows; any other keeps its size (D-070), and larger text never makes it grow.
    void another_scaling()
    {
        QCOMPARE(window->size(), QSize(960, 640));
        QCOMPARE(window->minimumSize(), QSize(860, 400));
        edit();
        QCOMPARE(qRound(widthOf("vaultColumn")), 220);
        QCOMPARE(qRound(widthOf("listColumn")), 300);
        for (int points : {8, -4, 0}) {
            CProgram::instance()->setFontScaling(points);
            QTest::qWait(150);
            QCOMPARE(window->size(), QSize(960, 640));
            QCOMPARE(window->minimumSize(), QSize(860, 400));
        }
        scaleTo(130);
        const QSize least = window->minimumSize();
        QCOMPARE(least, QSize(1117, 520));
        QCOMPARE(window->size(), QSize(least.width(), 640));
        QCOMPARE(outside(), QStringList());
        QVERIFY(!part("sidewaysBar"));
        scaleTo(90);
        QCOMPARE(window->size(), QSize(least.width(), 640));
        window->resize(1500, 900);
        scaleTo(130);
        QCOMPARE(window->size(), QSize(1500, 900));
        scaleTo(200);
        QCOMPARE(window->size(), QSize(1716, 900));
        QCOMPARE(outside(), QStringList());
    }
    // What it grows by stays on the screen.
    void at_the_edge_of_the_screen()
    {
        window->setPosition(900, 300);
        QTest::qWait(50);
        scaleTo(130);
        QCOMPARE(window->width(), 1117);
        const QRect now = window->geometry();
        QVERIFY2(window->screen()->availableGeometry().contains(now), qPrintable(QStringLiteral("%1 %2").arg(now.x()).arg(now.y())));
    }
    // A maximized window is not touched; made normal again it is large enough.
    void a_maximized_window()
    {
        window->setPosition(900, 300);
        QTest::qWait(50);
        window->showMaximized();
        QTest::qWait(100);
        const QSize large = window->size();
        scaleTo(130);
        QCOMPARE(window->size(), large);
        window->showNormal();
        QTRY_VERIFY(window->width() >= 1117 && window->height() >= 520);
        QTRY_VERIFY(window->screen()->availableGeometry().contains(window->geometry()));
    }
    // Kept by an earlier version, or left at another UI scaling.
    void a_start_with_a_kept_size()
    {
        startAgain(130, QSizeF(700, 350), QPoint(1200, 100));
        QCOMPARE(window->size(), QSize(1117, 520));
        QVERIFY(window->screen()->availableGeometry().contains(window->geometry()));
        edit();
        QCOMPARE(outside(), QStringList());
    }
#else
    // On a screen that is smaller than the smallest size the part at the right scrolls sideways, and the splitters still move.
    void a_smaller_screen()
    {
        startAgain(150, QSizeF(900, 600), QPoint(1950, 20));
        const QScreen* small = QGuiApplication::screens().constLast();
        QCOMPARE(window->screen(), small);
        QCOMPARE(window->size(), QSize(1000 - window->frameMargins().left() - window->frameMargins().right(), 600));
        QVERIFY(small->availableGeometry().contains(window->geometry()));
        QCOMPARE(qRound(widthOf("vaultColumn")), 270);
        QCOMPARE(qRound(widthOf("listColumn")), 300);
        QVERIFY(rightOf(part("rightPart")) <= window->width() + 1);
        edit();
        QVERIFY(part("sidewaysBar"));
        QQuickItem* sideways = part("sideways");
        QCOMPARE(qRound(sideways->property("contentWidth").toDouble()), 654);
        // The keyboard brings what it reaches into view.
        QQuickItem* cancel = part("cancelButton");
        QVERIFY(rightOf(cancel) > window->width());
        cancel->forceActiveFocus();
        QTRY_VERIFY(rightOf(cancel) <= window->width());
        QVERIFY(cancel->mapToScene(QPointF(0, 0)).x() >= rightOf(part("listColumn")));
        // After it the item list has the keyboard, and what is shown next starts at its left edge.
        QVERIFY(sideways->property("contentX").toDouble() > 0);
        click(cancel);
        QTRY_VERIFY(!part("cancelButton"));
        QTRY_COMPARE(sideways->property("contentX").toDouble(), 0.0);
        edit();
        QCOMPARE(sideways->property("contentX").toDouble(), 0.0);
        // A splitter that is moved stays there.
        const int at = listSplitter();
        drag(at, at + 80);
        QVERIFY2(qAbs(widthOf("listColumn") - 380) <= 2, qPrintable(QString::number(widthOf("listColumn"))));
        QVERIFY(rightOf(part("rightPart")) <= window->width() + 1);
        // Moved back, nothing of it stays: at a smaller UI scaling the editor has all it needs.
        drag(listSplitter(), at);
        scaleTo(100);
        window->resize(window->minimumSize());
        QTest::qWait(100);
        QVERIFY(!part("sidewaysBar"));
        QCOMPARE(outside(), QStringList());
        scaleTo(150);
        window->resize(996, 600);
        QTest::qWait(100);
        // With the sidebar at its icons there is more room.
        controller->setSidebarCollapsed(true);
        const auto back = qScopeGuard([this]() { controller->setSidebarCollapsed(false); });
        QTRY_COMPARE(qRound(widthOf("vaultColumn")), 96);
        QVERIFY(rightOf(part("rightPart")) <= window->width() + 1);
        // The buttons at the top leave out their words, so every menu can be reached.
        CProgram::instance()->setLanguage(QStringLiteral("de"));
        QTest::qWait(150);
        const QQuickItem* menus = part("menuBar");
        QVERIFY(menus->width() >= menus->implicitWidth() - 1);
        // At a smaller UI scaling all is as on any screen.
        scaleTo(100);
        QVERIFY(!part("sidewaysBar"));
        QCOMPARE(outside(), QStringList());
    }
    // The splitters stand where the user left them, in proportion to the UI scaling; without room they give way, and come back with it.
    void the_splitters_keep_their_places()
    {
        window->resize(1700, 800);
        QTest::qWait(100);
        edit();
        drag(listSplitter(), listSplitter() + 100);
        const double listWide = widthOf("listColumn");
        QVERIFY2(qAbs(listWide - 400) <= 2, qPrintable(QString::number(listWide)));
        const int side = qRound(widthOf("vaultColumn")) + 1;
        drag(side, side + 60);
        const double sidebarWide = widthOf("vaultColumn");
        QVERIFY2(qAbs(sidebarWide - 280) <= 2, qPrintable(QString::number(sidebarWide)));
        QCOMPARE(widthOf("listColumn"), listWide);
        scaleTo(130);
        QVERIFY(qAbs(widthOf("listColumn") - listWide * 1.3) <= 1);
        QVERIFY(qAbs(widthOf("vaultColumn") - sidebarWide * 1.3) <= 1);
        window->resize(window->minimumSize());
        QTest::qWait(100);
        QCOMPARE(qRound(widthOf("listColumn")), 260);
        QCOMPARE(qRound(widthOf("vaultColumn")), 286);
        QCOMPARE(outside(), QStringList());
        window->resize(1700, 800);
        scaleTo(100);
        QVERIFY(qAbs(widthOf("listColumn") - listWide) <= 1);
        QVERIFY(qAbs(widthOf("vaultColumn") - sidebarWide) <= 1);
        // Closed to its icons and opened again it is as wide as it was.
        controller->setSidebarCollapsed(true);
        QTRY_COMPARE(qRound(widthOf("vaultColumn")), 64);
        controller->setSidebarCollapsed(false);
        QTRY_VERIFY(qAbs(widthOf("vaultColumn") - sidebarWide) <= 1);
    }
    // In a narrow window one splitter is moved: the other doesn't jump, and is back in its place when there is room again.
    void a_moved_splitter_leaves_the_other()
    {
        window->resize(window->minimumSize());
        QTest::qWait(100);
        QCOMPARE(qRound(widthOf("listColumn")), 200);
        drag(qRound(widthOf("vaultColumn")) + 1, 191);
        QVERIFY2(qAbs(widthOf("vaultColumn") - 190) <= 2, qPrintable(QString::number(widthOf("vaultColumn"))));
        // The room this leaves goes to the list, which had to give way.
        QVERIFY2(qAbs(widthOf("listColumn") - 230) <= 2, qPrintable(QString::number(widthOf("listColumn"))));
        QCOMPARE(qRound(widthOf("rightPart")), 436);
        window->resize(1500, 700);
        QTRY_COMPARE(qRound(widthOf("listColumn")), 300);
        QVERIFY(qAbs(widthOf("vaultColumn") - 190) <= 2);
        const int side = qRound(widthOf("vaultColumn")) + 1;
        drag(side, side + 110);
        window->resize(window->minimumSize());
        QTRY_COMPARE(qRound(widthOf("listColumn")), 200);
        QVERIFY(qAbs(widthOf("vaultColumn") - 220) <= 2);
        drag(listSplitter(), listSplitter() + 30);
        QVERIFY2(qAbs(widthOf("vaultColumn") - 220) <= 2, qPrintable(QString::number(widthOf("vaultColumn"))));
        QVERIFY2(qAbs(widthOf("listColumn") - 230) <= 2, qPrintable(QString::number(widthOf("listColumn"))));
        window->resize(1500, 700);
        QTRY_VERIFY(qAbs(widthOf("vaultColumn") - 300) <= 2);
        QVERIFY(qAbs(widthOf("listColumn") - 230) <= 2);
    }
    // In the first window the three parts fill it: both splitters can still go to the right, and what then lacks room scrolls.
    void a_splitter_takes_room_from_the_editor()
    {
        edit();
        QVERIFY(!part("sidewaysBar"));
        drag(listSplitter(), listSplitter() + 60);
        QVERIFY2(qAbs(widthOf("listColumn") - 360) <= 2, qPrintable(QString::number(widthOf("listColumn"))));
        const int side = qRound(widthOf("vaultColumn")) + 1;
        drag(side, side + 40);
        QVERIFY2(qAbs(widthOf("vaultColumn") - 260) <= 2, qPrintable(QString::number(widthOf("vaultColumn"))));
        QVERIFY(qAbs(widthOf("listColumn") - 360) <= 2);
        QVERIFY(part("sidewaysBar"));
        QCOMPARE(qRound(part("sideways")->property("contentWidth").toDouble()), 436);
        QVERIFY(rightOf(part("rightPart")) <= window->width() + 1);
        // As far as it goes, there is still something to see at the right.
        drag(listSplitter(), 940);
        QVERIFY(widthOf("rightPart") >= 199);
        // Back again: all is whole.
        drag(listSplitter(), 480);
        QVERIFY(!part("sidewaysBar"));
        QCOMPARE(outside(), QStringList());
    }
#endif
};

int main(int argc, char** argv)
{
    // Qt splits the platform's name at a ":", so the file stands there without its folder.
    const QTemporaryDir place;
    QFile screens(place.filePath(QStringLiteral("screens.json")));
    if (!screens.open(QIODevice::WriteOnly)) {
        return 1;
    }
    screens.write(R"({"screens": [{"name": "large", "x": 0, "y": 0, "width": 1920, "height": 1040, "logicalDpi": 96, "logicalBaseDpi": 96, "dpr": 1},
                                  {"name": "small", "x": 1920, "y": 0, "width": 1000, "height": 700, "logicalDpi": 96, "logicalBaseDpi": 96, "dpr": 1}]})");
    screens.close();
    const QString before = QDir::currentPath();
    QDir::setCurrent(place.path());
    qputenv("QT_QPA_PLATFORM", "offscreen:configfile=screens.json");
    const QGuiApplication program(argc, argv);
    QDir::setCurrent(before);
    TestSmallestSize test;
    QTEST_SET_MAIN_SOURCE_PATH
    return QTest::qExec(&test, argc, argv);
}

#include "test_smallest_size.moc"
