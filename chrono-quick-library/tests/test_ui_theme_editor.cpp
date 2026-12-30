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

#include "chrono_quick/dialog/c_window_blocker.h"
#include "chrono_quick/look/ui_theme_file.h"
#include "chrono_quick/program/c_program.h"
#include "chrono_quick/program/qt_arguments.h"
#include "chrono_quick/sections_window/c_command_keys.h"
#include "chrono_quick/sections_window/c_shortcuts.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlExtensionPlugin>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSet>
#include <QSettings>
#include <QTemporaryDir>
#include <QtTest>

#include <algorithm>
#include <memory>
#include <vector>

// --- Version ------------------------------------------------------------
// test_ui_theme_editor.cpp 0.0.18

// --- Version history ----------------------------------------------------
// v0.0.18: The windows of a program stand before About box, which is in the menu View too
// v0.0.15: The windows of a program
// v0.0.3: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)
Q_IMPORT_QML_PLUGIN(Chrono_UiThemeEditorPlugin)

using namespace chrono_quick;

// The UI Theme Editor as the program shows it: its windows, its files and the click that finds a colour.
class TestUiThemeEditor : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void init();
    void cleanupTestCase();
    void everyRoleStandsOnARow();
    void everyRoleShowsInTheSamples();
    void aThemeComesBackFromItsFile_data();
    void aThemeComesBackFromItsFile();
    void aFileThatIsNoThemeLeavesTheThemeOnScreen();
    void undoAndRedoStepThroughTheChanges();
    void aRowTakesItsOwnColourOrFollows();
    void theWindowsOfTheEditorKeepTheirOwnColours();
    void aClickShowsTheColoursOfTheElement_data();
    void aClickShowsTheColoursOfTheElement();
    void theMessageBoxesStayOpenAndBlockNothing();
    void thePickerShowsEachColourAtOnceAndCancelPutsItBack();
    void anOpenDropdownHasTheColoursOfTheTheme();
    void aBrokenThemeOfAnApplicationIsTold();
    void changesThatAreNotSavedAreAskedAbout();
    void theLibraryThemeGoesToTheSideItWasAskedFor();
    void aProgramAddsItsOwnWindows();
    void aFactoryResetAsksOnceAndLeavesNoSettings();

private:
    void discard();
    QQuickWindow* window(const char* name) const { return m_editor->property(name).value<QQuickWindow*>(); }
    QQuickWindow* sample(const QString& name)
    {
        QVariant shown;
        QMetaObject::invokeMethod(m_editor, "forPicture", Q_RETURN_ARG(QVariant, shown), Q_ARG(QVariant, name));
        return qobject_cast<QQuickWindow*>(shown.value<QObject*>());
    }
    static QQuickWindow* windowTitled(const QString& title)
    {
        for (QWindow* each : QGuiApplication::allWindows()) {
            if (each->isVisible() && each->title() == title)
                return qobject_cast<QQuickWindow*>(each);
        }
        return nullptr;
    }
    static QQuickWindow* windowThatSays(const QString& text)
    {
        for (QWindow* each : QGuiApplication::allWindows()) {
            if (each->isVisible() && each->property("text").toString() == text)
                return qobject_cast<QQuickWindow*>(each);
        }
        return nullptr;
    }
    static QQuickItem* itemWith(QQuickItem* from, const std::function<bool(const QQuickItem*)>& isIt)
    {
        if (!from->isVisible())
            return nullptr;
        if (isIt(from))
            return from;
        for (QQuickItem* child : from->childItems()) {
            if (QQuickItem* found = itemWith(child, isIt))
                return found;
        }
        return nullptr;
    }
    static QQuickItem* itemNamed(const QQuickWindow* window, const QString& type, const QString& text = {})
    {
        return itemWith(window->contentItem(), [&](const QQuickItem* item) {
            bool isOfType = false;
            for (const QMetaObject* kind = item->metaObject(); kind != nullptr && !isOfType; kind = kind->superClass())
                isOfType = QString::fromLatin1(kind->className()).startsWith(type + QLatin1Char('_'));
            return isOfType && (text.isEmpty() || item->property("text").toString() == text);
        });
    }

    QTemporaryDir m_folder;
    std::optional<QSettings> m_settings;
    std::optional<ThemeEditor> m_themes;
    std::optional<EditorSettings> m_own;
    std::optional<CCommandKeys> m_keys;
    std::optional<ClickToFind> m_click;
    std::optional<QQmlApplicationEngine> m_engine;
    QQuickWindow* m_editor = nullptr;
};

