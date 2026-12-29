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

#pragma once

#include "app_setup.h"
#include "chrono_quick/look/program_scale.h"
#include "chrono_quick/program/c_program.h"
#include "settings_files.h"

#include <QFileInfo>
#include <QGuiApplication>
#include <QObject>
#include <QQuickWindow>
#include <QTest>
#include <QVariant>

// --- Version ------------------------------------------------------------
// start_for_tests.h 2.0.154

// --- Version history ----------------------------------------------------
// v2.0.154: In US English, whatever the language of the computer
// v2.0.151: Initial release: what the tests need of the library

// The program's own look, theme, shortcuts and updater, as at its start.
inline void startForTests()
{
    static chrono_vault::SettingsFile settings;
    if (!settings.contains(QStringLiteral("program/language"))) {
        settings.setValue(QStringLiteral("program/language"), QStringLiteral("en_US")); // never that of the computer
    }
    chrono_vault::startProgram(settings);
}

// Chrono Vault's own settings as the settings window shows them.
inline QObject* ownSettings(QObject* settingsWindow)
{
    return settingsWindow->property("own").value<QObject*>();
}

// The file window that is open, or null.
inline QObject* openFileWindow(QObject* root)
{
    const QList<QObject*> all = root->findChildren<QObject*>(QStringLiteral("filePickerWindow"));
    for (QObject* one : all) {
        if (one->property("visible").toBool()) {
            return one;
        }
    }
    return nullptr;
}

// Types the file's full path in the open file window and presses Enter.
inline void answerFileWindow(QObject* dialog, const QString& path)
{
    dialog->findChild<QObject*>(QStringLiteral("fileName"))->setProperty("text", path);
    QTest::keyClick(qobject_cast<QQuickWindow*>(dialog), Qt::Key_Return);
}

// Presses a button of the open question with this title, by its words.
inline bool pressIn(const QString& title, const QString& button)
{
    QWindow* question = nullptr;
    const bool isThere = QTest::qWaitFor([&]() {
        for (QWindow* one : QGuiApplication::allWindows()) {
            if (one->isVisible() && one->title() == title) {
                question = one;
            }
        }
        return question != nullptr;
    }, 3000);
    return isThere && QMetaObject::invokeMethod(question, "press", Q_ARG(QVariant, QVariant(button)))
           && QTest::qWaitFor([&]() { return !question->isVisible(); }, 3000);
}
inline bool discardChanges() { return pressIn(QStringLiteral("Unsaved changes"), QStringLiteral("Discard")); }
inline bool confirmDefaults() { return pressIn(QStringLiteral("Restore defaults"), QStringLiteral("Restore Defaults")); }
