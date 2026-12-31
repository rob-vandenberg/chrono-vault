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
#include "chrono_quick/look/c_window_tools.h"

#include "chrono_quick/look/c_window_place.h"

#include <QFontMetricsF>
#include <QGuiApplication>
#include <QTextLayout>
#include <QTextOption>
#include <QVariant>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_window_tools.cpp 0.0.27

// --- Version history ----------------------------------------------------
// v0.0.27: widthOfWords()
// v0.0.15: A minimized window comes back maximized when it was
// v0.0.2: Initial release

namespace chrono_quick {

CWindowTools::CWindowTools(QObject* parent) : QObject(parent) {}

QRect CWindowTools::areaOf(QWindow* window)
{
    return CWindowPlace::areaOf(window);
}

void CWindowTools::leaveOut(QWindow* window, int pixels)
{
    CWindowPlace::leaveOut(window, pixels);
}

bool CWindowTools::closeAllOf(QWindow* window)
{
    const auto isOpenOf = [window](const QWindow* each) {
        if (!each->isVisible() || each->type() == Qt::Popup || each->type() == Qt::ToolTip)
            return false;
        for (const QWindow* up = each->transientParent(); up != nullptr; up = up->transientParent()) {
            if (up == window)
                return true;
        }
        return false;
    };
    for (QWindow* each : QGuiApplication::topLevelWindows()) {
        if (isOpenOf(each) && !each->close())
            return false;
    }
    return true;
}

void CWindowTools::endMinimized(QWindow* window)
{
    window->setWindowStates(window->windowStates() & ~Qt::WindowStates(Qt::WindowMinimized));
}

QSize CWindowTools::roomFor(QWindow* window)
{
    return CWindowPlace::roomFor(window);
}

qreal CWindowTools::widthOf(const QString& text, const QFont& font)
{
    return QFontMetricsF(font).horizontalAdvance(text);
}

qreal CWindowTools::widthOfWords(const QStringList& texts, const QFont& font)
{
    qreal most = 0;
    for (const QString& text : texts) {
        QTextLayout layout(text, font);
        QTextOption option;
        option.setWrapMode(QTextOption::WordWrap);
        layout.setTextOption(option);
        layout.beginLayout();
        for (QTextLine line = layout.createLine(); line.isValid(); line = layout.createLine()) {
            line.setLineWidth(1);
            most = std::max(most, line.naturalTextWidth());
        }
        layout.endLayout();
    }
    return most;
}

void CWindowTools::setTakesKeyboard(QWindow* window, bool takes)
{
    // The name that Qt's platforms read; Qt Widgets sets the same one for WA_ShowWithoutActivating.
    if (window != nullptr)
        window->setProperty("_q_showWithoutActivating", !takes);
}

int CWindowTools::dialogFlags(bool mayMaximize)
{
    return CWindowPlace::dialogFlags(mayMaximize);
}

} // namespace chrono_quick