void TestUiThemeEditor::initTestCase()
{
    m_settings.emplace(m_folder.filePath(QStringLiteral("editor.ini")), QSettings::IniFormat);
    CProgram::start({.name = QStringLiteral("UI Theme Editor"), .version = QStringLiteral("1.0.0"), .repository = {}, .firstReleaseYear = 2026,
                     .icon = QStringLiteral(":/ui-theme-editor/chrono-ui-theme-editor.svg"), .licenseFile = QStringLiteral(":/ui-theme-editor/LICENSE"),
                     .settings = &*m_settings, .translations = {}, .hasLanguages = false});
    m_themes.emplace(&*m_settings);
    ThemeEditor::use(&*m_themes);
    m_own.emplace(*m_settings, *m_themes);
    m_keys.emplace([] { return QList<CShortcutProgram::Action>{{QStringLiteral("open"), QStringLiteral("File"), QStringLiteral("Open")}}; },
                   QHash<QString, QStringList>{{QStringLiteral("open"), {QStringLiteral("Ctrl+O")}}}, nullptr);
    CShortcuts::setProgram(&*m_keys);
    m_click.emplace(*m_themes);
    m_engine.emplace();
    m_engine->loadFromModule("Chrono.UiThemeEditor", "EditorWindow");
    QVERIFY(!m_engine->rootObjects().isEmpty());
    m_editor = qobject_cast<QQuickWindow*>(m_engine->rootObjects().constFirst());
    // With no theme of an earlier time it asks for one; Cancel leaves the built-in one.
    QTRY_VERIFY(windowTitled(QStringLiteral("Open a UI theme")) != nullptr);
    QQuickWindow* opening = windowTitled(QStringLiteral("Open a UI theme"));
    QVERIFY(QTest::qWaitForWindowActive(opening));
    QTest::keyClick(opening, Qt::Key_Escape);
    QTRY_VERIFY(!opening->isVisible());
    // High enough for every page as a whole.
    sample(QStringLiteral("preferences"))->resize(900, 900);
    QVERIFY(QTest::qWaitForWindowExposed(m_editor));
}

void TestUiThemeEditor::init()
{
    // Closes a question or a file window of the test before, and starts from the built-in themes.
    QTest::qWait(0);
    sample(QStringLiteral("editor"));
    m_themes->setDark(false);
    m_themes->openBuiltIn();
    m_themes->setDark(true);
    m_themes->openBuiltIn();
}

void TestUiThemeEditor::cleanupTestCase()
{
    m_engine.reset();
    m_click.reset();
}

void TestUiThemeEditor::everyRoleStandsOnARow()
{
    QSet<ColourRole> found;
    for (const RoleGroup& group : roleGroups()) {
        const QList<ColourRole> roles = group.roles();
        found.unite(QSet<ColourRole>(roles.cbegin(), roles.cend()));
    }
    QCOMPARE(found.size(), colourRoleCount);
}

