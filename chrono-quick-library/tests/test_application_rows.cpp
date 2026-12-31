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

#include "chrono_quick/look/program_font.h"
#include "chrono_quick/look/program_scale.h"
#include "chrono_quick/program/c_program.h"
#include "chrono_quick/program/qt_arguments.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlExtensionPlugin>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSettings>
#include <QTemporaryDir>
#include <QtTest>

#include <functional>
#include <memory>
#include <tuple>

// --- Version ------------------------------------------------------------
// test_application_rows.cpp 0.0.22

// --- Version history ----------------------------------------------------
// v0.0.22: A row that two applications have
// v0.0.21: A row has no colour that the program no longer has
// v0.0.20: The tick boxes of the rows and of the plain list stand in one line
// v0.0.19: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)
Q_IMPORT_QML_PLUGIN(Chrono_UiThemeEditorPlugin)

using namespace chrono_quick;
using namespace Qt::StringLiterals;

namespace {

const QByteArray colours = R"({"flight-deck": {"needle": "#ff0000", "load_high": "#c00000", "load_low": "#00c000", "load_medium": "warning", "dial": "accent"}})";
// Not in the order of the names, and with spaces of its own.
const QByteArray rows = R"({"flight-deck":  [
    {"name": "Load", "colors": [{"heading": "up to 60%", "color": "load_low"}, {"heading": "61 to 80%", "color": "load_medium"},
                                {"heading": "above 80%", "color": "load_high"}]},
    {"name": "alarm_Lamp", "colors": [ {"heading": "On", "color": "load_high"}, {"color": "dial", "heading": "Off"} ]} ]})";

} // namespace

// Several colours of an application in one row of the UI Theme Editor.
class TestApplicationRows : public QObject
{
    Q_OBJECT

private slots:
    void theRowsStandFirst();
    void aChangeShowsInEveryRow();
    void mistakesAreLeftOutAndTold();
    void aFileKeepsItsRows();
    void otherFilesWithRows();
    void aRowThatTwoApplicationsHave();
    void aClickFindsTheRow();
    void whatDoesNotFitGoesOnTheNextLine();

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
    // A theme file with the colours above, and these rows when there are any.
    QString theme(const QString& name, bool dark, const QByteArray& itsRows = {})
    {
        return write(name, "{\"other\": {\"a\": 1}, \"ui-theme\": {\"theme\": \"" + QByteArray(dark ? "dark" : "light") + "\", " + (itsRows.isEmpty() ? QByteArray() : "\"application-rows\": " + itsRows + ", ")
                               + "\"applications\": " + colours + "}}");
    }
    static QByteArray read(const QString& path)
    {
        QFile file(path);
        return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
    }
    static QString key(const char* name) { return u"application/flight-deck/"_s + QLatin1String(name); }
    // What the page shows: "name: heading=colour, ..." for a row, the colour alone for one of the plain list. "*" marks a frame.
    static QStringList shown(const ThemeEditor& editor)
    {
        const auto mark = [](const QVariantMap& one) { return one.value(u"isFound"_s).toBool() ? u"*"_s : QString(); };
        QStringList list;
        for (const QVariant& box : editor.page().value(u"boxes"_s).toList()) {
            for (const QVariant& each : box.toMap().value(u"rows"_s).toList()) {
                const QVariantMap row = each.toMap();
                if (!row.contains(u"patches"_s)) {
                    list << row.value(u"codes"_s).toString() + mark(row);
                    continue;
                }
                QStringList patches;
                for (const QVariant& patch : row.value(u"patches"_s).toList())
                    patches << patch.toMap().value(u"heading"_s).toString() + u'=' + patch.toMap().value(u"codes"_s).toString() + mark(patch.toMap());
                list << row.value(u"name"_s).toString() + mark(row) + u": "_s + patches.join(u", "_s);
            }
        }
        return list;
    }
    static void openSection(ThemeEditor& editor) { editor.setGroup(static_cast<int>(roleGroups().size()) + 1); }
    static QVariantMap numbers(double hue, double saturation, double value)
    {
        return {{u"hue"_s, hue}, {u"saturation"_s, saturation}, {u"value"_s, value}, {u"alpha"_s, 255}};
    }
    static QList<QQuickItem*> itemsNamed(QQuickItem* root, const QString& name)
    {
        QList<QQuickItem*> all;
        if (root->objectName() == name && root->isVisible())
            all << root;
        for (QQuickItem* child : root->childItems())
            all << itemsNamed(child, name);
        return all;
    }

