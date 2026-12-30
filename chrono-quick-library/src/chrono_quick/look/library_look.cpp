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
#include "chrono_quick/look/library_look.h"

#include "chrono_quick/look/c_mnemonics.h"
#include "chrono_quick/look/program_font.h"

#include <QFontDatabase>
#include <QGuiApplication>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickStyle>
#include <QUrl>

#include <memory>

// --- Version ------------------------------------------------------------
// library_look.cpp 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: The font comes from program_font
// v0.0.2: Initial release

namespace chrono_quick {

void useLibraryLook()
{
    for (const char* file : {":/chrono_quick/fonts/NotoSans-Regular.ttf", ":/chrono_quick/fonts/NotoSans-Bold.ttf",
                             ":/chrono_quick/fonts/NotoSansMono-Regular.ttf"})
        QFontDatabase::addApplicationFont(QLatin1String(file));
    useProgramFont();
    // For what a program still shows of Qt's own; the library's controls use no style.
    if (QQuickStyle::name().isEmpty())
        QQuickStyle::setStyle(QStringLiteral("Basic"));
    // Without a style loaded, Qt gives the controls the desktop's font instead of the program's. Loading the plainest one once, for no
    // control at all, puts that right for every window.
    {
        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData("import QtQml\nimport QtQuick.Controls.Basic\nQtObject {}", QUrl());
        const std::unique_ptr<QObject> nothing(component.create());
        if (component.isError())
            qWarning().noquote() << component.errorString();
    }
    CMnemonics::instance();
}

} // namespace chrono_quick