void TestUiThemeEditor::everyRoleShowsInTheSamples()
{
    // Every role gets a colour of its own, and the pictures of the sample windows are searched for all of them.
    QHash<QRgb, QString> wanted;
    for (int index = 0; index < colourRoleCount; ++index) {
        const QColor colour(255 - index, 40 + (index * 37) % 200, (index * 91) % 256);
        const QString key = colourRoleKey(static_cast<ColourRole>(index));
        wanted.insert(colour.rgb(), key);
        m_themes->tryColour(QStringLiteral("role/") + key, {{QStringLiteral("hue"), std::max(0, colour.hsvHue())}, {QStringLiteral("saturation"), colour.hsvSaturation()},
                                                            {QStringLiteral("value"), colour.value()}, {QStringLiteral("alpha"), 255}});
        const QRgb real = m_themes->colour(QStringLiteral("role/") + key).rgb();
        if (real != colour.rgb()) {
            wanted.remove(colour.rgb());
            wanted.insert(real, key);
        }
    }
    QCOMPARE(wanted.size(), colourRoleCount);
    const auto look = [&wanted](QQuickWindow* shown) {
        const QImage picture = shown->grabWindow().convertToFormat(QImage::Format_RGB32);
        for (int y = 0; y < picture.height(); ++y) {
            const auto* line = reinterpret_cast<const QRgb*>(picture.constScanLine(y));
            for (int x = 0; x < picture.width(); ++x) {
                if (x == 0 || line[x] != line[x - 1])
                    wanted.remove(line[x]);
            }
        }
    };
    QQuickWindow* main = sample(QStringLiteral("main"));
    look(main);
    // The mouse on what changes under it, and a button held down.
    const auto on = [&](QQuickWindow* shown, const QQuickItem* item) {
        QVERIFY(item != nullptr);
        const QPoint place = item->mapToScene(QPointF(item->width() / 2, item->height() / 2)).toPoint();
        QTest::mouseMove(shown, place);
        QTest::qWait(20);
        look(shown);
    };
    on(main, itemNamed(main, QStringLiteral("CIconButton"), QStringLiteral("\u205D")));
    on(main, itemNamed(main, QStringLiteral("CText"), QStringLiteral("laptop-33")));
    on(main, itemNamed(main, QStringLiteral("CScrollBar")));
    QQuickItem* button = itemNamed(main, QStringLiteral("CButton"), QStringLiteral("Warning..."));
    const QPoint place = button->mapToScene(QPointF(10, 10)).toPoint();
    QTest::mousePress(main, Qt::LeftButton, {}, place);
    look(main);
    QTest::mouseRelease(main, Qt::LeftButton, {}, QPoint(3, main->height() - 60));
    // A menu that is open, and a tip.
    QQuickItem* first = itemNamed(main, QStringLiteral("CMenuBarItem"));
    QVERIFY(first != nullptr);
    QTest::mouseClick(main, Qt::LeftButton, {}, first->mapToScene(QPointF(8, 8)).toPoint());
    QTest::qWait(30);
    look(main);
    QTest::mouseClick(main, Qt::LeftButton, {}, first->mapToScene(QPointF(8, 8)).toPoint());
    QQuickItem* play = itemNamed(main, QStringLiteral("CIconButton"), QStringLiteral("\u205D"));
    QTest::mouseMove(main, play->mapToScene(QPointF(6, 6)).toPoint());
    QTest::qWait(700);
    look(main);
    for (int page = 0; page < 7; ++page)
        look(sample(QStringLiteral("preferences:%1").arg(page)));
    look(sample(QStringLiteral("about")));
    // The colours of a gradient and of a thin round line are mixed with others: these must change the picture.
    const auto picture = [&](int page) { return (page == 0 ? main : sample(QStringLiteral("preferences:%1").arg(page)))->grabWindow(); };
    QQuickItem* busy = itemNamed(main, QStringLiteral("CBusyIndicator"));
    busy->setVisible(false);
    const QList<QImage> before{picture(0), picture(1), picture(2)};
    QCOMPARE(picture(0), before[0]);
    for (const QString& key : wanted.values()) {
        const QString name = QStringLiteral("role/") + key;
        const QVariantMap was = m_themes->hsv(name);
        m_themes->tryColour(name, {{QStringLiteral("hue"), 300}, {QStringLiteral("saturation"), 255}, {QStringLiteral("value"), 255}, {QStringLiteral("alpha"), 255}});
        if (picture(0) != before[0] || picture(1) != before[1] || picture(2) != before[2])
            wanted.remove(wanted.key(key));
        m_themes->tryColour(name, was);
    }
    busy->setVisible(true);
    QStringList missing = wanted.values();
    missing.sort();
    QVERIFY2(missing.isEmpty(), qPrintable(QStringLiteral("Not shown: ") + missing.join(QStringLiteral(", "))));
}

void TestUiThemeEditor::aThemeComesBackFromItsFile_data()
{
    QTest::addColumn<int>("space");
    QTest::newRow("HSV") << 0;
    QTest::newRow("RGB") << 1;
}

