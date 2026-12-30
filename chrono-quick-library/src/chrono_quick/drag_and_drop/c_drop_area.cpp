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
#include "chrono_quick/drag_and_drop/c_drop_area.h"

#include "chrono_quick/dialog/c_window_blocker.h"
#include "chrono_quick/drag_and_drop/drop_answer.h"

#include <QMimeData>
#include <QQuickWindow>

// --- Version ------------------------------------------------------------
// c_drop_area.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

CDropArea::CDropArea(QQuickItem* parent) : QQuickItem(parent)
{
    setFlag(ItemAcceptsDrops);
}

QByteArray CDropArea::data(const QString& format) const
{
    return m_data != nullptr ? m_data->data(format) : m_taken.value(format);
}

void CDropArea::setContainsDrag(bool contains)
{
    if (contains == m_containsDrag)
        return;
    m_containsDrag = contains;
    emit containsDragChanged();
}

bool CDropArea::judge(QDropEvent* event)
{
    m_data = event->mimeData();
    const QList<QUrl> urls = m_data->urls();
    // Behind a window that waits for an answer nothing is taken.
    const bool isBlocked = window() != nullptr && CWindowBlocker::instance()->isBlocked(window());
    if (!isBlocked)
        emit over(event->position().x(), event->position().y(), urls, m_data->formats());
    if (isBlocked || !m_isTaking) {
        drop_answer::refuse(event);
        return false;
    }
    // Never "moved", also when the sender proposes it: it would delete its files.
    event->setDropAction(Qt::CopyAction);
    event->accept();
    return true;
}

void CDropArea::dragEnterEvent(QDragEnterEvent* event)
{
    drop_answer::noticed(event->mimeData());
    setContainsDrag(true);
    judge(event);
    // Accepted in any case: an item that refuses the enter hears nothing more, also when a move would be taken.
    event->accept();
}

void CDropArea::dragMoveEvent(QDragMoveEvent* event)
{
    judge(event);
}

void CDropArea::dragLeaveEvent(QDragLeaveEvent*)
{
    drop_answer::left();
    m_data = nullptr;
    setContainsDrag(false);
}

void CDropArea::dropEvent(QDropEvent* event)
{
    if (judge(event)) {
        const QPointF at = event->position();
        const QList<QUrl> urls = event->mimeData()->urls();
        const QString text = event->mimeData()->text();
        // The answer can come later, when the drag and its data are gone.
        QHash<QString, QByteArray> contents;
        for (const QString& format : event->mimeData()->formats())
            contents.insert(format, event->mimeData()->data(format));
        drop_answer::take(event, [this, at, urls, text, contents] {
            m_taken = contents;
            emit taken(at.x(), at.y(), urls, text);
            m_taken.clear();
        });
    }
    m_data = nullptr;
    setContainsDrag(false);
}

} // namespace chrono_quick
