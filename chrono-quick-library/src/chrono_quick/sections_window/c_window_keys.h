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

#include <QEvent>
#include <QJSValue>
#include <QKeySequence>
#include <QObject>
#include <QPointer>
#include <QWindow>
#include <QtQml/qqmlregistration.h>

#include <functional>

// --- Version ------------------------------------------------------------
// c_window_keys.h 0.0.8

// --- Version history ----------------------------------------------------
// v0.0.8: A sign typed with Shift is named by its key; isSamePress() and corrected()
// v0.0.2: Initial release

class QKeyEvent;
class QQuickItem;

namespace chrono_quick {

// Offered to the item with the keyboard, and to those around it, before a pair runs: one that has its own use for the keys of a command
// takes it.
class CKeyPairEvent : public QEvent
{
public:
    explicit CKeyPairEvent(const QKeySequence& pair);

    static QEvent::Type ownType();
    const QKeySequence& keys() const { return m_keys; }

private:
    QKeySequence m_keys;
};

// The keys of one window: shortcuts of two keys in a row, and single keys that work from everywhere in it, also from a field. After the
// first key of two it waits, without a limit, and the next key goes to nothing else; Esc, a click and another window end it. A key that
// starts nothing is never held back.
class CWindowKeys : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QWindow* window READ window WRITE setWindow NOTIFY windowChanged)
    // Each {keys: "Ctrl+K, Ctrl+C", run: function, isHere: function (when it doesn't work everywhere), isPage: true (for PgUp and PgDn,
    // which a dropdown, a number field and a list keep for themselves)}.
    Q_PROPERTY(QJSValue keys READ keys WRITE setKeys NOTIFY keysChanged)
    // Whether a field that uses the key itself gets it first.
    Q_PROPERTY(bool isFieldFirst MEMBER m_isFieldFirst NOTIFY isFieldFirstChanged)
    Q_PROPERTY(bool isWaiting READ isWaiting NOTIFY waitingChanged)

public:
    struct Entry
    {
        QKeySequence keys;
        std::function<void()> run;
        std::function<bool()> isHere;
        bool isPage = false;
    };

    explicit CWindowKeys(QObject* parent = nullptr);

    QWindow* window() const { return m_window; }
    void setWindow(QWindow* window);
    QJSValue keys() const { return m_given; }
    void setKeys(const QJSValue& keys);
    void setEntries(const QList<Entry>& entries);
    bool isWaiting() const { return !m_first.isEmpty(); }
    // Nothing waits any longer.
    Q_INVOKABLE void end();

    static bool isPair(const QKeySequence& keys) { return keys.count() == 2; }
    // A digit or sign of the number pad: a key of its own, never the same as that of the main row.
    static bool isNumberPadKey(QKeyCombination key);
    static QKeySequence firstOf(const QKeySequence& keys);
    // The key as a shortcut names it, a sign typed with Shift by its key: Ctrl+Shift+8, not Ctrl+Shift+*. `isKey` is false for Shift, Ctrl
    // and the like, and for a key without a name.
    static QKeyCombination pressed(const QKeyEvent& press);
    static bool isKey(const QKeyEvent& press);
    // Whether both are the same press on this keyboard: Ctrl++ and Ctrl+Shift+= on a US one.
    static bool isSamePress(const QKeySequence& a, const QKeySequence& b);
    // Kept keys with Shift and a sign, which Qt never runs, by their key; any other stays.
    static QKeySequence corrected(const QKeySequence& keys);
    // Whether a window with sections, its fields or typing need the key.
    static bool isReserved(const QKeySequence& keys);

signals:
    void windowChanged();
    void keysChanged();
    void isFieldFirstChanged();
    void waitingChanged();
    void waiting(const QKeySequence& first);
    void ended();
    // The second key made no pair.
    void unknown(const QKeySequence& keys);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    bool take(QEvent* event);
    bool takeWhileWaiting(QEvent* event);
    void takeSecond(const QList<QKeyCombination>& written);
    const Entry* single(const QKeyEvent& press) const;
    QKeySequence startOf(const QKeyEvent& press) const;
    bool isOurs(QObject* watched) const;
    bool works(const Entry& entry) const;
    bool isWantedByField(const QKeyEvent& press);
    QQuickItem* focusItem() const;
    bool keepsPageKeys() const;
    void comeFirst();

    QPointer<QWindow> m_window;
    QJSValue m_given;
    QList<Entry> m_entries;
    bool m_isFieldFirst = false;
    QKeySequence m_coming; // the key that was asked about, on its way
    QKeySequence m_first;  // what is waited after
    int m_held = 0;        // the last key while it is held down: it counts once
    bool m_isAsking = false;
};

} // namespace chrono_quick
