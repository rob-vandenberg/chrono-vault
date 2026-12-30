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
#include <QPointer>
#include <QWindow>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_key_catcher.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

// Catches the keys that are pressed in a window, for a new shortcut: no shortcut of the program runs, and no key walks over the buttons.
// A second key makes two in a row, a third begins again.
class CKeyCatcher : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QWindow* window MEMBER m_window NOTIFY windowChanged)
    Q_PROPERTY(bool isCatching MEMBER m_isCatching NOTIFY isCatchingChanged)
    // As it is kept: "Ctrl+K, Ctrl+C".
    Q_PROPERTY(QString keys MEMBER m_keys NOTIFY keysChanged)

public:
    explicit CKeyCatcher(QObject* parent = nullptr);

signals:
    void windowChanged();
    void isCatchingChanged();
    void keysChanged();
    // Enter alone, after another key; Esc.
    void entered();
    void escaped();

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    QPointer<QWindow> m_window;
    bool m_isCatching = false;
    QString m_keys;
};

} // namespace chrono_quick
