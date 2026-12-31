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

#include <QObject>
#include <QRect>
#include <QFont>
#include <QSize>
#include <QStringList>
#include <QWindow>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_window_tools.h 0.0.27

// --- Version history ----------------------------------------------------
// v0.0.27: widthOfWords()
// v0.0.15: A minimized window comes back maximized when it was
// v0.0.2: Initial release

namespace chrono_quick {

// What a window asks of the screen and the desktop (c_window_place.h), for QML.
class CWindowTools : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit CWindowTools(QObject* parent = nullptr);

    // The room the window's screen has for its contents.
    Q_INVOKABLE static QSize roomFor(QWindow* window);
    // The part of the window's screen where its contents can stand.
    Q_INVOKABLE static QRect areaOf(QWindow* window);
    // So many pixels of its width come and go with what it shows: they are not part of the size it keeps.
    Q_INVOKABLE static void leaveOut(QWindow* window, int pixels);
    // Closes the windows that belong to it; false when one stays, such as one that asks about changes.
    Q_INVOKABLE static bool closeAllOf(QWindow* window);
    // Brings back a minimized window as it was, also when that was maximized; showNormal() would undo that.
    Q_INVOKABLE static void endMinimized(QWindow* window);
    // The width of a text at 100%.
    Q_INVOKABLE static qreal widthOf(const QString& text, const QFont& font);
    // The width at 100% of the widest piece of the texts that is left when they break between words.
    Q_INVOKABLE static qreal widthOfWords(const QStringList& texts, const QFont& font);
    // Whether the window takes the keyboard when it shows.
    Q_INVOKABLE static void setTakesKeyboard(QWindow* window, bool takes);
    Q_INVOKABLE static int dialogFlags(bool mayMaximize);
};

} // namespace chrono_quick
