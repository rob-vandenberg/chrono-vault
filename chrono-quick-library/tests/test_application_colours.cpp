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
#include "click_to_find.h"
#include "editor_settings.h"
#include "element_roles.h"
#include "role_layout.h"
#include "theme_editor.h"

#include "chrono_quick/look/ui_theme_file.h"
#include "chrono_quick/program/c_program.h"
#include "chrono_quick/program/qt_arguments.h"

#include <QGuiApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QQmlApplicationEngine>
#include <QQmlExtensionPlugin>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSettings>
#include <QTemporaryDir>
#include <QtTest>

#include <algorithm>
#include <functional>
#include <memory>

// --- Version ------------------------------------------------------------
// test_application_colours.cpp 0.0.21

// --- Version history ----------------------------------------------------
// v0.0.21: Colours that a program no longer has are not shown, and stay in the theme
// v0.0.18: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)
Q_IMPORT_QML_PLUGIN(Chrono_UiThemeEditorPlugin)

using namespace chrono_quick;
using namespace Qt::StringLiterals;

// The colours that only an application has, in the UI Theme Editor.
class TestApplicationColours : public QObject
{
    Q_OBJECT

private slots:
    void aFileGivesItsSections();
    void aChangeIsSavedAndComesBack_data();
    void aChangeIsSavedAndComesBack();
    void numbersThatDoNotFitAreLeftOut();
    void aHandedOverApplicationIsInEveryTheme();
    void coloursTheProgramNoLongerHasAreHidden_data();
    void coloursTheProgramNoLongerHasAreHidden();
    void wrongFilesOfAnApplicationAreRefused();
    void theOpenSectionStaysValid();
    void theFilesOfAnApplicationItself();
    void aClickInAWindowOfTheProgram();

private:
    QString write(const QString& name, const QByteArray& text)
    {
        const QString path = m_folder.filePath(name);
        QDir().mkpath(QFileInfo(path).absolutePath());
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly) || file.write(text) != text.size())
            qFatal("%s can't be written", qPrintable(path));
        return path;
    }
    // A theme file with these applications, as JSON text.
    QString theme(const QString& name, bool dark, const QByteArray& applications)
    {
        return write(name, "{\"ui-theme\": {\"theme\": \"" + QByteArray(dark ? "dark" : "light") + "\", \"applications\": " + applications + "}}");
    }
    static QByteArray read(const QString& path)
    {
        QFile file(path);
        return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
    }
    // The groups at the left below the library's own.
    static QStringList sections(const ThemeEditor& editor)
    {
        QStringList names;
        for (const QVariant& group : editor.groups().sliced(roleGroups().size() + 1))
            names << group.toMap().value(u"name"_s).toString();
        return names;
    }
    static QVariantMap firstBox(const ThemeEditor& editor) { return editor.page().value(u"boxes"_s).toList().value(0).toMap(); }
    // The names in the file of the rows shown.
    static QStringList rows(const ThemeEditor& editor, bool foundOnly = false)
    {
        QStringList names;
        for (const QVariant& box : editor.page().value(u"boxes"_s).toList()) {
            for (const QVariant& row : box.toMap().value(u"rows"_s).toList()) {
                if (!foundOnly || row.toMap().value(u"isFound"_s).toBool())
                    names << row.toMap().value(u"codes"_s).toString();
            }
        }
        return names;
    }
    static void openSection(ThemeEditor& editor, int index = 0) { editor.setGroup(static_cast<int>(roleGroups().size()) + 1 + index); }
    static QVariantMap numbers(double hue, double saturation, double value)
    {
        return {{u"hue"_s, hue}, {u"saturation"_s, saturation}, {u"value"_s, value}, {u"alpha"_s, 255}};
    }

    QTemporaryDir m_folder;
};

const QByteArray gauges = R"({"flight-deck": {"needle": "#ff0000", "gauge_blue": "#102030", "dial": "accent"}})";

