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
#include "chrono_quick/sections_window/c_shortcuts.h"

#include "chrono_quick/program/c_program.h"
#include "chrono_quick/sections_window/c_settings_file.h"
#include "chrono_quick/sections_window/c_window_keys.h"

#include <QQmlEngine>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_shortcuts.cpp 0.0.10

// --- Version history ----------------------------------------------------
// v0.0.10: A text of C++ shown in QML follows a change of language at once
// v0.0.8: isSameKey() goes by the keyboard in use
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

constexpr qsizetype mostNames = 3;

QKeySequence keyOf(const QString& text)
{
    return QKeySequence::fromString(text, QKeySequence::PortableText);
}

QString written(const QKeySequence& key)
{
    return key.toString(QKeySequence::PortableText);
}

QString textOf(const QKeySequence& key)
{
    QStringList keys;
    for (int place = 0; place < key.count(); ++place) {
        const QKeyCombination each = key[static_cast<uint>(place)];
        if (!CWindowKeys::isNumberPadKey(each)) {
            keys.append(QKeySequence(each).toString(QKeySequence::NativeText));
            continue;
        }
        const QString withHeld = QKeySequence(QKeyCombination(each.keyboardModifiers() & ~Qt::KeypadModifier, each.key())).toString(QKeySequence::NativeText);
        const QString alone = QKeySequence(each.key()).toString(QKeySequence::NativeText);
        keys.append(withHeld.chopped(alone.size()) + QStringLiteral("Num") + alone);
    }
    return keys.join(QStringLiteral(", "));
}

} // namespace

bool CShortcutProgram::isSameKey(const QKeySequence& a, const QKeySequence& b) const
{
    return CWindowKeys::isSamePress(a, b);
}

bool CShortcutProgram::isInTheWay(const QKeySequence& a, const QKeySequence& b) const
{
    if (isSameKey(a, b))
        return true;
    return a.count() != b.count() && isSameKey(CWindowKeys::firstOf(a), CWindowKeys::firstOf(b));
}

CShortcuts::CShortcuts(QObject* parent) : QObject(parent)
{
    // The names of the keys and of the actions.
    connect(CProgram::instance(), &CProgram::textsChanged, this, [this] { tellChanged(); });
}

CShortcuts* CShortcuts::instance()
{
    static CShortcuts* const shortcuts = new CShortcuts;
    return shortcuts;
}

CShortcuts* CShortcuts::create(QQmlEngine*, QJSEngine*)
{
    QJSEngine::setObjectOwnership(instance(), QJSEngine::CppOwnership);
    return instance();
}

void CShortcuts::setProgram(CShortcutProgram* program)
{
    CShortcuts* own = instance();
    own->m_program = program;
    own->tellChanged(true);
}

void CShortcuts::tellChanged(bool isKept)
{
    if (isKept)
        keep();
    ++m_revision;
    emit changed();
}

void CShortcuts::keep()
{
    m_saved = inUse();
    m_savedActions = m_program != nullptr ? m_program->ownActions() : QVariant();
}

QList<CShortcutProgram::Action> CShortcuts::actions() const
{
    return m_program != nullptr ? m_program->actions() : QList<CShortcutProgram::Action>();
}

CShortcutProgram::Action CShortcuts::actionOf(const QString& id) const
{
    const QList<CShortcutProgram::Action> all = actions();
    const auto found = std::find_if(all.cbegin(), all.cend(), [&id](const CShortcutProgram::Action& each) { return each.id == id; });
    return found == all.cend() ? CShortcutProgram::Action{id, {}, id} : *found;
}