    // The tick boxes that stand first on their line, and the colours below them, all start where those of the plain list do.
    static void checkInLine(QQuickWindow* window, const QByteArray& where)
    {
        const std::function<QQuickItem*(QQuickItem*)> colourIn = [&colourIn](QQuickItem* item) -> QQuickItem* {
            if (item->isVisible() && (item->property("colourKey").isValid() || item->property("followed").isValid()))
                return item;
            for (QQuickItem* child : item->childItems()) {
                if (QQuickItem* found = colourIn(child))
                    return found;
            }
            return nullptr;
        };
        const auto placeOf = [](const QQuickItem* item) { return item->mapToScene(QPointF()).x(); };
        const QList<QQuickItem*> patches = itemsNamed(window->contentItem(), u"patch"_s);
        QList<QQuickItem*> plain;
        for (QQuickItem* tick : itemsNamed(window->contentItem(), u"ownColours"_s)) {
            if (!patches.contains(tick->parentItem()))
                plain << tick;
        }
        QVERIFY2(!patches.isEmpty() && plain.size() == 1, where.constData());
        const double tickAt = placeOf(plain.constFirst());
        // The tick box of a plain row stands in its first line, the colour in the row itself.
        const double colourAt = placeOf(colourIn(plain.constFirst()->parentItem()->parentItem()));
        int first = 0;
        for (QQuickItem* patch : patches) {
            if (patch->x() > 0)
                continue;
            ++first;
            const double tick = placeOf(itemsNamed(patch, u"ownColours"_s).constFirst());
            const double colour = placeOf(colourIn(patch));
            QVERIFY2(qAbs(tick - tickAt) < 0.01 && qAbs(colour - colourAt) < 0.01,
                     (where + ": " + QByteArray::number(tick) + " and " + QByteArray::number(tickAt) + ", " + QByteArray::number(colour) + " and " + QByteArray::number(colourAt)).constData());
        }
        QVERIFY2(first >= 2, where.constData());
        // Nothing cuts off the frame of a clicked colour.
        const QList<QQuickItem*> frames = itemsNamed(window->contentItem(), u"patchFrame"_s);
        QVERIFY2(!frames.isEmpty(), where.constData());
        for (const QQuickItem* frame : frames) {
            for (const QQuickItem* around = frame->parentItem(); around != nullptr; around = around->parentItem())
                QVERIFY2(!around->clip() || placeOf(frame) >= placeOf(around), where.constData());
        }
    }

    const QStringList m_all{u"Load: up to 60%=load_low, 61 to 80%=load_medium, above 80%=load_high"_s, u"alarm_Lamp: On=load_high, Off=dial"_s, u"needle"_s};
    const QStringList m_plain{u"needle"_s, u"load_high"_s, u"load_low"_s, u"load_medium"_s, u"dial"_s};
    QTemporaryDir m_folder;
};

void TestApplicationRows::theRowsStandFirst()
{
    ThemeEditor editor(nullptr);
    // The light file's own rows don't count.
    QCOMPARE(editor.useApplicationThemes(theme(u"d.json"_s, true, rows), theme(u"l.json"_s, false, R"({"flight-deck": [{"name": "Other", "colors": [{"heading": "x", "color": "dial"}]}]})")), QString());
    openSection(editor);
    QCOMPARE(shown(editor), m_all);
    editor.setDark(false);
    QCOMPARE(shown(editor), m_all);
    editor.setDark(true);
    // With every theme.
    QCOMPARE(editor.open(write(u"without.json"_s, R"({"ui-theme": {"theme": "dark"}})"), 1), QString());
    QCOMPARE(shown(editor), m_all);
    QVERIFY(!editor.isUnsaved(true));
    // Rows of a theme from an older version of the program, with a colour it no longer has.
    ThemeEditor newer(nullptr);
    const QByteArray now = R"({"ui-theme": {"theme": "%", "applications": {"flight-deck": {"needle": "#ff0000", "load_low": "#00c000"}}}})";
    QCOMPARE(newer.useApplicationThemes(write(u"nd.json"_s, QByteArray(now).replace("%", "dark")), write(u"nl.json"_s, QByteArray(now).replace("%", "light"))), QString());
    QCOMPARE(newer.open(theme(u"older.json"_s, true, rows), 1), QString());
    openSection(newer);
    QCOMPARE(shown(newer), QStringList({u"Load: up to 60%=load_low"_s, u"needle"_s}));
    // Without rows: the plain list.
    ThemeEditor plain(nullptr);
    QCOMPARE(plain.useApplicationThemes(theme(u"pd.json"_s, true), theme(u"pl.json"_s, false, rows)), QString());
    openSection(plain);
    QCOMPARE(shown(plain), m_plain);
}

