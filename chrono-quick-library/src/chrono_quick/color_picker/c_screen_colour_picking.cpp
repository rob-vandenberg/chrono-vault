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
#include "chrono_quick/color_picker/c_screen_colour_picking.h"

#include <QCursor>
#include <QGuiApplication>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPixmap>
#include <QRasterWindow>
#include <QScreen>

// --- Version ------------------------------------------------------------
// c_screen_colour_picking.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

QColor screenColourAt(const QPoint& place)
{
    QScreen* screen = QGuiApplication::screenAt(place);
    if (screen == nullptr)
        screen = QGuiApplication::primaryScreen();
    if (screen == nullptr)
        return {};
    const QPoint onScreen = place - screen->geometry().topLeft();
    const QPixmap pixel = screen->grabWindow(0, onScreen.x(), onScreen.y(), 1, 1);
    return pixel.isNull() ? QColor() : pixel.toImage().pixelColor(0, 0);
}

// The picture of a screen, over that screen.
class ScreenCover : public QRasterWindow
{
public:
    ScreenCover(QScreen* screen, const QPixmap& picture) : m_picture(picture)
    {
        // A window as a tooltip: no window manager moves it and it never takes the keyboard.
        setFlags(Qt::ToolTip | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::WindowDoesNotAcceptFocus);
        setScreen(screen);
        setGeometry(screen->geometry());
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter(this).drawPixmap(QRect(QPoint(), size()), m_picture);
    }

private:
    QPixmap m_picture;
};

} // namespace

CScreenColourPicking::CScreenColourPicking(QObject* parent) : QObject(parent) {}

CScreenColourPicking::~CScreenColourPicking()
{
    letGo();
}

bool CScreenColourPicking::canReadScreen()
{
    return screenColourAt(QCursor::pos()).isValid();
}

void CScreenColourPicking::start(QQuickWindow* window)
{
    if (isPicking() || window == nullptr)
        return;
    m_window = window;
    QGuiApplication::setOverrideCursor(Qt::CrossCursor);
    qGuiApp->installEventFilter(this);
    connect(qGuiApp, &QGuiApplication::applicationStateChanged, this, [this](Qt::ApplicationState state) {
        // Switching to another program keeps the colour shown at that moment.
        if (state != Qt::ApplicationActive && isPicking())
            finish(true);
    });
    // All pictures first: a cover must not be in the picture of another.
    std::vector<std::unique_ptr<QWindow>> covers;
    for (QScreen* screen : QGuiApplication::screens()) {
        const QPixmap picture = screen->grabWindow(0);
        if (!picture.isNull())
            covers.push_back(std::make_unique<ScreenCover>(screen, picture));
    }
    m_covers = std::move(covers);
    for (const auto& cover : m_covers) {
        // The window that picks stays in sight, and shows the colour.
        const QRect all(QPoint(), cover->size());
        cover->setMask(QRegion(all) - m_window->frameGeometry().translated(-cover->position()));
        cover->show();
    }
    emit isPickingChanged();
    pointAt(QCursor::pos());
}

void CScreenColourPicking::pointAt(const QPoint& place)
{
    const QColor colour = screenColourAt(place);
    if (colour.isValid())
        emit colourUnderPointer(colour, place);
}

void CScreenColourPicking::letGo()
{
    if (!m_window)
        return;
    // Not here and now: the click can come from a cover.
    for (auto& cover : m_covers) {
        cover->hide();
        cover.release()->deleteLater();
    }
    m_covers.clear();
    qGuiApp->removeEventFilter(this);
    disconnect(qGuiApp, nullptr, this, nullptr);
    QGuiApplication::restoreOverrideCursor();
    m_window = nullptr;
}

void CScreenColourPicking::finish(bool taken)
{
    letGo();
    emit isPickingChanged();
    emit finished(taken);
}

bool CScreenColourPicking::eventFilter(QObject* watched, QEvent* event)
{
    if (!isPicking())
        return false;
    switch (event->type()) {
    case QEvent::MouseMove:
        pointAt(static_cast<QMouseEvent*>(event)->globalPosition().toPoint());
        return true;
    case QEvent::MouseButtonRelease:
        pointAt(static_cast<QMouseEvent*>(event)->globalPosition().toPoint());
        finish(true);
        return true;
    case QEvent::MouseButtonPress:
    case QEvent::MouseButtonDblClick:
    case QEvent::Wheel:
    case QEvent::KeyRelease:
    case QEvent::Shortcut:
        return true;
    case QEvent::ShortcutOverride:
        // Taken, so no shortcut runs: the key comes as a key press, to the picking.
        event->accept();
        return true;
    case QEvent::KeyPress: {
        const int key = static_cast<QKeyEvent*>(event)->key();
        if (key == Qt::Key_Escape) {
            finish(false);
        } else if (key == Qt::Key_Return || key == Qt::Key_Enter) {
            pointAt(QCursor::pos());
            finish(true);
        }
        return true;
    }
    default: return QObject::eventFilter(watched, event);
    }
}

} // namespace chrono_quick
