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
#include <QRectF>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_page_search.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

class QQuickItem;

namespace chrono_quick {

// Finds words in what a page shows: its headings and labels, the texts of its buttons, radio buttons and tick boxes, and the items of its
// dropdowns, whatever their case. What the user typed in a field is not searched, nor what has the property "isLeftOutOfSearch".
class CPageSearch : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit CPageSearch(QObject* parent = nullptr);

    Q_INVOKABLE static bool matches(QQuickItem* page, const QString& words);
    // Whether the words are the whole text of a control on the page.
    Q_INVOKABLE static bool matchesWhole(QQuickItem* page, const QString& words);
    // Every place where the words stand on the page, which is on the screen: {item, places} for a text, with the rectangles in it; {item}
    // for a dropdown with a matching choice. One whose whole text is the words comes first, so Ctrl+D is found before Ctrl+Del.
    Q_INVOKABLE static QVariantList places(QQuickItem* page, const QString& words);
};

} // namespace chrono_quick
