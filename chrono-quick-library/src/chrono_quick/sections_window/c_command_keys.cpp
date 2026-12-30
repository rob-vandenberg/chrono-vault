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
#include "chrono_quick/sections_window/c_command_keys.h"

#include "chrono_quick/sections_window/c_settings_file.h"
#include "chrono_quick/sections_window/c_keyboard_layout.h"
#include "chrono_quick/sections_window/c_shortcuts.h"
#include "chrono_quick/sections_window/c_window_keys.h"

#include <QGuiApplication>

// --- Version ------------------------------------------------------------
// c_command_keys.cpp 0.0.11

// --- Version history ----------------------------------------------------
// v0.0.11: What is kept never changes with the keyboard layout, and a key that can't be used stays in the settings
// v0.0.9: A kept key with a digit is never dropped on a French keyboard
// v0.0.8: Kept keys with Shift and a sign are corrected when they are read
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

const QString group = QStringLiteral("shortcuts/");
const QString bySignGroup = CSettingsFile::keysBySign + u'/';
const QString marker = CSettingsFile::keysBySign + QStringLiteral("-are-marked");

// Whether nothing but digits got another name, as on a French keyboard, where they need Shift: Ctrl+Shift+1 becomes Ctrl+Shift+&.
bool isOnlyOfDigits(const QKeySequence& kept, const QKeySequence& corrected)
{
    for (int place = 0; place < kept.count(); ++place) {
        const QKeyCombination key = kept[static_cast<uint>(place)];
        if (key != corrected[static_cast<uint>(place)] && (key.key() < Qt::Key_0 || key.key() > Qt::Key_9))
            return false;
    }
    return true;
}

// Whether a layout can't tell that this names a key itself: a sign with Shift that isn't what a key gives without it.
bool mayBeBySign(const QKeySequence& kept)
{
    const CKeyboardLayout layout = CKeyboardLayout::inUse();
    for (int place = 0; place < kept.count(); ++place) {
        const QKeyCombination key = kept[static_cast<uint>(place)];
        if (CKeyboardLayout::isSign(key.key()) && key.keyboardModifiers().testFlag(Qt::ShiftModifier)
            && !key.keyboardModifiers().testFlag(Qt::KeypadModifier) && !layout.plain.contains(key.key()))
            return true;
    }
    return false;
}

} // namespace

CCommandKeys::CCommandKeys(std::function<QList<Action>()> commands, const QHash<QString, QStringList>& defaults, QSettings* settings)
    : m_commands(std::move(commands)), m_settings(settings)
{
    for (auto each = defaults.begin(); each != defaults.end(); ++each) {
        for (const QString& text : each.value())
            m_defaults[each.key()].append(QKeySequence::fromString(text, QKeySequence::PortableText));
    }
    if (m_settings != nullptr) {
        take(keptIn(*m_settings));
        mark();
    } else {
        m_keys = m_defaults;
    }
    auto* const program = qobject_cast<QGuiApplication*>(QCoreApplication::instance());
    if (m_settings == nullptr || program == nullptr || CKeyboardLayout::inUse().isKnown())
        return;
    m_waiting = std::make_unique<QObject>();
    QObject::connect(program, &QGuiApplication::focusWindowChanged, m_waiting.get(), [this] { readAgainWithKeyboard(); });
}

void CCommandKeys::readAgainWithKeyboard()
{
    if (!CKeyboardLayout::inUse().isKnown())
        return;
    m_waiting.release()->deleteLater(); // it is what calls this
    const Keys before = m_keys;
    take(keptIn(*m_settings));
    mark();
    if (m_keys != before && CShortcuts::instance()->program() == this)
        CShortcuts::instance()->tellChanged(true);
}

void CCommandKeys::take(Kept kept)
{
    m_kept = std::move(kept);
    m_keys = m_kept.keys;
    m_restored.clear();
}

// Once, by the keyboard in use when this version first reads them: from then on a key by its own name isn't taken for one by its sign.
void CCommandKeys::mark() const
{
    if (m_kept.isMarked || m_kept.texts.isEmpty() || !CKeyboardLayout::inUse().isKnown())
        return;
    for (auto each = m_kept.texts.begin(); each != m_kept.texts.end(); ++each) {
        QStringList bySign;
        for (const Text& text : each.value()) {
            if (text.isBySign)
                bySign.append(text.text);
        }
        if (!bySign.isEmpty())
            m_settings->setValue(bySignGroup + each.key(), bySign);
    }
    m_settings->setValue(marker, true);
}