void TestUiThemeEditor::aThemeComesBackFromItsFile()
{
    QFETCH(const int, space);
    const QString path = m_folder.filePath(QStringLiteral("own-%1.json").arg(space));
    const QVariantMap hsv{{QStringLiteral("hue"), 200}, {QStringLiteral("saturation"), 120}, {QStringLiteral("value"), 90}, {QStringLiteral("alpha"), 255}};
    m_themes->tryColour(QStringLiteral("base/accent"), hsv);
    m_themes->tryColour(QStringLiteral("role/text"), hsv);
    m_themes->keep();
    QVERIFY(m_themes->isUnsaved(true));
    const QColor accent = m_themes->colour(QStringLiteral("base/accent"));
    QCOMPARE(m_themes->save(path, space), QString());
    QVERIFY(!m_themes->isUnsaved(true));
    m_themes->openBuiltIn();
    QVERIFY(m_themes->colour(QStringLiteral("base/accent")) != accent);
    QCOMPARE(m_themes->open(path, space), QString());
    QCOMPARE(m_themes->colour(QStringLiteral("base/accent")), accent);
    if (space == 0)
        QCOMPARE(m_themes->hsv(QStringLiteral("base/accent")), hsv);
    // The programs read the same file.
    QString problem;
    const std::optional<ColourTable> read = loadUiTheme(path, &problem);
    QVERIFY2(read.has_value(), qPrintable(problem));
    QCOMPARE(read->colour(ColourRole::Text), m_themes->colour(QStringLiteral("role/text")));
}

void TestUiThemeEditor::aFileThatIsNoThemeLeavesTheThemeOnScreen()
{
    const QString path = m_folder.filePath(QStringLiteral("none.json"));
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("hello");
    file.close();
    const QColor accent = m_themes->colour(QStringLiteral("base/accent"));
    QVERIFY(!m_themes->open(path, 1).isEmpty());
    QCOMPARE(m_themes->colour(QStringLiteral("base/accent")), accent);
    QVERIFY(!m_themes->save(QStringLiteral("/proc/nothing/theme.json"), 1).isEmpty());
}

void TestUiThemeEditor::undoAndRedoStepThroughTheChanges()
{
    const QString key = QStringLiteral("base/accent");
    const QColor first = m_themes->colour(key);
    const QVariantMap hsv{{QStringLiteral("hue"), 10}, {QStringLiteral("saturation"), 200}, {QStringLiteral("value"), 200}, {QStringLiteral("alpha"), 255}};
    m_themes->tryColour(key, hsv);
    m_themes->keep();
    const QColor second = m_themes->colour(key);
    QVERIFY(first != second);
    m_themes->undo();
    QCOMPARE(m_themes->colour(key), first);
    QVERIFY(!m_themes->isUnsaved(true));
    m_themes->redo();
    QCOMPARE(m_themes->colour(key), second);
    m_themes->resetToDefaults();
    QCOMPARE(m_themes->colour(key), first);
}

void TestUiThemeEditor::aRowTakesItsOwnColourOrFollows()
{
    const QString key = QStringLiteral("role/text");
    m_themes->tick({key}, true);
    QVERIFY(m_themes->isOwn(key));
    m_themes->tick({key}, false);
    QVERIFY(!m_themes->isOwn(key));
    m_themes->follow({key}, QStringLiteral("base/accent"));
    QCOMPARE(m_themes->followed(key), QStringLiteral("base/accent"));
    QCOMPARE(m_themes->colour(key), m_themes->colour(QStringLiteral("base/accent")));
}

void TestUiThemeEditor::theWindowsOfTheEditorKeepTheirOwnColours()
{
    QQuickWindow* main = sample(QStringLiteral("main"));
    const QColor own = m_editor->color();
    m_themes->tryColour(QStringLiteral("role/window_background"), {{QStringLiteral("hue"), 300}, {QStringLiteral("saturation"), 255}, {QStringLiteral("value"), 255}, {QStringLiteral("alpha"), 255}});
    QCOMPARE(main->color(), m_themes->colour(QStringLiteral("role/window_background")));
    QCOMPARE(m_editor->color(), own);
}

