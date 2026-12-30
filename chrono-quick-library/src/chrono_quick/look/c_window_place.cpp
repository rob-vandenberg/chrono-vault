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
#include "chrono_quick/look/c_window_place.h"

#include "chrono_quick/look/program_scale.h"
#include "chrono_quick/program/program_settings.h"

#include <QGuiApplication>
#include <QScreen>
#include <QSettings>

#include <algorithm>
#include <cstring>

#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
#include <QDBusConnection>
#include <QDBusConnectionInterface>

// --- Version ------------------------------------------------------------
// c_window_place.cpp 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: The size it keeps can be asked for before it opens
// v0.0.11: A window is brought whole on the screen when its frame is known, not after a fixed time
// v0.0.4: A window that keeps its size again reads it again
// v0.0.3: A place to open at the first time
// v0.0.2: Initial release

#endif

namespace chrono_quick {

namespace {

// KWin on X11 gives every ordinary dialog a minimize button, whatever it asks for; a utility window has none.
bool isKWinOnX11()
{
#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
    static const bool isIt = QGuiApplication::platformName() == QLatin1String("xcb") && QDBusConnection::sessionBus().isConnected()
                             && QDBusConnection::sessionBus().interface()->isServiceRegistered(QStringLiteral("org.kde.KWin"));
    return isIt;
#else
    return false;
#endif
}

} // namespace

namespace {

const char* const leftOut = "chronoQuickLeftOut";

} // namespace

CWindowPlace::CWindowPlace(QObject* parent) : QObject(parent)
{
    // Many changes come while a window is dragged; one write when it rests.
    constexpr int rest = 400;
    m_wait.setSingleShot(true);
    m_wait.setInterval(rest);
    connect(&m_wait, &QTimer::timeout, this, &CWindowPlace::keep);
}

void CWindowPlace::componentComplete()
{
    if (m_window == nullptr)
        return;
    const auto changed = [this] {
        if (!m_window->isVisible())
            return;
        noteSize();
        m_wait.start();
    };
    connect(m_window, &QWindow::widthChanged, this, changed);
    connect(m_window, &QWindow::heightChanged, this, changed);
    connect(m_window, &QWindow::xChanged, this, changed);
    connect(m_window, &QWindow::yChanged, this, changed);
    connect(m_window, &QWindow::visibleChanged, this, [this](bool isVisible) {
        if (isVisible) {
            // The program knows a frame from before, or gets it at once, but on X11 the window manager can tell it any time later.
            QMetaObject::invokeMethod(this, &CWindowPlace::keepWhole, Qt::QueuedConnection);
            if (QGuiApplication::platformName() == QLatin1String("xcb"))
                QCoreApplication::instance()->installNativeEventFilter(this);
            return;
        }
        QCoreApplication::instance()->removeNativeEventFilter(this);
        noteSize(); // a last change can come with the closing itself
        keep();
        endAfterLast();
    });
    connect(this, &CWindowPlace::firstChanged, this, &CWindowPlace::fit);
    if (m_scales)
        connect(&ProgramScaleNotifier::instance(), &ProgramScaleNotifier::changed, this, &CWindowPlace::fit);
}

// X11 only, from the showing of the window until its frame is known: a property of the window changed, and its frame is one.
bool CWindowPlace::nativeEventFilter(const QByteArray& type, void* message, qintptr*)
{
    constexpr int propertyNotify = 28;
    constexpr int typeOnly = 0x7f;
    constexpr int window = 4;
    if (type != "xcb_generic_event_t" || message == nullptr || m_window == nullptr)
        return false;
    const auto* bytes = static_cast<const char*>(message);
    quint32 of = 0;
    std::memcpy(&of, bytes + window, sizeof of);
    if ((static_cast<quint8>(bytes[0]) & typeOnly) == propertyNotify && of == m_window->winId())
        QMetaObject::invokeMethod(this, &CWindowPlace::lookAtFrame, Qt::QueuedConnection); // after Qt has seen it
    return false;
}

void CWindowPlace::lookAtFrame()
{
    // None yet, or one that Qt works out while the window manager still makes it.
    const QMargins frame = m_window != nullptr ? m_window->frameMargins() : QMargins();
    if (frame.isNull() || frame.left() < 0 || frame.top() < 0 || frame.right() < 0 || frame.bottom() < 0)
        return;
    QCoreApplication::instance()->removeNativeEventFilter(this);
    keepWhole();
}

QRect CWindowPlace::areaOf(const QWindow* window)
{
    const QScreen* screen = window != nullptr ? window->screen() : QGuiApplication::primaryScreen();
    if (screen == nullptr)
        return {0, 0, 1 << 20, 1 << 20};
    return screen->availableGeometry() - (window != nullptr ? window->frameMargins() : QMargins());
}

QSize CWindowPlace::roomFor(const QWindow* window)
{
    return areaOf(window).size();
}

void CWindowPlace::leaveOut(QWindow* window, int pixels)
{
    if (window != nullptr)
        window->setProperty(leftOut, pixels);
}

// The size the user gave it, at 100%.
QSizeF CWindowPlace::ownSize() const
{
    return QSizeF(m_window->size() - QSize(m_window->property(leftOut).toInt(), 0)) / (m_scales ? programScaleFactor() : 1.0);
}

QWindow* CWindowPlace::mainWindowOf(QWindow* window)
{
    while (window != nullptr && window->transientParent() != nullptr)
        window = window->transientParent();
    return window;
}

int CWindowPlace::dialogFlags(bool mayMaximize)
{
    Qt::WindowFlags flags = (isKWinOnX11() ? Qt::Tool : Qt::Dialog) | Qt::CustomizeWindowHint | Qt::WindowTitleHint
                            | Qt::WindowSystemMenuHint | Qt::WindowCloseButtonHint;
    if (mayMaximize)
        flags |= Qt::WindowMaximizeButtonHint;
    return static_cast<int>(flags);
}

QRect CWindowPlace::wholeOnScreen(const QRect& place, const QMargins& frame)
{
    const QScreen* most = nullptr;
    qint64 largest = 0;
    for (const QScreen* screen : QGuiApplication::screens()) {
        const QRect common = screen->availableGeometry().intersected(place);
        if (const qint64 size = qint64(common.width()) * common.height(); common.isValid() && size > largest) {
            largest = size;
            most = screen;
        }
    }
    if (most == nullptr)
        return {};
    const QRect room = most->availableGeometry() - frame;
    QRect moved(place.topLeft(), place.size().boundedTo(room.size()));
    moved.moveLeft(std::max(room.left(), std::min(moved.left(), room.right() + 1 - moved.width())));
    moved.moveTop(std::max(room.top(), std::min(moved.top(), room.bottom() + 1 - moved.height())));
    return moved;
}

QSizeF CWindowPlace::keptSize()
{
    read();
    return m_own;
}

void CWindowPlace::read()
{
    QSettings* settings = m_key.isEmpty() || m_forgets ? nullptr : programSettings();
    if (m_forgets) {
        m_own = QSizeF();
        m_hasPlace = false;
        m_isRead = false; // one that keeps its size again reads it again
    } else if (settings != nullptr && !m_isRead) {
        m_isRead = true;
        m_own = settings->value(m_key + QStringLiteral("-size")).toSizeF();
        m_hasPlace = settings->contains(m_key + QStringLiteral("-position"));
        m_place = settings->value(m_key + QStringLiteral("-position")).toPoint();
    }
}

void CWindowPlace::restore()
{
    if (m_window == nullptr)
        return;
    leaveOut(m_window, 0);
    read();
    QSettings* settings = m_key.isEmpty() || m_forgets ? nullptr : programSettings();
    // On its own screen first: that one limits its size.
    if (m_hasPlace) {
        const QPoint centre = QRect(m_place, m_own.isEmpty() ? m_window->size() : m_own.toSize()).center();
        QScreen* screen = QGuiApplication::screenAt(centre);
        if (screen == nullptr)
            screen = QGuiApplication::screenAt(m_place);
        if (screen != nullptr && screen != m_window->screen())
            m_window->setScreen(screen);
    }
    fit();
    const QRect kept = m_hasPlace ? wholeOnScreen(QRect(m_place, m_window->size())) : QRect();
    const QRect asked = m_hasPlace || qIsNaN(m_firstPlace.x()) ? QRect() : wholeOnScreen(QRect(m_firstPlace.toPoint(), m_window->size()));
    if (kept.isValid())
        m_window->setPosition(kept.topLeft());
    else if (asked.isValid())
        m_window->setPosition(asked.topLeft());
    else
        centre();
    if (settings != nullptr && settings->value(m_key + QStringLiteral("-maximized")).toBool())
        m_window->setWindowStates(Qt::WindowMaximized);
}

void CWindowPlace::show()
{
    if (m_window == nullptr)
        return;
    const QWindow* main = mainWindowOf(m_window);
    m_isOverMain = main != m_window && main->isVisible();
    // Shown the plain way, a window that was hidden forgets that it was maximized.
    if (m_window->windowStates() & Qt::WindowMaximized)
        m_window->showMaximized();
    else
        m_window->setVisible(true);
}

void CWindowPlace::fit()
{
    if (m_window == nullptr || m_window->windowStates() != Qt::WindowNoState)
        return;
    const QSizeF wanted = (m_own.isEmpty() ? m_first : m_own) * (m_scales ? programScaleFactor() : 1.0);
    if (wanted.isEmpty())
        return;
    m_given = QSize(qRound(wanted.width()) + m_window->property(leftOut).toInt(), qRound(wanted.height())).expandedTo(m_window->minimumSize()).boundedTo(m_window->maximumSize())
                  .boundedTo(roomFor(m_window));
    m_window->resize(m_given);
    if (m_window->isVisible())
        keepWhole();
}

// Its title bar and its buttons are always within reach.
void CWindowPlace::keepWhole()
{
    if (m_window == nullptr || !m_window->isVisible() || m_window->windowStates() != Qt::WindowNoState)
        return;
    const QRect now = m_window->geometry();
    const QRect whole = wholeOnScreen(now, m_window->frameMargins());
    if (!whole.isValid() || whole == now)
        return;
    if (whole.size() != now.size())
        m_given = whole.size();
    m_window->setGeometry(whole);
}

// The program ends with its last window, also when that is a dialog that still had a question while the main window closed.
void CWindowPlace::endAfterLast() const
{
    const QWindow* main = mainWindowOf(m_window);
    if (!m_isOverMain || main == m_window || main->isVisible() || !QGuiApplication::quitOnLastWindowClosed())
        return;
    const QWindowList all = QGuiApplication::topLevelWindows();
    if (std::none_of(all.cbegin(), all.cend(), [](const QWindow* each) { return each->isVisible(); }))
        QMetaObject::invokeMethod(QCoreApplication::instance(), &QCoreApplication::quit, Qt::QueuedConnection);
}

void CWindowPlace::centre()
{
    // On the main window; on the screen when that is hidden or minimized.
    const QWindow* main = mainWindowOf(m_window);
    const bool onMain = main != m_window && main->isVisible() && !(main->windowStates() & Qt::WindowMinimized);
    const QScreen* screen = onMain ? main->screen() : m_window->screen();
    if (screen == nullptr)
        return;
    const QRect under = onMain ? main->geometry() : screen->availableGeometry();
    QRect place(QPoint(), m_window->size());
    place.moveCenter(under.center());
    const QRect whole = wholeOnScreen(place);
    m_window->setPosition(whole.isValid() ? whole.topLeft() : place.topLeft());
}

void CWindowPlace::noteSize()
{
    // A size it was not given here is the user's.
    if (m_forgets || m_window->windowStates() != Qt::WindowNoState || m_window->size() == m_given)
        return;
    m_given = m_window->size();
    m_own = ownSize();
}

void CWindowPlace::keep()
{
    m_wait.stop();
    // Minimized says nothing about how the user left it.
    if (m_window == nullptr || m_forgets || (m_window->windowStates() & Qt::WindowMinimized))
        return;
    const bool isMaximized = m_window->windowStates() & Qt::WindowMaximized;
    if (m_window->windowStates() == Qt::WindowNoState) {
        m_place = m_window->position();
        m_hasPlace = true;
    }
    QSettings* settings = m_key.isEmpty() || areSettingsDeleted() ? nullptr : programSettings();
    if (settings == nullptr)
        return;
    settings->setValue(m_key + QStringLiteral("-maximized"), isMaximized);
    if (!isMaximized) {
        // The size the user gave it, never one made smaller to fit this screen.
        if (!m_own.isEmpty())
            settings->setValue(m_key + QStringLiteral("-size"), m_own);
        settings->setValue(m_key + QStringLiteral("-position"), m_place);
    }
}

} // namespace chrono_quick
