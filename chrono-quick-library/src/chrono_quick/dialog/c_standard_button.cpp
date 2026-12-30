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
#include "chrono_quick/dialog/c_standard_button.h"

#include "chrono_quick/program/c_program.h"

#include <QCoreApplication>
#include <QJSEngine>

// --- Version ------------------------------------------------------------
// c_standard_button.cpp 0.0.11

// --- Version history ----------------------------------------------------
// v0.0.11: The words of the buttons in every language, also where Qt has no translation
// v0.0.10: A text of C++ shown in QML follows a change of language at once
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

const char* englishWords(int button)
{
    switch (button) {
    case CStandardButton::Ok: return QT_TRANSLATE_NOOP("QPlatformTheme", "OK");
    case CStandardButton::Save: return QT_TRANSLATE_NOOP("QPlatformTheme", "Save");
    case CStandardButton::SaveAll: return QT_TRANSLATE_NOOP("QPlatformTheme", "Save All");
    case CStandardButton::Open: return QT_TRANSLATE_NOOP("QPlatformTheme", "Open");
    case CStandardButton::Yes: return QT_TRANSLATE_NOOP("QPlatformTheme", "&Yes");
    case CStandardButton::YesToAll: return QT_TRANSLATE_NOOP("QPlatformTheme", "Yes to &All");
    case CStandardButton::No: return QT_TRANSLATE_NOOP("QPlatformTheme", "&No");
    case CStandardButton::NoToAll: return QT_TRANSLATE_NOOP("QPlatformTheme", "N&o to All");
    case CStandardButton::Abort: return QT_TRANSLATE_NOOP("QPlatformTheme", "Abort");
    case CStandardButton::Retry: return QT_TRANSLATE_NOOP("QPlatformTheme", "Retry");
    case CStandardButton::Ignore: return QT_TRANSLATE_NOOP("QPlatformTheme", "Ignore");
    case CStandardButton::Close: return QT_TRANSLATE_NOOP("QPlatformTheme", "Close");
    case CStandardButton::Cancel: return QT_TRANSLATE_NOOP("QPlatformTheme", "Cancel");
    case CStandardButton::Discard: return QT_TRANSLATE_NOOP("QPlatformTheme", "Discard");
    case CStandardButton::Help: return QT_TRANSLATE_NOOP("QPlatformTheme", "Help");
    case CStandardButton::Apply: return QT_TRANSLATE_NOOP("QPlatformTheme", "Apply");
    case CStandardButton::Reset: return QT_TRANSLATE_NOOP("QPlatformTheme", "Reset");
    case CStandardButton::RestoreDefaults: return QT_TRANSLATE_NOOP("QPlatformTheme", "Restore Defaults");
    default: return nullptr;
    }
}

} // namespace

CStandardButton::CStandardButton(QObject* parent) : QObject(parent)
{
    connect(CProgram::instance(), &CProgram::textsChanged, this, &CStandardButton::wordsChanged);
}

QJSValue CStandardButton::wordsInQml()
{
    QJSEngine* engine = qjsEngine(this);
    if (engine != nullptr && m_words.isUndefined()) {
        // The one that is asked has a parent, so the engine never deletes it.
        const QJSValue maker = engine->evaluate(QStringLiteral("(function(asked) { return function(button) { return asked.wordsOf(button) } })"));
        m_words = maker.call({engine->newQObject(new CStandardButton(this))});
    }
    return m_words;
}

QString CStandardButton::words(int button)
{
    // Under the name Qt has for them. Qt translates them too, but not in every language, and its files are not on every computer.
    const char* english = englishWords(button);
    return english == nullptr ? QString() : QCoreApplication::translate("QPlatformTheme", english);
}

QString CStandardButton::icon(int button)
{
    switch (button) {
    case Ok:
    case Yes:
    case YesToAll:
    case Apply: return QStringLiteral("ok");
    case Cancel:
    case No:
    case NoToAll:
    case Abort: return QStringLiteral("cancel");
    case Close: return QStringLiteral("close");
    case Discard: return QStringLiteral("delete");
    default: return {};
    }
}

bool CStandardButton::accepts(int button)
{
    switch (button) {
    case Ok:
    case Save:
    case SaveAll:
    case Open:
    case Yes:
    case YesToAll:
    case Retry:
    case Ignore: return true;
    default: return false;
    }
}

bool CStandardButton::rejects(int button)
{
    return button == Cancel || button == Close || button == Abort || button == No || button == NoToAll;
}

} // namespace chrono_quick
