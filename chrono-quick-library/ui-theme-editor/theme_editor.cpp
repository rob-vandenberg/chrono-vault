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
#include "theme_editor.h"

#include "application_rows.h"
#include "application_theme.h"
#include "colour_names.h"
#include "element_roles.h"
#include "hsv_table_file.h"
#include "role_layout.h"

#include "chrono_quick/look/ui_theme_entries.h"
#include "chrono_quick/look/ui_theme_file.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QQmlEngine>
#include <QSet>
#include <QUndoCommand>
#include <QWindow>

#include <algorithm>
#include <functional>

// --- Version ------------------------------------------------------------
// theme_editor.cpp 0.0.22

// --- Version history ----------------------------------------------------
// v0.0.22: A row that two applications have is that of the program that opened the editor
// v0.0.21: A colour that the program that opened the editor no longer has is not shown
// v0.0.19: Several colours of an application in one row
// v0.0.18: A section for every application the theme has colours of, and the themes and the windows of a program that opens the editor
// v0.0.3: Initial release

using chrono_quick::BaseColour;
using chrono_quick::ColourRole;

namespace {

ThemeEditor* theEditor = nullptr;
constexpr int undoSteps = 10;

// One step of Undo: the theme before and after a change. The change is made already when the step is kept.
class ThemeStep : public QUndoCommand
{
public:
    ThemeStep(EditedTheme before, EditedTheme after, std::function<void(const EditedTheme&)> put)
        : m_before(std::move(before)), m_after(std::move(after)), m_put(std::move(put)) {}
    void undo() override { m_put(m_before); }
    void redo() override
    {
        if (std::exchange(m_isFirst, false))
            return;
        m_put(m_after);
    }

private:
    EditedTheme m_before;
    EditedTheme m_after;
    std::function<void(const EditedTheme&)> m_put;
    bool m_isFirst = true;
};

QString keyOf(BaseColour base) { return QStringLiteral("base/") + QString(chrono_quick::baseColourKey(base)); }
QString keyOf(ColourRole role) { return QStringLiteral("role/") + QString(chrono_quick::colourRoleKey(role)); }

std::optional<BaseColour> baseIn(const QString& key)
{
    return key.startsWith(QLatin1String("base/")) ? chrono_quick::baseColourFromKey(key.sliced(5)) : std::nullopt;
}

std::optional<ColourRole> roleIn(const QString& key)
{
    if (!key.startsWith(QLatin1String("role/")))
        return {};
    const QList<ColourRole> roles = chrono_quick::rolesNamed(key.sliced(5));
    return roles.isEmpty() ? std::nullopt : std::optional(roles.constFirst());
}

// {application, name}; empty for another key.
std::pair<QString, QString> applicationIn(const QString& key)
{
    if (!key.startsWith(QLatin1String("application/")))
        return {};
    return {key.section(QLatin1Char('/'), 1, 1), key.section(QLatin1Char('/'), 2)};
}

QStringList keysOf(const QList<ColourRole>& roles)
{
    QStringList keys;
    for (const ColourRole role : roles)
        keys.append(keyOf(role));
    return keys;
}

QVariantMap box(const QString& name, const QVariantList& rows, bool isBase = false)
{
    return {{QStringLiteral("name"), name}, {QStringLiteral("rows"), rows}, {QStringLiteral("isBase"), isBase}};
}

} // namespace

ThemeEditor::Side::Side(bool dark) : theme(builtInTheme(dark)), kept(theme), defaults(theme)
{
    history.setUndoLimit(undoSteps);
}

ThemeEditor::ThemeEditor(QSettings* settings) : m_sides{Side(true), Side(false)}, m_colours(m_sides[0].theme)
{
    if (settings != nullptr) {
        m_last.emplace(*settings);
        m_isDark = m_last->isDark();
        m_colours.setTable(theme());
    }
}

void ThemeEditor::use(ThemeEditor* editor)
{
    theEditor = editor;
}

ThemeEditor* ThemeEditor::create(QQmlEngine*, QJSEngine*)
{
    QJSEngine::setObjectOwnership(theEditor, QJSEngine::CppOwnership);
    return theEditor;
}