void TestUiThemeEditor::aClickShowsTheColoursOfTheElement_data()
{
    QTest::addColumn<QString>("shown");
    QTest::addColumn<QString>("type");
    QTest::addColumn<QString>("text");
    QTest::addColumn<QString>("name");
    QTest::newRow("button") << "main" << "CButton" << "Warning..." << "Button";
    QTest::newRow("toolbar button") << "main" << "CButton" << "Scan" << "Toolbar button";
    QTest::newRow("icon button") << "main" << "CIconButton" << "\u2023" << "Icon button";
    QTest::newRow("list row") << "main" << "CText" << "laptop-33" << "List row";
    QTest::newRow("group row") << "main" << "CText" << "Answering" << "Group row";
    QTest::newRow("tab") << "main" << "CTabButton" << "History" << "Tab";
    QTest::newRow("menu bar") << "main" << "CMenuBarItem" << "" << "Main menu item";
    QTest::newRow("disabled dropdown") << "main" << "CDropDown" << "" << "Dropdown";
    QTest::newRow("progress bar") << "main" << "CProgressBar" << "" << "Progress bar";
    QTest::newRow("alarm") << "main" << "CText" << "2 devices stopped answering" << "Alarm text";
    QTest::newRow("table") << "main" << "CTable" << "" << "Table row";
    QTest::newRow("field") << "preferences:0" << "CTextField" << "" << "Field";
    QTest::newRow("number") << "preferences:0" << "CNumberField" << "" << "Number box";
    QTest::newRow("tick box") << "preferences:1" << "CTickBox" << "Show the preview" << "Tick box";
    QTest::newRow("round button") << "preferences:1" << "CRadioButton" << "Light" << "Choice button";
    QTest::newRow("disabled tick box") << "preferences:1" << "CTickBox" << "Disabled tick box" << "Disabled tick box";
    QTest::newRow("switch") << "preferences:1" << "CSwitch" << "Off" << "Switch";
    QTest::newRow("key") << "preferences:2" << "KeyButton_QMLTYPE" << "Ctrl+O" << "Shortcut key";
    QTest::newRow("page name") << "preferences:0" << "CListRow" << "Services" << "Sidebar";
    QTest::newRow("message") << "message:3" << "CButton" << "" << "Button";
}

void TestUiThemeEditor::aClickShowsTheColoursOfTheElement()
{
    QFETCH(const QString, shown);
    QFETCH(const QString, type);
    QFETCH(const QString, text);
    QFETCH(const QString, name);
    QQuickWindow* window = sample(shown);
    QVERIFY(QTest::qWaitForWindowExposed(window));
    QQuickItem* item = type.startsWith(QStringLiteral("KeyButton"))
                           ? itemWith(window->contentItem(), [&](const QQuickItem* each) { return each->property("text").toString() == text && each->property("role").isValid(); })
                           : itemNamed(window, type, text);
    QVERIFY(item != nullptr);
    const QPoint place = item->mapToScene(QPointF(std::min(item->width() / 2, 20.0), item->height() / 2)).toPoint();
    QCOMPARE(elementAt(window, place).name, name);
    QTest::mouseClick(window, Qt::LeftButton, {}, place);
    QVERIFY2(m_themes->page().value(QStringLiteral("title")).toString().contains(name), qPrintable(m_themes->page().value(QStringLiteral("title")).toString()));
    QCOMPARE(m_themes->group(), -1);
    QTest::keyClick(window, Qt::Key_Escape);
}

void TestUiThemeEditor::theMessageBoxesStayOpenAndBlockNothing()
{
    QQuickWindow* box = sample(QStringLiteral("message:1"));
    QVERIFY(QTest::qWaitForWindowExposed(box));
    QQuickItem* yes = itemNamed(box, QStringLiteral("CButton"));
    QTest::mouseClick(box, Qt::LeftButton, {}, yes->mapToScene(QPointF(5, 5)).toPoint());
    QTest::keyClick(box, Qt::Key_Escape);
    QTest::qWait(10);
    QVERIFY(box->isVisible());
    box->close();
    QTRY_VERIFY(!box->isVisible());
}

void TestUiThemeEditor::thePickerShowsEachColourAtOnceAndCancelPutsItBack()
{
    const QString key = QStringLiteral("base/accent");
    const QColor before = m_themes->colour(key);
    QQuickWindow* picker = sample(QStringLiteral("picker"));
    QVERIFY(QTest::qWaitForWindowExposed(picker));
    QMetaObject::invokeMethod(picker, "changed", Q_ARG(QVariant, QStringLiteral("hue")), Q_ARG(QVariant, 5));
    QVERIFY(m_themes->colour(key) != before);
    QTest::keyClick(picker, Qt::Key_Escape);
    QTRY_VERIFY(!picker->isVisible());
    QCOMPARE(m_themes->colour(key), before);
    QVERIFY(!m_themes->isUnsaved(true));
}

