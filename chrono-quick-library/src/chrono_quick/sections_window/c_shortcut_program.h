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

#include <QHash>
#include <QKeySequence>
#include <QSettings>
#include <QString>
#include <QStringList>
#include <QVariant>

#include <functional>

// --- Version ------------------------------------------------------------
// c_shortcut_program.h 0.0.8

// --- Version history ----------------------------------------------------
// v0.0.8: isSameKey() goes by the keyboard in use
// v0.0.2: Initial release

namespace chrono_quick {

// What a program hands to its Keyboard Shortcuts: its actions and their keys. CCommandKeys is a ready one for a program with one list of
// commands.
class CShortcutProgram
{
public:
    struct Action
    {
        QString id;    // never shown, never translated
        QString group; // the heading it stands under; actions of one group stand together
        QString name;
        QString subSection = {}; // the page it stands on; empty in a program with one list
        bool isHidden = false;   // on no page, but its key is in use: another action that gets it, asks
    };
    using Keys = QHash<QString, QList<QKeySequence>>; // the keys of an action, by its id

    virtual ~CShortcutProgram() = default;

    // Every action that can have a key, in the order of the list; those of one page stand together. In the language in use.
    virtual QList<Action> actions() const = 0;
    virtual QList<QKeySequence> keys(const QString& id) const = 0;
    virtual QList<QKeySequence> defaultKeys(const QString& id) const = 0;
    // Puts these keys in use at once; actions not named keep theirs.
    virtual void setKeys(const Keys& keys) = 0;
    // Keeps the keys in use for the next start.
    virtual void saveKeys() = 0;
    // Whether the action cannot have the key, because something else needs it. Of two keys in a row the first is looked at.
    virtual bool isReserved(const QString&, const QKeySequence&) const { return false; }
    // Whether two keys are one and the same on the keyboard, although written differently, such as Ctrl++ and Ctrl+Shift+= on a US one.
    virtual bool isSameKey(const QKeySequence& a, const QKeySequence& b) const;
    // Whether only one of the two can be in use: they are the same, or the one is the first key of the other.
    bool isInTheWay(const QKeySequence& a, const QKeySequence& b) const;
    // Whether the context always makes clear which of the two actions a shared key runs.
    virtual bool mayShareKey(const QString&, const QString&) const { return false; }

    // A page whose actions the user makes: each has a button to change and one to delete it, and a button under them adds one. It is
    // shown without actions too. Its texts are in the language in use.
    struct OwnSubSection
    {
        QString name; // as the actions give it; empty in a program without one
        QString add;
        QString change; // the help texts of the buttons of an action
        QString remove;
        QStringList otherNames; // the search finds the page by these too
    };
    virtual OwnSubSection ownSubSection() const { return {}; }
    // Lets the user change the action, or make one when `id` is empty, and puts it in use; then tells `done` whether something changed.
    virtual void editOwn(const QString&, const std::function<void(bool)>& done) { done(false); }
    virtual void removeOwn(const QString&) {}
    // Everything about these actions but their keys, to put it back later; saveKeys() keeps it too.
    virtual QVariant ownActions() const { return {}; }
    virtual void setOwnActions(const QVariant&) {}
    virtual QVariant defaultOwnActions() const { return {}; }
    virtual bool hasDefaultOwnActions() const { return ownActions() == defaultOwnActions(); }
    // Whether the keys of the action are the user's own, so that there is no default for them.
    virtual bool hasOwnKeys(const QString&) const { return false; }
    // Whether the action has one key at most: a new one takes the place of the one it has.
    virtual bool hasOneKey(const QString&) const { return false; }

    // The keys of every action, and the actions the user made, in other settings than those of the program, for Export and Import. load()
    // puts them in use at once; what isn't there is the default.
    virtual void write(QSettings&) const {}
    virtual void load(const QSettings&) {}
    // The name of the action where it stands alone, such as in a question.
    virtual QString fullName(const Action& action) const { return action.name; }
};

} // namespace chrono_quick