void ThemeEditor::setDark(bool dark)
{
    if (dark != m_isDark)
        showSide(dark, openSection());
}

void ThemeEditor::showSide(bool dark, const QString& application)
{
    m_isDark = dark;
    if (m_last)
        m_last->setDark(dark);
    keepSection(application);
    emit sideChanged();
    emit pageChanged();
    tellChanged();
}

QString ThemeEditor::useApplicationThemes(const QString& darkFile, const QString& lightFile)
{
    std::array<std::optional<chrono_quick::ColourTable>, 2> themes;
    for (const bool dark : {true, false}) {
        const QString& path = dark ? darkFile : lightFile;
        QString problem;
        std::optional<chrono_quick::ColourTable>& theme = themes[dark ? 0 : 1];
        theme = chrono_quick::loadUiTheme(path, &problem);
        if (!theme)
            return problem;
        if (theme->isDark() != dark)
            return dark ? QStringLiteral("%1 is a light UI theme, not a dark one.").arg(path) : QStringLiteral("%1 is a dark UI theme, not a light one.").arg(path);
        if (theme->applicationColourNames().isEmpty())
            return QStringLiteral("%1 has no colors of an application.").arg(path);
    }
    const auto names = [](const chrono_quick::ColourTable& theme) { return QSet<QString>(theme.applicationColourNames().begin(), theme.applicationColourNames().end()); };
    if (names(*themes[0]) != names(*themes[1]))
        return QStringLiteral("%1 and %2 name different colors.").arg(darkFile, lightFile);
    // What is wrong in the rows refuses nothing: it is left out.
    QStringList mistakes;
    const QJsonObject rows = applicationRowsIn(darkFile, &mistakes);
    for (auto application = rows.begin(); application != rows.end(); ++application) {
        QStringList colours;
        for (const QString& key : themes[0]->applicationColourNames()) {
            if (key.section(QLatin1Char('/'), 0, 0) == application.key())
                colours.append(key.section(QLatin1Char('/'), 1));
        }
        rowsOfApplication(rows, application.key(), colours, &mistakes);
    }
    const QString open = openSection();
    m_starting = themes;
    m_startingRows = rows;
    for (Side& side : m_sides) {
        for (EditedTheme* theme : {&side.theme, &side.kept, &side.defaults})
            complete(*theme);
    }
    keepSection(open);
    emit pageChanged();
    tellChanged();
    return mistakes.isEmpty() ? QString() : QStringLiteral("Warning: %1 is used, but not all of its \"application-rows\":\n").arg(darkFile) + mistakes.join(QLatin1Char('\n'));
}

void ThemeEditor::complete(EditedTheme& theme) const
{
    // The files of an application itself hold what they hold: a color they lack can't be saved in them.
    if (const std::optional<chrono_quick::ColourTable>& starting = m_starting[theme.isDark() ? 0 : 1])
        theme.addStartingColours(*starting, m_starting[0]->applicationColourNames(), m_applications);
}

void ThemeEditor::takeWindows(const QVariantList& windows)
{
    m_windows.clear();
    for (const QVariant& window : windows)
        m_windows.append(window.value<QObject*>());
}

bool ThemeEditor::isOwnWindow(const QWindow* window) const
{
    return window != nullptr && std::any_of(m_windows.begin(), m_windows.end(), [window](const QPointer<QObject>& one) { return one == window; });
}

QStringList ThemeEditor::sections() const
{
    QStringList list = m_applications + applicationsIn(theme());
    list.removeDuplicates();
    return list;
}

QString ThemeEditor::openSection() const
{
    return sections().value(m_group - 1 - roleGroups().size());
}

void ThemeEditor::keepSection(const QString& application)
{
    if (m_group > roleGroups().size()) {
        const qsizetype at = sections().indexOf(application);
        m_group = at < 0 ? 0 : static_cast<int>(roleGroups().size() + 1 + at);
    } else if (m_group < 0 && page().value(QStringLiteral("boxes")).toList().isEmpty()) {
        // What was clicked has no colour in this theme.
        m_group = 0;
    }
}