void TestUiThemeEditor::anOpenDropdownHasTheColoursOfTheTheme()
{
    QQuickWindow* window = sample(QStringLiteral("main"));
    QVERIFY(window);
    QQuickItem* box = nullptr;
    const auto look = [&](const auto& self, QQuickItem* from) -> void {
        for (QQuickItem* item : from->childItems()) {
            if (!box && item->property("displayText").toString() == QLatin1String("All devices"))
                box = item;
            self(self, item);
        }
    };
    look(look, window->contentItem());
    QVERIFY(box);
    QObject* popup = box->property("popup").value<QObject*>();
    QVERIFY(QMetaObject::invokeMethod(popup, "open"));
    QTRY_VERIFY(popup->property("opened").toBool());
    // The words of a row that isn't chosen are read on the background of the list.
    const auto isRead = [&] {
        const QImage picture = window->grabWindow();
        if (qEnvironmentVariableIsSet("DROPDOWN_PICTURE"))
            picture.save(qEnvironmentVariable("DROPDOWN_PICTURE"));
        const QPoint at = (box->mapToScene(QPointF(6, box->height() + 40)) * picture.devicePixelRatio()).toPoint();
        int darkest = 255, lightest = 0;
        for (int x = at.x(); x < at.x() + 90; ++x) {
            for (int y = at.y() - 6; y < at.y() + 6; ++y) {
                const int gray = qGray(picture.pixel(x, y));
                darkest = qMin(darkest, gray);
                lightest = qMax(lightest, gray);
            }
        }
        return lightest - darkest > 120;
    };
    QTRY_VERIFY(isRead());
    QVERIFY(QMetaObject::invokeMethod(popup, "close"));
}

void TestUiThemeEditor::aBrokenThemeOfAnApplicationIsTold()
{
    QVERIFY(!ThemeEditor::applicationProblem(m_folder.path()).isEmpty());
}

void TestUiThemeEditor::changesThatAreNotSavedAreAskedAbout()
{
    m_themes->tryColour(QStringLiteral("base/accent"), {{QStringLiteral("hue"), 1}, {QStringLiteral("saturation"), 2}, {QStringLiteral("value"), 3}, {QStringLiteral("alpha"), 255}});
    m_themes->keep();
    QQuickWindow* main = sample(QStringLiteral("main"));
    QQuickWindow* preferences = sample(QStringLiteral("preferences"));
    m_editor->close();
    QVERIFY(m_editor->isVisible());
    QQuickWindow* question = nullptr;
    QTRY_VERIFY((question = windowThatSays(QStringLiteral("Save the changes to the UI theme?"))) != nullptr);
    QTRY_VERIFY(question->activeFocusItem() != nullptr); // it has the keyboard
    QTest::keyClick(question, Qt::Key_Escape);
    QTRY_VERIFY(!question->isVisible());
    QVERIFY(m_editor->isVisible());
    QVERIFY(main->isVisible() && preferences->isVisible());
    m_themes->undo();
}

// Presses Discard in the question about unsaved changes.
void TestUiThemeEditor::discard()
{
    QQuickWindow* question = nullptr;
    QTRY_VERIFY((question = windowThatSays(QStringLiteral("Save the changes to the UI theme?"))) != nullptr);
    QTRY_VERIFY(question->activeFocusItem() != nullptr);
    QQuickItem* button = itemNamed(question, QStringLiteral("CButton"), QStringLiteral("Discard"));
    QVERIFY(button != nullptr);
    QMetaObject::invokeMethod(button, "click");
    QTRY_VERIFY(!question->isVisible());
}

void TestUiThemeEditor::theLibraryThemeGoesToTheSideItWasAskedFor()
{
    const QVariantMap colour{{QStringLiteral("hue"), 1}, {QStringLiteral("saturation"), 2}, {QStringLiteral("value"), 3}, {QStringLiteral("alpha"), 255}};
    for (const bool isDark : {false, true}) {
        m_themes->setDark(isDark);
        m_themes->tryColour(QStringLiteral("base/accent"), colour);
        m_themes->keep();
    }
    m_themes->setDark(true);
    QVERIFY(QMetaObject::invokeMethod(m_editor, "loadLibraryTheme"));
    discard();
    QTRY_VERIFY(!m_themes->isUnsaved(true));
    QVERIFY(m_themes->isDark());
    QVERIFY(m_themes->isUnsaved(false)); // the other side is left alone
    m_themes->setDark(false);
    m_themes->undo();
}

