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

#include <QObject>
#include <QQmlEngine>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_shortcuts.h 0.0.8

// --- Version history ----------------------------------------------------
// v0.0.8: program()
// v0.0.2: Initial release

namespace chrono_quick {

// The keyboard shortcuts of the program for its windows: what the pages show, which key can be given, and saving, putting back and
// restoring them. In QML a key is its text as it is kept ("Ctrl+K, Ctrl+C"); text() is how it is shown.
class CShortcuts : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    // Raised by every change of a key or an action: a binding that names it is worked out again.
    Q_PROPERTY(int revision READ revision NOTIFY changed)
    // {title, ids, isOwn, otherNames}
    Q_PROPERTY(QVariantList pages READ pages NOTIFY changed)
    Q_PROPERTY(QVariantMap ownTexts READ ownTexts NOTIFY changed)
    Q_PROPERTY(bool hasChanges READ hasChanges NOTIFY changed)
    Q_PROPERTY(bool canRestoreDefaults READ canRestoreDefaults NOTIFY changed)

public:
    // What is in the way of a key for an action.
    enum Obstacle { None, Taken, Own, Reserved, FirstTaken, StartsPairs };
    Q_ENUM(Obstacle)

    static CShortcuts* instance();
    static CShortcuts* create(QQmlEngine* engine, QJSEngine* script);
    // Of the program, once, before its first window; it outlives the windows.
    static void setProgram(CShortcutProgram* program);
    const CShortcutProgram* program() const { return m_program; }

    int revision() const { return m_revision; }
    QVariantList pages() const;
    QVariantMap ownTexts() const;
    // The headings with their actions: {heading, actions: [{id, name}]}; every action when `ids` is empty.
    Q_INVOKABLE QVariantList groups(const QVariantMap& page) const;
    Q_INVOKABLE QStringList keys(const QString& id) const;
    // As the user reads it.
    Q_INVOKABLE static QString text(const QString& key);
    // The keys of an action as a menu shows them: the first, as the user reads it.
    Q_INVOKABLE QString shown(const QString& id) const;
    Q_INVOKABLE QString nameOf(const QString& id) const;
    // {kind, text, canBeTaken}: what is said about the key for the action.
    Q_INVOKABLE QVariantMap obstacle(const QString& id, const QString& key) const;
    // Those that would lose a key: {name, key}, for the question before give().
    Q_INVOKABLE QVariantList owners(const QString& id, const QString& key) const;
    // Gives the action the key, and takes it from the others.
    Q_INVOKABLE void give(const QString& id, const QString& key);
    Q_INVOKABLE void take(const QString& id, int index);
    Q_INVOKABLE void editOwn(const QString& id);
    Q_INVOKABLE void removeOwn(const QString& id);

    bool hasChanges() const;
    bool canRestoreDefaults() const;
    Q_INVOKABLE void save();
    Q_INVOKABLE void revert();
    Q_INVOKABLE void restoreDefaults();
    Q_INVOKABLE QVariantMap values() const;
    Q_INVOKABLE void use(const QVariantMap& values);
    // Something else changed the keys or the actions: the windows show them, and it counts as kept when `isKept`.
    void tellChanged(bool isKept = false);

signals:
    void changed();

private:
    struct Found
    {
        Obstacle kind = None;
        QStringList names;
    };
    struct Owner
    {
        QString id;
        QString name;
        QKeySequence key;
    };

    explicit CShortcuts(QObject* parent = nullptr);
    CShortcutProgram::Keys inUse() const;
    QList<CShortcutProgram::Action> actions() const;
    Found find(const CShortcutProgram::Action& action, const QKeySequence& key) const;
    QList<Owner> ownersOf(const CShortcutProgram::Action& action, const QKeySequence& key) const;
    CShortcutProgram::Action actionOf(const QString& id) const;
    void keep();

    CShortcutProgram* m_program = nullptr;
    CShortcutProgram::Keys m_saved;
    QVariant m_savedActions;
    int m_revision = 0;
};

} // namespace chrono_quick