void TestApplicationRows::aChangeShowsInEveryRow()
{
    ThemeEditor editor(nullptr);
    QCOMPARE(editor.useApplicationThemes(theme(u"d.json"_s, true, rows), theme(u"l.json"_s, false)), QString());
    openSection(editor);
    // Every place of a colour has the same key; one patch can follow while the next has its own.
    QVERIFY(editor.isOwn(key("load_low")));
    QVERIFY(!editor.isOwn(key("load_medium")));
    editor.follow({key("load_high")}, u"base/critical"_s);
    QVERIFY(!editor.isOwn(key("load_high")));
    QCOMPARE(editor.colour(key("load_high")), editor.colour(u"base/critical"_s));
    editor.undo();
    QCOMPARE(editor.colour(key("load_high")), QColor(0xc0, 0, 0));
    // Tick all and Untick all take the patches along, each colour once.
    for (const bool own : {false, true}) {
        editor.tickAll(own);
        for (const char* name : {"needle", "load_high", "load_low", "load_medium", "dial"})
            QCOMPARE(editor.isOwn(key(name)), own);
    }
    editor.undo();
    editor.undo();
    QVERIFY(!editor.isUnsaved(true));
}

void TestApplicationRows::mistakesAreLeftOutAndTold()
{
    const QString light = theme(u"l.json"_s, false);
    const QByteArray wrong = R"({"flight-deck": [
        {"name": "Load", "colors": [{"heading": "a", "color": "load_low"}, {"heading": "b", "color": "no_such"}, {"heading": 3, "color": "dial"}, "text"]},
        {"name": "Load", "colors": [{"heading": "twice", "color": "dial"}]},
        {"name": "Empty", "colors": [{"heading": "c", "color": "gone"}]},
        {"name": "No list", "colors": "dial"}, {"colors": []}, 7,
        {"name": "Good", "colors": [{"heading": "d", "color": "load_high"}]}],
        "unknown": [{"name": "Row", "colors": [{"heading": "e", "color": "dial"}]}], "text": "x"})";
    const QStringList left{u"Load: a=load_low"_s, u"Good: d=load_high"_s, u"needle"_s, u"load_medium"_s, u"dial"_s};
    ThemeEditor editor(nullptr);
    const QString answer = editor.useApplicationThemes(theme(u"wrong.json"_s, true, wrong), light);
    QVERIFY2(answer.startsWith(u"Warning: "_s), qPrintable(answer));
    for (const QString& told : {u"flight-deck, row \"Load\": the application has no color \"no_such\"."_s, u"flight-deck, row \"Load\", color 3:"_s, u"flight-deck, row \"Load\", color 4:"_s,
                                u"flight-deck: a second row has the name \"Load\"."_s, u"flight-deck: the row \"Empty\" has no colors left."_s, u"flight-deck, row 4:"_s, u"flight-deck, row 5:"_s,
                                u"flight-deck, row 6:"_s, u"unknown, row \"Row\": the application has no color \"dial\"."_s, u"text: its rows are not a list."_s})
        QVERIFY2(answer.contains(told), qPrintable(told + u"\n"_s + answer));
    openSection(editor);
    QCOMPARE(shown(editor), left);
    // A part of another form.
    for (const QByteArray& part : {QByteArray("[1, 2]"), QByteArray("\"x\""), QByteArray("null")}) {
        ThemeEditor other(nullptr);
        QVERIFY(other.useApplicationThemes(theme(u"part.json"_s, true, part), light).startsWith(u"Warning: "_s));
        openSection(other);
        QCOMPARE(shown(other), m_plain);
    }
    // Opened otherwise: no word about it.
    ThemeEditor opened(nullptr);
    QCOMPARE(opened.open(m_folder.filePath(u"wrong.json"_s), 1), QString());
    openSection(opened);
    QCOMPARE(shown(opened), left);
    // A fault that refuses the files still does, and is no warning.
    ThemeEditor refused(nullptr);
    const QString reason = refused.useApplicationThemes(light, light);
    QVERIFY(!reason.isEmpty() && !reason.startsWith(u"Warning: "_s));
}

