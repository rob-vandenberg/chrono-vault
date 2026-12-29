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
#include "program_shortcuts.h"

#include "chrono_quick/program/c_program.h"

#include <QDirIterator>
#include <QProcess>
#include <QRegularExpression>
#include <QXmlStreamReader>

// --- Version ------------------------------------------------------------
// test_languages.cpp 2.0.154

// --- Version history ----------------------------------------------------
// v2.0.154: Initial release (D-091)

namespace {

const QStringList languages{QStringLiteral("da"), QStringLiteral("de"), QStringLiteral("en_GB"), QStringLiteral("es"),
                            QStringLiteral("fi"), QStringLiteral("fr"), QStringLiteral("it"),    QStringLiteral("ja"),
                            QStringLiteral("nb"), QStringLiteral("nl"), QStringLiteral("pt_PT"), QStringLiteral("sv")};

struct Text {
    QString context;
    QString source;
    QString comment;
    bool isPlural = false;
    QStringList translations;
};

// The texts of a file in Qt's own format (.ts).
QList<Text> textsOf(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    QList<Text> texts;
    Text text;
    QString context;
    QXmlStreamReader reader(&file);
    while (!reader.atEnd()) {
        reader.readNext();
        if (reader.isEndElement() && reader.name() == QLatin1String("message")) {
            text.context = context;
            texts.append(text);
        }
        if (!reader.isStartElement()) {
            continue;
        }
        if (reader.name() == QLatin1String("name")) {
            context = reader.readElementText();
        } else if (reader.name() == QLatin1String("message")) {
            text = Text();
            text.isPlural = reader.attributes().value(QLatin1String("numerus")) == QLatin1String("yes");
        } else if (reader.name() == QLatin1String("source")) {
            text.source = reader.readElementText();
        } else if (reader.name() == QLatin1String("comment")) {
            text.comment = reader.readElementText();
        } else if (reader.name() == QLatin1String("numerusform") || (reader.name() == QLatin1String("translation") && !text.isPlural)) {
            text.translations.append(reader.readElementText());
        }
    }
    return texts;
}

QString keyOf(const Text& text) { return text.context + QLatin1Char('|') + text.comment + QLatin1Char('|') + text.source; }

QStringList found(const QString& text, const QString& pattern)
{
    QStringList all;
    for (const QRegularExpressionMatch& match : QRegularExpression(pattern).globalMatch(text)) {
        all.append(match.captured().toLower());
    }
    all.sort();
    return all;
}

bool run(const QString& program, const QStringList& arguments)
{
    QProcess process;
    process.start(program, arguments);
    return process.waitForFinished(15000) && process.exitStatus() == QProcess::NormalExit && process.exitCode() == 0;
}

} // namespace

// The thirteen languages (D-091).
class TestLanguages : public IntuitiveFixture
{
    Q_OBJECT

private:
    void useLanguage(const char* code) { chrono_quick::CProgram::instance()->setLanguage(QString::fromLatin1(code)); }

private slots:
    void theCatalogHasEveryText();
    void everyLanguageHasEveryText();
    void theFirstLanguageIsThatOfTheComputer();
    void aNewLanguageShowsAtOnce();
    void oneAndMore();
};

void TestLanguages::theCatalogHasEveryText()
{
    const QString gathered = folder.filePath(QStringLiteral("gathered.ts"));
    QVERIFY(run(QStringLiteral(CHRONO_VAULT_LUPDATE),
                {QStringLiteral("-silent"), QStringLiteral("-extensions"), QStringLiteral("cpp,h,qml"), QStringLiteral(CHRONO_VAULT_SOURCE_DIR "/src"),
                 QStringLiteral(CHRONO_VAULT_SOURCE_DIR "/qml"), QStringLiteral("-ts"), gathered}));
    QSet<QString> known;
    for (const Text& text : textsOf(QStringLiteral(CHRONO_VAULT_SOURCE_DIR "/translations/chrono-vault.ts"))) {
        known.insert(keyOf(text));
    }
    const QList<Text> inTheCode = textsOf(gathered);
    QVERIFY(inTheCode.size() > 900);
    for (const Text& text : inTheCode) {
        QVERIFY2(known.contains(keyOf(text)), qPrintable(QStringLiteral("not in the catalog, run update_translations: ") + keyOf(text)));
    }
}

