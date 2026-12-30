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
#include "click_to_find.h"

#include "element_roles.h"
#include "theme_editor.h"

#include "chrono_quick/dialog/c_window_blocker.h"

#include <QCoreApplication>
#include <QMouseEvent>
#include <QQuickWindow>

// --- Version ------------------------------------------------------------
// click_to_find.cpp 0.0.18

// --- Version history ----------------------------------------------------
// v0.0.18: The windows of a program too
// v0.0.3: Initial release

ClickToFind::ClickToFind(ThemeEditor& editor) : m_editor(editor)
{
    qApp->installEventFilter(this);
}

bool ClickToFind::isSample(const QWindow* window) const
{
    for (; window != nullptr; window = window->transientParent()) {
        if (window->property("isSample").toBool() || m_editor.isOwnWindow(window))
            return true;
    }
    return false;
}

bool ClickToFind::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() != QEvent::MouseButtonPress || static_cast<QMouseEvent*>(event)->button() != Qt::LeftButton)
        return false;
    // The window gets it first, then the items in it.
    auto* window = qobject_cast<QQuickWindow*>(watched);
    if (window != nullptr && isSample(window) && !chrono_quick::CWindowBlocker::instance()->isBlocked(window))
        m_editor.show(elementAt(window, static_cast<QMouseEvent*>(event)->position()));
    return false;
}