QVariantList CShortcuts::pages() const
{
    if (m_program == nullptr)
        return {};
    struct Page
    {
        QString title;
        QStringList ids;
    };
    std::vector<Page> pages;
    const CShortcutProgram::OwnSubSection own = m_program->ownSubSection();
    for (const CShortcutProgram::Action& action : actions()) {
        if (action.isHidden || (!own.name.isEmpty() && action.subSection == own.name))
            continue;
        if (pages.empty() || pages.back().title != action.subSection)
            pages.push_back({action.subSection, {}});
        pages.back().ids.append(action.id);
    }
    QVariantList list;
    const auto add = [&list](const QString& title, const QStringList& ids, bool isOwn, const QStringList& otherNames) {
        list.append(QVariantMap{{QStringLiteral("title"), title}, {QStringLiteral("ids"), ids}, {QStringLiteral("isOwn"), isOwn},
                                {QStringLiteral("otherNames"), otherNames}});
    };
    for (const Page& each : pages)
        add(each.title.isEmpty() ? tr("Keyboard shortcuts") : each.title, each.ids, false, {});
    if (!own.name.isEmpty())
        add(own.name, {}, true, own.otherNames);
    return list;
}

QVariantMap CShortcuts::ownTexts() const
{
    if (m_program == nullptr)
        return {};
    const CShortcutProgram::OwnSubSection own = m_program->ownSubSection();
    return {{QStringLiteral("add"), own.add}, {QStringLiteral("change"), own.change}, {QStringLiteral("remove"), own.remove}};
}

QVariantList CShortcuts::groups(const QVariantMap& page) const
{
    const QStringList ids = page.value(QStringLiteral("ids")).toStringList();
    const bool isOwn = page.value(QStringLiteral("isOwn")).toBool();
    QVariantList groups;
    QString heading;
    QVariantList rows;
    const auto close = [&] {
        if (!rows.isEmpty())
            groups.append(QVariantMap{{QStringLiteral("heading"), heading}, {QStringLiteral("actions"), rows}});
        rows.clear();
    };
    for (const CShortcutProgram::Action& action : actions()) {
        const bool isHere = isOwn ? action.subSection == m_program->ownSubSection().name : ids.isEmpty() || ids.contains(action.id);
        if (action.isHidden || !isHere)
            continue;
        if (action.group != heading) {
            close();
            heading = action.group;
        }
        rows.append(QVariantMap{{QStringLiteral("id"), action.id}, {QStringLiteral("name"), action.name}});
    }
    close();
    return groups;
}

QStringList CShortcuts::keys(const QString& id) const
{
    QStringList texts;
    if (m_program != nullptr) {
        for (const QKeySequence& each : m_program->keys(id))
            texts.append(written(each));
    }
    return texts;
}

QString CShortcuts::text(const QString& key)
{
    return textOf(keyOf(key));
}

QString CShortcuts::shown(const QString& id) const
{
    return text(keys(id).value(0));
}

QString CShortcuts::nameOf(const QString& id) const
{
    return m_program != nullptr ? m_program->fullName(actionOf(id)) : QString();
}

CShortcuts::Found CShortcuts::find(const CShortcutProgram::Action& action, const QKeySequence& key) const
{
    if (m_program->isReserved(action.id, key))
        return {Reserved, {}};
    Found found;
    const auto look = [&](const CShortcutProgram::Action& owner, bool isItself) {
        for (const QKeySequence& each : m_program->keys(owner.id)) {
            if (!m_program->isInTheWay(each, key))
                continue;
            const bool isSame = m_program->isSameKey(each, key);
            if (isItself && m_program->hasOneKey(owner.id) && !isSame)
                continue; // it goes when the new one comes
            const Obstacle kind = !isSame ? (CWindowKeys::isPair(key) ? FirstTaken : StartsPairs) : isItself ? Own : Taken;
            if (kind != found.kind) {
                if (found.kind != None && kind != Own)
                    continue; // the first counts, but a key that it has already is never given again
                found = {kind, {}};
            }
            const QString name = kind == StartsPairs ? QStringLiteral("%1 (%2)").arg(textOf(each), m_program->fullName(owner)) : m_program->fullName(owner);
            if (!found.names.contains(name))
                found.names.append(name);
        }
    };
    look(action, true);
    for (const CShortcutProgram::Action& other : actions()) {
        if (other.id != action.id && !m_program->mayShareKey(other.id, action.id))
            look(other, false);
    }
    return found;
}