QString ThemeEditor::title() const
{
    QString theme = fileName(file());
    if (editsApplication()) {
        QStringList names;
        for (const QString& application : m_applications)
            names.append(applicationInWords(application));
        theme = QStringLiteral("%1 (%2)").arg(theme, names.join(QStringLiteral(", ")));
    } else if (theme.isEmpty()) {
        theme = m_isDark ? QStringLiteral("ui-theme-dark.json (Library)") : QStringLiteral("ui-theme-light.json (Library)");
    }
    return theme + QStringLiteral(" - UI Theme Editor");
}

QVariantList ThemeEditor::groups() const
{
    const auto entry = [](const QString& name, bool isBold) { return QVariantMap{{QStringLiteral("name"), name}, {QStringLiteral("isBold"), isBold}}; };
    QVariantList list{entry(QStringLiteral("Base colors"), m_clickedBase.has_value())};
    for (const RoleGroup& group : roleGroups()) {
        const QList<ColourRole> roles = group.roles();
        list.append(entry(group.name, std::any_of(m_clicked.begin(), m_clicked.end(), [&](ColourRole one) { return roles.contains(one); })));
    }
    for (const QString& application : sections())
        list.append(entry(applicationInWords(application), std::any_of(m_clickedOfApplications.begin(), m_clickedOfApplications.end(),
                                                                       [&](const QString& key) { return key.startsWith(application + QLatin1Char('/')); })));
    return list;
}

void ThemeEditor::setGroup(int group)
{
    if (group == m_group || group < 0 || group > roleGroups().size() + sections().size())
        return;
    m_group = group;
    emit pageChanged();
}

bool ThemeEditor::canChange() const
{
    if (!editsApplication())
        return true;
    if (m_group >= 0)
        return m_applications.contains(openSection());
    return !m_clickedOfApplications.isEmpty()
           && std::all_of(m_clickedOfApplications.begin(), m_clickedOfApplications.end(),
                          [this](const QString& key) { return m_applications.contains(key.section(QLatin1Char('/'), 0, 0)); });
}

bool ThemeEditor::canTick() const
{
    return m_group != 0 && canChange();
}

void ThemeEditor::setColourSpace(int space)
{
    if (space == colourSpace())
        return;
    m_space = space == 1 ? ColourSpace::Rgb : ColourSpace::Hsv;
    emit colourSpaceChanged();
}

QVariantMap ThemeEditor::baseRow(BaseColour base) const
{
    QStringList keys{keyOf(base)};
    const std::optional<BaseColour> bottom = pairedBase(base);
    if (bottom)
        keys.append(keyOf(*bottom));
    return {{QStringLiteral("name"), baseRowName(base)}, {QStringLiteral("background"), keys},
            {QStringLiteral("isFound"), m_clickedBase == base || (bottom && m_clickedBase == bottom)}};
}

QVariantMap ThemeEditor::rowOf(const RoleRow& row) const
{
    const QList<ColourRole> roles = row.roles();
    QStringList codes;
    for (const ColourRole role : roles)
        codes.append(roleCodeName(role));
    QVariantMap map{{QStringLiteral("name"), row.name}, {QStringLiteral("codes"), codes.join(QStringLiteral(", "))},
                    {QStringLiteral("hasGap"), row.gapBefore}, {QStringLiteral("foreground"), keysOf(row.foreground)},
                    {QStringLiteral("background"), keysOf(row.background)}, {QStringLiteral("border"), keysOf(row.border)},
                    {QStringLiteral("isFound"), std::any_of(roles.begin(), roles.end(), [this](ColourRole one) { return m_framed.contains(one); })}};
    if (const std::optional<ColourRole> behind = backgroundOfText(roles.constFirst()))
        map.insert(QStringLiteral("behind"), keyOf(*behind));
    return map;
}

QStringList ThemeEditor::shownColoursOf(const QString& application) const
{
    QStringList colours = coloursOfApplication(theme(), application);
    // The files of an application itself show all they hold.
    if (!m_starting[0] || m_applications.contains(application))
        return colours;
    const QString start = application + QLatin1Char('/');
    const QStringList& known = m_starting[0]->applicationColourNames();
    if (std::any_of(known.begin(), known.end(), [&start](const QString& key) { return key.startsWith(start); }))
        colours.removeIf([&](const QString& name) { return !known.contains(start + name); });
    return colours;
}

