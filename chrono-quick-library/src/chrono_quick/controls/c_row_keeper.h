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

#include <QAbstractItemModel>
#include <QList>
#include <QObject>
#include <QPersistentModelIndex>
#include <QPointer>
#include <QVariant>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_row_keeper.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

// The rows that are chosen in a CTable stay the same rows when the model puts others before them, takes some away, or sorts.
class CRowKeeper : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QVariant model READ model WRITE setModel NOTIFY modelChanged)

public:
    QVariant model() const { return m_model.data() == nullptr ? QVariant() : QVariant::fromValue(m_model.data()); }
    // A list without signals of its own, such as one of JavaScript, is left alone.
    void setModel(const QVariant& model);
    Q_INVOKABLE void keep(const QList<int>& rows, int current);

signals:
    void modelChanged();
    // They have these numbers now; `current` is -1 when it is gone.
    void moved(const QList<int>& rows, int current);

private:
    void look();

    QPointer<QAbstractItemModel> m_model;
    QList<QPersistentModelIndex> m_rows;
    QPersistentModelIndex m_current;
};

} // namespace chrono_quick
