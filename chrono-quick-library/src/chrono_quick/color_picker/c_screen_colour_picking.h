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
#pragma once

#include <QColor>
#include <QObject>
#include <QPoint>
#include <QPointer>
#include <QQuickWindow>
#include <QtQml/qqmlregistration.h>

#include <memory>
#include <vector>

// --- Version ------------------------------------------------------------
// c_screen_colour_picking.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

// Picks a colour from anywhere on the screen: the colour under the pointer comes live; a click or Enter takes it, Esc gives up.
class CScreenColourPicking : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    // Not on a desktop that keeps the screen to itself, such as Wayland.
    Q_PROPERTY(bool canReadScreen READ canReadScreen CONSTANT)
    Q_PROPERTY(bool isPicking READ isPicking NOTIFY isPickingChanged)

public:
    explicit CScreenColourPicking(QObject* parent = nullptr);
    ~CScreenColourPicking() override;

    static bool canReadScreen();
    bool isPicking() const { return !m_window.isNull(); }
    Q_INVOKABLE void start(QQuickWindow* window);
    // As if the pointer moved to `place` of the desktop.
    Q_INVOKABLE void pointAt(const QPoint& place);

signals:
    void isPickingChanged();
    void colourUnderPointer(const QColor& colour, const QPoint& place);
    // `taken` is false after Esc.
    void finished(bool taken);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void finish(bool taken);
    void letGo();

    QPointer<QQuickWindow> m_window;
    // Each screen under a picture of itself, so the click that takes a colour never reaches another program.
    std::vector<std::unique_ptr<QWindow>> m_covers;
};

} // namespace chrono_quick