void TestApplicationRows::aFileKeepsItsRows()
{
    const QString path = theme(u"own.json"_s, true, rows);
    ThemeEditor editor(nullptr);
    QCOMPARE(editor.open(path, 1), QString());
    openSection(editor);
    QCOMPARE(shown(editor), m_all);
    editor.tryColour(key("load_low"), numbers(240, 255, 255));
    editor.keep();
    for (const int space : {0, 1}) {
        QCOMPARE(editor.save(path, space), QString());
        QVERIFY(read(path).contains("\"application-rows\": " + rows + ",")); // letter by letter
        QCOMPARE(shown(editor), m_all);
        ThemeEditor again(nullptr);
        QCOMPARE(again.open(path, space), QString());
        openSection(again);
        QCOMPARE(shown(again), m_all);
        QCOMPARE(again.colour(key("load_low")), QColor(0, 0, 255));
    }
    // A new file gets the colours, not the rows; another application's file with rows keeps its own.
    const QString fresh = m_folder.filePath(u"fresh.json"_s);
    QCOMPARE(editor.save(fresh, 1), QString());
    QVERIFY(!read(fresh).contains("application-rows"));
    const QByteArray others = R"({"zoo": [ 1,2 ]})";
    const QString other = theme(u"other.json"_s, true, others);
    QCOMPARE(editor.save(other, 1), QString());
    QVERIFY(read(other).contains("\"application-rows\": " + others + ","));
}

void TestApplicationRows::otherFilesWithRows()
{
    // The files of an application itself: the rows of the dark one, and Save changes only the values.
    const QString dark = theme(u"deck/src/ui-themes/ui-theme-dark.json"_s, true, rows);
    const QString light = theme(u"deck/src/ui-themes/ui-theme-light.json"_s, false);
    const QByteArray before = read(light);
    ThemeEditor editor(nullptr);
    editor.openApplication(m_folder.filePath(u"deck"_s));
    QCOMPARE(shown(editor), m_all);
    editor.setDark(false);
    QCOMPARE(shown(editor), m_all);
    QVERIFY(editor.canChange() && editor.canTick());
    editor.tryColour(key("load_low"), numbers(240, 255, 255));
    editor.keep();
    QCOMPARE(editor.saveApplication(false), QString());
    QCOMPARE(editor.saveApplication(true), QString());
    QCOMPARE(read(light), QByteArray(before).replace("#00c000", "#0000ff"));
    QVERIFY(read(dark).contains(rows));
    // The library theme has none of it.
    editor.openBuiltIn();
    QCOMPARE(editor.groups().size(), roleGroups().size() + 1);
    // A light file with rows that is opened alone.
    QCOMPARE(editor.open(theme(u"alone.json"_s, false, rows), 1), QString());
    openSection(editor);
    QCOMPARE(shown(editor), m_all);
}