QList<ApplicationRow> ThemeEditor::rowsOf(const QString& application) const
{
    // The dark file of an application counts for both sides; a light one that was opened alone has only its own rows.
    const QJsonObject& ofDark = m_sides[0].rows;
    const QJsonObject& rows = m_applications.contains(application) ? ofDark
                              : m_startingRows.contains(application) ? m_startingRows
                              : ofDark.contains(application)         ? ofDark
                                                                     : side().rows;
    return rowsOfApplication(rows, application, shownColoursOf(application));
}

QVariantMap ThemeEditor::applicationBox(const QString& application, bool isClicked) const
{
    const QString start = application + QLatin1Char('/');
    QVariantList rows;
    QStringList inRows;
    for (const ApplicationRow& row : rowsOf(application)) {
        const bool isNamed = m_clickedRow == start + row.name;
        bool hasClicked = false;
        QVariantList patches;
        for (const ApplicationPatch& patch : row.patches) {
            const QString name = start + patch.colour;
            hasClicked = hasClicked || m_clickedOfApplications.contains(name);
            inRows.append(patch.colour);
            patches.append(QVariantMap{{QStringLiteral("heading"), patch.heading}, {QStringLiteral("codes"), patch.colour},
                                       {QStringLiteral("key"), QStringLiteral("application/") + name},
                                       {QStringLiteral("isFound"), m_framedOfApplications.contains(name)}});
        }
        if (isClicked && !(m_clickedRow.isEmpty() ? hasClicked : isNamed))
            continue;
        rows.append(QVariantMap{{QStringLiteral("name"), row.name}, {QStringLiteral("patches"), patches}, {QStringLiteral("isFound"), isNamed && m_isRowFramed}});
    }
    for (const QString& name : shownColoursOf(application)) {
        if (inRows.contains(name) || (isClicked && (!m_clickedRow.isEmpty() || !m_clickedOfApplications.contains(start + name))))
            continue;
        rows.append(QVariantMap{{QStringLiteral("name"), applicationColourInWords(name)}, {QStringLiteral("codes"), name},
                                {QStringLiteral("foreground"), QStringList{QStringLiteral("application/") + start + name}},
                                {QStringLiteral("isFound"), m_framedOfApplications.contains(start + name)}});
    }
    QVariantMap all = box(applicationInWords(application), rows);
    all.insert(QStringLiteral("isApplication"), true);
    all.insert(QStringLiteral("isPlain"), !isClicked);
    return all;
}

QVariantMap ThemeEditor::page() const
{
    QVariantList boxes;
    QString title;
    if (m_group < 0) {
        title = m_clickedName.isEmpty() ? QStringLiteral("Clicked item") : QStringLiteral("Clicked item: ") + m_clickedName;
        // The base colour it shows first, then a block for every box with one of its colours, in the order of the list.
        for (const BaseGroup& group : baseGroups()) {
            if (m_clickedBase && group.bases.contains(*m_clickedBase))
                boxes.append(box(group.name, {baseRow(*m_clickedBase)}, true));
        }
        for (const RoleGroup& group : roleGroups()) {
            for (const RoleBox& one : group.boxes) {
                QVariantList rows;
                for (const RoleRow& row : one.rows) {
                    const QList<ColourRole> roles = row.roles();
                    if (std::any_of(roles.begin(), roles.end(), [this](ColourRole role) { return m_clicked.contains(role); }))
                        rows.append(rowOf(row));
                }
                if (!rows.isEmpty())
                    boxes.append(box(one.name, rows));
            }
        }
        if (!m_clickedOfApplications.isEmpty()) {
            for (const QString& application : sections()) {
                const QVariantMap clicked = applicationBox(application, true);
                if (!clicked.value(QStringLiteral("rows")).toList().isEmpty())
                    boxes.append(clicked);
            }
        }
    } else if (m_group == 0) {
        for (const BaseGroup& group : baseGroups()) {
            QVariantList rows;
            for (const BaseColour base : group.bases)
                rows.append(baseRow(base));
            boxes.append(box(group.name, rows, true));
        }
    } else if (m_group > roleGroups().size()) {
        boxes.append(applicationBox(openSection()));
    } else {
        for (const RoleBox& one : roleGroups().at(m_group - 1).boxes) {
            QVariantList rows;
            for (const RoleRow& row : one.rows)
                rows.append(rowOf(row));
            boxes.append(box(one.name, rows));
        }
    }
    return {{QStringLiteral("title"), title}, {QStringLiteral("boxes"), boxes}};
}

