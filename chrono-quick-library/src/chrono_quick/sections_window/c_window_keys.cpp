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
#include "chrono_quick/sections_window/c_window_keys.h"

#include "chrono_quick/dialog/c_window_blocker.h"
#include "chrono_quick/sections_window/c_keyboard_layout.h"

#include <QGuiApplication>
#include <QInputMethodEvent>
#include <QKeyEvent>
#include <QQuickItem>
#include <QQuickWindow>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_window_keys.cpp 0.0.9

// --- Version history ----------------------------------------------------
// v0.0.9: Ctrl+1 and Ctrl+Shift+1 are two keys on a French keyboard too
// v0.0.8: A sign typed with Shift is named by its key and runs
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

constexpr Qt::KeyboardModifiers modifiersOfAKey =
    Qt::ShiftModifier | Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier | Qt::KeypadModifier;

// The ways in which a shortcut can name this key, the exact one first: Shift is already part of a character such as "+", and an arrow or
// Enter of the number pad is also the key itself. A digit or sign of the number pad is only itself.
QList<QKeyCombination> waysToWrite(QKeyCombination key)
{
    QList<QKeyCombination> ways{key};
    if (key.keyboardModifiers().testFlag(Qt::KeypadModifier) && !CWindowKeys::isNumberPadKey(key))
        ways.append(QKeyCombination(key.keyboardModifiers() & ~Qt::KeypadModifier, key.key()));
    if (CKeyboardLayout::isSign(key.key()) && key.keyboardModifiers().testFlag(Qt::ShiftModifier))
        ways.append(QKeyCombination(key.keyboardModifiers() & ~Qt::ShiftModifier, key.key()));
    return ways;
}

// The key as Qt gives it: for a sign typed with Shift that sign.
QKeyCombination given(const QKeyEvent& press)
{
    // Shift+Tab has a name of its own in Qt.
    const int key = press.key() == Qt::Key_Backtab ? int(Qt::Key_Tab) : press.key();
    return QKeyCombination(press.modifiers() & modifiersOfAKey, static_cast<Qt::Key>(key));
}

QList<QKeyCombination> waysToWrite(const QKeyEvent& press)
{
    QList<QKeyCombination> ways = waysToWrite(given(press));
    const QKeyCombination key = CWindowKeys::pressed(press);
    if (key != given(press)) {
        // The sign with Shift comes last, because Qt never runs it: on a French keyboard this press is Ctrl+1, not Ctrl+Shift+1.
        ways.removeAll(key);
        ways.append(ways.takeFirst());
        ways.prepend(key);
    }
    return ways;
}

QKeySequence named(const QKeySequence& keys, const CKeyboardLayout& layout, bool isOnlyWithShift)
{
    int each[4] = {};
    for (int place = 0; place < keys.count(); ++place) {
        const QKeyCombination key = keys[static_cast<uint>(place)];
        each[place] = (isOnlyWithShift && !key.keyboardModifiers().testFlag(Qt::ShiftModifier) ? key : layout.keyOf(key)).toCombined();
    }
    return QKeySequence(each[0], each[1], each[2], each[3]);
}

bool hasSign(const QKeySequence& keys)
{
    for (int place = 0; place < keys.count(); ++place) {
        if (CKeyboardLayout::isSign(keys[static_cast<uint>(place)].key()))
            return true;
    }
    return false;
}

// Ctrl+1 and Ctrl+Shift+1: always two shortcuts, also on a French keyboard, where a digit needs Shift and only the first can be pressed.
bool isOtherOnlyByShift(const QKeySequence& a, const QKeySequence& b)
{
    for (int place = 0; place < a.count(); ++place) {
        const QKeyCombination first = a[static_cast<uint>(place)];
        const QKeyCombination second = b[static_cast<uint>(place)];
        if (first.key() == second.key() && first.keyboardModifiers() != second.keyboardModifiers())
            return true;
    }
    return false;
}

} // namespace

CKeyPairEvent::CKeyPairEvent(const QKeySequence& pair) : QEvent(ownType()), m_keys(pair)
{
    ignore();
}

QEvent::Type CKeyPairEvent::ownType()
{
    static const auto type = static_cast<QEvent::Type>(QEvent::registerEventType());
    return type;
}