void TestApplicationRows::aRowThatTwoApplicationsHave()
{
    // The program that opened the editor, and the files of another application, each with a row "Load".
    const QByteArray cabin = R"({"ui-theme": {"theme": "%", "application-rows": {"cabin": [{"name": "Load", "colors": [{"heading": "seats", "color": "seat"}]}]},
        "applications": {"cabin": {"seat": "#112233"}}}})";
    ThemeEditor editor(nullptr);
    QCOMPARE(editor.useApplicationThemes(write(u"cabin-dark.json"_s, QByteArray(cabin).replace("%", "dark")), write(u"cabin-light.json"_s, QByteArray(cabin).replace("%", "light"))), QString());
    theme(u"both/src/ui-themes/ui-theme-dark.json"_s, true, rows);
    theme(u"both/src/ui-themes/ui-theme-light.json"_s, false);
    editor.openApplication(m_folder.filePath(u"both"_s));
    QVERIFY(editor.editsApplication());
    const auto click = [&editor](const QString& row) {
        ClickedElement element;
        element.application.row = row;
        editor.show(element);
        return shown(editor);
    };
    const QStringList own{u"Load*: seats=seat"_s};
    const QStringList other{u"Load*: up to 60%=load_low, 61 to 80%=load_medium, above 80%=load_high"_s};
    for (const bool dark : {true, false}) {
        editor.setDark(dark);
        QCOMPARE(click(u"Load"_s), own);
        QCOMPARE(click(u"cabin/Load"_s), own);
        QCOMPARE(click(u"flight-deck/Load"_s), other);
        QCOMPARE(click(u"alarm_Lamp"_s), QStringList({u"alarm_Lamp*: On=load_high, Off=dial"_s})); // only the other one has it
    }
}

void TestApplicationRows::aClickFindsTheRow()
{
    QSettings settings(m_folder.filePath(u"editor.ini"_s), QSettings::IniFormat);
    ThemeEditor editor(&settings);
    ThemeEditor::use(&editor);
    QCOMPARE(editor.useApplicationThemes(theme(u"cd.json"_s, true, rows), theme(u"cl.json"_s, false)), QString());
    const ClickToFind clickToFind(editor);
    QQmlEngine engine;
    QQmlComponent component(&engine);
    component.setData(R"(import QtQuick
import Chrono.Quick
import Chrono.UiThemeEditor
Window {
    id: preview
    width: 600; height: 200; visible: true
    property int load: 30
    CStyle.colours: ThemeEditor.colours
    Item { width: 100; height: 100; property string applicationRow: "Load" }
    Item { x: 100; width: 100; height: 100; property string applicationColours: "load_low" }
    Item {
        x: 200; width: 100; height: 100
        property string applicationRow: "flight-deck/Load"
        property string applicationColourNow: preview.load <= 60 ? "load_low" : preview.load <= 80 ? "load_medium" : "load_high"
        CText { width: 100; height: 40; text: "In it" }
    }
    Item { x: 300; width: 100; height: 100; property var applicationColours: ["load_low", "needle"]; property string applicationColourNow: "load_high" }
    Item { x: 400; width: 100; height: 100; property string applicationColours: "needle"; property string applicationColourNow: "load_high" }
    Item { x: 500; width: 100; height: 100; property string applicationRow: "No such row"; property string applicationColours: "needle" }
    Item { y: 100; width: 100; height: 100; property string applicationColourNow: "load_medium" }
}
)", QUrl());
    std::unique_ptr<QObject> made(component.create());
    QVERIFY2(made != nullptr, qPrintable(component.errorString()));
    auto* preview = qobject_cast<QQuickWindow*>(made.get());
    QVERIFY(QTest::qWaitForWindowExposed(preview));
    editor.takeWindows({QVariant::fromValue(made.get())});
    const auto click = [&](int x, int y = 50) { QTest::mouseClick(preview, Qt::LeftButton, {}, QPoint(x, y)); return shown(editor); };

    // A row by its name: that row alone, framed itself.
    QCOMPARE(click(50), QStringList({u"Load*: up to 60%=load_low, 61 to 80%=load_medium, above 80%=load_high"_s}));
    QCOMPARE(editor.group(), -1);
    QVERIFY(editor.groups().last().toMap().value(u"isBold"_s).toBool());
    editor.tickAll(false); // what is shown, and nothing else
    QVERIFY(!editor.isOwn(key("load_low")) && editor.isOwn(key("needle")));
    editor.undo();
    editor.setDark(false);
    QCOMPARE(shown(editor), QStringList({u"Load*: up to 60%=load_low, 61 to 80%=load_medium, above 80%=load_high"_s}));
    editor.setDark(true);
    // A colour: every row that has it, whole.
    QCOMPARE(click(150), QStringList({u"Load: up to 60%=load_low*, 61 to 80%=load_medium, above 80%=load_high"_s}));
    // The colour of the moment, as it is when the click comes.
    QCOMPARE(click(250), QStringList({u"Load: up to 60%=load_low*, 61 to 80%=load_medium, above 80%=load_high"_s}));
    preview->setProperty("load", 70);
    QCOMPARE(click(250, 20), QStringList({u"Load: up to 60%=load_low, 61 to 80%=load_medium*, above 80%=load_high"_s})); // on its text
    preview->setProperty("load", 90);
    QCOMPARE(click(250), QStringList({u"Load: up to 60%=load_low, 61 to 80%=load_medium, above 80%=load_high*"_s}));
    // Named colours, one in a row and one in none.
    QCOMPARE(click(350), QStringList({u"Load: up to 60%=load_low, 61 to 80%=load_medium, above 80%=load_high*"_s, u"needle"_s}));
    // A colour of the moment that isn't shown frames nothing: what was named has the frame.
    QCOMPARE(click(450), QStringList({u"needle*"_s}));
    QCOMPARE(click(550), QStringList({u"needle*"_s}));
    QCOMPARE(click(50, 150), QStringList({u"Load: up to 60%=load_low, 61 to 80%=load_medium*, above 80%=load_high"_s}));
    // Nothing named: the library's colours.
    click(550, 150);
    QVERIFY(!shown(editor).contains(u"needle*"_s));
}

