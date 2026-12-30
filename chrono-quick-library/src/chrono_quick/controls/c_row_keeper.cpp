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
#include "c_row_keeper.h"

// --- Version ------------------------------------------------------------
// c_row_keeper.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

void CRowKeeper::setModel(const QVariant& model)
{
    auto* given = qobject_cast<QAbstractItemModel*>(model.value<QObject*>());
    if (given == m_model)
        return;
    if (m_model != nullptr)
        disconnect(m_model, nullptr, this, nullptr);
    m_model = given;
    m_rows.clear();
    m_current = QPersistentModelIndex();
    if (m_model != nullptr) {
        connect(m_model, &QAbstractItemModel::rowsInserted, this, &CRowKeeper::look);
        connect(m_model, &QAbstractItemModel::rowsRemoved, this, &CRowKeeper::look);
        connect(m_model, &QAbstractItemModel::rowsMoved, this, &CRowKeeper::look);
        connect(m_model, &QAbstractItemModel::layoutChanged, this, &CRowKeeper::look);
        // Read again as a whole: nobody can say which rows these are now.
        connect(m_model, &QAbstractItemModel::modelReset, this, &CRowKeeper::look);
    }
    emit modelChanged();
}

void CRowKeeper::keep(const QList<int>& rows, int current)
{
    m_rows.clear();
    m_current = QPersistentModelIndex();
    if (m_model == nullptr)
        return;
    for (const int row : rows)
        m_rows.append(m_model->index(row, 0));
    m_current = m_model->index(current, 0);
}

void CRowKeeper::look()
{
    if (m_rows.isEmpty())
        return;
    QList<int> rows;
    for (const QPersistentModelIndex& row : std::as_const(m_rows)) {
        if (row.isValid())
            rows.append(row.row());
    }
    emit moved(rows, m_current.isValid() ? m_current.row() : -1);
}

} // namespace chrono_quick
