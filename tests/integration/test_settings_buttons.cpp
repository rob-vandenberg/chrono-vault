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

#include <QtQml/QQmlExtensionPlugin>

// --- Version ------------------------------------------------------------
// test_settings_buttons.cpp 2.1.159

// --- Version history ----------------------------------------------------
// v2.1.159: Initial release

Q_IMPORT_QML_PLUGIN(ChronoVaultPlugin)

using chrono_quick::CProgram;

// The buttons below the window Settings, in all languages.
class TestSettingsButtons : public IntuitiveFixture
{
    Q_OBJECT

private slots:
    // On the page Vaults the row below has two buttons of its own: none of the seven is cut, in any language, and with normal text they stand
    // in one row.
    void the_buttons_below_settings_are_whole()
    {
        QQuickWindow* settings = dialog("settingsWindow");
        const auto back = qScopeGuard([settings]() {
            QMetaObject::invokeMethod(settings, "closeWithoutAsking");
            CProgram::instance()->setLanguage(QStringLiteral("en_US"));
            CProgram::instance()->setFontScaling(0);
        });
        QVERIFY(QMetaObject::invokeMethod(settings, "open"));
        QVERIFY(comesUp(settings));
        settings->resize(settings->minimumWidth(), 640);
        for (int index = 0; index < 8 && !settings->property("onVaults").toBool(); ++index)
            QVERIFY(QMetaObject::invokeMethod(settings, "setCurrent", Q_ARG(QVariant, index)));
        QVERIFY(settings->property("onVaults").toBool());
        for (const int points : {0, 8}) {
            CProgram::instance()->setFontScaling(points);
            // With the largest text those with the longest words
            const QList<const char*> all = {"da", "de", "en_GB", "es", "fr", "it", "nl", "nb", "pt_PT", "fi", "sv", "ja", "en_US"}, longest = {"de", "fr", "ja", "nl"};
            for (const char* language : points == 0 ? all : longest) {
                CProgram::instance()->setLanguage(QString::fromLatin1(language));
                QTest::qWait(60); // the new words are laid out
                const QByteArray where = QByteArray(language) + " " + QByteArray::number(points);
                QList<QQuickItem*> buttons;
                const std::function<void(QQuickItem*)> look = [&](QQuickItem* item) {
                    if (!item->isVisible())
                        return;
                    if (item->inherits("QQuickButton") && item->mapToScene(QPointF(0, 0)).y() > settings->height() - (points > 0 ? 110 : 45))
                        buttons << item;
                    for (QQuickItem* child : item->childItems())
                        look(child);
                };
                look(settings->contentItem());
                QVERIFY2(buttons.size() == 7, (where + ": " + QByteArray::number(buttons.size())).constData());
                for (QQuickItem* button : std::as_const(buttons)) {
                    const QByteArray words = where + ": " + button->property("text").toString().toUtf8();
                    const double needs = button->property("implicitContentWidth").toDouble() + button->property("leftPadding").toDouble()
                                         + button->property("rightPadding").toDouble();
                    QVERIFY2(button->width() >= needs - 0.01, (words + " has " + QByteArray::number(button->width()) + " of " + QByteArray::number(needs)).constData());
                    QVERIFY2(button->mapToScene(QPointF(button->width(), 0)).x() <= settings->width() - 11.5, words.constData());
                    if (points == 0)
                        QVERIFY2(qAbs(button->mapToScene(QPointF(0, 0)).y() - buttons.first()->mapToScene(QPointF(0, 0)).y()) < 1, words.constData());
                }
            }
        }
    }
};

QTEST_MAIN(TestSettingsButtons)
#include "test_settings_buttons.moc"
