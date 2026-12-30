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

#include <QJSValue>
#include <QObject>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_standard_button.h 0.0.10

// --- Version history ----------------------------------------------------
// v0.0.10: A text of C++ shown in QML follows a change of language at once
// v0.0.2: Initial release

namespace chrono_quick {

// The predefined buttons of a dialog: their words in the language in use, their icons, and what a click means.
class CStandardButton : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    // words(button) in QML. A property, because a binding only follows what it reads: with the function itself the words would stay in
    // the language they were first asked in.
    Q_PROPERTY(QJSValue words READ wordsInQml NOTIFY wordsChanged)

public:
    // The same numbers as Qt's own standard buttons.
    enum Button {
        NoButton = 0x00000000,
        Ok = 0x00000400,
        Save = 0x00000800,
        SaveAll = 0x00001000,
        Open = 0x00002000,
        Yes = 0x00004000,
        YesToAll = 0x00008000,
        No = 0x00010000,
        NoToAll = 0x00020000,
        Abort = 0x00040000,
        Retry = 0x00080000,
        Ignore = 0x00100000,
        Close = 0x00200000,
        Cancel = 0x00400000,
        Discard = 0x00800000,
        Help = 0x01000000,
        Apply = 0x02000000,
        Reset = 0x04000000,
        RestoreDefaults = 0x08000000,
    };
    Q_ENUM(Button)

    explicit CStandardButton(QObject* parent = nullptr);

    static QString words(int button);
    Q_INVOKABLE static QString wordsOf(int button) { return words(button); }
    QJSValue wordsInQml();
    // The name of its icon, or nothing.
    Q_INVOKABLE static QString icon(int button);
    // Ok, Save, Open, Yes, Retry, Ignore and the like say yes; Cancel, Close, Abort and No say no.
    Q_INVOKABLE static bool accepts(int button);
    Q_INVOKABLE static bool rejects(int button);

signals:
    void wordsChanged();

private:
    QJSValue m_words;
};

} // namespace chrono_quick