void TestLanguages::everyLanguageHasEveryText()
{
    for (const QString& language : languages) {
        const QString file = folder.filePath(language + QStringLiteral(".ts"));
        QVERIFY(run(QStringLiteral(CHRONO_VAULT_LCONVERT),
                    {QStringLiteral("-i"), QStringLiteral(CHRONO_VAULT_SOURCE_DIR "/translations/chrono-vault_%1.po").arg(language),
                     QStringLiteral("-o"), file}));
        QHash<QString, Text> translated;
        for (const Text& text : textsOf(file)) {
            translated.insert(keyOf(text), text);
        }
        const QList<Text> all = textsOf(QStringLiteral(CHRONO_VAULT_SOURCE_DIR "/translations/chrono-vault.ts"));
        QVERIFY(all.size() > 1000);
        QCOMPARE(translated.size(), all.size());
        QHash<QString, QStringList> letters;
        const QString letter = QStringLiteral("&\\w");
        for (const Text& text : all) {
            const Text own = translated.value(keyOf(text));
            const QString where = keyOf(text) + QStringLiteral(" => ") + own.translations.join(QStringLiteral(" / "));
            QCOMPARE(own.translations.size(), !text.isPlural || language == QLatin1String("ja") ? 1 : 2);
            for (const QString& translation : own.translations) {
                QVERIFY2(!translation.trimmed().isEmpty(), qPrintable(where));
                const QString placeholder = QStringLiteral("%(\\d|n)");
                QVERIFY2(found(translation, placeholder) == found(text.source, placeholder), qPrintable(where));
                QVERIFY2(found(translation, letter).size() <= found(text.source, letter).size(), qPrintable(where));
                letters[text.context] += found(translation, letter);
            }
        }
        // The menu bar, and the buttons Yes and No: no underlined letter twice.
        for (auto one = letters.cbegin(); one != letters.cend(); ++one) {
            QVERIFY2(QSet<QString>(one->cbegin(), one->cend()).size() == one->size(), qPrintable(one.key() + QLatin1Char(' ') + one->join(QLatin1Char(' '))));
        }
    }
}

void TestLanguages::theFirstLanguageIsThatOfTheComputer()
{
    for (const QString& language : languages) {
        QCOMPARE(languageFor(language), language);
    }
    const QList<std::pair<const char*, const char*>> others{{"nl_NL", "nl"}, {"nl_BE", "nl"}, {"de_AT", "de"}, {"ja_JP", "ja"}, {"nb_NO", "nb"},
                                                            {"no", "nb"}, {"en_US", "en_US"}, {"en_AU", "en_US"}, {"pt_BR", "en_US"}, {"pl_PL", "en_US"}, {"C", "en_US"}};
    for (const auto& [computer, language] : others) {
        QCOMPARE(languageFor(QString::fromLatin1(computer)), QString::fromLatin1(language));
    }
}

