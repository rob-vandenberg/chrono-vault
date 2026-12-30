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


#include "chrono_quick/look/colour_table.h"
#include "chrono_quick/look/ui_theme_file.h"
#include "ui_themes_of_4.0.71.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QTemporaryDir>
#include <QTest>

// --- Version ------------------------------------------------------------
// test_ui_theme_file.cpp 0.0.18

// --- Version history ----------------------------------------------------
// v0.0.18: The order of the colours of applications
// v0.0.2: Taken over from the library made with Qt Widgets

using namespace chrono_quick;

namespace {

void write(const QString& path, const QByteArray& text)
{
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write(text);
}

QByteArray read(const QString& path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

// The UI theme of a saved file, which is always JSON.
QJsonObject savedTheme(const QString& path)
{
    return QJsonDocument::fromJson(read(path)).object().value(QLatin1String(uiThemeSection)).toObject();
}

// Whether a saved file holds a colour: "own.text = #102030", or "own.text = " for any colour.
bool holds(const QString& path, const char* entry)
{
    const QString text = QString::fromLatin1(entry);
    const QString key = text.section(QStringLiteral(" = "), 0, 0);
    const QString wanted = text.section(QStringLiteral(" = "), 1);
    const QString value = savedTheme(path).value(key.section(QLatin1Char('.'), 0, 0)).toObject().value(key.section(QLatin1Char('.'), 1)).toString();
    return wanted.isEmpty() ? !value.isEmpty() : value == wanted;
}

// Two tables are the same when every base, own colour and colour is.
bool sameTable(const ColourTable& one, const ColourTable& other)
{
    if (one.isDark() != other.isDark() || one.applicationColours() != other.applicationColours())
        return false;
    for (int i = 0; i < baseColourCount; ++i)
        if (one.base(static_cast<BaseColour>(i)) != other.base(static_cast<BaseColour>(i)))
            return false;
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        // A role comes back with its colour and its link, and with an own colour exactly when it had one.
        if (one.colour(role) != other.colour(role) || one.ownColour(role) != other.ownColour(role)
            || one.followed(role) != other.followed(role))
            return false;
    }
    return true;
}

// The table as a file from before 4.0.69 gives it: the inside of the radio buttons and checkboxes follows what they followed then (D-062).
ColourTable withOlderLinks(ColourTable table)
{
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        if (chrono_quick::baseOf(role) == BaseColour::Subdued)
            table.setFollowed(role, BaseColour::Secluded);
    }
    return table;
}

// The Icon button has nine roles in place of the two of the round button (D-054).
constexpr int newRoles = 7;

// The colour `role` had in the version of `look`. The nine of the Icon button were those of the round button, and of the window
// behind it; its icons had the text colour.
QString lookOf(const QJsonObject& look, const ColourTable& table, ColourRole role)
{
    switch (role) {
    case ColourRole::IconButtonIcon:
    case ColourRole::IconButtonActiveIcon:
    case ColourRole::IconButtonHoverIcon: return uiThemeColourText(table.base(BaseColour::Text));
    case ColourRole::IconButtonBackground:
    case ColourRole::IconButtonBorder:
    case ColourRole::IconButtonActiveBackground: return look.value(QStringLiteral("window_background")).toString();
    case ColourRole::IconButtonActiveBorder: return look.value(QStringLiteral("circle_border")).toString();
    case ColourRole::IconButtonHoverBackground:
    case ColourRole::IconButtonHoverBorder: return look.value(QStringLiteral("circle_background")).toString();
    default: return look.value(colourRoleKey(role)).toString();
    }
}

} // namespace

class TestUiThemeFile : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void aSavedThemeComesBackUnchanged_data();
    void aSavedThemeComesBackUnchanged();
    void theBuiltInThemesComeBackUnchanged();
    void savingKeepsTheFilesOtherSections();
    void aWrongValueNamesItsLine();
    void aFileWithoutAThemeIsRefused();
    void aMissingFileIsRefused();
    void aFileThatCannotBeWrittenIsLeftAsItWas();
    void theShippedThemesHoldOnlyBaseAndOwnColours();
    void everyRowOfABuiltInThemeHasTheColourOfItsFile_data();
    void everyRowOfABuiltInThemeHasTheColourOfItsFile();
    void aFileThatNamesLittleLooksAsIn4071_data();
    void aFileThatNamesLittleLooksAsIn4071();
    void anOlderFileIsRead();
    void theNewBackgroundsAreSavedAndRead();
    void aColourWithOpacityHasItsOpacityLast();
    void theTextOfFieldsAndOfListsAreSavedApart();
    void anOlderFilesTextInFieldsGivesBoth();
    void theRowBordersOfAnOlderFileAreLeftOut();
    void anOlderFilesTickBoxColoursGoToEveryState();
    void theTickBoxColoursAreSavedAndRead();
    void theSliderColoursAreSavedAndRead();
    void theMenuTextColoursAreSavedAndRead();
    void theGroupTitleAndTheButtonStatesAreSavedAndRead();

    void aThemeIsTheSameInEveryFormat();
    void aDamagedOrWrongFileIsRefused_data();
    void aDamagedOrWrongFileIsRefused();
    void theBottomOfAPressedButtonWinsWhereverItStands();
    void anOlderFileLooksTheSame_data();
    void aFileOf4068KeepsItsLookAndItsLinks_data();
    void aFileOf4068KeepsItsLookAndItsLinks();
    void aFileOf4070KeepsItsLookWithoutProminent_data();
    void aFileOf4070KeepsItsLookWithoutProminent();
    void aRowWithoutALinkFollowedProminent();
    void aNewFileKnowsNoOlderShades();
    void anOlderFileLooksTheSame();
    void anIconButtonOfAnOlderFileLooksTheSame();
    void theThemesOf4071LookAsIn3150();
    void aFileOfThisVersionGetsNoOwnColours();
    void theLinksAreSavedAndRead();
    void aLinkLeftOutIsTheStandardOne();
    void partsForAProgramAloneAreSavedAndLeftAloneAtReading();
    void anApplicationBringsItsOwnColours();
    void theColoursOfApplicationsKeepTheirOrder();

private:
    QTemporaryDir m_folder;
};

void TestUiThemeFile::initTestCase()
{
    QVERIFY(m_folder.isValid());
}

void TestUiThemeFile::aSavedThemeComesBackUnchanged_data()
{
    QTest::addColumn<bool>("dark");
    QTest::newRow("dark") << true;
    QTest::newRow("light") << false;
}

void TestUiThemeFile::aSavedThemeComesBackUnchanged()
{
    QFETCH(bool, dark);
    ColourTable table = dark ? ColourTable::dark() : ColourTable::light();
    table.setBase(BaseColour::Accent, QColor(0x12, 0x34, 0x56));
    table.setColour(ColourRole::HeaderTop, QColor());
    table.setColour(ColourRole::FocusRing, QColor(0xab, 0xcd, 0xef));
    table.setColour(QStringLiteral("search"), QStringLiteral("found"), {std::nullopt, QColor(0x01, 0x02, 0x03)});
    table.setColour(QStringLiteral("search"), QStringLiteral("wrapped"), {BaseColour::Success, {}});
    table.setColour(QStringLiteral("other"), QStringLiteral("found"), {std::nullopt, QColor(0x04, 0x05, 0x06, 0x80)});
    const QString path = m_folder.filePath(QStringLiteral("round-trip.json"));
    QString problem;
    QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1.2.3"), &problem), qPrintable(problem));
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(sameTable(*loaded, table));
    const QJsonObject theme = savedTheme(path);
    QCOMPARE(theme.value(QStringLiteral("program")).toString(), QStringLiteral("Test"));
    QCOMPARE(theme.value(QStringLiteral("version")).toString(), QStringLiteral("1.2.3"));
    QCOMPARE(theme.value(QStringLiteral("theme")).toString(), dark ? QStringLiteral("dark") : QStringLiteral("light"));
    // Of every application, each with its own part, whether this program knows it or not.
    const QJsonObject search{{QStringLiteral("found"), QStringLiteral("#010203")}, {QStringLiteral("wrapped"), QStringLiteral("success")}};
    const QJsonObject other{{QStringLiteral("found"), QStringLiteral("#04050680")}};
    QCOMPARE(theme.value(QStringLiteral("applications")).toObject(), QJsonObject({{QStringLiteral("search"), search}, {QStringLiteral("other"), other}}));
}

