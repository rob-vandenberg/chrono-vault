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

#include <QLocalServer>
#include <QObject>

#include <functional>

class QDrag;
class QDropEvent;
class QLocalSocket;
class QMimeData;

// --- Version ------------------------------------------------------------
// drop_answer.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

// How a program answers a drag from another program of ours, such as a tab that goes to another instance. The drag itself
// tells the sender only what the system passes on, and an ordinary refusal looks to it as a drop on the desktop. So the
// receiver also tells it directly, over a local connection whose name travels with the drag. The same on every system.
// See docs/drag-and-drop.md.

// The receiver's side. A window calls these from its drag events; the reason of a refusal is its own affair.
namespace chrono_quick {

namespace drop_answer {

// Whether the sender of this drag waits for an answer: it has a CDropSender.
bool isCarried(const QMimeData* data);
// A drag came over a window, or left it. Harmless for every other drag.
void noticed(const QMimeData* data);
void left();
// For dragEnter, dragMove and drop: no, whatever the reason. Every other drag gets the ordinary refusal.
void refuse(QDropEvent* event);
// For drop, after the event has its drop action (setDropAction and accept): yes. `keep` runs once the sender knows it, and
// never when the sender gave up waiting: so what is dragged is never lost and never in two places. When the sender waits
// for no answer, `keep` runs at once.
void take(QDropEvent* event, const std::function<void()>& keep);

} // namespace drop_answer

// The sender's side, one for each drag.
class CDropSender : public QObject
{
    Q_OBJECT

public:
    enum class Result {
        Taken,    // a window took it, and said so
        Refused,  // a window of ours said no, or never said yes: nothing went
        Nobody,   // the desktop or a window of another program, whatever that did with it
    };

    CDropSender();
    // Puts the name of the connection with the data of `drag`, and the sign for a refusal on its pointer. Called once the
    // drag has its data.
    void attach(QDrag* drag);
    // `possible` and this one go to QDrag::exec(): a refusal comes back as this action, so it is never one of the drag's own.
    // On Wayland, which has no link, it comes back as a copy or a move: only result() tells what happened.
    static constexpr Qt::DropAction refusal = Qt::LinkAction;
    // After QDrag::exec(). What exec() reported doesn't count: another program can report every action too. Waits for the
    // receiver's word, a few seconds at most.
    Result result();

private:
    void listen();
    QLocalServer m_server;
    QList<QLocalSocket*> m_over;  // the receivers that the drag is over
    bool m_isTaken = false;
    bool m_isRefused = false;
};

} // namespace chrono_quick