void TestApplicationRows::whatDoesNotFitGoesOnTheNextLine()
{
    QSettings settings(m_folder.filePath(u"screen.ini"_s), QSettings::IniFormat);
    CProgram::start({.name = u"Flight Deck"_s, .version = u"1.0.0"_s, .repository = {}, .firstReleaseYear = 2026, .icon = u":/ui-theme-editor/chrono-ui-theme-editor.svg"_s,
                     .licenseFile = u":/ui-theme-editor/LICENSE"_s, .settings = &settings, .translations = {}, .hasLanguages = false});
    ThemeEditor editor(&settings);
    ThemeEditor::use(&editor);
    const QByteArray many = R"({"flight-deck": [
        {"name": "Load", "colors": [{"heading": "up to 60%", "color": "load_low"}, {"heading": "61 to 80%", "color": "load_medium"}, {"heading": "above 80%", "color": "load_high"}]},
        {"name": "Alarm lamp", "colors": [{"heading": "On", "color": "load_high"}, {"heading": "Off", "color": "dial"}]},
        {"name": "Many", "colors": [{"heading": "One", "color": "load_low"}, {"heading": "Two", "color": "load_medium"}, {"heading": "Three", "color": "load_high"},
            {"heading": "Four", "color": "dial"}, {"heading": "A heading with so many words that no page of the editor has the room to show them all on one line, whatever its width is", "color": "needle"}]}]})";
    QCOMPARE(editor.useApplicationThemes(theme(u"sd.json"_s, true, many), theme(u"sl.json"_s, false)), QString());
    editor.setSettled(true, true);
    EditorSettings own(settings, editor);
    QQmlApplicationEngine engine;
    engine.loadFromModule("Chrono.UiThemeEditor", "EditorWindow");
    QVERIFY(!engine.rootObjects().isEmpty());
    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().constFirst());
    QVERIFY(QTest::qWaitForWindowExposed(window));
    openSection(editor);
    const QString picture = qEnvironmentVariable("CHRONO_QUICK_TEST_PICTURE");
    // At the usual size, with the largest text, and with everything twice as large.
    for (const auto& [name, percent, larger] : {std::tuple(u"normal"_s, 100, 0), std::tuple(u"large-text"_s, 100, 8), std::tuple(u"large"_s, 200, 8)}) {
        setProgramScale(percent);
        setProgramFontScaling(larger);
        QTest::qWait(50);
        const QList<QQuickItem*> all = itemsNamed(window->contentItem(), u"patch"_s);
        QCOMPARE(all.size(), 10);
        for (qsizetype i = 0; i < all.size(); ++i) {
            const QQuickItem* patch = all.at(i);
            const QByteArray where = name.toUtf8() + ", patch " + QByteArray::number(i);
            QVERIFY2(patch->x() + patch->width() <= patch->parentItem()->width() + 0.5, where.constData());
            // The heading has all its words, in the room it has.
            const QQuickItem* heading = itemsNamed(all.at(i), u"heading"_s).constFirst();
            const QQuickItem* text = heading->childItems().constFirst();
            QVERIFY2(text->property("contentWidth").toReal() <= text->width() + 1 && !text->property("truncated").toBool(), where.constData());
            QVERIFY2(heading->x() + text->x() + text->width() <= patch->width() + 0.5, where.constData());
            QVERIFY2(heading->y() + text->property("contentHeight").toReal() + 24 * percent / 100.0 <= patch->height(), where.constData());
        }
        // The scroll bars stand beside the page and each other.
        const QQuickItem* page = all.at(0);
        while (page && !page->property("standingRoom").isValid())
            page = page->parentItem();
        QVERIFY(page);
        const double right = page->x() + page->width();
        const double bottom = page->y() + page->height();
        QCOMPARE(right + page->property("standingRoom").toReal() + 1, page->parentItem()->width());
        QCOMPARE(bottom + page->property("lyingRoom").toReal() + 1, page->parentItem()->height());
        int bars = 0;
        for (const QQuickItem* bar : page->parentItem()->childItems()) {
            if (bar == page || !bar->isVisible() || !bar->property("policy").isValid())
                continue;
            ++bars;
            QVERIFY2(bar->x() >= right || bar->y() >= bottom, name.toUtf8().constData());
        }
        QVERIFY(bars > 0 || percent == 100);
        if (percent == 100 && larger == 0)
            QVERIFY(all.at(1)->y() == 0 && all.at(2)->y() == 0 && all.at(2)->x() > all.at(1)->x() && all.at(1)->x() > 0); // side by side
        QVERIFY(all.at(5)->y() == 0 && all.at(9)->y() > 0);
        QVERIFY(all.at(0)->parentItem()->height() <= itemsNamed(window->contentItem(), u"rowName"_s).at(1)->mapToItem(all.at(0)->parentItem(), QPointF()).y());
        if (!picture.isEmpty())
            QVERIFY(window->grabWindow().save(picture + u'-' + name + u".png"_s));
    }
    setProgramScale(100);
    setProgramFontScaling(0);
    QTest::qWait(50);
    // The tick box and the frame of one patch, on screen.
    QList<QQuickItem*> patches = itemsNamed(window->contentItem(), u"patch"_s);
    QCOMPARE(patches.size(), 10);
    QVERIFY(itemsNamed(window->contentItem(), u"patchFrame"_s).isEmpty());
    QQuickItem* tick = itemsNamed(patches.at(2), u"ownColours"_s).constFirst();
    QTest::mouseClick(window, Qt::LeftButton, {}, tick->mapToScene(QPointF(tick->width() / 2, tick->height() / 2)).toPoint());
    QVERIFY(!editor.isOwn(key("load_high")));
    // The other row with this colour shows it too, and the patches beside it stay as they are.
    QCOMPARE(itemsNamed(patches.at(3), u"ownColours"_s).constFirst()->property("checked").toBool(), false);
    QCOMPARE(itemsNamed(patches.at(0), u"ownColours"_s).constFirst()->property("checked").toBool(), true);
    ClickedElement element;
    element.application.row = u"Load"_s;
    element.application.colourNow = u"load_low"_s;
    editor.show(element);
    QTRY_COMPARE(itemsNamed(window->contentItem(), u"patchFrame"_s).size(), 1);

    // Rows with a plain list below them: everything starts in one line. The clicked colour keeps its frame on the page of the section.
    QCOMPARE(editor.useApplicationThemes(theme(u"line.json"_s, true, rows), theme(u"sl.json"_s, false)), QString());
    openSection(editor);
    for (const int percent : {100, 150}) {
        for (const int larger : {0, 8}) {
            setProgramScale(percent);
            setProgramFontScaling(larger);
            QTest::qWait(50);
            checkInLine(window, QByteArray::number(percent) + "%, +" + QByteArray::number(larger));
            if (QTest::currentTestFailed())
                return;
            if (!picture.isEmpty())
                QVERIFY(window->grabWindow().save(picture + u"-line-%1-%2.png"_s.arg(percent).arg(larger)));
        }
    }
    window->setProperty("isClosingAll", true);
}

int main(int argc, char* argv[])
{
    chrono_quick::QtArguments arguments(argc, argv);
    QGuiApplication application(arguments.count(), arguments.values());
    TestApplicationRows test;
    return QTest::qExec(&test, argc, argv);
}

#include "test_application_rows.moc"