QStringList ThemeEditor::keysNamed(const QStringList& names) const
{
    // Those of the program that opened the editor come first in the theme, so a name alone is its colour.
    QStringList all = theme().applicationColourNames();
    QSet<QString> shown;
    for (const QString& application : sections()) {
        for (const QString& name : shownColoursOf(application))
            shown.insert(application + QLatin1Char('/') + name);
    }
    all.removeIf([&shown](const QString& key) { return !shown.contains(key); });
    QStringList keys;
    for (const QString& name : names) {
        const auto key = std::find_if(all.begin(), all.end(), [&name](const QString& one) { return one == name || one.section(QLatin1Char('/'), 1) == name; });
        if (key != all.end() && !keys.contains(*key))
            keys.append(*key);
    }
    return keys;
}

void ThemeEditor::show(const ClickedElement& element)
{
    const NamedByElement& named = element.application;
    const QString now = keysNamed({named.colourNow}).value(0);
    QStringList keys;
    QString clickedRow;
    if (!named.row.isEmpty()) {
        // In the order of the theme, as for the names of colours: the program that opened the editor comes first.
        for (const QString& application : applicationsIn(theme())) {
            for (const ApplicationRow& row : rowsOf(application)) {
                if (!clickedRow.isEmpty() || (named.row != row.name && named.row != application + QLatin1Char('/') + row.name))
                    continue;
                clickedRow = application + QLatin1Char('/') + row.name;
                for (const ApplicationPatch& patch : row.patches)
                    keys.append(application + QLatin1Char('/') + patch.colour);
            }
        }
    }
    if (clickedRow.isEmpty())
        keys = keysNamed(named.colours);
    // The colour of the moment alone is what the element names.
    if (keys.isEmpty() && !now.isEmpty())
        keys.append(now);
    if (!keys.isEmpty()) {
        m_clicked.clear();
        m_framed.clear();
        m_clickedName.clear();
        m_clickedBase.reset();
        m_clickedOfApplications = keys;
        m_clickedRow = clickedRow;
        m_group = -1;
        // The colour of the moment has the frame when it is among those shown; else what was named has it.
        const bool showsNow = !now.isEmpty() && shownKeys().contains(QStringLiteral("application/") + now);
        m_isRowFramed = !showsNow;
        m_framedOfApplications = showsNow ? QStringList{now} : clickedRow.isEmpty() ? keys : QStringList();
        emit pageChanged();
        return;
    }
    if (element.roles.isEmpty() && !element.base)
        return;
    m_clickedOfApplications.clear();
    m_framedOfApplications.clear();
    m_clickedRow.clear();
    m_clicked = element.roles;
    m_framed = element.part.isEmpty() ? element.roles : element.part;
    m_clickedName = element.name;
    m_clickedBase = element.base;
    // Only a base colour: its row in the section of them.
    m_group = element.roles.isEmpty() ? 0 : -1;
    emit pageChanged();
}

QColor ThemeEditor::colour(const QString& key) const
{
    if (const std::optional<ColourRole> role = roleIn(key))
        return theme().colour(*role);
    if (const std::optional<BaseColour> base = baseIn(key))
        return theme().base(*base);
    const auto [application, name] = applicationIn(key);
    return application.isEmpty() ? QColor() : theme().applicationHsv(application, name).colour();
}

QString ThemeEditor::code(const QString& key) const
{
    return chrono_quick::uiThemeColourText(colour(key));
}

QVariantMap ThemeEditor::hsv(const QString& key) const
{
    if (const std::optional<ColourRole> role = roleIn(key))
        return theme().roleHsv(*role).map();
    if (const std::optional<BaseColour> base = baseIn(key))
        return theme().baseHsv(*base).map();
    const auto [application, name] = applicationIn(key);
    return application.isEmpty() ? QVariantMap() : theme().applicationHsv(application, name).map();
}

