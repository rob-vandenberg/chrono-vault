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

#include <QAbstractNativeEventFilter>
#include <QMargins>
#include <QObject>
#include <QPointer>
#include <QQmlParserStatus>
#include <QRect>
#include <QSizeF>
#include <QTimer>
#include <QWindow>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_window_place.h 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: The size it keeps can be asked for before it opens
// v0.0.11: A window is brought whole on the screen when its frame is known, not after a fixed time
// v0.0.3: A place to open at the first time
// v0.0.2: Initial release

namespace chrono_quick {

// A window's size and place, kept in the program's settings under `key`: "<key>-size" (at 100%), "<key>-position", "<key>-maximized".
// The first time it opens in its first size, centred on its main window; later where and as large as it was left, always on a screen.
class CWindowPlace : public QObject, public QQmlParserStatus, public QAbstractNativeEventFilter
{
    Q_OBJECT
    Q_INTERFACES(QQmlParserStatus)
    QML_ELEMENT

    Q_PROPERTY(QWindow* window MEMBER m_window)
    // Empty: the size and place last as long as the window.
    Q_PROPERTY(QString key MEMBER m_key)
    // At 100%.
    Q_PROPERTY(QSizeF first MEMBER m_first NOTIFY firstChanged)
    // Where it opens as long as no place is kept, on a screen; without it, centred.
    Q_PROPERTY(QPointF firstPlace MEMBER m_firstPlace)
    // Whether its size follows the UI scaling: every window but the main window.
    Q_PROPERTY(bool scales MEMBER m_scales)
    // Opens centred every time, in its first size.
    Q_PROPERTY(bool forgets MEMBER m_forgets)

public:
    explicit CWindowPlace(QObject* parent = nullptr);

    void classBegin() override {}
    void componentComplete() override;
    bool nativeEventFilter(const QByteArray& type, void* message, qintptr* result) override;

    // The size the user gave it, at 100%; invalid when there is none.
    Q_INVOKABLE QSizeF keptSize();
    // Before the window shows: its size and place now.
    Q_INVOKABLE void restore();
    // Shows it as restore() left it: the window's own show() would undo "maximized".
    Q_INVOKABLE void show();
    // The room its screen has for the contents of the window.
    static QSize roomFor(const QWindow* window);
    static QRect areaOf(const QWindow* window);
    // So many pixels of its width are not part of the size it keeps.
    static void leaveOut(QWindow* window, int pixels);
    // The last window up from `window`: the main application window.
    static QWindow* mainWindowOf(QWindow* window);
    // A dialog's flags: a title and a close button, and a maximize button when it may have one; never minimize, as far as the desktop
    // listens.
    static int dialogFlags(bool mayMaximize);
    // `place` moved and made smaller until it is whole on its screen; invalid when it is on none.
    static QRect wholeOnScreen(const QRect& place, const QMargins& frame = {});

signals:
    void firstChanged();

private:
    void read();
    void fit();
    void keepWhole();
    void lookAtFrame();
    void endAfterLast() const;
    void centre();
    void noteSize();
    QSizeF ownSize() const;
    void keep();

    QPointer<QWindow> m_window;
    QString m_key;
    QSizeF m_first;
    QPointF m_firstPlace{qQNaN(), qQNaN()};
    QSizeF m_own; // at 100%; the size the user gave it
    QSize m_given; // what it was last told to be
    QPoint m_place;
    bool m_hasPlace = false;
    bool m_scales = true;
    bool m_forgets = false;
    bool m_isRead = false;
    bool m_isOverMain = false; // the main window was there when it opened
    QTimer m_wait;
};

} // namespace chrono_quick
