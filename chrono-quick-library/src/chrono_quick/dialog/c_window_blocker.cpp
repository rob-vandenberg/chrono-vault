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
#include "chrono_quick/dialog/c_window_blocker.h"

#include <QDropEvent>
#include <QGuiApplication>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTimer>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_window_blocker.cpp 0.0.6

// --- Version history ----------------------------------------------------
// v0.0.6: A shortcut that goes on working, such as Quit; the end of the session is never refused
// v0.0.2: Initial release

namespace chrono_quick {

CWindowBlocker::CWindowBlocker()
{
    qGuiApp->installEventFilter(this);
}

CWindowBlocker* CWindowBlocker::instance()
{
    static CWindowBlocker* const blocker = new CWindowBlocker;
    return blocker;
}

CWindowBlocker* CWindowBlocker::create(QQmlEngine* engine, QJSEngine* script)
{
    Q_UNUSED(engine);
    Q_UNUSED(script);
    QQmlEngine::setObjectOwnership(instance(), QQmlEngine::CppOwnership);
    return instance();
}

QList<CWindowBlocker::Open>::iterator CWindowBlocker::find(const QObject* window)
{
    return std::find_if(m_open.begin(), m_open.end(), [window](const Open& each) { return each.key == window; });
}

void CWindowBlocker::begin(QWindow* window)
{
    if (window == nullptr || find(window) != m_open.end())
        return;
    QWindow* active = QGuiApplication::focusWindow();
    m_open.append(Open{window, window, active != window ? active : nullptr});
    connect(window, &QObject::destroyed, this, &CWindowBlocker::release);
    connect(window, &QWindow::visibleChanged, this, [this, window](bool isVisible) {
        if (!isVisible)
            release(window);
    });
    emit currentChanged();
}

QWindow* CWindowBlocker::current() const
{
    return m_open.isEmpty() ? nullptr : m_open.constLast().window.data();
}

bool CWindowBlocker::belongsTo(const QWindow* window, const QWindow* owner)
{
    while (window != nullptr && window != owner)
        window = window->transientParent();
    return window != nullptr;
}

bool CWindowBlocker::isBlocked(QWindow* window) const
{
    const QWindow* top = current();
    return top != nullptr && window != nullptr && !belongsTo(window, top);
}

bool CWindowBlocker::isSessionEnding() const
{
    return qGuiApp->isSavingSession();
}

bool CWindowBlocker::close(QWindow* window)
{
    const QPointer<QWindow> before = m_closing;
    m_closing = window;
    const bool isClosed = window->close();
    m_closing = before;
    return isClosed;
}

bool CWindowBlocker::closeFrom(QWindow* window)
{
    while (QWindow* top = current()) {
        if (top == window || (window != nullptr && !belongsTo(top, window)))
            break;
        const qsizetype before = m_open.size();
        close(top);
        if (m_open.size() >= before)
            return false;
    }
    return true;
}

void CWindowBlocker::release(QObject* window)
{
    const auto found = find(window);
    if (found == m_open.end())
        return;
    const Open closed = *found;
    const bool wasInFront = found + 1 == m_open.end();
    const auto above = m_open.erase(found);
    // The one that was opened from it goes back to where this one would.
    if (above != m_open.end() && (above->before == nullptr || above->before == closed.window))
        above->before = closed.before;
    window->disconnect(this);
    emit currentChanged();
    // The keyboard goes back to where it was, once the closing is over.
    if (wasInFront && QGuiApplication::applicationState() == Qt::ApplicationActive) {
        QTimer::singleShot(0, this, [this, before = closed.before] {
            bringBack(before != nullptr && before->isVisible() && !isBlocked(before) ? before.data() : current());
        });
    }
}

void CWindowBlocker::bringBack(QWindow* window)
{
    if (window != nullptr && window->isVisible() && QGuiApplication::focusWindow() != window) {
        window->raise();
        window->requestActivate();
    }
}

QWindow* CWindowBlocker::windowOf(QObject* receiver)
{
    for (QObject* each = receiver; each != nullptr; each = each->parent()) {
        if (each->isWindowType())
            return static_cast<QWindow*>(each);
        if (const auto* item = qobject_cast<QQuickItem*>(each); item != nullptr && item->window() != nullptr)
            return item->window();
    }
    return nullptr;
}

bool CWindowBlocker::eventFilter(QObject* watched, QEvent* event)
{
    if (m_open.isEmpty())
        return false;
    if (event->type() == QEvent::Quit && watched == qGuiApp) {
        closeFrom(nullptr);
        return false;
    }
    // Everything a person does arrives at a window first; a shortcut arrives at its owner.
    const bool isShortcut = event->type() == QEvent::Shortcut;
    if (!watched->isWindowType() && !isShortcut)
        return false;
    if (isShortcut && watched->property("worksBehind").toBool())
        return false;
    QWindow* window = windowOf(watched);
    if (!isBlocked(window))
        return false;
    const auto front = [this] { QTimer::singleShot(0, this, [this] { bringBack(current()); }); };
    switch (event->type()) {
    case QEvent::MouseButtonPress:
    case QEvent::TouchBegin:
        front();
        [[fallthrough]];
    case QEvent::KeyPress:
    case QEvent::KeyRelease:
    case QEvent::ShortcutOverride:
    case QEvent::Shortcut:
    case QEvent::InputMethod:
    case QEvent::MouseButtonRelease:
    case QEvent::MouseButtonDblClick:
    case QEvent::MouseMove:
    case QEvent::Enter:
    case QEvent::Wheel:
    case QEvent::ContextMenu:
    case QEvent::TouchUpdate:
    case QEvent::TouchEnd:
    case QEvent::TabletPress:
    case QEvent::TabletMove:
    case QEvent::TabletRelease:
    case QEvent::NativeGesture:
        event->ignore();
        return true;
    case QEvent::FocusIn:
        // The desktop gave the keyboard to a blocked window: back to the one that works.
        front();
        return false;
    case QEvent::Close:
        // Logging out or shutting down closes everything: the program must get to store what is being typed.
        if (m_closing == window || !event->spontaneous() || isSessionEnding())
            return false;
        event->ignore();
        emit closeRefused(window);
        front();
        return true;
    case QEvent::DragEnter:
    case QEvent::DragMove:
    case QEvent::Drop: {
        auto* drop = static_cast<QDropEvent*>(event);
        drop->setDropAction(Qt::IgnoreAction);
        drop->ignore();
        if (event->type() == QEvent::Drop)
            emit dropRefused(window, drop->mimeData());
        return true;
    }
    default:
        return false;
    }
}

} // namespace chrono_quick