void TestLanguages::aNewLanguageShowsAtOnce()
{
    // A login with a field of the program's own, one that the person named, and a category of the person's.
    QVariantMap item = controller->newItemFrom(QStringLiteral("login"));
    item.insert(QStringLiteral("title"), QStringLiteral("Password"));
    QVariantList fields = item.value(QStringLiteral("fields")).toList();
    fields.append(QVariantMap{{QStringLiteral("role"), QString()}, {QStringLiteral("label"), QStringLiteral("Server")},
                              {QStringLiteral("kind"), QStringLiteral("text")}, {QStringLiteral("value"), QStringLiteral("alpha")}});
    item.insert(QStringLiteral("fields"), fields);
    QVERIFY(controller->saveItem(item));
    QVERIFY(!controller->saveCategory(QString(), QStringLiteral("Finance of the club")).isEmpty());
    QTRY_VERIFY(controller->isIdle());
    const QString id = item.value(QStringLiteral("id")).toString();
    QFile vault(controller->vaultPath());
    QVERIFY(vault.open(QIODevice::ReadOnly));
    const QByteArray before = vault.readAll();

    const auto namesOf = [](const QVariantList& rows) {
        QStringList names;
        for (const QVariant& one : rows) {
            names.append(one.toMap().value(QStringLiteral("name")).toString());
        }
        return names;
    };
    const auto fieldNames = [&]() { return namesOf(controller->item(id).value(QStringLiteral("fields")).toList()); };
    QMetaObject::invokeMethod(page, "showItem", Q_ARG(QVariant, QVariant(id)));
    const QStringList categories = namesOf(controller->categories());
    const QStringList englishFields = fieldNames();
    QVERIFY(categories.contains(QStringLiteral("Finance")));
    QVERIFY(englishFields.contains(QStringLiteral("Password")));

    // The item is being edited while the language changes.
    QMetaObject::invokeMethod(page, "editChosen");
    useLanguage("nl");
    QCOMPARE(namesOf(controller->categories()).contains(QStringLiteral("Finance")), false);
    QVERIFY(namesOf(controller->categories()).contains(QStringLiteral("Finance of the club")));
    const QStringList dutchFields = fieldNames();
    QVERIFY(dutchFields.contains(QStringLiteral("Wachtwoord")));
    QVERIFY(dutchFields.contains(QStringLiteral("Server")));
    QCOMPARE(controller->item(id).value(QStringLiteral("title")).toString(), QStringLiteral("Password"));
    // Every text on the screen, from the menu bar to the list of categories.
    const std::function<QStringList(QQuickItem*)> shown = [&shown](QQuickItem* one) {
        QStringList texts;
        if (!one->isVisible()) {
            return texts;
        }
        if (const QString text = one->property("text").toString(); !text.isEmpty()) {
            texts.append(text);
        }
        for (QQuickItem* child : one->childItems()) {
            texts += shown(child);
        }
        return texts;
    };
    QTRY_VERIFY(shown(window->contentItem()).contains(QStringLiteral("Favorieten")));
    const QStringList texts = shown(window->contentItem());
    for (const char* english : {"Favorites", "Archive", "Trash", "Categories", "Finance", "&File", "&Tools"}) {
        QVERIFY2(!texts.contains(QString::fromLatin1(english)), english);
    }

    // The commands of the window Keyboard Shortcuts too, under the names of the menus.
    const chrono_vault::ProgramShortcuts shortcuts(nullptr);
    const auto commands = shortcuts.actions();
    QCOMPARE(commands.first().group, QStringLiteral("Bestand"));
    QCOMPARE(commands.first().name, QStringLiteral("Nieuwe kluis"));

    // Nothing of the vault changed, not in its file either.
    QTRY_VERIFY(controller->isIdle());
    QVERIFY(vault.seek(0));
    QCOMPARE(vault.readAll(), before);
    useLanguage("en_US");
    QCOMPARE(namesOf(controller->categories()), categories);
    QCOMPARE(fieldNames(), englishFields);
}

void TestLanguages::oneAndMore()
{
    const auto items = [](int count) { return QCoreApplication::translate("VaultPage", "%n item(s)", nullptr, count); };
    QCOMPARE(items(1), QStringLiteral("1 item"));
    QCOMPARE(items(2), QStringLiteral("2 items"));
    useLanguage("nl");
    QCOMPARE(items(1), QStringLiteral("1 item"));
    QCOMPARE(items(2), QStringLiteral("2 items"));
    useLanguage("ja");
    QVERIFY(items(2) != QStringLiteral("2 items"));
    useLanguage("en_US");
    QCOMPARE(items(2), QStringLiteral("2 items"));
}

QTEST_MAIN(TestLanguages)
#include "test_languages.moc"
