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

#include "app_setup.h"
#include "appearance.h"
#include "settings_files.h"

#include <QColor>
#include <QFont>
#include <QImage>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QStandardPaths>
#include <QtQml/QQmlExtensionPlugin>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_about_box.cpp 1.2.147

// --- Version history ----------------------------------------------------
// v1.2.147: The answer of Check for update 16 after the button, at most 360 wide
// v1.2.145: Its texts at 11 points, the name at 1.4 times that (the owner)
// v1.2.144: Initial release: the About box as section 6 of the application requirements says (D-021)

Q_IMPORT_QML_PLUGIN(ChronoVaultPlugin)

// The About box's sizes and colours, as section 6 of the application
// requirements sets them (the owner).
class TestAboutBox : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void the_about_box_is_built_as_section_6_says();
};

void TestAboutBox::initTestCase()
{
    QStandardPaths::setTestModeEnabled(true);
    QCoreApplication::setOrganizationName(QStringLiteral("Chrono Vault Tests"));
    QCoreApplication::setApplicationName(QStringLiteral("test_about_box"));
    chrono_vault::applyStyle();
}

namespace {

bool near(const QColor& seen, const QColor& wanted, int room)
{
    return qAbs(seen.red() - wanted.red()) <= room && qAbs(seen.green() - wanted.green()) <= room
           && qAbs(seen.blue() - wanted.blue()) <= room;
}

QRectF placeOf(QQuickItem* item)
{
    return QRectF(item->mapToScene(QPointF(0, 0)), QSizeF(item->width(), item->height()));
}

} // namespace