void TestUiThemeFile::theBuiltInThemesComeBackUnchanged()
{
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
        const QString path = m_folder.filePath(QStringLiteral("built-in.json"));
        QString problem;
        QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
        const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
        QVERIFY2(loaded.has_value(), qPrintable(problem));
        QVERIFY(sameTable(*loaded, table));
        QFile::remove(path);
    }
}

void TestUiThemeFile::savingKeepsTheFilesOtherSections()
{
    const QString path = m_folder.filePath(QStringLiteral("with-editor-theme.json"));
    write(path, R"({"editor-theme": {"keyword": "#ff0000"}, "ui-theme": {"theme": "dark", "own": {"text": "#010203"}}})");
    QString problem;
    QVERIFY2(saveUiTheme(path, ColourTable::light(), QStringLiteral("Test"), QStringLiteral("1"), &problem),
             qPrintable(problem));
    const QJsonObject sections = QJsonDocument::fromJson(read(path)).object();
    QCOMPARE(sections.keys(), QStringList({QStringLiteral("editor-theme"), QStringLiteral("ui-theme")}));
    QCOMPARE(sections.value(QStringLiteral("editor-theme")).toObject(), QJsonObject({{QStringLiteral("keyword"), QStringLiteral("#ff0000")}}));
    QVERIFY(sameTable(*loadUiTheme(path, &problem), ColourTable::light()));
    // Without a colour of an application, the file has no such part.
    QVERIFY(!savedTheme(path).contains(QStringLiteral("applications")));
    // A file that is no JSON is replaced whole.
    write(path, "a letter to a friend\n");
    QVERIFY2(saveUiTheme(path, ColourTable::dark(), QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    QVERIFY(!read(path).contains("friend"));
    QVERIFY(sameTable(*loadUiTheme(path, &problem), ColourTable::dark()));
}

void TestUiThemeFile::aWrongValueNamesItsLine()
{
    const QString path = m_folder.filePath(QStringLiteral("wrong.ini"));
    write(path, "[ui-theme]\ntheme = dark\nrole.focus_ring = nonsense +5\n");
    QString problem;
    QVERIFY(!loadUiTheme(path, &problem).has_value());
    QVERIFY2(problem.contains(QLatin1String("3")), qPrintable(problem));
}

void TestUiThemeFile::aFileWithoutAThemeIsRefused()
{
    const QString path = m_folder.filePath(QStringLiteral("no-theme.ini"));
    write(path, "[editor-theme]\nkeyword = #ff0000\n");
    QString problem;
    QVERIFY(!loadUiTheme(path, &problem).has_value());
    QVERIFY(!problem.isEmpty());
}

void TestUiThemeFile::aMissingFileIsRefused()
{
    QString problem;
    QVERIFY(!loadUiTheme(m_folder.filePath(QStringLiteral("not-there.json")), &problem).has_value());
    QVERIFY(!problem.isEmpty());
}

void TestUiThemeFile::aFileThatCannotBeWrittenIsLeftAsItWas()
{
    QString problem;
    QVERIFY(!saveUiTheme(m_folder.filePath(QStringLiteral("no-such-folder/theme.json")), ColourTable::dark(),
                         QStringLiteral("Test"), QStringLiteral("1"), &problem));
    QVERIFY(!problem.isEmpty());
}

void TestUiThemeFile::theShippedThemesHoldOnlyBaseAndOwnColours()
{
    static const QRegularExpression colour(QStringLiteral("^#[0-9a-f]{6}([0-9a-f]{2})?$"));
    for (const QString& path : {QStringLiteral(":/chrono_quick/ui-themes/ui-theme-dark.json"), QStringLiteral(":/chrono_quick/ui-themes/ui-theme-light.json")}) {
        const QJsonObject theme = savedTheme(path);
        QCOMPARE(theme.keys(), QStringList({QStringLiteral("base"), QStringLiteral("color-space"), QStringLiteral("follow"),
                                            QStringLiteral("hsv"), QStringLiteral("own"), QStringLiteral("program"),
                                            QStringLiteral("theme"), QStringLiteral("version")}));
        QCOMPARE(theme.value(QStringLiteral("base")).toObject().size(), baseColourCount);
        QCOMPARE(theme.value(QStringLiteral("follow")).toObject().size(), colourRoleCount);
        for (const char* part : {"base", "own"}) {
            for (const QJsonValue& value : theme.value(QLatin1String(part)).toObject())
                QVERIFY2(colour.match(value.toString()).hasMatch(), qPrintable(value.toString()));
        }
    }
}

void TestUiThemeFile::anOlderFileIsRead()
{
    // A role colour that differs from its base becomes an own colour; a shade is left alone; base.black is unknown.
    const QString path = m_folder.filePath(QStringLiteral("older.ini"));
    write(path, "[ui-theme]\ntheme = dark\nrole.focus_ring = #123456\nrole.button_pressed = #ff0000\n"
                "role.header_top = raised +6\nbase.accent = #123456\nbase.black = #000000\nbase.danger = #abcdef\n"
                "role.text_alarm = danger -50\n");
    QString problem;
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(!loaded->ownColour(ColourRole::FocusRing).isValid());
    QCOMPARE(loaded->colour(ColourRole::FocusRing), QColor(0x12, 0x34, 0x56));
    QCOMPARE(loaded->ownColour(ColourRole::ButtonPressed), QColor(Qt::red));
    QVERIFY(!loaded->ownColour(ColourRole::HeaderTop).isValid());
    QCOMPARE(loaded->colour(ColourRole::HeaderTop), loaded->base(BaseColour::GradientTop));
    // The separator followed Line: it keeps that colour, as its own (D-044).
    QCOMPARE(loaded->ownColour(ColourRole::WindowSeparator), loaded->base(BaseColour::Line));
    // Danger is now called Critical.
    QCOMPARE(loaded->base(BaseColour::Critical), QColor(0xab, 0xcd, 0xef));
}

void TestUiThemeFile::theNewBackgroundsAreSavedAndRead()
{
    // Their own colours are saved under their keys and read back; a file without them gives the starting values.
    ColourTable table = ColourTable::dark();
    const std::pair<ColourRole, const char*> roles[] = {
        {ColourRole::ListRowBackground, "own.list_row_background = #010203"},
        {ColourRole::SidebarBackground, "own.sidebar_background = #010204"},
        {ColourRole::PreviewBackground, "own.preview_background = #010205"},
        {ColourRole::MenuBarBackground, "own.menu_bar_background = #010206"},
        {ColourRole::GroupBackground, "own.group_background = #010207"},
        {ColourRole::DisabledBorder, "own.disabled_border = #010208"},
        {ColourRole::HeaderText, "own.header_text = #010209"},
        {ColourRole::HeaderAlternateText, "own.header_alternate_text = #01020a"},
        {ColourRole::HeaderAlternateTop, "own.header_alternate_top = #01020b"},
        {ColourRole::HeaderAlternateBottom, "own.header_alternate_bottom = #01020c"},
    };
    int blue = 3;
    for (const auto& [role, line] : roles)
        table.setColour(role, QColor(1, 2, blue++));
    const QString path = m_folder.filePath(QStringLiteral("backgrounds.json"));
    QString problem;
    QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    for (const auto& [role, line] : roles)
        QVERIFY2(holds(path, line), line);
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    for (const auto& [role, line] : roles)
        QCOMPARE(loaded->colour(role), table.colour(role));
    const QString older = m_folder.filePath(QStringLiteral("without-backgrounds.ini"));
    write(older, "[ui-theme]\ntheme = dark\nown.field_background = #445566\n");
    const std::optional<ColourTable> old = loadUiTheme(older, &problem);
    QVERIFY2(old.has_value(), qPrintable(problem));
    QCOMPARE(old->colour(ColourRole::FieldBackground), QColor(0x44, 0x55, 0x66));
    QVERIFY(!old->ownColour(ColourRole::ListRowBackground).isValid());
    QCOMPARE(old->colour(ColourRole::ListRowBackground), old->base(BaseColour::Secluded));
    QCOMPARE(old->colour(ColourRole::GroupBackground), old->colour(ColourRole::WindowBackground));
    QCOMPARE(old->colour(ColourRole::DisabledBorder), old->base(BaseColour::LineSoft));
}

void TestUiThemeFile::everyRowOfABuiltInThemeHasTheColourOfItsFile_data()
{
    QTest::addColumn<bool>("dark");
    QTest::newRow("dark") << true;
    QTest::newRow("light") << false;
}

void TestUiThemeFile::everyRowOfABuiltInThemeHasTheColourOfItsFile()
{
    // Whatever the values are: the own colour the file gives a row, or else the base colour the file links it to (D-066).
    QFETCH(bool, dark);
    const ColourTable table = dark ? ColourTable::dark() : ColourTable::light();
    const QJsonObject theme = savedTheme(dark ? QStringLiteral(":/chrono_quick/ui-themes/ui-theme-dark.json") : QStringLiteral(":/chrono_quick/ui-themes/ui-theme-light.json"));
    const QJsonObject bases = theme.value(QStringLiteral("base")).toObject();
    const QJsonObject own = theme.value(QStringLiteral("own")).toObject();
    const QJsonObject follow = theme.value(QStringLiteral("follow")).toObject();
    QCOMPARE(theme.value(QStringLiteral("theme")).toString(), dark ? QStringLiteral("dark") : QStringLiteral("light"));
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        const QString key = colourRoleKey(role);
        const QString link = follow.value(key).toString();
        const QString wanted = own.contains(key) ? own.value(key).toString() : bases.value(link).toString();
        QVERIFY2(!wanted.isEmpty() && uiThemeColourText(table.colour(role)) == wanted, qPrintable(key));
        QCOMPARE(baseColourKey(table.followed(role)), link);
    }
}

void TestUiThemeFile::aFileThatNamesLittleLooksAsIn4071_data()
{
    everyRowOfABuiltInThemeHasTheColourOfItsFile_data();
}

void TestUiThemeFile::aFileThatNamesLittleLooksAsIn4071()
{
    // What a file leaves out is that of 4.0.71, not of the built-in themes now (D-066).
    QFETCH(bool, dark);
    const QString path = m_folder.filePath(QStringLiteral("names-little.json"));
    QString problem;
    const ColourTable before = themeOf4071(dark);
    const QJsonObject whole = savedTheme(pathOf4071(dark));
    const auto loaded = [&](const QJsonObject& theme) {
        write(path, QJsonDocument(QJsonObject{{QLatin1String(uiThemeSection), theme}}).toJson());
        return loadUiTheme(path, &problem);
    };
    // Almost empty; Secluded makes it a file with the shades of now.
    const QString secluded = QStringLiteral("secluded");
    const QJsonObject bases = whole.value(QStringLiteral("base")).toObject();
    const std::optional<ColourTable> empty = loaded({{QStringLiteral("theme"), whole.value(QStringLiteral("theme"))},
                                                     {QStringLiteral("base"), QJsonObject{{secluded, bases.value(secluded)}}}});
    QVERIFY2(empty.has_value(), qPrintable(problem));
    for (int i = 0; i < baseColourCount; ++i)
        QCOMPARE(empty->base(static_cast<BaseColour>(i)), before.base(static_cast<BaseColour>(i)));
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        QCOMPARE(empty->followed(role), chrono_quick::baseOf(role));
        QCOMPARE(empty->colour(role), before.base(chrono_quick::baseOf(role)));
    }
    // Without its links.
    QJsonObject withoutLinks = whole;
    withoutLinks.remove(QStringLiteral("follow"));
    const std::optional<ColourTable> linked = loaded(withoutLinks);
    QVERIFY2(linked.has_value(), qPrintable(problem));
    QVERIFY(sameTable(*linked, before));
    // Without Success.
    QJsonObject withoutSuccess = whole;
    QJsonObject fewer = bases;
    fewer.remove(QStringLiteral("success"));
    withoutSuccess.insert(QStringLiteral("base"), fewer);
    const std::optional<ColourTable> green = loaded(withoutSuccess);
    QVERIFY2(green.has_value(), qPrintable(problem));
    QVERIFY(sameTable(*green, before));
    QCOMPARE(green->base(BaseColour::Success), dark ? QColor(0x27, 0xae, 0x60) : QColor(0x1e, 0x84, 0x49));
}

void TestUiThemeFile::aColourWithOpacityHasItsOpacityLast()
{
    // #rrggbbaa: written and read with the opacity last; #rrggbb is fully opaque.
    ColourTable table = ColourTable::dark();
    table.setColour(ColourRole::IconButtonHoverBackground, QColor(0xaa, 0xbb, 0xcc, 0x80));
    table.setBase(BaseColour::Accent, QColor(0x12, 0x34, 0x56, 0x40));
    const QString path = m_folder.filePath(QStringLiteral("opacity.json"));
    QString problem;
    QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    QVERIFY(holds(path, "own.icon_button_hover_background = #aabbcc80"));
    QVERIFY(holds(path, "base.accent = #12345640"));
    QCOMPARE(savedTheme(path).value(QStringLiteral("base")).toObject().value(QStringLiteral("background")).toString(),
             table.base(BaseColour::Background).name());
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QCOMPARE(loaded->colour(ColourRole::IconButtonHoverBackground), QColor(0xaa, 0xbb, 0xcc, 0x80));
    QCOMPARE(loaded->base(BaseColour::Accent), QColor(0x12, 0x34, 0x56, 0x40));
    QCOMPARE(loaded->base(BaseColour::Neutral).alpha(), 255);
}

void TestUiThemeFile::theTextOfFieldsAndOfListsAreSavedApart()
{
    for (const ColourRole role : {ColourRole::FieldText, ColourRole::ListText}) {
        const ColourRole other = role == ColourRole::FieldText ? ColourRole::ListText : ColourRole::FieldText;
        ColourTable table = ColourTable::dark();
        table.setColour(role, QColor(0x12, 0x34, 0x56));
        const QString path = m_folder.filePath(QStringLiteral("text-apart.json"));
        QString problem;
        QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
        const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
        QVERIFY2(loaded.has_value(), qPrintable(problem));
        QCOMPARE(loaded->ownColour(role), QColor(0x12, 0x34, 0x56));
        QVERIFY(!loaded->ownColour(other).isValid());
        QCOMPARE(loaded->colour(other), loaded->base(BaseColour::Text));
    }
}

void TestUiThemeFile::anOlderFilesTextInFieldsGivesBoth()
{
    // Before 3.1.44 one role was the text of fields and lists both (D-033).
    for (const QByteArray& line : {QByteArray("own.text_in_fields = #102030\n"), QByteArray("role.text_in_fields = #102030\n")}) {
        const QString path = m_folder.filePath(QStringLiteral("older-text.ini"));
        write(path, "[ui-theme]\ntheme = dark\n" + line);
        QString problem;
        const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
        QVERIFY2(loaded.has_value(), qPrintable(problem));
        QCOMPARE(loaded->ownColour(ColourRole::FieldText), QColor(0x10, 0x20, 0x30));
        QCOMPARE(loaded->ownColour(ColourRole::ListText), QColor(0x10, 0x20, 0x30));
    }
}

void TestUiThemeFile::theRowBordersOfAnOlderFileAreLeftOut()
{
    // Up to 3.1.44 the grey selected row had a border (D-034): its keys load without a problem and are not written.
    const QString path = m_folder.filePath(QStringLiteral("older-borders.ini"));
    write(path, "[ui-theme]\ntheme = dark\nown.selected_border = #102030\nown.hover_border = #102031\n"
                "role.selected_border = #102032\nrole.hover_border = #102033\nown.selected_fill = #102034\n");
    QString problem;
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(problem.isEmpty());
    QCOMPARE(loaded->ownColour(ColourRole::SelectedFill), QColor(0x10, 0x20, 0x34));
    const QString again = m_folder.filePath(QStringLiteral("without-borders.json"));
    QVERIFY2(saveUiTheme(again, *loaded, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    QVERIFY(!read(again).contains("selected_border"));
    QVERIFY(!read(again).contains("\"hover_border"));
}

namespace {

// The roles of the states of a tick box and a radio button whose key ends with `end`.
QList<ColourRole> stateRoles(const QString& end)
{
    QList<ColourRole> roles;
    for (int i = static_cast<int>(ColourRole::RadioOffBackground); i <= static_cast<int>(ColourRole::TickOnDisabledBorder); ++i) {
        if (chrono_quick::colourRoleKey(static_cast<ColourRole>(i)).endsWith(end))
            roles.append(static_cast<ColourRole>(i));
    }
    return roles;
}

} // namespace

void TestUiThemeFile::anOlderFilesTickBoxColoursGoToEveryState()
{
    // Before 3.1.46 every state had one background, one mark and one border, and there was no Line, strong (D-035).
    const QString path = m_folder.filePath(QStringLiteral("older-tick-boxes.ini"));
    QString problem;
    for (const QByteArray& kind : {QByteArray("own."), QByteArray("role.")}) {
        write(path, "[ui-theme]\ntheme = dark\n" + kind + "indicator_inside = #102030\n" + kind + "indicator_mark = #102031\n"
                        + kind + "indicator_border = #102032\n");
        const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
        QVERIFY2(loaded.has_value(), qPrintable(problem));
        const QList<ColourRole> backgrounds = stateRoles(QStringLiteral("_background"));
        const QList<ColourRole> borders = stateRoles(QStringLiteral("_border"));
        QCOMPARE(backgrounds.size(), 8);
        QCOMPARE(borders.size(), 8);
        for (const ColourRole role : backgrounds)
            QCOMPARE(loaded->ownColour(role), QColor(0x10, 0x20, 0x30));
        for (const ColourRole role : borders)
            QCOMPARE(loaded->ownColour(role), QColor(0x10, 0x20, 0x32));
        for (const ColourRole role : {ColourRole::RadioOnMark, ColourRole::TickOnMark})
            QCOMPARE(loaded->ownColour(role), QColor(0x10, 0x20, 0x31));
        for (const ColourRole role : {ColourRole::RadioOnDisabledMark, ColourRole::TickOnDisabledMark})
            QVERIFY(!loaded->ownColour(role).isValid());
    }
    // The border every file saved from a built-in theme names is nobody's choice: no own colours.
    for (const bool dark : {true, false}) {
        write(path, dark ? "[ui-theme]\ntheme = dark\nbase.line = #445566\nown.indicator_border = #8d8f92\n"
                         : "[ui-theme]\ntheme = light\nbase.line = #445566\nown.indicator_border = #909193\n");
        const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
        QVERIFY2(loaded.has_value(), qPrintable(problem));
        QCOMPARE(loaded->base(BaseColour::LineStrong), dark ? QColor(0x8d, 0x8f, 0x92) : QColor(0x90, 0x91, 0x93));
        for (const ColourRole role : stateRoles(QStringLiteral("_border")))
            QVERIFY(!loaded->ownColour(role).isValid());
    }
}

void TestUiThemeFile::theTickBoxColoursAreSavedAndRead()
{
    ColourTable table = ColourTable::light();
    table.setBase(BaseColour::LineStrong, QColor(0x01, 0x02, 0x03));
    const QList<ColourRole> roles = stateRoles(QString());
    QCOMPARE(roles.size(), 20);
    int blue = 4;
    for (const ColourRole role : roles)
        table.setColour(role, QColor(1, 2, blue++));
    const QString path = m_folder.filePath(QStringLiteral("tick-boxes.json"));
    QString problem;
    QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    QVERIFY(holds(path, "base.line_strong = #010203"));
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(sameTable(*loaded, table));
    // A border of the colour of Line, strong is an own colour when the file names it itself.
    table.setColour(ColourRole::TickOnBorder, table.base(BaseColour::LineStrong));
    QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    QCOMPARE(loadUiTheme(path, &problem)->ownColour(ColourRole::TickOnBorder), QColor(0x01, 0x02, 0x03));
}

void TestUiThemeFile::theSliderColoursAreSavedAndRead()
{
    ColourTable table = ColourTable::dark();
    int blue = 4;
    for (int i = static_cast<int>(ColourRole::SliderGroove); i <= static_cast<int>(ColourRole::SliderTickAlternateDisabled); ++i)
        table.setColour(static_cast<ColourRole>(i), QColor(1, 2, blue++));
    const QString path = m_folder.filePath(QStringLiteral("slider.json"));
    QString problem;
    QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    QVERIFY(holds(path, "own.slider_handle_border = "));
    QVERIFY(holds(path, "own.slider_tick_alternate_disabled = "));
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(sameTable(*loaded, table));
}

void TestUiThemeFile::theMenuTextColoursAreSavedAndRead()
{
    using enum ColourRole;
    ColourTable table = ColourTable::dark();
    int blue = 4;
    for (const ColourRole role : {MenuBarText, MenuBarTextDisabled, MenuText, MenuTextDisabled})
        table.setColour(role, QColor(1, 2, blue++));
    const QString path = m_folder.filePath(QStringLiteral("menus.json"));
    QString problem;
    QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    for (const char* key : {"own.menu_bar_text = ", "own.menu_bar_text_disabled = ", "own.menu_text = ", "own.menu_text_disabled = "})
        QVERIFY(holds(path, key));
    std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(sameTable(*loaded, table));
    // An older file has none of them: menus are written in the base colour Text, whatever the text of fields is; a
    // disabled text colour of its own reaches the disabled items.
    write(path, "[ui-theme]\ntheme = dark\nbase.text = #102030\nown.field_text = #405060\nown.text_disabled = #708090\n");
    loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QCOMPARE(loaded->colour(MenuText), QColor(0x10, 0x20, 0x30));
    QCOMPARE(loaded->colour(MenuBarText), QColor(0x10, 0x20, 0x30));
    QCOMPARE(loaded->colour(MenuTextDisabled), QColor(0x70, 0x80, 0x90));
    QCOMPARE(themeOf4071(false).ownColour(MenuText), QColor(0x23, 0x26, 0x29));
}

void TestUiThemeFile::theGroupTitleAndTheButtonStatesAreSavedAndRead()
{
    using enum ColourRole;
    ColourTable table = ColourTable::dark();
    int blue = 4;
    for (const ColourRole role : {GroupTitle, ButtonPressed, ButtonPressedBottom, ButtonDisabledTop, ButtonDisabledBottom, ButtonTextDisabled})
        table.setColour(role, QColor(1, 2, blue++));
    const QString path = m_folder.filePath(QStringLiteral("button-states.json"));
    QString problem;
    QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(sameTable(*loaded, table));
    // An older file looks the same: one pressed colour is both of the gradient, a disabled button is as it was.
    write(path, "[ui-theme]\ntheme = dark\nown.button_pressed = #102030\nown.button_top = #405060\nown.text_disabled = #708090\n"
                "own.text = #a0b0c0\n");
    loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QCOMPARE(loaded->colour(ButtonPressed), QColor(0x10, 0x20, 0x30));
    QCOMPARE(loaded->colour(ButtonPressedBottom), QColor(0x10, 0x20, 0x30));
    QCOMPARE(loaded->colour(ButtonDisabledTop), QColor(0x40, 0x50, 0x60));
    QCOMPARE(loaded->colour(ButtonTextDisabled), QColor(0x70, 0x80, 0x90));
    QCOMPARE(loaded->colour(GroupTitle), QColor(0xa0, 0xb0, 0xc0));
}

void TestUiThemeFile::aThemeIsTheSameInEveryFormat()
{
    const QByteArray json = R"({"ui-theme": {"program": "Test", "version": "1", "theme": "light",
        "base": {"accent": "#123456", "neutral": "#e0e1e2"}, "own": {"focus_ring": "#ff0000", "circle_background": "#aabbcc80", "later": "#010203"},
        "group": {"search/found": "#00ff00"}}, "editor-theme": {"keyword": "#ff0000"}})";
    const QByteArray jsonNow = QByteArray(json).replace(R"("group": {"search/found": "#00ff00"})", R"("applications": {"search": {"found": "#00ff00"}})");
    const QByteArray theme = R"(<ui-theme program="Test" version="1" theme="light">
        <!-- a remark --><base name="accent" colour="#123456"/><base name="neutral" colour="#e0e1e2"/>
        <own name="focus_ring" colour="#ff0000"/><own name="circle_background" colour="#aabbcc80"/><own name="later" colour="#010203"/>
        <group name="search/found" colour="#00ff00"/></ui-theme>)";
    const QByteArray xml = R"(<?xml version="1.0" encoding="UTF-8"?>
        <chrono-themes><editor-theme><keyword colour="#ff0000"/></editor-theme>)" + theme + "</chrono-themes>\n";
    const QByteArray ini = "# a remark\n[ui-theme]\nprogram = Test\nversion = 1\ntheme = light\nbase.accent = #123456\nbase.neutral = #e0e1e2\nown.focus_ring = #ff0000\n"
                           "own.circle_background = #aabbcc80\nown.later = #010203\ngroup.search/found = #00ff00\n[editor-theme]\nkeyword = #ff0000\n";
    ColourTable wanted = themeOf4071(false);
    // A file names every own colour: the built-in theme's own ones are gone.
    for (int i = 0; i < colourRoleCount; ++i)
        wanted.setColour(static_cast<ColourRole>(i), QColor());
    wanted.setBase(BaseColour::Accent, QColor(0x12, 0x34, 0x56));
    // "neutral" of a file without Secluded, which is from before 4.0.69, and Subdued halfway to it.
    wanted = withOlderLinks(wanted);
    wanted.setBase(BaseColour::Background, QColor(0xe0, 0xe1, 0xe2));
    wanted.setBase(BaseColour::Subdued, QColor(0xf0, 0xf0, 0xf1));
    wanted.setColour(ColourRole::FocusRing, QColor(0xff, 0, 0));
    // Its name from before 4.0.62, in all four formats.
    wanted.setColour(ColourRole::IconButtonHoverBackground, QColor(0xaa, 0xbb, 0xcc, 0x80));
    wanted.setColour(ColourRole::IconButtonHoverBorder, QColor(0xaa, 0xbb, 0xcc, 0x80));
    wanted.setColour(QStringLiteral("search"), QStringLiteral("found"), {std::nullopt, QColor(0, 0xff, 0)});
    // Whatever the file is called: its content says what it is. Some editors put a mark in front of the text.
    for (const char* ending : {"json", "xml", "ini", "txt"}) {
        for (const QByteArray& content : {json, jsonNow, xml, theme, ini, "\xEF\xBB\xBF" + json, "\n  " + json}) {
            const QString path = m_folder.filePath(QStringLiteral("any-format.") + QLatin1String(ending));
            write(path, content);
            QString problem;
            const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
            QVERIFY2(loaded.has_value(), qPrintable(problem));
            QVERIFY2(sameTable(*loaded, wanted), content.constData());
        }
    }
}