void TestApplicationColours::aFileGivesItsSections()
{
    ThemeEditor editor(nullptr);
    QCOMPARE(sections(editor), QStringList());
    QCOMPARE(editor.open(theme(u"two.json"_s, true, R"({"zoo-keeper": {"tiger": "#ff8000", "bear": "warning"}, "atlas": {"sea": "#0000ff"}})"), 1), QString());
    QCOMPARE(sections(editor), QStringList({u"Zoo Keeper"_s, u"Atlas"_s}));
    QCOMPARE(editor.groups().at(roleGroups().size()).toMap().value(u"name"_s).toString(), u"Frames"_s);
    openSection(editor);
    QCOMPARE(rows(editor), QStringList({u"tiger"_s, u"bear"_s}));
    QVERIFY(firstBox(editor).value(u"isPlain"_s).toBool());
    QCOMPARE(firstBox(editor).value(u"rows"_s).toList().at(0).toMap().value(u"name"_s).toString(), u"Tiger"_s);
    QVERIFY(editor.isOwn(u"application/zoo-keeper/tiger"_s));
    QCOMPARE(editor.followed(u"application/zoo-keeper/bear"_s), u"base/warning"_s);
    QVERIFY(editor.canChange() && editor.canTick());
    openSection(editor, 1);
    QCOMPARE(rows(editor), QStringList({u"sea"_s}));
    // The colours of the library stay editable.
    for (const int group : {0, 1}) {
        editor.setGroup(group);
        QVERIFY(editor.canChange());
    }
    // A base colour takes along what follows it.
    editor.tryColour(u"base/warning"_s, numbers(100, 100, 100));
    QCOMPARE(editor.colour(u"application/zoo-keeper/bear"_s), editor.colour(u"base/warning"_s));
}

void TestApplicationColours::aChangeIsSavedAndComesBack_data()
{
    QTest::addColumn<int>("space");
    QTest::newRow("HSV") << 0;
    QTest::newRow("RGB") << 1;
}

void TestApplicationColours::aChangeIsSavedAndComesBack()
{
    QFETCH(const int, space);
    const QString path = theme(u"change-%1.json"_s.arg(space), true, gauges);
    const QString needle = u"application/flight-deck/needle"_s;
    const QString dial = u"application/flight-deck/dial"_s;
    ThemeEditor editor(nullptr);
    QCOMPARE(editor.open(path, 1), QString());
    openSection(editor);
    const QVariantMap before = editor.hsv(needle);
    // So dark that red, green and blue alone don't give these numbers back.
    const QVariantMap hsv = numbers(213, 101, 9);
    editor.tryColour(needle, hsv);
    editor.keep();
    QVERIFY(editor.isUnsaved(true));
    editor.undo();
    QCOMPARE(editor.hsv(needle), before);
    QVERIFY(!editor.isUnsaved(true));
    editor.redo();
    QCOMPARE(editor.hsv(needle), hsv);
    editor.resetToDefaults();
    QCOMPARE(editor.hsv(needle), before);
    editor.tryColour(needle, hsv);
    editor.keep();
    editor.follow({dial}, u"base/success"_s);
    editor.tick({u"application/flight-deck/gauge_blue"_s}, false);
    editor.tick({u"application/flight-deck/gauge_blue"_s}, true);
    editor.tryColour(u"base/accent"_s, numbers(10, 20, 30));
    editor.keep();
    const QColor colour = editor.colour(needle);
    const QColor blue = editor.colour(u"application/flight-deck/gauge_blue"_s);
    QCOMPARE(editor.save(path, space), QString());
    QVERIFY(!editor.isUnsaved(true));

    ThemeEditor again(nullptr);
    QCOMPARE(again.open(path, space), QString());
    openSection(again);
    QCOMPARE(rows(again), QStringList({u"needle"_s, u"gauge_blue"_s, u"dial"_s}));
    QCOMPARE(again.colour(needle), colour);
    QCOMPARE(again.hsv(needle), hsv);
    QCOMPARE(again.colour(u"application/flight-deck/gauge_blue"_s), blue);
    QCOMPARE(again.followed(dial), u"base/success"_s);
    QCOMPARE(again.hsv(u"base/accent"_s), numbers(10, 20, 30));
    QVERIFY(!again.isUnsaved(true));
    // Tick all is one step for this list alone.
    again.tickAll(true);
    QVERIFY(again.isOwn(dial));
    QVERIFY(!again.isOwn(u"role/text"_s));
    again.undo();
    QVERIFY(!again.isOwn(dial));
}

void TestApplicationColours::numbersThatDoNotFitAreLeftOut()
{
    const QString needle = u"application/flight-deck/needle"_s;
    const QByteArray start = R"({"ui-theme": {"theme": "dark", "color-space": "hsv", "applications": {"flight-deck": {"needle": "#ff0000", "dial": "accent"}}, "hsv": {"base": {}, "own": {})";
    ThemeEditor editor(nullptr);
    // An older file has none for the application.
    QCOMPARE(editor.open(write(u"older.json"_s, start + "}}}"), 0), QString());
    QCOMPARE(editor.colour(needle), QColor(255, 0, 0));
    QCOMPARE(editor.followed(u"application/flight-deck/dial"_s), u"base/accent"_s);
    // The colour was changed by hand later, or made to follow.
    QCOMPARE(editor.open(write(u"by-hand.json"_s, start + R"(, "applications": {"flight-deck": {"needle": "120, 255, 255", "dial": "120, 255, 255", "gone": "1, 2, 3"}}}}})"), 0), QString());
    QCOMPARE(editor.colour(needle), QColor(255, 0, 0));
    QVERIFY(!editor.isOwn(u"application/flight-deck/dial"_s));
    openSection(editor);
    QCOMPARE(rows(editor), QStringList({u"needle"_s, u"dial"_s}));
    const QString damaged = write(u"damaged.json"_s, start + R"(, "applications": {"flight-deck": {"needle": "red"}}}}})");
    QVERIFY(editor.open(damaged, 0).contains(u"flight-deck/needle"_s));
    QCOMPARE(editor.open(damaged, 1), QString());
}

void TestApplicationColours::aHandedOverApplicationIsInEveryTheme()
{
    const QString dark = theme(u"handed-dark.json"_s, true, gauges);
    const QString light = theme(u"handed-light.json"_s, false, R"({"flight-deck": {"dial": "accent", "gauge_blue": "#a0b0c0", "needle": "#800000"}})");
    const QString needle = u"application/flight-deck/needle"_s;
    const QString blue = u"application/flight-deck/gauge_blue"_s;
    const QStringList all{u"needle"_s, u"gauge_blue"_s, u"dial"_s};
    ThemeEditor editor(nullptr);
    QCOMPARE(editor.useApplicationThemes(dark, light), QString());
    const auto isUnchanged = [&editor] { return !editor.isUnsaved(true) && !editor.isUnsaved(false) && !editor.canUndo() && !editor.canReset(); };
    QCOMPARE(sections(editor), QStringList({u"Flight Deck"_s}));
    openSection(editor);
    QCOMPARE(rows(editor), all);
    QCOMPARE(editor.colour(blue), QColor(0x10, 0x20, 0x30));
    QCOMPARE(editor.colours()->ofApplication(u"flight-deck"_s, u"gauge_blue"_s), QColor(0x10, 0x20, 0x30));
    QVERIFY(isUnchanged());
    editor.setDark(false);
    QCOMPARE(rows(editor), all);
    QCOMPARE(editor.colour(blue), QColor(0xa0, 0xb0, 0xc0));
    editor.setDark(true);
    editor.openBuiltIn();
    QCOMPARE(rows(editor), all);

    // A theme without the section, and one with some of the colours and one more.
    QCOMPARE(editor.open(write(u"without.json"_s, R"({"ui-theme": {"theme": "dark"}})"), 1), QString());
    QCOMPARE(rows(editor), all);
    QCOMPARE(editor.colour(needle), QColor(255, 0, 0));
    QVERIFY(isUnchanged());
    const QString some = theme(u"some.json"_s, true, R"({"other": {"one": "#010101"}, "flight-deck": {"alarm": "#00ff00", "gauge_blue": "#0000ff"}})");
    QCOMPARE(editor.open(some, 1), QString());
    QCOMPARE(sections(editor), QStringList({u"Flight Deck"_s, u"Other"_s}));
    QCOMPARE(rows(editor), all); // the program has no "alarm"
    QCOMPARE(editor.colour(blue), QColor(0, 0, 255));
    QCOMPARE(editor.colour(needle), QColor(255, 0, 0));
    QVERIFY(isUnchanged());
    // A change is a step of its own; saving writes them all.
    editor.tryColour(needle, numbers(120, 255, 255));
    editor.keep();
    QVERIFY(editor.isUnsaved(true));
    editor.undo();
    QVERIFY(!editor.isUnsaved(true));
    QCOMPARE(editor.colour(needle), QColor(255, 0, 0));
    editor.redo();
    QCOMPARE(editor.save(some, 1), QString());
    QString problem;
    const std::optional<ColourTable> saved = loadUiTheme(some, &problem);
    QVERIFY2(saved.has_value(), qPrintable(problem));
    QCOMPARE(saved->applicationColourNames(), QStringList({u"flight-deck/needle"_s, u"flight-deck/gauge_blue"_s, u"flight-deck/dial"_s, u"flight-deck/alarm"_s, u"other/one"_s}));
    QCOMPARE(saved->colour(u"flight-deck"_s, u"needle"_s), QColor(0, 255, 0));
}

void TestApplicationColours::coloursTheProgramNoLongerHasAreHidden_data()
{
    QTest::addColumn<bool>("dark");
    QTest::addColumn<int>("space");
    QTest::newRow("dark, HSV") << true << 0;
    QTest::newRow("dark, RGB") << true << 1;
    QTest::newRow("light, HSV") << false << 0;
    QTest::newRow("light, RGB") << false << 1;
}

void TestApplicationColours::coloursTheProgramNoLongerHasAreHidden()
{
    QFETCH(const bool, dark);
    QFETCH(const int, space);
    // Of an older version: one with a value of its own, one that follows, and a row with one of them. Another application has an old name too.
    const QString path = write(u"old.json"_s, R"({"ui-theme": {"theme": ")" + QByteArray(dark ? "dark" : "light") + R"(", "applications": {
        "flight-deck": {"old_lamp": "#12345678", "dial": "#0000ff", "old_link": "warning", "needle": "#00ff00"},
        "other": {"two": "#020202", "old_lamp": "#010101", "one": "accent"}}}})");
    const QString old = u"application/flight-deck/old_lamp"_s;
    const QString link = u"application/flight-deck/old_link"_s;
    const QColor oldColour(0x12, 0x34, 0x56, 0x78);
    const QStringList shown{u"needle"_s, u"gauge_blue"_s, u"dial"_s};
    ThemeEditor editor(nullptr);
    const QString light = theme(u"now-light.json"_s, false, gauges);
    QCOMPARE(editor.useApplicationThemes(theme(u"now-dark.json"_s, true, gauges), light), QString());
    QCOMPARE(editor.open(path, 1), QString());
    openSection(editor);
    QCOMPARE(rows(editor), shown);
    openSection(editor, 1);
    QCOMPARE(rows(editor), QStringList({u"two"_s, u"old_lamp"_s, u"one"_s}));
    openSection(editor);

    // Nothing in the editor touches them.
    const auto isUntouched = [&] { return editor.colour(old) == oldColour && editor.isOwn(old) && !editor.isOwn(link) && editor.followed(link) == u"base/warning"_s; };
    for (const bool all : {false, true}) {
        editor.tickAll(all);
        QCOMPARE(editor.isOwn(u"application/flight-deck/dial"_s), all);
        QVERIFY(isUntouched());
    }
    editor.undo();
    QVERIFY(isUntouched());
    editor.resetToDefaults();
    QVERIFY(isUntouched());
    editor.tryColour(u"application/flight-deck/needle"_s, numbers(240, 255, 255));
    editor.keep();
    QVERIFY(isUntouched());

    // A click: the shown one of two names; the one of the other application; with a hidden one alone, the colours of the library.
    const auto click = [&editor](const QStringList& names) {
        ClickedElement element;
        element.name = u"Button"_s;
        element.roles = {ColourRole::Text};
        element.application.colours = names;
        editor.show(element);
    };
    click({u"old_link"_s, u"needle"_s});
    QCOMPARE(rows(editor), QStringList({u"needle"_s}));
    click({u"old_lamp"_s});
    QCOMPARE(rows(editor), QStringList({u"old_lamp"_s}));
    QCOMPARE(firstBox(editor).value(u"name"_s).toString(), u"Other"_s);
    for (const QString& name : {u"old_link"_s, u"flight-deck/old_lamp"_s}) {
        click({name});
        QCOMPARE(editor.page().value(u"title"_s).toString(), u"Clicked item: Button"_s);
        QVERIFY(!firstBox(editor).contains(u"isApplication"_s));
    }

    // Saved over the file and in a new one, with the shown ones in the order of the program.
    for (const QString& file : {path, m_folder.filePath(u"new-%1-%2.json"_s.arg(dark).arg(space))}) {
        QCOMPARE(editor.save(file, space), QString());
        QString problem;
        const std::optional<ColourTable> saved = loadUiTheme(file, &problem);
        QVERIFY2(saved.has_value(), qPrintable(problem));
        QCOMPARE(saved->applicationColourNames(), QStringList({u"flight-deck/needle"_s, u"flight-deck/gauge_blue"_s, u"flight-deck/dial"_s, u"flight-deck/old_lamp"_s, u"flight-deck/old_link"_s,
                                                              u"other/two"_s, u"other/old_lamp"_s, u"other/one"_s}));
        QVERIFY(read(file).contains("\"old_lamp\": \"#12345678\""));
        QVERIFY(read(file).contains("\"old_link\": \"warning\""));
        // Without the program, everything is shown.
        ThemeEditor alone(nullptr);
        QCOMPARE(alone.open(file, space), QString());
        openSection(alone);
        QCOMPARE(rows(alone), shown + QStringList({u"old_lamp"_s, u"old_link"_s}));
        QCOMPARE(alone.colour(old), oldColour);
    }
    // The files of the application itself show all they hold, also when the program that opened the editor has its name.
    for (const bool side : {true, false})
        theme(u"itself/src/ui-themes/ui-theme-%1.json"_s.arg(side ? u"dark"_s : u"light"_s), side, R"({"flight-deck": {"old_lamp": "#123456", "needle": "#00ff00"}})");
    editor.openApplication(m_folder.filePath(u"itself"_s));
    editor.setDark(dark);
    QCOMPARE(rows(editor), QStringList({u"old_lamp"_s, u"needle"_s}));
}

void TestApplicationColours::wrongFilesOfAnApplicationAreRefused()
{
    const QString dark = theme(u"right-dark.json"_s, true, gauges);
    const QString light = theme(u"right-light.json"_s, false, gauges);
    ThemeEditor editor(nullptr);
    for (const auto& [first, second] : {std::pair(m_folder.filePath(u"no-such.json"_s), light), std::pair(light, dark), std::pair(dark, dark),
                                        std::pair(dark, theme(u"fewer.json"_s, false, R"({"flight-deck": {"needle": "#800000"}})")),
                                        std::pair(theme(u"none.json"_s, true, "{}"), light)}) {
        QVERIFY(!editor.useApplicationThemes(first, second).isEmpty());
        QCOMPARE(sections(editor), QStringList());
    }
    QCOMPARE(editor.useApplicationThemes(dark, light), QString());
}

void TestApplicationColours::theOpenSectionStaysValid()
{
    ThemeEditor editor(nullptr);
    QCOMPARE(editor.open(theme(u"sides-light.json"_s, false, R"({"atlas": {"sea": "#0000ff"}})"), 1), QString());
    QCOMPARE(editor.open(theme(u"sides-dark.json"_s, true, R"({"zoo": {"bear": "#010101"}, "atlas": {"land": "#00ff00", "sea": "#000080"}})"), 1), QString());
    QVERIFY(editor.isDark());
    // The same section on the other side, though it stands at another place there.
    openSection(editor, 1);
    editor.setDark(false);
    QCOMPARE(rows(editor), QStringList({u"sea"_s}));
    editor.setDark(true);
    QCOMPARE(rows(editor), QStringList({u"land"_s, u"sea"_s}));
    // One that the other side lacks: the base colours.
    openSection(editor, 0);
    editor.setDark(false);
    QCOMPARE(editor.group(), 0);
    QVERIFY(firstBox(editor).value(u"isBase"_s).toBool());
    openSection(editor);
    editor.openBuiltIn();
    QCOMPARE(editor.group(), 0);
    QCOMPARE(sections(editor), QStringList());
    // Another theme with the same section keeps it open, also when it goes to the other side.
    editor.setDark(true);
    openSection(editor, 1);
    QCOMPARE(editor.open(m_folder.filePath(u"sides-light.json"_s), 1), QString());
    QVERIFY(!editor.isDark());
    QCOMPARE(rows(editor), QStringList({u"sea"_s}));
    // A group of the library stays as it is.
    editor.setGroup(3);
    editor.setDark(true);
    QCOMPARE(editor.group(), 3);
}

void TestApplicationColours::theFilesOfAnApplicationItself()
{
    const QByteArray text = "{\n  \"note\": [1,2],  \"ui-theme\": { \"applications\": { \"flight-deck\": {\"needle\":\"#ff0000\",\n\"dial\" : \"accent\" , \"alarm\": \"#00FF00\"}}, \"theme\": \"%\" }\n}\n";
    const auto file = [this, &text](bool dark) { return write(dark ? u"deck/src/ui-themes/ui-theme-dark.json"_s : u"deck/src/ui-themes/ui-theme-light.json"_s, QByteArray(text).replace("%", dark ? "dark" : "light")); };
    const QString dark = file(true);
    const QString light = file(false);
    const QString folder = m_folder.filePath(u"deck"_s);
    ThemeEditor editor(nullptr);
    // The program that opened the editor has colours too: its section is there, but it can't be saved in these files.
    const QByteArray other = R"({"cabin": {"seat": "#112233"}})";
    QCOMPARE(editor.useApplicationThemes(theme(u"cabin-dark.json"_s, true, other), theme(u"cabin-light.json"_s, false, other)), QString());
    QCOMPARE(ThemeEditor::applicationProblem(folder), QString());
    editor.openApplication(folder);
    QVERIFY(editor.editsApplication());
    QCOMPARE(sections(editor), QStringList({u"Flight Deck"_s, u"Cabin"_s}));
    QCOMPARE(rows(editor), QStringList({u"needle"_s, u"dial"_s, u"alarm"_s}));
    QVERIFY(editor.canChange() && editor.canTick());
    QCOMPARE(editor.colours()->ofApplication(u"cabin"_s, u"seat"_s), QColor(0x11, 0x22, 0x33));
    // A name that both have, clicked in a window of that program, is its own colour.
    ThemeEditor both(nullptr);
    const QByteArray same = R"({"cabin": {"needle": "#112233"}})";
    QCOMPARE(both.useApplicationThemes(theme(u"same-dark.json"_s, true, same), theme(u"same-light.json"_s, false, same)), QString());
    both.openApplication(folder);
    ClickedElement element;
    element.application.colours = {u"needle"_s};
    both.show(element);
    QCOMPARE(firstBox(both).value(u"name"_s).toString(), u"Cabin"_s);
    for (const int locked : {0, 1, static_cast<int>(roleGroups().size()) + 2}) {
        editor.setGroup(locked);
        QCOMPARE(editor.group(), locked);
        QVERIFY(!editor.canChange());
        QVERIFY(!editor.canTick());
    }
    openSection(editor);
    editor.tryColour(u"application/flight-deck/alarm"_s, numbers(240, 255, 255));
    editor.keep();
    QCOMPARE(editor.saveApplication(true), QString());
    QCOMPARE(read(dark), QByteArray(text).replace("%", "dark").replace("#00FF00", "#0000ff"));
    QCOMPARE(read(light), QByteArray(text).replace("%", "light"));
    // Another theme ends it.
    editor.openBuiltIn();
    QVERIFY(!editor.editsApplication());
    QCOMPARE(sections(editor), QStringList({u"Cabin"_s}));
}

void TestApplicationColours::aClickInAWindowOfTheProgram()
{
    QSettings settings(m_folder.filePath(u"editor.ini"_s), QSettings::IniFormat);
    CProgram::start({.name = u"Flight Deck"_s, .version = u"1.0.0"_s, .repository = {}, .firstReleaseYear = 2026, .icon = u":/ui-theme-editor/chrono-ui-theme-editor.svg"_s,
                     .licenseFile = u":/ui-theme-editor/LICENSE"_s, .settings = &settings, .translations = {}, .hasLanguages = false});
    ThemeEditor editor(&settings);
    ThemeEditor::use(&editor);
    QCOMPARE(editor.useApplicationThemes(theme(u"click-dark.json"_s, true, gauges), theme(u"click-light.json"_s, false, gauges)), QString());
    editor.setSettled(true, true);
    EditorSettings own(settings, editor);
    const ClickToFind clickToFind(editor);
    QQmlApplicationEngine engine;
    engine.loadFromModule("Chrono.UiThemeEditor", "EditorWindow");
    QVERIFY(!engine.rootObjects().isEmpty());
    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().constFirst());
    QVERIFY(QTest::qWaitForWindowExposed(window));
    QQmlComponent component(&engine);
    // Nothing in this window says that it is one of the editor.
    component.setData(R"(import QtQuick
import Chrono.Quick
import Chrono.UiThemeEditor
Window {
    id: preview
    width: 400; height: 400; visible: true
    property int clicks: 0
    property alias blue: blue
    CStyle.colours: ThemeEditor.colours
    Rectangle {
        id: blue
        width: 100; height: 100
        color: { ThemeEditor.revision; return ThemeEditor.colours.ofApplication("flight-deck", "gauge_blue") }
        property string applicationColours: "gauge_blue"
        CText { width: 100; height: 40; text: "In it" }
        CButton { y: 60; width: 100; height: 40; text: "A control"; onClicked: ++preview.clicks }
    }
    Item { x: 100; width: 100; height: 100; property var applicationColours: ["dial", "flight-deck/needle", "no_such"] }
    CButton { x: 200; width: 100; height: 40; text: "Named"; property string applicationColours: "needle"; onClicked: ++preview.clicks }
    CButton { x: 200; y: 50; width: 100; height: 40; text: "Not named" }
    CNumberField { x: 200; y: 100; width: 150; property string applicationColours: "needle" }
    Rectangle { y: 200; width: 100; height: 100; property string applicationColours: "no_such" }
}
)", QUrl());
    std::unique_ptr<QObject> made(component.create());
    QVERIFY2(made != nullptr, qPrintable(component.errorString()));
    auto* preview = qobject_cast<QQuickWindow*>(made.get());
    QVERIFY(QTest::qWaitForWindowExposed(preview));
    const auto click = [preview](int x, int y) { QTest::mouseClick(preview, Qt::LeftButton, {}, QPoint(x, y)); };

    editor.setGroup(2);
    click(50, 50);
    QCOMPARE(editor.group(), 2); // not a window of the editor yet
    window->setProperty("ownWindows", QVariantList{QVariantMap{{u"name"_s, u"Deck"_s}, {u"window"_s, QVariant::fromValue(made.get())}}});

    const auto isLibrary = [&editor](const QString& name) { return editor.page().value(u"title"_s).toString() == u"Clicked item: "_s + name && !firstBox(editor).contains(u"isApplication"_s); };
    const int calls = preview->property("clicks").toInt();
    click(50, 50);
    QCOMPARE(editor.group(), -1);
    QCOMPARE(rows(editor, true), QStringList({u"gauge_blue"_s}));
    QCOMPARE(rows(editor), QStringList({u"gauge_blue"_s}));
    QCOMPARE(editor.page().value(u"title"_s).toString(), u"Clicked item"_s);
    QVERIFY(editor.groups().last().toMap().value(u"isBold"_s).toBool());
    // The frame is on screen.
    std::function<const QQuickItem*(const QQuickItem*)> framed = [&framed](const QQuickItem* item) -> const QQuickItem* {
        if (item->property("isFound").toBool() && item->isVisible())
            return item;
        for (const QQuickItem* child : item->childItems()) {
            if (const QQuickItem* found = framed(child))
                return found;
        }
        return nullptr;
    };
    QTRY_VERIFY(framed(window->contentItem()) != nullptr);
    QCOMPARE(framed(window->contentItem())->property("words").toString(), u"Gauge blue"_s);
    click(20, 20); // its text belongs to it
    QCOMPARE(rows(editor), QStringList({u"gauge_blue"_s}));
    click(50, 80); // a control in it that names nothing is an element of its own, and still works
    QVERIFY2(isLibrary(u"Button"_s), qPrintable(editor.page().value(u"title"_s).toString()));
    QCOMPARE(preview->property("clicks").toInt(), calls + 1);
    click(150, 50);
    QCOMPARE(rows(editor, true), QStringList({u"needle"_s, u"dial"_s}));
    click(250, 20);
    QCOMPARE(rows(editor, true), QStringList({u"needle"_s}));
    QCOMPARE(preview->property("clicks").toInt(), calls + 2);
    click(250, 70);
    QVERIFY(isLibrary(u"Button"_s));
    QVERIFY(!editor.groups().last().toMap().value(u"isBold"_s).toBool());
    click(210, 110);
    QCOMPARE(rows(editor, true), QStringList({u"needle"_s}));
    click(50, 250); // a name the theme doesn't have
    QVERIFY(isLibrary(u"Window"_s));

    // A change shows in the window at once.
    editor.tryColour(u"application/flight-deck/gauge_blue"_s, numbers(0, 255, 255));
    QCOMPARE(preview->property("blue").value<QQuickItem*>()->property("color").value<QColor>(), QColor(255, 0, 0));
    editor.keep();
    editor.undo();
    // The page of the section, on screen without a frame around it.
    openSection(editor);
    QTest::qWait(20);
    QCOMPARE(rows(editor), QStringList({u"needle"_s, u"gauge_blue"_s, u"dial"_s}));
    if (const QString picture = qEnvironmentVariable("CHRONO_QUICK_TEST_PICTURE"); !picture.isEmpty())
        QVERIFY(window->grabWindow().save(picture));
    // A window that is gone.
    made.reset();
    window->setProperty("isClosingAll", true);
}

int main(int argc, char* argv[])
{
    chrono_quick::QtArguments arguments(argc, argv);
    QGuiApplication application(arguments.count(), arguments.values());
    TestApplicationColours test;
    return QTest::qExec(&test, argc, argv);
}

#include "test_application_colours.moc"
