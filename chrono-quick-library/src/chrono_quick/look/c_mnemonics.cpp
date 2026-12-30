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
#include "chrono_quick/look/c_mnemonics.h"

#include <QGuiApplication>
#include <QKeyEvent>
#include <QKeySequence>
#include <QQmlEngine>

// --- Version ------------------------------------------------------------
// c_mnemonics.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

CMnemonics::CMnemonics()
{
    qGuiApp->installEventFilter(this);
}

CMnemonics* CMnemonics::instance()
{
    static CMnemonics* const mnemonics = new CMnemonics;
    return mnemonics;
}

CMnemonics* CMnemonics::create(QQmlEngine* engine, QJSEngine* script)
{
    Q_UNUSED(engine);
    Q_UNUSED(script);
    QQmlEngine::setObjectOwnership(instance(), QQmlEngine::CppOwnership);
    return instance();
}

QString CMnemonics::plain(const QString& text)
{
    QString words;
    for (qsizetype at = 0; at < text.size(); ++at) {
        if (text.at(at) == QLatin1Char('&') && at + 1 < text.size())
            ++at;
        words += text.at(at);
    }
    return words;
}

QString CMnemonics::shown(const QString& text, bool underlined)
{
    // Qt draws the letter after "&" underlined; without the "&" it draws the text as it is. A real "&" stays "&&".
    if (underlined)
        return text;
    return plain(text).replace(QLatin1String("&"), QLatin1String("&&"));
}

QString CMnemonics::keyOf(const QString& text)
{
    return QKeySequence::mnemonic(text).toString(QKeySequence::PortableText);
}

bool CMnemonics::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() == QEvent::KeyPress || event->type() == QEvent::KeyRelease) {
        const auto* key = static_cast<QKeyEvent*>(event);
        if (key->key() == Qt::Key_Alt)
            setUnderlined(event->type() == QEvent::KeyPress);
    } else if (event->type() == QEvent::ApplicationStateChange || event->type() == QEvent::FocusOut) {
        // Alt+Tab goes to another program, which gets the release of the key.
        setUnderlined(false);
    }
    return QObject::eventFilter(watched, event);
}

void CMnemonics::setUnderlined(bool underlined)
{
    if (underlined == m_areUnderlined)
        return;
    m_areUnderlined = underlined;
    emit areUnderlinedChanged();
}

} // namespace chrono_quick
