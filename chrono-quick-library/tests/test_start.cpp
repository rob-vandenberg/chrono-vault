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
#include "chrono_quick/look/library_look.h"
#include "chrono_quick/program/c_program.h"
#include "chrono_quick/program/qt_arguments.h"

#include <QGuiApplication>
#include <QProcess>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>
#include <QtQml/QQmlExtensionPlugin>

#include <cstdio>

// --- Version ------------------------------------------------------------
// test_start.cpp 0.0.11

// --- Version history ----------------------------------------------------
// v0.0.11: The language of the computer
// v0.0.8: What Qt gets on each system; a file name keeps its letters
// v0.0.2: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)

static const QString sayWords = QStringLiteral("--say-words");
static const QString sayLanguage = QStringLiteral("--say-language");

// How every program starts: Qt never takes the keyboard and mouse of the whole desktop for a menu (-nograb), and the texts have the
// program's own font, never the desktop's.
class TestStart : public QObject
{
    Q_OBJECT

private slots:
    void qtGetsNoGrab()
    {
        char program[] = "example";
        char option[] = "--window";
        char* given[] = {program, option, nullptr};
        chrono_quick::QtArguments arguments(2, given);
        QStringList words;
        for (int index = 0; index < arguments.count(); ++index)
            words.append(QString::fromLocal8Bit(arguments.values()[index]));
#ifdef Q_OS_WIN
        // The switch means nothing there, and Qt gets the arguments as they are.
        QCOMPARE(words, (QStringList{QStringLiteral("example"), QStringLiteral("--window")}));
        QCOMPARE(arguments.values()[1], given[1]);
#else
        QCOMPARE(words, (QStringList{QStringLiteral("example"), QStringLiteral("-nograb"), QStringLiteral("--window")}));
#endif
        QCOMPARE(arguments.values()[arguments.count()], nullptr);
        QCOMPARE(QString::fromLocal8Bit(given[1]), QStringLiteral("--window"));
    }

    // This program again, with a file name of letters that no language of a Windows computer has together.
    void aFileNameKeepsItsLetters()
    {
        const QString name = QString::fromUtf8("\xe6\x97\xa5\xc5\x82.png");
        QProcess again;
        again.start(QCoreApplication::applicationFilePath(), {sayWords, name});
        QVERIFY(again.waitForFinished(10000));
        QVERIFY2(QString::fromUtf8(again.readAllStandardOutput()).split(QLatin1Char('|')).contains(name), "the name lost letters");
    }

#ifndef Q_OS_WIN // where the language of the computer can't be given to one program
    void theFirstStartAndRestoreDefaultsHaveTheLanguageOfTheComputer_data()
    {
        QTest::addColumn<QString>("computer");
        QTest::addColumn<QString>("language");
        QTest::newRow("Dutch") << "nl_NL.UTF-8" << "nl";
        QTest::newRow("Dutch of Belgium") << "nl_BE.UTF-8" << "nl";
        QTest::newRow("British English") << "en_GB.UTF-8" << "en_GB";
        QTest::newRow("Australian English") << "en_AU.UTF-8" << "en_US";
        QTest::newRow("Portuguese") << "pt_PT.UTF-8" << "pt_PT";
        QTest::newRow("Brazilian Portuguese") << "pt_BR.UTF-8" << "en_US";
        QTest::newRow("Norwegian") << "nb_NO.UTF-8" << "nb";
        QTest::newRow("Polish") << "pl_PL.UTF-8" << "en_US";
        QTest::newRow("Dutch with the formats of Germany") << "nl_NL.UTF-8 de_DE.UTF-8" << "nl";
        QTest::newRow("none") << "C" << "en_US";
    }