QString ThemeEditor::nameOf(const QString& key) const
{
    if (const std::optional<ColourRole> role = roleIn(key))
        return roleName(*role);
    if (const std::optional<BaseColour> base = baseIn(key))
        return baseColourName(*base);
    return applicationColourInWords(applicationIn(key).second);
}

bool ThemeEditor::isOwn(const QString& key) const
{
    if (const std::optional<ColourRole> role = roleIn(key))
        return theme().ownColour(*role).isValid();
    const auto [application, name] = applicationIn(key);
    return application.isEmpty() || !theme().applicationColours().value(application + QLatin1Char('/') + name).followed;
}

QString ThemeEditor::followed(const QString& key) const
{
    if (const std::optional<ColourRole> role = roleIn(key))
        return keyOf(theme().followed(*role));
    const auto [application, name] = applicationIn(key);
    return application.isEmpty() ? QString() : keyOf(theme().applicationFollowed(application, name));
}

QVariantList ThemeEditor::choices(bool isGradient)
{
    QVariantList list;
    for (const BaseGroup& group : baseGroups()) {
        // A group is all gradients or has none.
        if (pairedBase(group.bases.constFirst()).has_value() != isGradient)
            continue;
        if (!isGradient)
            list.append(QVariantMap{{QStringLiteral("name"), group.name}, {QStringLiteral("top"), QString()}, {QStringLiteral("bottom"), QString()}});
        for (const BaseColour base : group.bases)
            list.append(QVariantMap{{QStringLiteral("name"), baseRowName(base)}, {QStringLiteral("top"), keyOf(base)},
                                    {QStringLiteral("bottom"), keyOf(pairedBase(base).value_or(base))}});
    }
    return list;
}

void ThemeEditor::tellChanged()
{
    ++m_revision;
    if (editsApplication() && m_starting[m_isDark ? 0 : 1]) {
        // The windows of the program always have all its colours.
        EditedTheme all = theme();
        all.addStartingColours(*m_starting[m_isDark ? 0 : 1], m_starting[0]->applicationColourNames(), {});
        m_colours.setTable(all);
    } else {
        m_colours.setTable(theme());
    }
    emit changed();
}

void ThemeEditor::tryColour(const QString& key, const QVariantMap& hsv)
{
    const HsvColour given = HsvColour::of(hsv);
    if (const std::optional<ColourRole> role = roleIn(key))
        side().theme.setColour(*role, given);
    else if (const std::optional<BaseColour> base = baseIn(key))
        side().theme.setBase(*base, given);
    else if (const auto [application, name] = applicationIn(key); !application.isEmpty())
        side().theme.setApplicationColour(application, name, given);
    tellChanged();
}

void ThemeEditor::keep()
{
    if (theme() == side().kept)
        return;
    const bool dark = m_isDark;
    side().history.push(new ThemeStep(side().kept, theme(), [this, dark](const EditedTheme& theme) { put(dark, theme); }));
    side().kept = theme();
    tellChanged();
}

void ThemeEditor::put(bool dark, const EditedTheme& theme)
{
    sideOf(dark).theme = theme;
    sideOf(dark).kept = theme;
    if (dark == m_isDark)
        tellChanged();
}

void ThemeEditor::tick(const QStringList& keys, bool own)
{
    EditedTheme& theme = side().theme;
    for (const QString& key : keys) {
        if (const std::optional<ColourRole> role = roleIn(key)) {
            if (own && !theme.ownColour(*role).isValid())
                theme.setColour(*role, theme.roleHsv(*role));
            else if (!own)
                theme.clearColour(*role);
        } else if (const auto [application, name] = applicationIn(key); !application.isEmpty()) {
            if (own)
                theme.setApplicationColour(application, name, theme.applicationHsv(application, name));
            else
                theme.setApplicationFollowed(application, name, theme.applicationFollowed(application, name));
        }
    }
    keep();
}

QStringList ThemeEditor::shownKeys() const
{
    QStringList keys;
    for (const QVariant& one : page().value(QStringLiteral("boxes")).toList()) {
        if (one.toMap().value(QStringLiteral("isBase")).toBool())
            continue;
        for (const QVariant& row : one.toMap().value(QStringLiteral("rows")).toList()) {
            for (const char* column : {"foreground", "background", "border"})
                keys.append(row.toMap().value(QLatin1String(column)).toStringList());
            for (const QVariant& patch : row.toMap().value(QStringLiteral("patches")).toList())
                keys.append(patch.toMap().value(QStringLiteral("key")).toString());
        }
    }
    return keys;
}