CWindowKeys::CWindowKeys(QObject* parent) : QObject(parent)
{
    comeFirst();
    connect(qGuiApp, &QGuiApplication::focusWindowChanged, this, &CWindowKeys::end);
}

void CWindowKeys::comeFirst()
{
    // Of the whole program. The filter that was installed last is asked first.
    qGuiApp->installEventFilter(this);
}

void CWindowKeys::setWindow(QWindow* window)
{
    if (m_window == window)
        return;
    m_window = window;
    emit windowChanged();
}

void CWindowKeys::setKeys(const QJSValue& keys)
{
    m_given = keys;
    QList<Entry> entries;
    const int count = keys.property(QStringLiteral("length")).toInt();
    for (int index = 0; index < count; ++index) {
        const QJSValue each = keys.property(static_cast<quint32>(index));
        const QKeySequence sequence(each.property(QStringLiteral("keys")).toString(), QKeySequence::PortableText);
        const QJSValue run = each.property(QStringLiteral("run"));
        const QJSValue isHere = each.property(QStringLiteral("isHere"));
        if (sequence.isEmpty() || !run.isCallable())
            continue;
        entries.append({sequence, [run] { run.call(); }, isHere.isCallable() ? [isHere] { return isHere.call().toBool(); } : std::function<bool()>(),
                        each.property(QStringLiteral("isPage")).toBool()});
    }
    setEntries(entries);
    emit keysChanged();
}

void CWindowKeys::setEntries(const QList<Entry>& entries)
{
    end();
    m_coming = {};
    m_entries = entries;
}

void CWindowKeys::end()
{
    if (!isWaiting())
        return;
    m_first = {};
    emit waitingChanged();
    emit ended();
}

QKeySequence CWindowKeys::firstOf(const QKeySequence& keys)
{
    return keys.isEmpty() ? QKeySequence() : QKeySequence(keys[0]);
}

bool CWindowKeys::isNumberPadKey(QKeyCombination key)
{
    if (!key.keyboardModifiers().testFlag(Qt::KeypadModifier))
        return false;
    switch (key.key()) {
    case Qt::Key_Plus:
    case Qt::Key_Minus:
    case Qt::Key_Asterisk:
    case Qt::Key_Slash:
    case Qt::Key_Period:
    case Qt::Key_Comma: return true;
    default: return key.key() >= Qt::Key_0 && key.key() <= Qt::Key_9;
    }
}

QKeyCombination CWindowKeys::pressed(const QKeyEvent& press)
{
    return CKeyboardLayout::keyOf(press, given(press));
}

bool CWindowKeys::isSamePress(const QKeySequence& a, const QKeySequence& b)
{
    if (a == b)
        return true;
    // One of the two can be a letter, such as the "ß" under the German "?".
    if (a.count() != b.count() || (!hasSign(a) && !hasSign(b)) || isOtherOnlyByShift(a, b))
        return false;
    const CKeyboardLayout layout = CKeyboardLayout::inUse();
    return named(a, layout, false) == named(b, layout, false);
}

QKeySequence CWindowKeys::corrected(const QKeySequence& keys)
{
    return hasSign(keys) ? named(keys, CKeyboardLayout::inUse(), true) : keys;
}

bool CWindowKeys::isKey(const QKeyEvent& press)
{
    // A key that waits for a letter has no name: kept, it would come back as nothing.
    if (press.key() >= Qt::Key_Dead_Grave && press.key() <= Qt::Key_Dead_Longsolidusoverlay)
        return false;
    switch (press.key()) {
    case 0:
    case Qt::Key_unknown:
    case Qt::Key_Shift:
    case Qt::Key_Control:
    case Qt::Key_Alt:
    case Qt::Key_AltGr:
    case Qt::Key_Meta:
    case Qt::Key_Super_L:
    case Qt::Key_Super_R:
    case Qt::Key_CapsLock:
    case Qt::Key_NumLock:
    case Qt::Key_ScrollLock: return false;
    default: return true;
    }
}

