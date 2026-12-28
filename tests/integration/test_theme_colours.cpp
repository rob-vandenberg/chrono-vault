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

#include "colours_in_code.h"

#include "chrono_quick/look/colour_table.h"
#include "chrono_quick/look/ui_theme_file.h"

#include <QtTest>

#include <cmath>

// --- Version ------------------------------------------------------------
// test_theme_colours.cpp 2.0.151

// --- Version history ----------------------------------------------------
// v2.0.151: Initial release

using namespace chrono_quick;

// Every color comes from the theme; Chrono Vault's own are readable in each.
class TestThemeColours : public QObject
{
    Q_OBJECT

    static double lightness(const QColor& colour)
    {
        const auto part = [](double value) { return value <= 0.03928 ? value / 12.92 : std::pow((value + 0.055) / 1.055, 2.4); };
        return 0.2126 * part(colour.redF()) + 0.7152 * part(colour.greenF()) + 0.0722 * part(colour.blueF());
    }
    static double contrast(const QColor& one, const QColor& other)
    {
        const double a = lightness(one);
        const double b = lightness(other);
        return (std::max(a, b) + 0.05) / (std::min(a, b) + 0.05);
    }

private slots:
    void the_code_has_none()
    {
        QStringList found = coloursInCode(QStringLiteral(SOURCE_FOLDER "/qml"), {});
        found += coloursInCode(QStringLiteral(SOURCE_FOLDER "/src"), {});
        // A property of our own can be called anything.
        static const QRegularExpression named(QString::fromLatin1("\\bcolor\\s+\\w+:[^/]*\"(?!transparent\")[#\\w]+\""));
        QDirIterator files(QStringLiteral(SOURCE_FOLDER "/qml"), {QStringLiteral("*.qml")}, QDir::Files);
        while (files.hasNext()) {
            QFile file(files.next());
            QVERIFY(file.open(QIODevice::ReadOnly));
            for (const QString& line : QString::fromUtf8(file.readAll()).split(QLatin1Char('\n'))) {
                if (line.contains(named) && !line.trimmed().startsWith(QLatin1String("//")))
                    found.append(file.fileName() + QStringLiteral(": ") + line.trimmed());
            }
        }
        QVERIFY2(found.isEmpty(), qPrintable(found.join(QLatin1Char('\n'))));
    }

    void its_own_are_readable()
    {
        const QString folder = QStringLiteral(SOURCE_FOLDER "/ui-themes/chrono-vault-%1.json");
        useApplicationColours(folder.arg(QStringLiteral("dark")), folder.arg(QStringLiteral("light")), folder.arg(QStringLiteral("high-contrast-dark")),
                              folder.arg(QStringLiteral("high-contrast-light")));
        const QString program = QStringLiteral("chrono-vault");
        const QList<std::pair<const char*, ColourTable>> tables{{"dark", ColourTable::dark()},
                                                                {"light", ColourTable::light()},
                                                                {"high-contrast-dark", ColourTable::highContrastDark()},
                                                                {"high-contrast-light", ColourTable::highContrastLight()}};
        for (const auto& [name, theme] : tables) {
            const ColourTable* table = &theme;
            const QColor page = table->colour(ColourRole::WindowBackground);
            const QColor text = table->colour(ColourRole::Text);
            // The card of a number on the overview, darkest while it is pressed.
            const auto mixed = [&](double a, double b) { return float(a * 0.86 + b * 0.14); };
            const QColor card = QColor::fromRgbF(mixed(page.redF(), text.redF()), mixed(page.greenF(), text.greenF()), mixed(page.blueF(), text.blueF()));
            for (const char* words : {"good", "fair", "poor"}) {
                const QColor colour = table->colour(program, QString::fromLatin1(words));
                QVERIFY2(colour.isValid(), words);
                const double least = table->isHighContrast() ? 7 : 2.9;
                QVERIFY2(contrast(colour, card) >= least, qPrintable(QStringLiteral("%1 %2 %3").arg(QLatin1String(name), QLatin1String(words)).arg(contrast(colour, card))));
            }
            for (const char* mark : {"good", "missing", "difference"}) {
                const QColor colour = table->colour(program, QString::fromLatin1(mark));
                for (const ColourRole behind : {ColourRole::WindowBackground, ColourRole::FieldBackground}) {
                    const double found = contrast(colour, table->colour(behind));
                    QVERIFY2(found >= 3, qPrintable(QStringLiteral("%1 %2 %3").arg(QLatin1String(name), QLatin1String(mark)).arg(found)));
                }
            }
        }
    }
};

QTEST_GUILESS_MAIN(TestThemeColours)
#include "test_theme_colours.moc"