void TestUiThemeFile::aDamagedOrWrongFileIsRefused_data()
{
    QTest::addColumn<QByteArray>("content");
    QTest::addColumn<QString>("reason");
    QTest::newRow("cut-off JSON") << QByteArray("{\n\"ui-theme\": {\n\"theme\": \"dark\",\n\"own\": {") << QStringLiteral("line 4: this JSON cannot be read");
    QTest::newRow("cut-off XML") << QByteArray("<a>\n<ui-theme theme=\"dark\">\n<own name=") << QStringLiteral("line 3: this XML cannot be read");
    QTest::newRow("XML cut off after the theme") << QByteArray("<a>\n<ui-theme theme=\"dark\"/>\n") << QStringLiteral("this XML cannot be read");
    QTest::newRow("empty") << QByteArray() << QStringLiteral("holds no UI theme");
    QTest::newRow("JSON without a UI theme") << QByteArray("{\"editor-theme\": {}}") << QStringLiteral("holds no UI theme");
    QTest::newRow("XML without a UI theme") << QByteArray("<a><b/></a>") << QStringLiteral("holds no UI theme");
    QTest::newRow("JSON without dark or light") << QByteArray("{\"ui-theme\": {}}") << QStringLiteral("dark or light");
    QTest::newRow("XML without dark or light") << QByteArray("<ui-theme/>") << QStringLiteral("dark or light");
    QTest::newRow("JSON, neither dark nor light") << QByteArray("{\"ui-theme\": {\"theme\": \"blue\"}}") << QStringLiteral("\"theme = blue\" is not");
    QTest::newRow("JSON, a wrong colour") << QByteArray("{\"ui-theme\": {\"theme\": \"dark\", \"own\": {\"focus_ring\": \"nonsense\"}}}")
                                          << QStringLiteral("\"own.focus_ring = nonsense\" is not");
    QTest::newRow("JSON, a number for a colour") << QByteArray("{\"ui-theme\": {\"theme\": \"dark\", \"base\": {\"accent\": 5}}}")
                                                 << QStringLiteral("\"base.accent = 5\" is not");
    QTest::newRow("JSON, a colour for the colours") << QByteArray("{\"ui-theme\": {\"theme\": \"dark\", \"own\": \"#ff0000\"}}")
                                                    << QStringLiteral("\"own = #ff0000\" is not");
    // Links (D-045): no such base colour, a gradient for a colour without one, and a gradient's bottom of another gradient.
    QTest::newRow("JSON, a wrong link") << QByteArray("{\"ui-theme\": {\"theme\": \"dark\", \"follow\": {\"tab\": \"presnt\"}}}")
                                        << QStringLiteral("\"follow.tab = presnt\" is not");
    QTest::newRow("a gradient for a tab") << QByteArray("{\"ui-theme\": {\"theme\": \"dark\", \"follow\": {\"tab\": \"gradient_top\"}}}")
                                          << QStringLiteral("\"follow.tab = gradient_top\" is not");
    QTest::newRow("a plain colour for a button") << QByteArray("{\"ui-theme\": {\"theme\": \"dark\", \"follow\": {\"button_top\": \"accent\"}}}")
                                                 << QStringLiteral("\"follow.button_top = accent\" is not");
    QTest::newRow("two gradients") << QByteArray("{\"ui-theme\": {\"theme\": \"dark\", \"follow\": {\"button_top\": \"gradient_top\", "
                                                 "\"button_bottom\": \"gradient_pressed_bottom\"}}}")
                                   << QStringLiteral("\"follow.button_bottom = gradient_pressed_bottom\" is not");
    QTest::newRow("XML, a wrong link") << QByteArray("<ui-theme theme=\"dark\">\n<follow name=\"tab\" base=\"red\"/>\n</ui-theme>")
                                       << QStringLiteral("line 2: \"follow.tab = red\" is not");
    QTest::newRow("XML, a wrong colour") << QByteArray("<ui-theme theme=\"dark\">\n<own name=\"focus_ring\" colour=\"red\"/>\n</ui-theme>")
                                         << QStringLiteral("line 2: \"own.focus_ring = red\" is not");
}