bool CWindowKeys::isReserved(const QKeySequence& keys)
{
    if (keys.isEmpty())
        return false;
    const QKeySequence key = firstOf(keys); // the second can be any key
    const Qt::KeyboardModifiers modifiers = key[0].keyboardModifiers();
    switch (key[0].key()) {
    case Qt::Key_Escape:
    case Qt::Key_Return:
    case Qt::Key_Enter:
    case Qt::Key_Tab:
    case Qt::Key_Backtab:
    case Qt::Key_Space:
    case Qt::Key_Left:
    case Qt::Key_Right:
    case Qt::Key_Up:
    case Qt::Key_Down:
    case Qt::Key_Home:
    case Qt::Key_End:
    case Qt::Key_Delete:
    case Qt::Key_Backspace: return true;
    case Qt::Key_F4: return (modifiers & ~Qt::KeypadModifier) == 0; // opens the list of a dropdown
    default: break;
    }
    const bool isCharacter = key[0].key() < Qt::Key_Escape;
    if (isCharacter && (modifiers & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier)) == 0)
        return true;
    // What a text field does with a key.
    constexpr QKeySequence::StandardKey editing[] = {
        QKeySequence::Undo, QKeySequence::Redo, QKeySequence::Cut, QKeySequence::Copy, QKeySequence::Paste, QKeySequence::SelectAll,
        QKeySequence::Deselect, QKeySequence::DeleteStartOfWord, QKeySequence::DeleteEndOfWord, QKeySequence::DeleteEndOfLine,
        QKeySequence::DeleteCompleteLine, QKeySequence::MoveToStartOfLine, QKeySequence::MoveToEndOfLine,
        QKeySequence::SelectStartOfLine, QKeySequence::SelectEndOfLine};
    return std::any_of(std::begin(editing), std::end(editing),
                       [&key](QKeySequence::StandardKey each) {
                           const QList<QKeySequence> bindings = QKeySequence::keyBindings(each);
                           return std::any_of(bindings.cbegin(), bindings.cend(), [&key](const QKeySequence& other) { return isSamePress(other, key); });
                       });
}

bool CWindowKeys::eventFilter(QObject* watched, QEvent* event)
{
    if (m_isAsking || m_entries.isEmpty())
        return false;
    switch (event->type()) {
    case QEvent::ShortcutOverride:
    case QEvent::KeyPress: {
        // The window gets every key first, then hands it to the item with the keyboard.
        if (!isOurs(watched))
            return false;
        const auto& press = *static_cast<QKeyEvent*>(event);
        if (m_held != 0 && press.isAutoRepeat() && press.key() == m_held) {
            event->accept();
            return true;
        }
        if (!press.isAutoRepeat() && event->type() == QEvent::ShortcutOverride)
            m_held = 0;
        return isWaiting() ? takeWhileWaiting(event) : take(event);
    }
    case QEvent::KeyRelease:
        if (const auto& release = *static_cast<QKeyEvent*>(event); !release.isAutoRepeat() && release.key() == m_held)
            m_held = 0;
        return false;
    case QEvent::InputMethod: return isWaiting() && takeWhileWaiting(event);
    case QEvent::MouseButtonPress:
    case QEvent::MouseButtonDblClick: end(); return false;
    default: return false;
    }
}

bool CWindowKeys::take(QEvent* event)
{
    const auto& press = *static_cast<QKeyEvent*>(event);
    const bool isBefore = event->type() == QEvent::ShortcutOverride;
    if (isBefore)
        m_coming = {};
    const QKeySequence first = press.isAutoRepeat() ? QKeySequence() : startOf(press);
    const Entry* one = first.isEmpty() ? single(press) : nullptr;
    if (first.isEmpty() && one == nullptr)
        return false;
    const QKeySequence key = first.isEmpty() ? one->keys : first;
    if (isBefore) {
        // The press itself comes next, and to this filter before any other.
        if (m_isFieldFirst && isWantedByField(press))
            return false;
        m_coming = key;
        comeFirst();
        event->accept();
        return true;
    }
    if (m_isFieldFirst && m_coming != key)
        return false;
    m_coming = {};
    event->accept();
    if (one != nullptr) {
        const std::function<void()> run = one->run; // it can change the keys
        run();
        return true;
    }
    m_first = first;
    comeFirst();
    emit waitingChanged();
    emit waiting(first);
    return true;
}