QVariantMap CShortcuts::obstacle(const QString& id, const QString& text) const
{
    const QKeySequence key = keyOf(text);
    const Found found = m_program == nullptr || key.isEmpty() ? Found() : find(actionOf(id), key);
    const QString first = textOf(CWindowKeys::firstOf(key));
    QStringList quoted;
    for (const QString& name : found.names)
        quoted.append(QStringLiteral("\"%1\"").arg(name));
    const QString names = quoted.join(QStringLiteral(", "));
    QString said;
    switch (found.kind) {
    case None: break;
    case Taken: said = tr("%1 is already used by %2.").arg(textOf(key), names); break;
    case Own: said = tr("%1 is already a key of this command.").arg(textOf(key)); break;
    case Reserved: said = tr("The %1 key is reserved and cannot be assigned.").arg(first); break;
    case FirstTaken: said = tr("%1 is already used by %2.").arg(first, names); break;
    case StartsPairs: {
        QString all = QStringList(found.names.mid(0, mostNames)).join(QStringLiteral("; "));
        if (found.names.size() > mostNames)
            all = tr("%1 and %2 more").arg(all).arg(found.names.size() - mostNames);
        said = tr("%1 is the first key of %2.").arg(first, all);
        break;
    }
    }
    return {{QStringLiteral("kind"), found.kind}, {QStringLiteral("text"), said}, {QStringLiteral("canBeTaken"), found.kind != Own && found.kind != Reserved}};
}

QList<CShortcuts::Owner> CShortcuts::ownersOf(const CShortcutProgram::Action& action, const QKeySequence& key) const
{
    QList<Owner> owners;
    const auto look = [&](const CShortcutProgram::Action& owner) {
        for (const QKeySequence& each : m_program->keys(owner.id)) {
            if (m_program->isInTheWay(each, key))
                owners.append({owner.id, m_program->fullName(owner), each});
        }
    };
    // Its own keys too, unless it has one, which the new one replaces anyway.
    if (!m_program->hasOneKey(action.id))
        look(action);
    for (const CShortcutProgram::Action& other : actions()) {
        if (other.id != action.id && !m_program->mayShareKey(other.id, action.id))
            look(other);
    }
    return owners;
}

QVariantList CShortcuts::owners(const QString& id, const QString& key) const
{
    QVariantList list;
    if (m_program == nullptr)
        return list;
    for (const Owner& each : ownersOf(actionOf(id), keyOf(key)))
        list.append(QVariantMap{{QStringLiteral("name"), each.name}, {QStringLiteral("key"), written(each.key)}});
    return list;
}

void CShortcuts::give(const QString& id, const QString& text)
{
    const QKeySequence key = keyOf(text);
    const CShortcutProgram::Action action = actionOf(id);
    if (m_program == nullptr || key.isEmpty())
        return;
    if (const Obstacle kind = find(action, key).kind; kind == Own || kind == Reserved)
        return;
    CShortcutProgram::Keys changes;
    for (const Owner& each : ownersOf(action, key)) {
        QList<QKeySequence> left = m_program->keys(each.id);
        left.removeIf([this, &key](const QKeySequence& own) { return m_program->isInTheWay(own, key); });
        changes.insert(each.id, left);
    }
    QList<QKeySequence> own = changes.contains(id) ? changes.value(id) : m_program->keys(id);
    if (m_program->hasOneKey(id))
        own.clear();
    own.append(key);
    changes.insert(id, own);
    m_program->setKeys(changes);
    tellChanged();
}

