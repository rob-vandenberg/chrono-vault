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
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_mnemonics.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

class QJSEngine;
class QQmlEngine;

namespace chrono_quick {

// The letter after "&" in the text of a button, a box or a menu: pressed with Alt it clicks, and it is underlined while Alt is held.
class CMnemonics : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool areUnderlined READ areUnderlined NOTIFY areUnderlinedChanged)

public:
    static CMnemonics* instance();
    static CMnemonics* create(QQmlEngine* engine, QJSEngine* script);

    bool areUnderlined() const { return m_areUnderlined; }

    // The text as it is drawn: with its letter underlined, or without the "&".
    Q_INVOKABLE static QString shown(const QString& text, bool underlined);
    Q_INVOKABLE static QString plain(const QString& text);
    // A name that is no text of the program: its & is shown as it is.
    Q_INVOKABLE static QString escaped(const QString& name) { return QString(name).replace(QLatin1Char('&'), QStringLiteral("&&")); }
    // "Alt+S", or nothing for a text without a letter.
    Q_INVOKABLE static QString keyOf(const QString& text);

signals:
    void areUnderlinedChanged();

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    CMnemonics();
    void setUnderlined(bool underlined);

    bool m_areUnderlined = false;
};

} // namespace chrono_quick
