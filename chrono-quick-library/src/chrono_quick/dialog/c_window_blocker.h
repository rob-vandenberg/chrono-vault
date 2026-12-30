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

#include <QList>
#include <QMimeData>
#include <QObject>
#include <QPointer>
#include <QWindow>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_window_blocker.h 0.0.6

// --- Version history ----------------------------------------------------
// v0.0.6: A shortcut that goes on working, such as Quit
// v0.0.2: Initial release

class QJSEngine;

class QQmlEngine;

namespace chrono_quick {

// Our own modal, without Qt's: while a window that blocks is open, the other windows of the program get no keyboard, no mouse, no touch
// and no shortcut; they go on repainting. A blocked window can be moved, not closed, and refuses a drop. When the window closes, the one
// that had the keyboard before gets it back. One shortcut can go on working, such as the one of Quit: a Shortcut with
// `property bool worksBehind: true`.
class CWindowBlocker : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(QWindow* current READ current NOTIFY currentChanged)

public:
    static CWindowBlocker* instance();
    static CWindowBlocker* create(QQmlEngine* engine, QJSEngine* script);

    // From now on `window` blocks, whether it is on the screen already or is about to be shown, until it hides, closes or is deleted.
    Q_INVOKABLE void begin(QWindow* window);
    // Closes `window` for the program itself, also while another window blocks it.
    Q_INVOKABLE bool close(QWindow* window);
    // Closes what was opened from `window`, the last first; null means everything. False when one of them stays.
    Q_INVOKABLE bool closeFrom(QWindow* window);
    // The window that waits for an answer now, in front of every other. Null when there is none.
    QWindow* current() const;
    Q_INVOKABLE bool isBlocked(QWindow* window) const;
    // The user logs out or shuts down.
    Q_INVOKABLE bool isSessionEnding() const;

signals:
    void currentChanged();
    void closeRefused(QWindow* window);
    void dropRefused(QWindow* window, const QMimeData* data);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    CWindowBlocker();

    struct Open
    {
        QObject* key; // also once it is being deleted
        QPointer<QWindow> window;
        QPointer<QWindow> before; // had the keyboard when it opened
    };
    QList<Open>::iterator find(const QObject* window);
    void release(QObject* window);
    void bringBack(QWindow* window);
    static bool belongsTo(const QWindow* window, const QWindow* owner);
    static QWindow* windowOf(QObject* receiver);

    QList<Open> m_open;
    QPointer<QWindow> m_closing; // by the program itself
};

} // namespace chrono_quick
