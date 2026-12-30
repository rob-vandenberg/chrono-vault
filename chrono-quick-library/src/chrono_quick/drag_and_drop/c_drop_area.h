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

#include <QHash>
#include <QQuickItem>
#include <QUrl>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_drop_area.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

// Where things can be dropped. It answers in the one general way (drop_answer.h): a refusal shows the forbidden sign, and a Chrono
// program that sent the drag hears whether it was taken, so what is dragged is never lost and never in two places.
class CDropArea : public QQuickItem
{
    Q_OBJECT
    QML_ELEMENT

    // Whether what is over it now would be taken; the program sets it when it hears "over".
    Q_PROPERTY(bool isTaking MEMBER m_isTaking NOTIFY isTakingChanged)
    Q_PROPERTY(bool containsDrag READ containsDrag NOTIFY containsDragChanged)

public:
    explicit CDropArea(QQuickItem* parent = nullptr);

    bool containsDrag() const { return m_containsDrag; }
    // What is dragged now, in a format of the program's own.
    Q_INVOKABLE QByteArray data(const QString& format) const;
    const QMimeData* mimeData() const { return m_data; }

signals:
    void isTakingChanged();
    void containsDragChanged();
    // On every move. `urls` are the files, `formats` everything that there is.
    void over(qreal x, qreal y, const QList<QUrl>& urls, const QStringList& formats);
    // It is taken, and the sender knows it.
    void taken(qreal x, qreal y, const QList<QUrl>& urls, const QString& text);

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    void dragLeaveEvent(QDragLeaveEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    // Whether it is taken.
    bool judge(QDropEvent* event);
    void setContainsDrag(bool contains);

    bool m_isTaking = false;
    bool m_containsDrag = false;
    const QMimeData* m_data = nullptr;
    QHash<QString, QByteArray> m_taken; // what was dropped, while `taken` is told
};

} // namespace chrono_quick
