// SPDX-License-Identifier: AGPL-3.0-only
//
// WebNameLookup, asks for the address of a website without anybody having to wait for it.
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

#include <QElapsedTimer>
#include <QHash>
#include <QObject>

#include <functional>
#include <memory>

// --- Version ------------------------------------------------------------
// web_name_lookup.h 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

// Whether a site's name is known. Qt asks that by itself, but it can't break the question off: with a name server that
// doesn't answer, a program would stay for ten seconds or more after its windows are closed. So the question is asked here
// first, in a thread that is left alone when the program ends, and Qt is only asked for a site that was found.
class WebNameLookup
{
public:
    explicit WebNameLookup(QObject *owner);
    ~WebNameLookup();

    // Calls `answered` in the thread of the owner, at once when the name was found lately; never after this object is gone.
    void find(const QString &host, const std::function<void(bool isFound)> &answered);

private:
    struct Line;

    std::shared_ptr<Line> m_line;
    QHash<QString, QElapsedTimer> m_found;
};

} // namespace chrono_quick
