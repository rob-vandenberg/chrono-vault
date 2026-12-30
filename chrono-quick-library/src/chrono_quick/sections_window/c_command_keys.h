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

#include "chrono_quick/sections_window/c_shortcut_program.h"

#include <QHash>
#include <QObject>
#include <QSet>

#include <memory>

// --- Version ------------------------------------------------------------
// c_command_keys.h 0.0.11

// --- Version history ----------------------------------------------------
// v0.0.11: What is kept never changes with the keyboard layout
// v0.0.8: Reads the kept keys again when the keyboard layout is known
// v0.0.2: Initial release

namespace chrono_quick {

// The keys of a program with a list of commands, kept in its settings under "shortcuts/<id>"; only what differs from the default is kept.
class CCommandKeys : public CShortcutProgram
{
public:
    // `commands` gives them in the language in use, `defaults` their keys as texts ("Ctrl+N", "Ctrl+K, Ctrl+C").
    CCommandKeys(std::function<QList<Action>()> commands, const QHash<QString, QStringList>& defaults, QSettings* settings);

    QList<Action> actions() const override { return m_commands(); }
    QList<QKeySequence> keys(const QString& id) const override { return m_keys.value(id); }
    QList<QKeySequence> defaultKeys(const QString& id) const override { return m_defaults.value(id); }
    void setKeys(const Keys& keys) override;
    void saveKeys() override;
    bool isReserved(const QString& id, const QKeySequence& key) const override;
    void write(QSettings& settings) const override;
    void load(const QSettings& settings) override;

private:
    // A key as the settings have it. "By sign" names what is typed ("Ctrl+Shift+*"), as versions before 0.0.8 did: which key that is depends
    // on the keyboard. What is kept never changes with the keyboard; only the key in use does.
    struct Text
    {
        QString text;
        QKeySequence key; // in use for it; none while it can't be used
        bool isBySign = false;
    };
    struct Kept
    {
        Keys keys;
        QHash<QString, QList<Text>> texts;
        bool isMarked = false; // the settings say which are by sign
    };
    Kept keptIn(const QSettings& settings) const;
    void take(Kept kept);
    void mark() const;
    void readAgainWithKeyboard();
    QList<Text> textsOf(const QString& id) const;
    void put(QSettings& settings, const QString& id) const;

    std::function<QList<Action>()> m_commands;
    Keys m_defaults;
    Keys m_keys;
    Kept m_kept; // as it was read
    QSet<QString> m_restored; // the user gave these their default keys
    QSettings* m_settings;
    std::unique_ptr<QObject> m_waiting; // for the keyboard, while its layout isn't known
};

} // namespace chrono_quick
