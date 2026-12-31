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
#include "chrono_quick/program/c_program.h"
#include "chrono_quick/sections_window/c_command_keys.h"
#include "chrono_quick/sections_window/c_shortcuts.h"
#include "chrono_quick/updates/c_updater.h"

#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMouseEvent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSettings>
#include <QTemporaryDir>
#include <QtQml/QQmlExtensionPlugin>
#include <QtQuickTest/quicktest.h>

// --- Version ------------------------------------------------------------
// test_in_windows.cpp 0.0.27

// --- Version history ----------------------------------------------------
// v0.0.27: nameCommands()
// v0.0.2: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)

using namespace chrono_quick;

// GitHub's answer with one release of this version.
static QByteArray releases(const QString& version);

// What the tests in windows/ need of the world outside the windows: "Outside".
class Outside : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString folder READ folder CONSTANT)

public:
    Outside() : settings(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat) {}

    QString folder() const { return m_folder.path(); }
    Q_INVOKABLE void write(const QString& path, const QString& text) const
    {
        QDir().mkpath(QFileInfo(path).path());
        QFile file(path);
        if (file.open(QIODevice::WriteOnly))
            file.write(text.toUtf8());
    }
    Q_INVOKABLE QString read(const QString& path) const
    {
        QFile file(path);
        return file.open(QIODevice::ReadOnly) ? QString::fromUtf8(file.readAll()) : QString();
    }
    Q_INVOKABLE QVariant setting(const QString& key) { return settings.value(key); }
    Q_INVOKABLE void forget() { settings.clear(); }
    // Other names for the commands, such as long ones of another language: by their ids. Without any they have their own again.
    Q_INVOKABLE void nameCommands(const QVariantMap& names)
    {
        commandNames = names;
        CShortcuts::instance()->tellChanged();
    }
    // The window of the program in front of the others, for a question that a window opened by itself.
    Q_INVOKABLE QObject* front() const { return kept(QGuiApplication::focusWindow()); }
    // What a function gives to QML without a parent, QML deletes when it likes, unless it is said to stay.
    template<typename Object> static Object* kept(Object* object)
    {
        if (object != nullptr && QJSEngine::objectOwnership(object) == QJSEngine::CppOwnership)
            QJSEngine::setObjectOwnership(object, QJSEngine::CppOwnership);
        return object;
    }
    Q_INVOKABLE QQuickItem* itemWith(QObject* window, const QString& property, const QString& value) const
    {
        const auto* quick = qobject_cast<QQuickWindow*>(window);
        return quick == nullptr ? nullptr : kept(find(quick->contentItem(), property.toUtf8(), value));
    }
    // A key as the desktop gives it: to the window with the keyboard.
    Q_INVOKABLE void press(int key, int modifiers = 0, const QString& text = QString()) const
    {
        QTest::keyEvent(QTest::Click, QGuiApplication::focusWindow(), static_cast<Qt::Key>(key), static_cast<Qt::KeyboardModifiers>(modifiers));
        Q_UNUSED(text)
    }
    Q_INVOKABLE void type(const QString& text) const
    {
        for (const QChar& letter : text)
            QTest::keyEvent(QTest::Click, QGuiApplication::focusWindow(), letter.toLatin1());
    }
    Q_INVOKABLE void offerUpdate(const QString& version)
    {
        CUpdater* updater = CProgram::instance()->updater();
        updater->setInstallKindForTests(CUpdater::InstallKind::Deb);
        updater->answerForTests(releases(version), true);
    }
    Q_INVOKABLE void downloaded(const QString& path) { CProgram::instance()->updater()->downloadedForTests(path); }
    Q_INVOKABLE void installed(bool succeeded) { CProgram::instance()->updater()->installAnsweredForTests(succeeded, QString()); }

private:
    static QQuickItem* find(QQuickItem* from, const QByteArray& property, const QString& value)
    {
        if (from->isVisible() && from->property(property.constData()).toString() == value)
            return from;
        for (QQuickItem* child : from->childItems()) {
            if (QQuickItem* found = find(child, property, value); found != nullptr)
                return found;
        }
        return nullptr;
    }

    QTemporaryDir m_folder;

public:
    QSettings settings;
    QVariantMap commandNames;
};

class Setup : public QObject
{
    Q_OBJECT

public slots:
    void applicationAvailable()
    {
        m_outside = std::make_unique<Outside>();
        CProgram::start({.name = QStringLiteral("Chrono Example"), .version = QStringLiteral("1.0.0"),
                         .repository = QStringLiteral("owner/chrono-example"), .firstReleaseYear = 2026, .settings = &m_outside->settings});
        using Action = CShortcutProgram::Action;
        m_keys = std::make_unique<CCommandKeys>(
            [names = &m_outside->commandNames] {
                QList<Action> actions{{QStringLiteral("open"), QStringLiteral("File"), QStringLiteral("Open")},
                                      {QStringLiteral("save"), QStringLiteral("File"), QStringLiteral("Save")},
                                      {QStringLiteral("comment"), QStringLiteral("Edit"), QStringLiteral("Comment")},
                                      {QStringLiteral("other"), QStringLiteral("Edit"), QStringLiteral("Other")}};
                for (Action& action : actions)
                    action.name = names->value(action.id, action.name).toString();
                return actions;
            },
            QHash<QString, QStringList>{{QStringLiteral("open"), {QStringLiteral("Ctrl+O")}}, {QStringLiteral("save"), {QStringLiteral("Ctrl+S")}},
                                        {QStringLiteral("comment"), {QStringLiteral("Ctrl+K, Ctrl+C")}}},
            &m_outside->settings);
        CShortcuts::setProgram(m_keys.get());
    }
    void qmlEngineAvailable(QQmlEngine* engine)
    {
        engine->rootContext()->setContextProperty(QStringLiteral("Outside"), m_outside.get());
        CProgram::follow(engine);
    }

private:
    std::unique_ptr<Outside> m_outside;
    std::unique_ptr<CCommandKeys> m_keys;
};

static QByteArray releases(const QString& version)
{
    const QString page = QStringLiteral("https://github.com/owner/chrono-example/releases/");
    const QString package = QStringLiteral("chrono-example-%1-amd64.deb").arg(version);
    const QJsonObject asset{{QStringLiteral("name"), package}, {QStringLiteral("size"), 1000},
                            {QStringLiteral("digest"), QString(QStringLiteral("sha256:") + QString(64, QLatin1Char('a')))},
                            {QStringLiteral("browser_download_url"), QString(page + QStringLiteral("download/%1/").arg(version) + package)}};
    const QJsonObject release{{QStringLiteral("tag_name"), version}, {QStringLiteral("draft"), false}, {QStringLiteral("prerelease"), false},
                              {QStringLiteral("html_url"), QString(page + QStringLiteral("tag/") + version)},
                              {QStringLiteral("assets"), QJsonArray{asset}}};
    return QJsonDocument(QJsonArray{release}).toJson();
}

int main(int argc, char** argv)
{
    QTEST_SET_MAIN_SOURCE_PATH
    Setup setup;
    return quick_test_main_with_setup(argc, argv, "windows", nullptr, &setup);
}

#include "test_in_windows.moc"