void ThemeEditor::tickAll(bool own)
{
    if (canTick())
        tick(shownKeys(), own);
}

void ThemeEditor::follow(const QStringList& keys, const QString& top)
{
    const std::optional<BaseColour> base = baseIn(top);
    if (!base || keys.isEmpty())
        return;
    if (const std::optional<ColourRole> first = roleIn(keys.constFirst())) {
        side().theme.setFollowed(*first, *base);
        if (const std::optional<ColourRole> last = roleIn(keys.constLast()); keys.size() > 1 && last)
            side().theme.setFollowed(*last, pairedBase(*base).value_or(*base));
    } else if (const auto [application, name] = applicationIn(keys.constFirst()); !application.isEmpty()) {
        side().theme.setApplicationFollowed(application, name, *base);
    }
    keep();
}

void ThemeEditor::undo()
{
    side().history.undo();
    emit changed();
}

void ThemeEditor::redo()
{
    side().history.redo();
    emit changed();
}

void ThemeEditor::resetToDefaults()
{
    side().theme = side().defaults;
    keep();
    side().history.setClean();
    emit changed();
}

bool ThemeEditor::isUnsaved(bool dark) const
{
    // Back at the state opened or saved, by Undo or Redo, counts as saved.
    return !m_sides[dark ? 0 : 1].history.isClean();
}

std::optional<EditedTheme> ThemeEditor::themeIn(const QString& path, ColourSpace space, QString* problem) const
{
    const std::optional<chrono_quick::ColourTable> inRgb = chrono_quick::loadUiTheme(path, problem);
    if (!inRgb)
        return {};
    std::optional<EditedTheme> theme(*inRgb);
    if (!readHsvTable(path, space, *theme, problem))
        return {};
    return theme;
}

void ThemeEditor::begin(const EditedTheme& theme, const QString& file, const QJsonObject& rows)
{
    // As it was opened: nothing to save, a fresh Undo, and Reset defaults comes back to it.
    Side& side = sideOf(theme.isDark());
    side.theme = theme;
    complete(side.theme);
    side.kept = side.theme;
    side.defaults = side.theme;
    side.file = file;
    side.rows = rows;
    side.history.clear();
    side.isSettled = true;
}

void ThemeEditor::start(const EditedTheme& theme, const QString& file)
{
    const QString open = openSection();
    leaveApplication(theme.isDark());
    begin(theme, file, applicationRowsIn(file));
    if (theme.isDark() != m_isDark) {
        showSide(theme.isDark(), open);
        return;
    }
    keepSection(open);
    emit pageChanged();
    tellChanged();
}

void ThemeEditor::leaveApplication(bool newIsDark)
{
    if (!editsApplication())
        return;
    m_applications.clear();
    begin(builtInTheme(!newIsDark), QString(), {});
    sideOf(!newIsDark).isSettled = false;
}

QString ThemeEditor::openLast()
{
    const QString path = m_last ? m_last->file(m_isDark) : QString();
    if (path.isEmpty())
        return QStringLiteral("none");
    // No question about its colour tables: the one of the color space in use, else the RGB table every file has.
    const ColourSpace space = m_space == ColourSpace::Hsv && spacesOf(path).hasHsvTable ? ColourSpace::Hsv : ColourSpace::Rgb;
    QString problem;
    const std::optional<EditedTheme> found = themeIn(path, space, &problem);
    if (!found)
        return problem;
    if (found->isDark() != m_isDark)
        return found->isDark() ? QStringLiteral("%1 is a dark UI theme now, not a light one.").arg(path)
                               : QStringLiteral("%1 is a light UI theme now, not a dark one.").arg(path);
    start(*found, path);
    return {};
}

int ThemeEditor::savedIn(const QString& path)
{
    const std::optional<ColourSpace> space = QFileInfo(path).isFile() ? spacesOf(path).savedIn : std::nullopt;
    return space ? static_cast<int>(*space) : -1;
}