void TestUiThemeFile::aDamagedOrWrongFileIsRefused()
{
    QFETCH(QByteArray, content);
    QFETCH(QString, reason);
    const QString path = m_folder.filePath(QStringLiteral("refused.json"));
    write(path, content);
    QString problem;
    QVERIFY(!loadUiTheme(path, &problem).has_value());
    QVERIFY2(problem.contains(reason), qPrintable(problem));
    QVERIFY2(problem.startsWith(path), qPrintable(problem));
}

void TestUiThemeFile::theBottomOfAPressedButtonWinsWhereverItStands()
{
    const QString path = m_folder.filePath(QStringLiteral("pressed.xml"));
    write(path, R"(<ui-theme theme="dark"><own name="button_pressed_bottom" colour="#010203"/><own name="button_pressed" colour="#040506"/></ui-theme>)");
    QString problem;
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QCOMPARE(loaded->ownColour(ColourRole::ButtonPressed), QColor(4, 5, 6));
    QCOMPARE(loaded->ownColour(ColourRole::ButtonPressedBottom), QColor(1, 2, 3));
}

void TestUiThemeFile::aFileOf4068KeepsItsLookAndItsLinks_data()
{
    QTest::addColumn<QString>("name");
    for (const char* name : {"dark.json", "light.json", "links-and-own-colours.json"})
        QTest::newRow(name) << QString::fromLatin1(name);
}

void TestUiThemeFile::aFileOf4068KeepsItsLookAndItsLinks()
{
    // Files 4.0.68 saved, and the colour every role had in it (looks.json) (D-062).
    QFETCH(QString, name);
    const QString folder = QFINDTESTDATA("ui-themes-4.0.68");
    const QString path = folder + QLatin1Char('/') + name;
    const QByteArray before = read(path);
    const QJsonObject look = QJsonDocument::fromJson(read(folder + QStringLiteral("/looks.json"))).object().value(name).toObject();
    QCOMPARE(look.size(), colourRoleCount);
    QString problem;
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    const QHash<QString, QString> moved{{QStringLiteral("subdued"), QStringLiteral("secluded")},
                                        {QStringLiteral("neutral"), QStringLiteral("background")},
                                        {QStringLiteral("present"), QStringLiteral("neutral")},
                                        {QStringLiteral("emphasized"), QStringLiteral("featured")},
                                        {QStringLiteral("prominent"), QStringLiteral("featured")}};
    const QStringList gone{QStringLiteral("emphasized"), QStringLiteral("prominent")};
    const QJsonObject theme = savedTheme(path);
    const QJsonObject follow = theme.value(QStringLiteral("follow")).toObject();
    const QJsonObject own = theme.value(QStringLiteral("own")).toObject();
    const QJsonObject bases = theme.value(QStringLiteral("base")).toObject();
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        const QString key = colourRoleKey(role);
        QVERIFY2(uiThemeColourText(loaded->colour(role)) == look.value(key).toString(), qPrintable(key));
        const QString link = follow.value(key).toString();
        QCOMPARE(baseColourKey(loaded->followed(role)), moved.value(link, link));
        // An own colour where it had one, and where it followed Emphasized or Prominent.
        QCOMPARE(loaded->ownColour(role).isValid(), own.contains(key) || gone.contains(link));
    }
    for (auto base = bases.begin(); base != bases.end(); ++base) {
        if (!gone.contains(base.key()))
            QCOMPARE(uiThemeColourText(loaded->base(*chrono_quick::baseColourFromKey(moved.value(base.key(), base.key())))), base.value().toString());
    }
    const QColor secluded = loaded->base(BaseColour::Secluded), subdued = loaded->base(BaseColour::Subdued), background = loaded->base(BaseColour::Background);
    QVERIFY(std::abs(2 * subdued.red() - secluded.red() - background.red()) <= 1);
    QVERIFY(std::abs(2 * subdued.green() - secluded.green() - background.green()) <= 1);
    QVERIFY(std::abs(2 * subdued.blue() - secluded.blue() - background.blue()) <= 1);
    // Opening changes nothing in the file. Saved, it has the new form and reads back the same.
    QCOMPARE(read(path), before);
    const QString saved = m_folder.filePath(QStringLiteral("saved-") + name);
    QVERIFY2(saveUiTheme(saved, *loaded, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    const QStringList names = savedTheme(saved).value(QStringLiteral("base")).toObject().keys();
    QCOMPARE(names.size(), baseColourCount);
    QVERIFY(names.contains(QStringLiteral("secluded")) && !names.contains(QStringLiteral("present")) && !names.contains(QStringLiteral("emphasized"))
            && !names.contains(QStringLiteral("prominent")));
    const std::optional<ColourTable> again = loadUiTheme(saved, &problem);
    QVERIFY2(again.has_value(), qPrintable(problem));
    QVERIFY(sameTable(*again, *loaded));
}

void TestUiThemeFile::aFileOf4070KeepsItsLookWithoutProminent_data()
{
    QTest::addColumn<QString>("name");
    for (const char* name : {"dark.json", "light.json", "links-and-own-colours.json", "no-row-follows-prominent.json"})
        QTest::newRow(name) << QString::fromLatin1(name);
}

void TestUiThemeFile::aFileOf4070KeepsItsLookWithoutProminent()
{
    // Files 4.0.70 saved, and the colour every role had in it (looks.json) (D-064).
    QFETCH(QString, name);
    const QString prominent = QStringLiteral("prominent");
    const QString folder = QFINDTESTDATA("ui-themes-4.0.70");
    const QString path = folder + QLatin1Char('/') + name;
    const QByteArray before = read(path);
    const QJsonObject look = QJsonDocument::fromJson(read(folder + QStringLiteral("/looks.json"))).object().value(name).toObject();
    QCOMPARE(look.size(), colourRoleCount);
    QString problem;
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    const QJsonObject theme = savedTheme(path);
    const QJsonObject follow = theme.value(QStringLiteral("follow")).toObject();
    const QJsonObject own = theme.value(QStringLiteral("own")).toObject();
    const QJsonObject bases = theme.value(QStringLiteral("base")).toObject();
    QVERIFY(bases.contains(prominent));
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        const QString key = colourRoleKey(role);
        QVERIFY2(uiThemeColourText(loaded->colour(role)) == look.value(key).toString(), qPrintable(key));
        const QString link = follow.value(key).toString();
        QCOMPARE(baseColourKey(loaded->followed(role)), link == prominent ? QStringLiteral("featured") : link);
        QCOMPARE(loaded->ownColour(role).isValid(), own.contains(key) || link == prominent);
        // The themes of 4.0.71 look as they did.
        if (name == QLatin1String("dark.json") || name == QLatin1String("light.json"))
            QCOMPARE(uiThemeColourText((loaded->isDark() ? themeOf4071(true) : themeOf4071(false)).colour(role)), look.value(key).toString());
    }
    for (auto base = bases.begin(); base != bases.end(); ++base) {
        if (base.key() != prominent)
            QCOMPARE(uiThemeColourText(loaded->base(*chrono_quick::baseColourFromKey(base.key()))), base.value().toString());
    }
    // Opening changes nothing in the file. Saved, it has the new form and reads back the same.
    QCOMPARE(read(path), before);
    const QString saved = m_folder.filePath(QStringLiteral("saved-4070-") + name);
    QVERIFY2(saveUiTheme(saved, *loaded, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    QVERIFY(!read(saved).contains("prominent"));
    const std::optional<ColourTable> again = loadUiTheme(saved, &problem);
    QVERIFY2(again.has_value(), qPrintable(problem));
    QVERIFY(sameTable(*again, *loaded));
}

void TestUiThemeFile::aRowWithoutALinkFollowedProminent()
{
    // A file that names Prominent and leaves out the link of its two rows: they followed it. Without Prominent they follow Featured.
    const QString path = m_folder.filePath(QStringLiteral("no-links.json"));
    QString problem;
    for (const bool named : {true, false}) {
        write(path, QByteArray(R"({"ui-theme": {"theme": "dark", "base": {"secluded": "#070809", "featured": "#010203")")
                        + (named ? R"(, "prominent": "#040506")" : "") + "}}}");
        const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
        QVERIFY2(loaded.has_value(), qPrintable(problem));
        for (const ColourRole role : {ColourRole::SelectedFill, ColourRole::GroupRowBackground}) {
            QCOMPARE(loaded->followed(role), BaseColour::Featured);
            QCOMPARE(loaded->ownColour(role).isValid(), named);
            QCOMPARE(loaded->colour(role), named ? QColor(4, 5, 6) : QColor(1, 2, 3));
        }
        QVERIFY(!loaded->ownColour(ColourRole::SelectedTab).isValid());
    }
}

void TestUiThemeFile::aNewFileKnowsNoOlderShades()
{
    // Secluded among the base colours or the links makes a file a new one, whatever its version says: "neutral" is Neutral.
    const QString path = m_folder.filePath(QStringLiteral("new-shades.json"));
    QString problem;
    for (const char* secluded : {R"("base": {"neutral": "#010203", "present": "#040506", "secluded": "#070809"})",
                                 R"("base": {"neutral": "#010203"}, "follow": {"tab": "secluded"})"}) {
        write(path, QByteArray(R"({"ui-theme": {"theme": "dark", "version": "4.0.68", )") + secluded + "}}");
        const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
        QVERIFY2(loaded.has_value(), qPrintable(problem));
        QCOMPARE(loaded->base(BaseColour::Neutral), QColor(1, 2, 3));
        QCOMPARE(loaded->base(BaseColour::Background), themeOf4071(true).base(BaseColour::Background));
        QCOMPARE(loaded->followed(ColourRole::TickOnBackground), BaseColour::Subdued);
        QVERIFY(!loaded->ownColour(ColourRole::SelectedFill).isValid());
    }
    for (const char* gone : {"present", "emphasized"}) {
        write(path, QByteArray(R"({"ui-theme": {"theme": "dark", "base": {"secluded": "#070809"}, "follow": {"tab": ")") + gone + "\"}}}");
        QVERIFY(!loadUiTheme(path, &problem).has_value());
        QVERIFY2(problem.contains(QLatin1String(gone)), qPrintable(problem));
    }
}

void TestUiThemeFile::anOlderFileLooksTheSame_data()
{
    QTest::addColumn<QString>("folder");
    QTest::addColumn<QString>("name");
    for (const char* name : {"dark.json", "light.json", "no-own-colours.json", "own-button.json", "before-3.1.26.ini", "by-hand.xml"})
        QTest::addRow("3.1.50 %s", name) << QFINDTESTDATA("ui-themes-3.1.50") << QString::fromLatin1(name);
    for (const char* name : {"dark.json", "light.json", "rows-that-follow-rows.json", "rows-before-4.0.51.json"})
        QTest::addRow("4.0.51 %s", name) << QFINDTESTDATA("ui-themes-4.0.51") << QString::fromLatin1(name);
}

void TestUiThemeFile::anOlderFileLooksTheSame()
{
    // Files of the version of their folder and before, and the colour every role had in that version (looks.json).
    QFETCH(QString, folder);
    QFETCH(QString, name);
    const QJsonObject look = QJsonDocument::fromJson(read(folder + QStringLiteral("/looks.json"))).object().value(name).toObject();
    QCOMPARE(look.size(), colourRoleCount - newRoles);
    QString problem;
    const std::optional<ColourTable> loaded = loadUiTheme(folder + QLatin1Char('/') + name, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        const QString text = uiThemeColourText(loaded->colour(role));
        QVERIFY2(text == lookOf(look, *loaded, role), qPrintable(colourRoleKey(role) + QStringLiteral(" is ") + text));
    }
}

void TestUiThemeFile::theThemesOf4071LookAsIn3150()
{
    const QJsonObject looks = QJsonDocument::fromJson(read(QFINDTESTDATA("ui-themes-3.1.50/looks.json"))).object();
    for (const ColourTable& table : {themeOf4071(true), themeOf4071(false)}) {
        const QJsonObject look = looks.value(table.isDark() ? QStringLiteral("dark.json") : QStringLiteral("light.json")).toObject();
        QCOMPARE(look.size(), colourRoleCount - newRoles);
        for (int i = 0; i < colourRoleCount; ++i) {
            const auto role = static_cast<ColourRole>(i);
            // The inside of the radio buttons and checkboxes has a shade of its own since 4.0.69 (D-062).
            const QString wanted = table.followed(role) == BaseColour::Subdued ? uiThemeColourText(table.base(BaseColour::Subdued)) : lookOf(look, table, role);
            QVERIFY2(uiThemeColourText(table.colour(role)) == wanted, qPrintable(colourRoleKey(role)));
        }
    }
    // Their files of 3.1.50 load as the themes themselves, with the same own colours.
    QString problem;
    QVERIFY(sameTable(*loadUiTheme(QFINDTESTDATA("ui-themes-3.1.50/dark.json"), &problem), withOlderLinks(themeOf4071(true))));
    QVERIFY(sameTable(*loadUiTheme(QFINDTESTDATA("ui-themes-3.1.50/light.json"), &problem), withOlderLinks(themeOf4071(false))));
}

void TestUiThemeFile::anIconButtonOfAnOlderFileLooksTheSame()
{
    using enum ColourRole;
    // The circle under the mouse now has a border, of its own colour; a button that is not under it shows the window (D-054).
    const char* const colours[] = {"\"own\": {\"circle_background\": \"#010203\", \"circle_border\": \"#040506\", \"window_background\": \"#070809\"}",
                                   "\"role\": {\"circle_background\": \"#010203\", \"circle_border\": \"#040506\", \"window_background\": \"#070809\"}"};
    for (const char* const part : colours) {
        const QByteArray json = QByteArray("{\"ui-theme\": {\"theme\": \"dark\", ") + part + "}}";
        const QByteArray kind = part[1] == 'o' ? "own" : "role";
        const QByteArray ini = "[ui-theme]\ntheme = dark\n" + kind + ".circle_background = #010203\n" + kind + ".circle_border = #040506\n" + kind + ".window_background = #070809\n";
        const QByteArray xml = "<ui-theme theme=\"dark\"><" + kind + " name=\"circle_background\" colour=\"#010203\"/><" + kind
            + " name=\"circle_border\" colour=\"#040506\"/><" + kind + " name=\"window_background\" colour=\"#070809\"/></ui-theme>";
        for (const QByteArray& content : {json, ini, xml}) {
            const QString path = m_folder.filePath(QStringLiteral("older-icon-button"));
            write(path, content);
            QString problem;
            const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
            QVERIFY2(loaded.has_value(), qPrintable(problem));
            for (const ColourRole role : {IconButtonHoverBackground, IconButtonHoverBorder})
                QCOMPARE(loaded->colour(role), QColor(1, 2, 3));
            QCOMPARE(loaded->colour(IconButtonActiveBorder), QColor(4, 5, 6));
            for (const ColourRole role : {IconButtonBackground, IconButtonBorder, IconButtonActiveBackground})
                QCOMPARE(loaded->colour(role), QColor(7, 8, 9));
        }
    }
    // The links of such a file, too.
    const QString path = m_folder.filePath(QStringLiteral("older-links.json"));
    write(path, R"({"ui-theme": {"theme": "dark", "follow": {"circle_background": "accent", "circle_border": "critical", "window_background": "subdued"}}})");
    QString problem;
    std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    for (const ColourRole role : {IconButtonHoverBackground, IconButtonHoverBorder})
        QCOMPARE(loaded->followed(role), BaseColour::Accent);
    QCOMPARE(loaded->followed(IconButtonActiveBorder), BaseColour::Critical);
    for (const ColourRole role : {IconButtonBackground, IconButtonBorder, IconButtonActiveBackground})
        QCOMPARE(loaded->followed(role), BaseColour::Secluded);
    // A file of this version names the Icon button: its window says nothing about it.
    write(path, R"({"ui-theme": {"theme": "dark", "own": {"window_background": "#070809"}, "follow": {"icon_button_background": "neutral"}}})");
    loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(!loaded->ownColour(IconButtonBackground).isValid());
}

void TestUiThemeFile::aFileOfThisVersionGetsNoOwnColours()
{
    // All base colours different and nothing own: read as it stands, no colour kept from before.
    ColourTable table = ColourTable::dark();
    for (int i = 0; i < colourRoleCount; ++i)
        table.setColour(static_cast<ColourRole>(i), QColor());
    for (int i = 0; i < baseColourCount; ++i)
        table.setBase(static_cast<BaseColour>(i), QColor(10 + i, 100, 200 - i));
    const QString path = m_folder.filePath(QStringLiteral("no-own.json"));
    QString problem;
    QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(sameTable(*loaded, table));
}

void TestUiThemeFile::theLinksAreSavedAndRead()
{
    // Every link is in the file, the standard ones too (D-045).
    ColourTable table = ColourTable::light();
    table.setFollowed(ColourRole::Tab, BaseColour::Critical);
    table.setFollowed(ColourRole::HeaderTop, BaseColour::GradientPressedTop);
    table.setFollowed(ColourRole::HeaderBottom, BaseColour::GradientPressedBottom);
    const QString path = m_folder.filePath(QStringLiteral("links.json"));
    QString problem;
    QVERIFY2(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
    const QJsonObject links = savedTheme(path).value(QStringLiteral("follow")).toObject();
    QCOMPARE(links.size(), colourRoleCount);
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        QCOMPARE(links.value(colourRoleKey(role)).toString(), baseColourKey(table.followed(role)));
    }
    const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
    QVERIFY2(loaded.has_value(), qPrintable(problem));
    QVERIFY(sameTable(*loaded, table));
}

void TestUiThemeFile::aLinkLeftOutIsTheStandardOne()
{
    // An unknown role is left alone, and a shade may have its name from before 4.0.51. JSON and XML alike.
    const QByteArray contents[] = {
        R"({"ui-theme": {"theme": "dark", "own": {"text": "#010203"}, "follow": {"tab": "raised", "no_such_role": "accent", "text_link": "critical"}}})",
        R"(<ui-theme theme="dark"><own name="text" colour="#010203"/><follow name="tab" base="raised"/><follow name="no_such_role" base="accent"/><follow name="text_link" base="critical"/></ui-theme>)",
    };
    for (const QByteArray& content : contents) {
        const QString path = m_folder.filePath(QStringLiteral("some-links.json"));
        write(path, content);
        QString problem;
        const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
        QVERIFY2(loaded.has_value(), qPrintable(problem));
        for (int i = 0; i < colourRoleCount; ++i) {
            const auto role = static_cast<ColourRole>(i);
            QCOMPARE(loaded->followed(role), role == ColourRole::Tab         ? BaseColour::Neutral
                                                 : role == ColourRole::TextLink ? BaseColour::Critical
                                                                                : withOlderLinks(themeOf4071(true)).followed(role));
        }
        // A file with links is no older file: Group title has no colour of its own because Text has one.
        QVERIFY(!loaded->ownColour(ColourRole::GroupTitle).isValid());
    }
}

void TestUiThemeFile::anApplicationBringsItsOwnColours()
{
    const QString dark = m_folder.filePath(QStringLiteral("ui-theme-dark.json"));
    const QString light = m_folder.filePath(QStringLiteral("ui-theme-light.json"));
    write(dark, R"({"ui-theme": {"theme": "dark", "applications": {"letters": {"stamp": "#a01020", "seal": "accent"}}}})");
    write(light, R"({"ui-theme": {"theme": "light", "applications": {"letters": {"stamp": "#ff8090", "seal": "warning"}}}})");
    const QString letters = QStringLiteral("letters");
    const QString stamp = QStringLiteral("stamp");
    const QString seal = QStringLiteral("seal");
    QVERIFY(!ColourTable::dark().colour(letters, stamp).isValid());
    useApplicationColours(dark, light);
    ColourTable table = ColourTable::dark();
    QCOMPARE(table.colour(letters, stamp), QColor(0xa0, 0x10, 0x20));
    QCOMPARE(ColourTable::light().colour(letters, stamp), QColor(0xff, 0x80, 0x90));
    QCOMPARE(ColourTable::light().colour(letters, seal), ColourTable::light().base(BaseColour::Warning));
    // One that follows a base colour goes along with it.
    table.setBase(BaseColour::Accent, QColor(1, 2, 3));
    QCOMPARE(table.colour(letters, seal), QColor(1, 2, 3));
    QVERIFY(!table.colour(letters, QStringLiteral("ink")).isValid());
    QVERIFY(!table.colour(QStringLiteral("parcels"), stamp).isValid());
    // What a theme gives itself wins, and only for that colour.
    table.setColour(letters, stamp, {BaseColour::Success, {}});
    QCOMPARE(table.colour(letters, stamp), table.base(BaseColour::Success));
    QCOMPARE(table.colour(letters, seal), QColor(1, 2, 3));
    // A theme holds only what it gives itself, not what came with the application.
    QCOMPARE(table.applicationColours().size(), 1);
}

void TestUiThemeFile::theColoursOfApplicationsKeepTheirOrder()
{
    const QStringList names{QStringLiteral("zebra/stripe"), QStringLiteral("zebra/eye \"left\""), QStringLiteral("zebra/belly"), QStringLiteral("ant/leg"), QStringLiteral("ant/\u00e9l\u00e9gant")};
    const QString path = m_folder.filePath(QStringLiteral("order.json"));
    write(path, QStringLiteral(R"({"other": {"applications": {"zebra": {"belly": "x"}}}, "ui-theme": {"applications": {"zebra": {"stripe": "#010203", "eye \"left\"": "accent",
        "belly": "#01020380"}, "ant": {"leg": "warning", "\u00e9l\u00e9gant": "#0a0b0c"}}, "theme": "dark"}})").toUtf8());
    QString problem;
    std::optional<ColourTable> table = loadUiTheme(path, &problem);
    QVERIFY2(table.has_value(), qPrintable(problem));
    QCOMPARE(table->applicationColourNames(), names);
    for (int time = 0; time < 2; ++time) {
        QVERIFY2(saveUiTheme(path, *table, QStringLiteral("Test"), QStringLiteral("1"), &problem), qPrintable(problem));
        const std::optional<ColourTable> again = loadUiTheme(path, &problem);
        QVERIFY2(again.has_value(), qPrintable(problem));
        QCOMPARE(again->applicationColourNames(), names);
        QVERIFY(sameTable(*again, *table));
    }
    // The order makes no other theme of it.
    ColourTable other(true);
    ColourTable same(true);
    other.setColour(QStringLiteral("a"), QStringLiteral("1"), {BaseColour::Text, {}});
    other.setColour(QStringLiteral("a"), QStringLiteral("2"), {BaseColour::Text, {}});
    same.setColour(QStringLiteral("a"), QStringLiteral("2"), {BaseColour::Text, {}});
    same.setColour(QStringLiteral("a"), QStringLiteral("1"), {BaseColour::Text, {}});
    QVERIFY(other == same);
    const QString xml = m_folder.filePath(QStringLiteral("order.xml"));
    write(xml, R"(<ui-theme theme="dark"><group name="b/z" colour="#010203"/><group name="b/a" colour="#010203"/><group name="a/x" colour="#010203"/></ui-theme>)");
    table = loadUiTheme(xml, &problem);
    QVERIFY2(table.has_value(), qPrintable(problem));
    QCOMPARE(table->applicationColourNames(), QStringList({QStringLiteral("b/z"), QStringLiteral("b/a"), QStringLiteral("a/x")}));
}

void TestUiThemeFile::partsForAProgramAloneAreSavedAndLeftAloneAtReading()
{
    // The UI Theme Editor's HSV table (D-046): the theme is the same with and without it, whatever it holds.
    ColourTable table = ColourTable::dark();
    table.setColour(ColourRole::FocusRing, QColor(0xab, 0xcd, 0xef));
    const QString plain = m_folder.filePath(QStringLiteral("without-parts.json"));
    const QString path = m_folder.filePath(QStringLiteral("with-parts.json"));
    QString problem;
    QVERIFY(saveUiTheme(plain, table, QStringLiteral("Test"), QStringLiteral("1"), &problem));
    const QJsonObject parts[] = {
        {{QStringLiteral("color-space"), QStringLiteral("hsv")},
         {QStringLiteral("hsv"), QJsonObject{{QStringLiteral("base"), QJsonObject{{QStringLiteral("accent"), QStringLiteral("1, 2, 3")}}}}}},
        {{QStringLiteral("color-space"), QStringLiteral("no such")}, {QStringLiteral("hsv"), QStringLiteral("damaged")}},
        // None takes the place of a part of the theme.
        {{QStringLiteral("base"), QJsonObject{{QStringLiteral("accent"), QStringLiteral("#010203")}}}},
    };
    for (const QJsonObject& added : parts) {
        QVERIFY(saveUiTheme(path, table, QStringLiteral("Test"), QStringLiteral("1"), &problem, added));
        const std::optional<ColourTable> loaded = loadUiTheme(path, &problem);
        QVERIFY2(loaded.has_value(), qPrintable(problem));
        QVERIFY(sameTable(*loaded, table));
        for (const char* part : {"base", "own", "follow"})
            QCOMPARE(savedTheme(path).value(QLatin1String(part)), savedTheme(plain).value(QLatin1String(part)));
        for (auto part = added.begin(); part != added.end(); ++part) {
            if (part.key() != QLatin1String("base"))
                QCOMPARE(savedTheme(path).value(part.key()), part.value());
        }
    }
}

QTEST_MAIN(TestUiThemeFile)
#include "test_ui_theme_file.moc"