CCommandKeys::Kept CCommandKeys::keptIn(const QSettings& settings) const
{
    Kept read{m_defaults, {}, settings.contains(marker)};
    Keys& keys = read.keys;
    const QList<Action> commands = m_commands();
    QStringList chosen;
    struct Changed
    {
        QString id;
        QKeySequence kept; // by an earlier version with Shift and a sign, which never ran
        QKeySequence key;
    };
    QList<Changed> changed;
    for (const Action& action : commands) {
        if (!settings.contains(group + action.id))
            continue;
        chosen.append(action.id);
        QList<QKeySequence> own;
        QList<Text>& known = read.texts[action.id];
        const QStringList bySign = settings.value(bySignGroup + action.id).toStringList();
        for (const QString& text : settings.value(group + action.id).toStringList()) {
            const QKeySequence kept = QKeySequence::fromString(text, QKeySequence::PortableText);
            const bool isBySign = read.isMarked ? bySign.contains(text) : mayBeBySign(kept);
            const QKeySequence key = isBySign ? CWindowKeys::corrected(kept) : kept;
            if (!text.isEmpty())
                known.append({text, {}, isBySign});
            // What a later version, or a hand, wrote and this one can't use, isn't in use; it stays in the settings.
            if (!text.isEmpty() && !key.isEmpty() && key[0].key() != Qt::Key_unknown && !isReserved(action.id, key)
                && std::none_of(own.cbegin(), own.cend(), [&](const QKeySequence& each) { return isSameKey(each, key); })) {
                own.append(key);
                known.last().key = key;
                if (key != kept)
                    changed.append({action.id, kept, key});
            } else if (key != kept && isOnlyOfDigits(kept, key) && !isReserved(action.id, kept) && !own.contains(kept)) {
                own.append(kept);
                known.last().key = kept;
            }
        }
        keys.insert(action.id, own);
    }
    // Such a key isn't in use when it turns out to be one that works for another command, a default too. One with a digit stays as it was kept:
    // Ctrl+1 and Ctrl+Shift+1 are two keys on most keyboards.
    for (const Changed& each : changed) {
        const bool isTaken = std::any_of(commands.cbegin(), commands.cend(), [&](const Action& other) {
            const QList<QKeySequence> theirs = keys.value(other.id);
            return other.id != each.id && !mayShareKey(other.id, each.id)
                   && std::any_of(theirs.cbegin(), theirs.cend(), [&](const QKeySequence& their) { return isInTheWay(their, each.key); });
        });
        if (!isTaken)
            continue;
        QList<QKeySequence>& own = keys[each.id];
        const bool stays = isOnlyOfDigits(each.kept, each.key);
        for (Text& text : read.texts[each.id]) {
            if (text.key == each.key)
                text.key = stays ? each.kept : QKeySequence();
        }
        if (stays)
            own.replace(own.indexOf(each.key), each.kept);
        else
            own.removeOne(each.key);
    }
    // The user's own keys go before a default, such as that of a command a later version added: a key never belongs to two.
    for (const Action& action : commands) {
        if (chosen.contains(action.id))
            continue;
        keys[action.id].removeIf([&](const QKeySequence& key) {
            return std::any_of(chosen.cbegin(), chosen.cend(), [&](const QString& other) {
                const QList<QKeySequence> theirs = keys.value(other);
                return !mayShareKey(other, action.id)
                       && std::any_of(theirs.cbegin(), theirs.cend(), [&](const QKeySequence& each) { return isInTheWay(each, key); });
            });
        });
    }
    return read;
}

// What the settings get for a command: a key that was kept before in the words it had, and what can't be used now too, unless the user
// gave the command its default keys.
QList<CCommandKeys::Text> CCommandKeys::textsOf(const QString& id) const
{
    const QList<Text> known = m_kept.texts.value(id);
    QList<Text> texts;
    for (const QKeySequence& key : m_keys.value(id)) {
        const auto same = std::find_if(known.cbegin(), known.cend(), [&key](const Text& each) { return each.key == key; });
        texts.append(same != known.cend() ? *same : Text{key.toString(QKeySequence::PortableText), key});
    }
    if (!m_restored.contains(id)) {
        for (const Text& each : known) {
            if (each.key.isEmpty())
                texts.append(each);
        }
    }
    return texts;
}

void CCommandKeys::put(QSettings& settings, const QString& id) const
{
    QStringList all;
    QStringList bySign;
    for (const Text& each : textsOf(id)) {
        all.append(each.text);
        if (each.isBySign)
            bySign.append(each.text);
    }
    settings.setValue(group + id, all);
    if (bySign.isEmpty())
        settings.remove(bySignGroup + id);
    else
        settings.setValue(bySignGroup + id, bySign);
    if (m_kept.isMarked || CKeyboardLayout::inUse().isKnown())
        settings.setValue(marker, true);
}

void CCommandKeys::setKeys(const Keys& keys)
{
    m_waiting.reset(); // what is chosen now isn't read over
    for (auto each = keys.begin(); each != keys.end(); ++each) {
        if (each.value() == m_keys.value(each.key()))
            continue;
        if (each.value() == m_defaults.value(each.key()))
            m_restored.insert(each.key());
        else
            m_restored.remove(each.key());
        m_keys.insert(each.key(), each.value());
    }
}

void CCommandKeys::saveKeys()
{
    if (m_settings == nullptr)
        return;
    for (const Action& action : m_commands()) {
        const QList<Text> texts = textsOf(action.id);
        const bool hasUnused = std::any_of(texts.cbegin(), texts.cend(), [](const Text& each) { return each.key.isEmpty(); });
        if (m_keys.value(action.id) == m_defaults.value(action.id) && !hasUnused) {
            m_settings->remove(group + action.id);
            m_settings->remove(bySignGroup + action.id);
        } else {
            put(*m_settings, action.id);
        }
    }
}

bool CCommandKeys::isReserved(const QString&, const QKeySequence& key) const
{
    return CWindowKeys::isReserved(key);
}

void CCommandKeys::write(QSettings& settings) const
{
    for (const Action& action : m_commands()) {
        put(settings, action.id);
        // An import tells how many of its commands have a key that can't be used here.
        QStringList unused;
        for (const Text& each : textsOf(action.id)) {
            if (each.key.isEmpty())
                unused.append(each.text);
        }
        if (!unused.isEmpty())
            settings.setValue(CSettingsFile::unusedKeys + action.id, unused);
    }
}

void CCommandKeys::load(const QSettings& settings)
{
    if (&settings != m_settings) // a program with an isReserved() of its own loads its settings once more when it is made
        m_waiting.reset();
    take(keptIn(settings));
}

} // namespace chrono_quick