void TestUiThemeEditor::aProgramAddsItsOwnWindows()
{
    const auto buttons = [this] {
        QList<const QQuickItem*> all;
        const QQuickItem* about = itemNamed(m_editor, QStringLiteral("CButton"), QStringLiteral("About box"));
        for (const QQuickItem* each : about->parentItem()->childItems()) {
            if (!each->property("text").toString().isEmpty())
                all << each;
        }
        // As a person reads them.
        std::ranges::sort(all, {}, [](const QQuickItem* each) { return std::pair(each->y(), each->x()); });
        QStringList names;
        for (const QQuickItem* each : std::as_const(all))
            names << each->property("text").toString();
        return names;
    };
    // A menu closes when another window gets the keyboard, so the editor has it first.
    const auto openView = [this] {
        m_editor->requestActivate();
        QVERIFY(QTest::qWaitForWindowActive(m_editor));
        const QQuickItem* view = itemNamed(m_editor, QStringLiteral("CMenuBarItem"), QStringLiteral("&View"));
        QTest::mouseClick(m_editor, Qt::LeftButton, {}, view->mapToScene(QPointF(8, 8)).toPoint());
        QTRY_VERIFY(itemNamed(m_editor, QStringLiteral("CMenuItem"), QStringLiteral("&Main window")) != nullptr);
        // Its entries get their places when it is drawn.
        QVERIFY(QTest::qWaitForWindowExposed(m_editor));
        QTest::qWait(50);
    };
    const auto entries = [this, &openView] {
        openView();
        QStringList names;
        const QQuickItem* first = itemNamed(m_editor, QStringLiteral("CMenuItem"), QStringLiteral("&Main window"));
        if (first == nullptr)
            return names;
        QList<const QQuickItem*> all;
        for (const QQuickItem* each : first->parentItem()->childItems()) {
            if (each->isVisible() && !each->property("text").toString().isEmpty())
                all << each;
        }
        std::ranges::sort(all, {}, [](const QQuickItem* each) { return each->y(); });
        for (const QQuickItem* each : std::as_const(all))
            names << each->property("text").toString();
        QTest::keyClick(m_editor, Qt::Key_Escape);
        static_cast<void>(QTest::qWaitFor([this] { return itemNamed(m_editor, QStringLiteral("CMenuItem"), QStringLiteral("&Main window")) == nullptr; }));
        QTest::qWait(50);
        return names;
    };
    const auto click = [this](const QQuickItem* item) {
        QVERIFY(item != nullptr);
        QTest::mouseClick(m_editor, Qt::LeftButton, {}, item->mapToScene(QPointF(item->width() / 2, item->height() / 2)).toPoint());
    };
    // Always in the same order: the windows of the program after the first two, the About box last.
    const auto samples = [](const QStringList& own) { return QStringList{QStringLiteral("Main window"), QStringLiteral("Preferences window")} + own + QStringList{QStringLiteral("About box")}; };
    const auto view = [](const QStringList& own) { return QStringList{QStringLiteral("&Main window"), QStringLiteral("&Preferences window")} + own + QStringList{QStringLiteral("&About box")}; };
    QCOMPARE(buttons(), samples({}));
    QCOMPARE(entries(), view({}));
    // The About box from the menu.
    QQuickWindow* aboutBox = sample(QStringLiteral("about"));
    aboutBox->close();
    openView();
    click(itemNamed(m_editor, QStringLiteral("CMenuItem"), QStringLiteral("&About box")));
    QTRY_VERIFY(aboutBox->isVisible());
    aboutBox->close();

    // One made with the library, and one of Qt's own.
    std::vector<std::unique_ptr<QQuickWindow>> windows;
    for (const char* code : {"import Chrono.Quick\nCWindow { title: \"First\"; placeKey: \"first-of-the-program\" }", "import QtQuick\nWindow { title: \"Second\"; width: 300; height: 200 }"}) {
        QQmlComponent component(&*m_engine);
        component.setData(code, QUrl());
        windows.emplace_back(qobject_cast<QQuickWindow*>(component.create()));
        QVERIFY2(windows.back(), qPrintable(component.errorString()));
    }
    const QStringList names{QStringLiteral("Files & folders"), QStringLiteral("Second")};
    const QStringList written{QStringLiteral("Files && folders"), QStringLiteral("Second")};
    QVariantList own;
    for (int count = 1; count <= 2; ++count) {
        own << QVariantMap{{QStringLiteral("name"), names[count - 1]}, {QStringLiteral("window"), QVariant::fromValue<QObject*>(windows[count - 1].get())}};
        m_editor->setProperty("ownWindows", own);
        QTest::qWait(50);
        QCOMPARE(buttons(), samples(written.first(count)));
        QCOMPARE(entries(), view(written.first(count)));
        for (int index = 0; index < count; ++index) {
            QQuickWindow* window = windows[index].get();
            for (const bool byMenu : {false, true}) {
                for (const bool isMinimized : {false, true}) {
                    isMinimized ? window->showMinimized() : window->hide();
                    m_editor->requestActivate();
                    QTRY_VERIFY(m_editor->isActive());
                    if (byMenu)
                        openView();
                    click(itemNamed(m_editor, byMenu ? QStringLiteral("CMenuItem") : QStringLiteral("CButton"), written[index]));
                    QTRY_VERIFY(window->isVisible());
                    QVERIFY(window->visibility() != QWindow::Minimized);
                    QTRY_VERIFY(window->isActive());
                }
            }
        }
    }
    // The buttons stay in view, also in the narrowest window.
    const QSize was = m_editor->size();
    m_editor->resize(m_editor->minimumWidth(), was.height());
    QTest::qWait(50);
    for (const QString& name : samples(written)) {
        const QQuickItem* button = itemNamed(m_editor, QStringLiteral("CButton"), name);
        QVERIFY(button != nullptr);
        QVERIFY2(button->mapToScene(QPointF(button->width(), 0)).x() <= m_editor->width(), qPrintable(name));
    }
    m_editor->resize(was);
    // A window that is gone does nothing.
    windows.pop_back();
    QTest::failOnWarning(QRegularExpression(QStringLiteral("Error")));
    QCOMPARE(itemNamed(m_editor, QStringLiteral("CButton"), written[1])->property("target").value<QObject*>(), nullptr);
    openView();
    QCOMPARE(itemNamed(m_editor, QStringLiteral("CMenuItem"), written[1])->property("target").value<QObject*>(), nullptr);
    click(itemNamed(m_editor, QStringLiteral("CMenuItem"), written[1]));
    click(itemNamed(m_editor, QStringLiteral("CButton"), written[1]));
    m_editor->setProperty("ownWindows", QVariantList());
    QTest::qWait(50);
    QCOMPARE(buttons(), samples({}));
    QCOMPARE(entries(), view({}));
}

