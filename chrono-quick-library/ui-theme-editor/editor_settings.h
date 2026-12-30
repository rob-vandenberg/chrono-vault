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
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// editor_settings.h 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Initial release

class QJSEngine;
class QQmlEngine;
class QSettings;
class ThemeEditor;

// What only this editor has in Preferences > General: the code names after the names, and the color space. In use at once; save() keeps it.
class EditorSettings : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool showsCodeNames READ showsCodeNames WRITE setShowsCodeNames NOTIFY changed)
    // 0 for HSV, 1 for RGB.
    Q_PROPERTY(int colourSpace READ colourSpace WRITE setColourSpace NOTIFY changed)
    Q_PROPERTY(bool hasChanges READ hasChanges NOTIFY changed)

public:
    EditorSettings(QSettings& settings, ThemeEditor& editor);
    ~EditorSettings() override;
    static EditorSettings* create(QQmlEngine* engine, QJSEngine* script);

    bool showsCodeNames() const { return m_inUse.showsCodeNames; }
    void setShowsCodeNames(bool shows);
    int colourSpace() const { return m_inUse.space; }
    void setColourSpace(int space);
    bool hasChanges() const { return !(m_inUse == m_saved); }

    Q_INVOKABLE void save();
    Q_INVOKABLE void revert() { put(m_saved); }
    Q_INVOKABLE void restoreDefaults() { put({}); }
    Q_INVOKABLE QVariantMap values() const;
    Q_INVOKABLE void use(const QVariantMap& values);

signals:
    void changed();

private:
    struct Values
    {
        bool showsCodeNames = true;
        int space = 0;
        bool operator==(const Values&) const = default;
    };
    void put(const Values& values);

    QSettings& m_settings;
    ThemeEditor& m_editor;
    Values m_inUse;
    Values m_saved;
};
