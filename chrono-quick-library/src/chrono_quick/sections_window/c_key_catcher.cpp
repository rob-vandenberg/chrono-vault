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
#include "chrono_quick/sections_window/c_key_catcher.h"

#include "chrono_quick/sections_window/c_window_keys.h"

#include <QGuiApplication>
#include <QKeyEvent>

// --- Version ------------------------------------------------------------
// c_key_catcher.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

CKeyCatcher::CKeyCatcher(QObject* parent) : QObject(parent)
{
    qGuiApp->installEventFilter(this);
}

bool CKeyCatcher::eventFilter(QObject* watched, QEvent* event)
{
    if (!m_isCatching || m_window == nullptr || QGuiApplication::focusWindow() != m_window)
        return false;
    if (event->type() == QEvent::ShortcutOverride) {
        event->accept();
        return true;
    }
    if (event->type() != QEvent::KeyPress || watched != m_window)
        return false;
    const auto& press = *static_cast<QKeyEvent*>(event);
    event->accept();
    if (press.isAutoRepeat() || !CWindowKeys::isKey(press))
        return true;
    if (press.key() == Qt::Key_Escape) {
        emit escaped();
        return true;
    }
    const QKeyCombination key = CWindowKeys::pressed(press);
    const bool isEnter = key.key() == Qt::Key_Return || key.key() == Qt::Key_Enter;
    if (isEnter && (key.keyboardModifiers() & ~Qt::KeypadModifier) == Qt::NoModifier && !m_keys.isEmpty()) {
        emit entered();
        return true;
    }
    const QKeySequence before = QKeySequence::fromString(m_keys, QKeySequence::PortableText);
    m_keys = (before.count() == 1 ? QKeySequence(before[0], key) : QKeySequence(key)).toString(QKeySequence::PortableText);
    emit keysChanged();
    return true;
}

} // namespace chrono_quick