void TestUiThemeEditor::aFactoryResetAsksOnceAndLeavesNoSettings()
{
    m_themes->tryColour(QStringLiteral("base/accent"), {{QStringLiteral("hue"), 1}, {QStringLiteral("saturation"), 2}, {QStringLiteral("value"), 3}, {QStringLiteral("alpha"), 255}});
    m_themes->keep();
    m_settings->setValue(QStringLiteral("something"), 1);
    QSignalSpy restart(CProgram::instance(), &CProgram::restartRequested);
    auto* general = sample(QStringLiteral("settings"))->property("general").value<QObject*>();
    QVERIFY(general != nullptr);
    QVERIFY(QMetaObject::invokeMethod(general, "askFactoryReset"));
    QQuickWindow* question = nullptr;
    QTRY_VERIFY((question = windowThatSays(general->property("factoryResetText").toString())) != nullptr);
    QTRY_VERIFY(question->activeFocusItem() != nullptr);
    QQuickItem* reset = itemNamed(question, QStringLiteral("CButton"), QStringLiteral("Reset"));
    QVERIFY(reset != nullptr);
    QMetaObject::invokeMethod(reset, "click");
    discard();
    QTRY_COMPARE(restart.count(), 1);
    // The program ends now, a sample message box open or not: no second question, and no window brings its place back.
    QQuickWindow* box = sample(QStringLiteral("message:0"));
    QTRY_VERIFY(box->isVisible());
    QVERIFY(box->close());
    QVERIFY(!box->isVisible());
    m_editor->close();
    QTRY_VERIFY(!m_editor->isVisible());
    QVERIFY(windowThatSays(QStringLiteral("Save the changes to the UI theme?")) == nullptr);
    QCOMPARE(m_settings->allKeys(), QStringList());
}

int main(int argc, char* argv[])
{
    chrono_quick::QtArguments arguments(argc, argv);
    QGuiApplication application(arguments.count(), arguments.values());
    TestUiThemeEditor test;
    return QTest::qExec(&test, argc, argv);
}

#include "test_ui_theme_editor.moc"
