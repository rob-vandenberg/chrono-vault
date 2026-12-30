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
#include "editor_settings.h"

#include "theme_editor.h"

#include <QJSEngine>
#include <QSettings>

// --- Version ------------------------------------------------------------
// editor_settings.cpp 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Initial release

namespace {

const QString codeNamesKey = QStringLiteral("editor/show-code-names");
const QString spaceKey = QStringLiteral("editor/color-space");
EditorSettings* theSettings = nullptr;

} // namespace

EditorSettings::EditorSettings(QSettings& settings, ThemeEditor& editor) : m_settings(settings), m_editor(editor)
{
    theSettings = this;
    use({{codeNamesKey, settings.value(codeNamesKey, true)}, {spaceKey, settings.value(spaceKey)}});
    m_saved = m_inUse;
}

EditorSettings::~EditorSettings()
{
    theSettings = nullptr;
}

EditorSettings* EditorSettings::create(QQmlEngine*, QJSEngine*)
{
    QJSEngine::setObjectOwnership(theSettings, QJSEngine::CppOwnership);
    return theSettings;
}

void EditorSettings::put(const Values& values)
{
    m_inUse = values;
    m_editor.setColourSpace(values.space);
    emit changed();
}

void EditorSettings::setShowsCodeNames(bool shows)
{
    put({shows, m_inUse.space});
}

void EditorSettings::setColourSpace(int space)
{
    put({m_inUse.showsCodeNames, space});
}

QVariantMap EditorSettings::values() const
{
    return {{codeNamesKey, m_inUse.showsCodeNames}, {spaceKey, m_inUse.space == 1 ? QStringLiteral("rgb") : QStringLiteral("hsv")}};
}

void EditorSettings::use(const QVariantMap& values)
{
    Values given = m_inUse;
    given.showsCodeNames = values.value(codeNamesKey, given.showsCodeNames).toBool();
    if (const QString space = values.value(spaceKey).toString(); space == QLatin1String("rgb") || space == QLatin1String("hsv"))
        given.space = space == QLatin1String("rgb") ? 1 : 0;
    put(given);
}

void EditorSettings::save()
{
    const QVariantMap kept = values();
    for (auto value = kept.begin(); value != kept.end(); ++value)
        m_settings.setValue(value.key(), value.value());
    m_saved = m_inUse;
    emit changed();
}
