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
import QtQuick
import QtQuick.Layouts

// --- Version ------------------------------------------------------------
// CExactColumn.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 6 between the items where no gap is given
// v0.0.2: Initial release

// A column that is exactly its size at 100% times the UI scaling, as CExactRow.
ColumnLayout {
    id: control
    property real gap: 6 * CScale.factor
    function along(item: Item) : real {
        const at = item.Layout
        return (at.preferredHeight >= 0 ? at.preferredHeight : item.implicitHeight) + at.topMargin + at.bottomMargin
    }
    function across(item: Item) : real {
        const at = item.Layout
        return (at.preferredWidth >= 0 ? at.preferredWidth : item.implicitWidth) + at.leftMargin + at.rightMargin
    }
    readonly property var measured: {
        if (CScale.factor === 1)
            return [implicitHeight, implicitWidth, 0, 0]
        let sum = 0, most = 0, added = 0, count = 0
        for (const item of visibleChildren) {
            if (item instanceof Repeater)
                continue
            const size = along(item)
            sum += size
            added += Math.ceil(size) - size
            most = Math.max(most, across(item))
            ++count
        }
        return [sum + gap * Math.max(0, count - 1), most, added, count]
    }
    spacing: measured[3] > 1 ? gap - measured[2] / (measured[3] - 1) : gap
    Layout.preferredHeight: measured[0]
    Layout.preferredWidth: measured[1]
}