void CShortcuts::take(const QString& id, int index)
{
    if (m_program == nullptr)
        return;
    QList<QKeySequence> keys = m_program->keys(id);
    if (index < 0 || index >= keys.size())
        return;
    keys.removeAt(index);
    m_program->setKeys({{id, keys}});
    tellChanged();
}

void CShortcuts::editOwn(const QString& id)
{
    if (m_program == nullptr)
        return;
    m_program->editOwn(id, [this](bool isChanged) {
        if (isChanged)
            tellChanged();
    });
}

void CShortcuts::removeOwn(const QString& id)
{
    if (m_program == nullptr)
        return;
    m_program->removeOwn(id);
    tellChanged();
}

CShortcutProgram::Keys CShortcuts::inUse() const
{
    CShortcutProgram::Keys keys;
    for (const CShortcutProgram::Action& action : actions())
        keys.insert(action.id, m_program->keys(action.id));
    return keys;
}

bool CShortcuts::hasChanges() const
{
    if (m_program == nullptr)
        return false;
    if (m_program->ownActions() != m_savedActions)
        return true;
    const QList<CShortcutProgram::Action> all = actions();
    return std::any_of(all.cbegin(), all.cend(), [this](const CShortcutProgram::Action& action) {
        // A hidden one that came since then was made and kept elsewhere.
        const bool isNew = action.isHidden && !m_saved.contains(action.id);
        return !isNew && m_program->keys(action.id) != m_saved.value(action.id);
    });
}

bool CShortcuts::canRestoreDefaults() const
{
    if (m_program == nullptr)
        return false;
    if (!m_program->ownSubSection().name.isEmpty() && !m_program->hasDefaultOwnActions())
        return true;
    const QList<CShortcutProgram::Action> all = actions();
    return std::any_of(all.cbegin(), all.cend(), [this](const CShortcutProgram::Action& action) {
        return !m_program->hasOwnKeys(action.id) && m_program->keys(action.id) != m_program->defaultKeys(action.id);
    });
}

void CShortcuts::save()
{
    if (!hasChanges())
        return;
    m_program->saveKeys();
    tellChanged(true);
}

void CShortcuts::revert()
{
    if (!hasChanges())
        return;
    if (!m_program->ownSubSection().name.isEmpty())
        m_program->setOwnActions(m_savedActions);
    m_program->setKeys(m_saved);
    tellChanged();
}

void CShortcuts::restoreDefaults()
{
    if (m_program == nullptr)
        return;
    if (!m_program->ownSubSection().name.isEmpty())
        m_program->setOwnActions(m_program->defaultOwnActions());
    const QList<CShortcutProgram::Action> all = actions();
    CShortcutProgram::Keys keys;
    for (const CShortcutProgram::Action& action : all)
        keys.insert(action.id, m_program->hasOwnKeys(action.id) ? m_program->keys(action.id) : m_program->defaultKeys(action.id));
    // An action with keys of the user's own keeps them, except one that a default needs.
    for (const CShortcutProgram::Action& own : all) {
        if (!m_program->hasOwnKeys(own.id))
            continue;
        for (const CShortcutProgram::Action& other : all) {
            if (m_program->hasOwnKeys(other.id) || m_program->mayShareKey(own.id, other.id))
                continue;
            for (const QKeySequence& needed : keys.value(other.id))
                keys[own.id].removeIf([this, &needed](const QKeySequence& each) { return m_program->isInTheWay(each, needed); });
        }
    }
    m_program->setKeys(keys);
    tellChanged();
}

QVariantMap CShortcuts::values() const
{
    if (m_program == nullptr)
        return {};
    CPassingSettings passing;
    m_program->write(passing.settings());
    return CSettingsFile::allOf(passing.settings());
}

void CShortcuts::use(const QVariantMap& values)
{
    if (m_program == nullptr)
        return;
    CPassingSettings passing;
    CSettingsFile::putAll(values, passing.settings());
    m_program->load(passing.settings());
    tellChanged();
}

} // namespace chrono_quick
