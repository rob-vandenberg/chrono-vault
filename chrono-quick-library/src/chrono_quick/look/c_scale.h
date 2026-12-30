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

#include <QFont>
#include <QObject>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_scale.h 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: The font scaling: font, morePixels, moreLine, lineChange and textGrowth
// v0.0.2: Initial release

class QJSEngine;
class QQmlEngine;

namespace chrono_quick {

// The UI scaling as the controls see it, one factor for every size (program_scale.h sets it), and the font scaling (program_font.h).
// Every size here is that at 100%: times the factor it is the one on the screen.
class CScale : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(double factor READ factor NOTIFY factorChanged)
    // The font of the program's text now. CWindow and CDialog give it to all that is in them.
    Q_PROPERTY(QFont font READ font NOTIFY textChanged)
    // For a text with a size of its own: font.pixelSize: 15 + CScale.morePixels. Less than 0 for a smaller text.
    Q_PROPERTY(int morePixels READ morePixels NOTIFY textChanged)
    // How much higher a line of text is than at 10 points, never less than 0: height: (24 + CScale.moreLine) * CScale.factor.
    Q_PROPERTY(double moreLine READ moreLine NOTIFY textChanged)
    // The same, less than 0 for a smaller text.
    Q_PROPERTY(double lineChange READ lineChange NOTIFY textChanged)
    // How many times as wide the text is as at 10 points, never less than 1: width: 80 * CScale.textGrowth * CScale.factor.
    Q_PROPERTY(double textGrowth READ textGrowth NOTIFY textChanged)
    // The one window that has the keyboard: menus and dropdowns close when it is another one than theirs.
    Q_PROPERTY(QObject* focusWindow READ focusWindow NOTIFY focusWindowChanged)

public:
    static CScale* instance();
    static CScale* create(QQmlEngine* engine, QJSEngine* script);

    static double factor();
    static QFont font();
    static int morePixels();
    static double moreLine();
    static double lineChange();
    static double textGrowth();
    static QObject* focusWindow();
    // A size at 100% in whole pixels at the scale now, never below 1.
    Q_INVOKABLE static int px(double size);
    // A size rounded up to what it is in whole pixels at 100%, as Qt's layouts do there, at the scale now: a layout is the one of 100%,
    // enlarged.
    Q_INVOKABLE static double whole(double pixels);

signals:
    void factorChanged();
    void textAboutToChange();
    void textChanged();
    void focusWindowChanged();

private:
    CScale();
};

} // namespace chrono_quick
