// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono Quick library, shared by every Chrono program.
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


#include <QDir>
#include <QFile>
#include <QRegularExpression>
#include <QSet>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_translations.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace {

struct Entry {
    QString context;
    QString source;
    QString translation;
};

// The text of one keyword of a .po entry: its quoted lines joined.
QString joined(const QStringList &lines, qsizetype &index, const QString &keyword)
{
    QString text = lines.at(index).mid(keyword.size() + 1);
    text = text.mid(1, text.size() - 2);
    while (index + 1 < lines.size() && lines.at(index + 1).startsWith(QLatin1Char('"'))) {
        ++index;
        text += lines.at(index).mid(1, lines.at(index).size() - 2);
    }
    return text;
}

QList<Entry> entriesOf(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return {};
    const QStringList lines = QString::fromUtf8(file.readAll()).split(QLatin1Char('\n'));
    QList<Entry> entries;
    Entry entry;
    for (qsizetype index = 0; index < lines.size(); ++index) {
        const QString &line = lines.at(index);
        if (line.startsWith(QLatin1String("msgctxt ")))
            entry.context = joined(lines, index, QStringLiteral("msgctxt"));
        else if (line.startsWith(QLatin1String("msgid ")))
            entry.source = joined(lines, index, QStringLiteral("msgid"));
        else if (line.startsWith(QLatin1String("msgstr "))) {
            entry.translation = joined(lines, index, QStringLiteral("msgstr"));
            if (!entry.source.isEmpty())  // not the header
                entries.append(entry);
            entry = Entry();
        }
    }
    return entries;
}

QSet<QString> placeholdersOf(const QString &text)
{
    QSet<QString> found;
    static const QRegularExpression placeholder(QStringLiteral("%\\d+"));
    for (const QRegularExpressionMatch &match : placeholder.globalMatch(text))
        found.insert(match.captured());
    return found;
}

} // namespace

class TestTranslations : public QObject
{
    Q_OBJECT

private slots:
    void everyTextIsTranslatedWithItsPlaceholders_data();
    void everyTextIsTranslatedWithItsPlaceholders();
};

void TestTranslations::everyTextIsTranslatedWithItsPlaceholders_data()
{
    QTest::addColumn<QString>("language");
    for (const char *language : {"da", "de", "en_GB", "es", "fr", "it", "nl", "nb", "pt_PT", "fi", "sv", "ja"})
        QTest::newRow(language) << QString::fromLatin1(language);
}

void TestTranslations::everyTextIsTranslatedWithItsPlaceholders()
{
    QFETCH(QString, language);
    const QDir folder(QStringLiteral(CHRONO_QUICK_LIBRARY_TRANSLATIONS_DIR));
    const QList<Entry> template_ = entriesOf(folder.filePath(QStringLiteral("chrono-quick-library.pot")));
    const QList<Entry> entries = entriesOf(folder.filePath(QStringLiteral("chrono-quick-library_%1.po").arg(language)));
    QVERIFY(!template_.isEmpty());
    QCOMPARE(entries.size(), template_.size());
    for (const Entry &entry : entries) {
        const QString where = entry.context + QLatin1Char(' ') + entry.source.left(60);
        QVERIFY2(!entry.translation.isEmpty(), qPrintable(where));
        QVERIFY2(placeholdersOf(entry.translation) == placeholdersOf(entry.source), qPrintable(where + QLatin1String(" => ") + entry.translation));
    }
}

QTEST_MAIN(TestTranslations)
#include "test_translations.moc"