QVariantMap ThemeEditor::about(const QString& path)
{
    QString problem;
    const std::optional<chrono_quick::ColourTable> theme = chrono_quick::loadUiTheme(path, &problem);
    return {{QStringLiteral("isTheme"), theme.has_value()}, {QStringLiteral("isDark"), theme && theme->isDark()}, {QStringLiteral("problem"), problem},
            {QStringLiteral("hasHsvTable"), spacesOf(path).hasHsvTable}, {QStringLiteral("savedIn"), savedIn(path)}};
}

QString ThemeEditor::open(const QString& path, int space)
{
    QString problem;
    const std::optional<EditedTheme> theme = themeIn(path, static_cast<ColourSpace>(space), &problem);
    if (!theme)
        return problem;
    const QString file = QFileInfo(path).absoluteFilePath();
    if (m_last)
        m_last->setFile(theme->isDark(), file);
    start(*theme, file);
    return {};
}

void ThemeEditor::openBuiltIn()
{
    // The file that was open stays the one remembered for the next start, until this theme is saved.
    start(builtInTheme(m_isDark), QString());
}

QString ThemeEditor::save(const QString& path, int space)
{
    QString problem;
    if (!chrono_quick::saveUiTheme(path, theme(), QStringLiteral("Chrono UI Theme Editor"), QCoreApplication::applicationVersion(), &problem,
                                   hsvParts(theme(), static_cast<ColourSpace>(space))))
        return problem;
    side().file = QFileInfo(path).absoluteFilePath();
    if (m_last)
        m_last->setFile(m_isDark, side().file);
    side().defaults = theme();
    side().history.setClean();
    emit changed();
    return {};
}

QString ThemeEditor::jsonPath(const QString& path)
{
    QString json = path;
    for (const QString& other : {QStringLiteral(".ini"), QStringLiteral(".xml")}) {
        if (json.endsWith(other, Qt::CaseInsensitive))
            json.chop(other.size());
    }
    return json.endsWith(QStringLiteral(".json"), Qt::CaseInsensitive) ? json : json + QStringLiteral(".json");
}

QString ThemeEditor::fileName(const QString& path)
{
    return QFileInfo(path).fileName();
}

bool ThemeEditor::exists(const QString& path)
{
    return QFileInfo::exists(path);
}

QString ThemeEditor::applicationProblem(const QString& folder)
{
    const QString darkFile = applicationThemeFile(folder, true);
    const QString lightFile = applicationThemeFile(folder, false);
    if (!QFileInfo(darkFile).isFile() || !QFileInfo(lightFile).isFile())
        return QStringLiteral("The theme files were not found in %1. This application may not have been converted yet.")
            .arg(QDir::toNativeSeparators(applicationThemeFolder(folder)));
    QString problem;
    if (loadApplicationTheme(darkFile, true, &problem))
        loadApplicationTheme(lightFile, false, &problem);
    return problem;
}

void ThemeEditor::openApplication(const QString& folder)
{
    QString problem;
    const std::optional<EditedTheme> dark = loadApplicationTheme(applicationThemeFile(folder, true), true, &problem);
    const std::optional<EditedTheme> light = loadApplicationTheme(applicationThemeFile(folder, false), false, &problem);
    if (!dark || !light)
        return;
    m_applications = applicationsIn(*dark) + applicationsIn(*light);
    m_applications.removeDuplicates();
    // Files that give no colour of its own: the section has the name of the folder, and no rows.
    if (m_applications.isEmpty())
        m_applications.append(QFileInfo(folder).fileName());
    begin(*dark, applicationThemeFile(folder, true), applicationRowsIn(applicationThemeFile(folder, true)));
    begin(*light, applicationThemeFile(folder, false), {});
    m_group = static_cast<int>(roleGroups().size()) + 1;
    emit pageChanged();
    tellChanged();
}

QString ThemeEditor::saveApplication(bool dark)
{
    QString problem;
    Side& side = sideOf(dark);
    if (!saveApplicationColours(side.file, side.theme, m_applications, &problem))
        return problem;
    side.defaults = side.theme;
    side.history.setClean();
    emit changed();
    return {};
}