    void theFirstStartAndRestoreDefaultsHaveTheLanguageOfTheComputer()
    {
        QFETCH(const QString, computer);
        QFETCH(const QString, language);
        QProcess again;
        QProcessEnvironment environment = QProcessEnvironment::systemEnvironment();
        for (const char* name : {"LANGUAGE", "LC_ALL"})
            environment.remove(QString::fromLatin1(name));
        environment.insert(QStringLiteral("LC_MESSAGES"), computer.section(QLatin1Char(' '), 0, 0));
        environment.insert(QStringLiteral("LANG"), computer.section(QLatin1Char(' '), -1));
        again.setProcessEnvironment(environment);
        again.start(QCoreApplication::applicationFilePath(), {sayLanguage});
        QVERIFY(again.waitForFinished(10000));
        // At the first start, after another choice, and after Restore Defaults.
        QCOMPARE(QString::fromUtf8(again.readAllStandardOutput()), QStringLiteral("%1 sv %1").arg(language));
    }
#endif

    void anOpenMenuAndDropdownLeaveTheKeyboardAlone()
    {
        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData(R"(
import QtQuick
import Chrono.Quick
Window {
    width: 300; height: 200; visible: true
    property alias menu: menu
    property alias choice: choice
    CMenu { id: menu; CMenuItem { text: "One" } }
    CDropDown { id: choice; model: ["One", "Two"] }
})", QUrl());
        const std::unique_ptr<QQuickWindow> window(qobject_cast<QQuickWindow*>(component.create()));
        QVERIFY2(window, qPrintable(component.errorString()));
        QVERIFY(QTest::qWaitForWindowExposed(window.get()));
        for (const char* name : {"menu", "choice"}) {
            QObject* part = window->property(name).value<QObject*>();
            QObject* popup = QByteArray(name) == "menu" ? part : part->property("popup").value<QObject*>();
            QVERIFY(QMetaObject::invokeMethod(popup, "open"));
            QTRY_VERIFY(popup->property("opened").toBool());
            // Inside the window: no window of its own that could take the keyboard.
            const auto* content = popup->property("contentItem").value<QQuickItem*>();
            QCOMPARE(content->window(), window.get());
            QCOMPARE(QGuiApplication::allWindows().size(), 1);
            QMetaObject::invokeMethod(popup, "close");
        }
    }

    void everyControlHasTheFontOfTheProgram()
    {
        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData("import QtQuick\nimport Chrono.Quick\nItem { property font words: a.font; property font button: b.font; CText { id: a } CButton { id: b } }", QUrl());
        const std::unique_ptr<QObject> item(component.create());
        QVERIFY2(item, qPrintable(component.errorString()));
        for (const char* name : {"words", "button"}) {
            QCOMPARE(item->property(name).value<QFont>().family(), QStringLiteral("Noto Sans"));
            QCOMPARE(item->property(name).value<QFont>().pointSizeF(), 10.0);
        }
    }
};

int main(int argc, char* argv[])
{
    if (argc > 1 && QString::fromLatin1(argv[1]) == sayWords) {
        chrono_quick::QtArguments arguments(argc, argv);
        QGuiApplication application(arguments.count(), arguments.values());
        std::fputs(QCoreApplication::arguments().join(QLatin1Char('|')).toUtf8().constData(), stdout);
        return 0;
    }
    QGuiApplication application(argc, argv);
    if (argc > 1 && QString::fromLatin1(argv[1]) == sayLanguage) {
        const QTemporaryDir folder;
        QSettings settings(folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
        chrono_quick::CProgram::start({.name = QStringLiteral("Example"), .version = QStringLiteral("1.0.0"), .repository = {}, .firstReleaseYear = 2026, .settings = &settings, .translations = QStringLiteral(":/i18n/example_")});
        auto* const program = chrono_quick::CProgram::instance();
        QStringList said{program->language()};
        program->setLanguage(QStringLiteral("sv"));
        said.append(program->language());
        program->restoreDefaults();
        said.append(program->language());
        std::fputs(said.join(QLatin1Char(' ')).toUtf8().constData(), stdout);
        return 0;
    }
    chrono_quick::useLibraryLook();
    TestStart test;
    return QTest::qExec(&test, argc, argv);
}

#include "test_start.moc"