void TestAboutBox::the_about_box_is_built_as_section_6_says()
{
    // Every size and colour of section 6 of the application requirements, at
    // 100% scaling, in both themes (the owner).
    struct Look
    {
        QString theme;
        QColor link, handle, top, bottom, outline, text, border;
    };
    const QList<Look> looks{
        {QStringLiteral("dark"), QColor("#5A88B5"), QColor("#707173"), QColor("#4B4E52"), QColor("#404347"),
         QColor("#212224"), QColor("#E8E8E8"), QColor("#222427")},
        {QStringLiteral("light"), QColor("#5E8ABE"), QColor("#A4A4A4"), QColor("#FEFEFE"), QColor("#E4E4E4"),
         QColor("#AFAFAF"), QColor("#1C1C1C"), QColor("#B8B8B8")},
    };
    for (const Look& look : looks) {
        chrono_vault::SettingsFile().setValue(QStringLiteral("view/theme"), look.theme);
        chrono_vault::Appearance::applyKept();
        chrono_vault::SettingsFile().remove(QStringLiteral("windows/about"));
        QQmlApplicationEngine engine;
        engine.loadFromModule("ChronoVault", "Main");
        QVERIFY(!engine.rootObjects().isEmpty());
        auto* about = qobject_cast<QQuickWindow*>(
            engine.rootObjects().constFirst()->findChild<QObject*>(QStringLiteral("aboutWindow")));
        QVERIFY(about);
        QVERIFY(QMetaObject::invokeMethod(about, "open"));
        QTRY_VERIFY(about->isExposed());
        QCOMPARE(about->width(), 689);
        QCOMPARE(about->height(), 496);

        auto* icon = about->findChild<QQuickItem*>(QStringLiteral("aboutIcon"));
        auto* nameLine = about->findChild<QQuickItem*>(QStringLiteral("nameLine"));
        auto* siteLine = about->findChild<QQuickItem*>(QStringLiteral("siteLine"));
        auto* box = about->findChild<QQuickItem*>(QStringLiteral("licenceBox"));
        auto* bar = about->findChild<QQuickItem*>(QStringLiteral("licenceScrollBar"));
        auto* text = about->findChild<QQuickItem*>(QStringLiteral("licenceText"));
        auto* check = about->findChild<QQuickItem*>(QStringLiteral("checkForUpdateButton"));
        QVariant closeVariant;
        QVERIFY(QMetaObject::invokeMethod(about, "standardButton", Q_RETURN_ARG(QVariant, closeVariant),
                                          Q_ARG(QVariant, 0x00200000))); // Dialog.Close
        auto* close = qobject_cast<QQuickItem*>(closeVariant.value<QObject*>());
        QVERIFY(icon && nameLine && siteLine && box && bar && text && check && close);

        QTRY_COMPARE(placeOf(icon), QRectF(18, 18, 80, 80));
        QCOMPARE(nameLine->mapToScene(QPointF(0, 0)).x(), 116.0);
        QCOMPARE(placeOf(box), QRectF(18, 116, 629, 302));
        QCOMPARE(placeOf(bar), QRectF(653, 116, 18, 302));
        // 12 between the border and the text: the field's pixel and 11 more.
        const QPointF textAt = text->mapToScene(QPointF(text->property("leftPadding").toDouble(),
                                                        text->property("topPadding").toDouble()));
        QCOMPARE(textAt, QPointF(30, 128));
        QCOMPARE(text->property("rightPadding").toDouble(), 11.0);
        QCOMPARE(placeOf(check), QRectF(18, 442, 150, 36));
        QCOMPARE(placeOf(close), QRectF(571, 442, 100, 36));
        // The answer of Check for update: 16 after the button, at most 360
        // wide, wrapping beyond that.
        auto* note = about->findChild<QQuickItem*>(QStringLiteral("updateNote"));
        QVERIFY(note);
        note->setProperty("text", QStringLiteral("You have the newest version, 1.2.147."));
        note->setVisible(true);
        QTRY_COMPARE(note->mapToScene(QPointF(0, 0)).x(), 184.0);
        QCOMPARE(note->property("lineCount").toInt(), 1);
        note->setProperty("text", QString(QStringLiteral("word ")).repeated(40));
        QTRY_VERIFY(note->property("lineCount").toInt() > 1);
        QVERIFY(note->width() <= 360.0);
        note->setVisible(false);

        // 11 points at 100% (the owner), the name 1.4 times that and bold.
        auto* copyrightLine = about->findChild<QQuickItem*>(QStringLiteral("copyrightLine"));
        QVERIFY(copyrightLine);
        for (QQuickItem* one : {static_cast<QQuickItem*>(text), copyrightLine, siteLine, check, close}) {
            QVERIFY2(qFuzzyCompare(one->property("font").value<QFont>().pointSizeF(), 11.0),
                     qPrintable(one->objectName() + QStringLiteral(": ")
                                + QString::number(one->property("font").value<QFont>().pointSizeF())));
        }
        const QFont name = nameLine->property("font").value<QFont>();
        QVERIFY(qFuzzyCompare(name.pointSizeF(), 15.4));
        QVERIFY(name.bold());

        QCOMPARE(siteLine->property("linkColor").value<QColor>(), look.link);
        QCOMPARE(check->property("palette").value<QObject*>()->property("buttonText").value<QColor>(), look.text);
        const QImage shot = about->grabWindow();
        QVERIFY(near(shot.pixelColor(18 + 75, 442 + 2), look.top, 3));
        QVERIFY(near(shot.pixelColor(18 + 75, 442 + 33), look.bottom, 3));
        QVERIFY(near(shot.pixelColor(18, 442 + 18), look.outline, 2));
        QVERIFY(near(shot.pixelColor(18, 116 + 150), look.border, 2));
        QVERIFY(near(shot.pixelColor(653 + 9, 116 + 18 + 8), look.handle, 2));
        about->close();
    }
    chrono_vault::SettingsFile().remove(QStringLiteral("view/theme"));
    chrono_vault::SettingsFile().remove(QStringLiteral("windows/about"));
    chrono_vault::Appearance::applyKept();
}

QTEST_MAIN(TestAboutBox)
#include "test_about_box.moc"