bool CWindowKeys::takeWhileWaiting(QEvent* event)
{
    event->accept();
    if (event->type() == QEvent::InputMethod) {
        // Text of an input method is a key too, never text. What it is still composing isn't one yet.
        const QString text = static_cast<QInputMethodEvent*>(event)->commitString();
        if (text.size() == 1)
            takeSecond(waysToWrite(QKeyCombination(text[0].isUpper() ? Qt::ShiftModifier : Qt::NoModifier, static_cast<Qt::Key>(text[0].toUpper().unicode()))));
        else if (!text.isEmpty())
            end();
        return true;
    }
    const auto& press = *static_cast<QKeyEvent*>(event);
    if (event->type() == QEvent::ShortcutOverride || press.isAutoRepeat() || !isKey(press))
        return true;
    m_held = press.key();
    if (press.key() == Qt::Key_Escape)
        end();
    else
        takeSecond(waysToWrite(press));
    return true;
}

void CWindowKeys::takeSecond(const QList<QKeyCombination>& written)
{
    const QKeyCombination first = m_first[0];
    for (const QKeyCombination second : written) {
        const QKeySequence keys(first, second);
        const auto found = std::find_if(m_entries.cbegin(), m_entries.cend(), [this, &keys](const Entry& each) { return each.keys == keys && works(each); });
        if (found == m_entries.cend())
            continue;
        const std::function<void()> run = found->run; // it can change the keys
        end();
        for (QQuickItem* each = focusItem(); each != nullptr; each = each->parentItem()) {
            CKeyPairEvent offered(keys);
            QCoreApplication::sendEvent(each, &offered);
            if (offered.isAccepted())
                return;
        }
        run();
        return;
    }
    end();
    emit unknown(QKeySequence(first, written.constFirst()));
}

const CWindowKeys::Entry* CWindowKeys::single(const QKeyEvent& press) const
{
    if (!isKey(press))
        return nullptr;
    for (const QKeyCombination each : waysToWrite(press)) {
        const QKeySequence key(each);
        const auto found = std::find_if(m_entries.cbegin(), m_entries.cend(), [this, &key](const Entry& entry) { return entry.keys == key && works(entry); });
        if (found != m_entries.cend())
            return &*found;
    }
    return nullptr;
}

QKeySequence CWindowKeys::startOf(const QKeyEvent& press) const
{
    if (!isKey(press))
        return {};
    for (const QKeyCombination each : waysToWrite(press)) {
        const QKeySequence first(each);
        if (std::any_of(m_entries.cbegin(), m_entries.cend(),
                        [this, &first](const Entry& entry) { return isPair(entry.keys) && firstOf(entry.keys) == first && works(entry); }))
            return first;
    }
    return {};
}

bool CWindowKeys::works(const Entry& entry) const
{
    return !(entry.isPage && keepsPageKeys()) && (!entry.isHere || entry.isHere());
}

QQuickItem* CWindowKeys::focusItem() const
{
    const auto* window = qobject_cast<QQuickWindow*>(m_window.data());
    return window != nullptr ? window->activeFocusItem() : nullptr;
}

// A dropdown and a number field use PgUp and PgDn themselves, and so does a list or a table of a page.
bool CWindowKeys::keepsPageKeys() const
{
    for (const QQuickItem* each = focusItem(); each != nullptr; each = each->parentItem()) {
        for (const char* type : {"QQuickComboBox", "QQuickSpinBox", "QQuickItemView", "QQuickTableView"}) {
            if (each->inherits(type))
                return true;
        }
    }
    return false;
}

// Nothing while an open menu or list has the keyboard, or while another window waits for an answer.
bool CWindowKeys::isOurs(QObject* watched) const
{
    if (m_window == nullptr || watched != m_window || CWindowBlocker::instance()->isBlocked(m_window))
        return false;
    for (const QQuickItem* each = focusItem(); each != nullptr; each = each->parentItem()) {
        if (each->inherits("QQuickPopupItem"))
            return false;
    }
    return true;
}

// Asks what Qt asks before a single key becomes a shortcut.
bool CWindowKeys::isWantedByField(const QKeyEvent& press)
{
    QQuickItem* field = focusItem();
    if (field == nullptr)
        return false;
    QKeyEvent question(QEvent::ShortcutOverride, press.key(), press.modifiers(), press.text());
    question.ignore();
    m_isAsking = true;
    QCoreApplication::sendEvent(field, &question);
    m_isAsking = false;
    return question.isAccepted();
}

} // namespace chrono_quick
