// SPDX-License-Identifier: AGPL-3.0-only
//
// Chrono Vault, a password manager.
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

#include "program_shortcuts.h"

#include <QCoreApplication>

// --- Version ------------------------------------------------------------
// program_shortcuts.cpp 2.0.151

// --- Version history ----------------------------------------------------
// v2.0.151: Initial release: the commands and their first keys, from the vault controller, for the library's Keyboard Shortcuts

namespace chrono_vault {

namespace {

QString tr(const char* text)
{
    return QCoreApplication::translate("ProgramShortcuts", text);
}

// In the order of the menus, with the words of the menus.
QList<chrono_quick::CShortcutProgram::Action> commands()
{
    return {
        {QStringLiteral("newVault"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "File")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "New vault"))},
        {QStringLiteral("openVault"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "File")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Open vault"))},
        {QStringLiteral("lock"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "File")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Lock vault"))},
        {QStringLiteral("changeMasterPassword"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "File")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Change Master Password"))},
        {QStringLiteral("import"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "File")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Import"))},
        {QStringLiteral("export"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "File")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Export"))},
        {QStringLiteral("quit"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "File")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Quit"))},
        {QStringLiteral("showItemCounts"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "View")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Show Item Counts"))},
        {QStringLiteral("hideSidebar"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "View")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Hide Sidebar"))},
        {QStringLiteral("sidebar"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "View")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Collapse or expand the sidebar"))},
        {QStringLiteral("hideSensitive"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "View")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Hide Sensitive"))},
        {QStringLiteral("showCategories"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "View")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Categories"))},
        {QStringLiteral("showTags"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "View")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Tags"))},
        {QStringLiteral("showAudit"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "View")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Audit"))},
        {QStringLiteral("showOthers"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "View")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Others"))},
        {QStringLiteral("archive"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Item")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Archive"))},
        {QStringLiteral("moveToTrash"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Item")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Move to Trash"))},
        {QStringLiteral("deletePermanently"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Item")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Delete Permanently…"))},
        {QStringLiteral("copyUsername"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Item")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Copy Username"))},
        {QStringLiteral("copyEmail"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Item")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Copy E-mail"))},
        {QStringLiteral("copyPassword"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Item")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Copy Password"))},
        {QStringLiteral("showPasswords"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Item")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Show Passwords"))},
        {QStringLiteral("copyUrl"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Item")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Copy URL"))},
        {QStringLiteral("copyOtp"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Item")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Copy OTP"))},
        {QStringLiteral("launchUrl"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Item")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Launch URL"))},
        {QStringLiteral("syncNow"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Tools")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Sync Now"))},
        {QStringLiteral("clearClipboard"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Tools")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Clear Clipboard"))},
        {QStringLiteral("generatePassword"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Tools")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Generate Password"))},
        {QStringLiteral("preferences"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Tools")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Options"))},
        {QStringLiteral("checkUpdates"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Help")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Check for updates"))},
        {QStringLiteral("supportWebsite"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Help")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Support website"))},
        {QStringLiteral("shortcuts"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Help")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Keyboard shortcuts…"))},
        {QStringLiteral("about"), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "Help")), tr(QT_TRANSLATE_NOOP("ProgramShortcuts", "About"))},
    };
}

// The keys Chrono Vault starts with: the reference program's (D-039),
// Ctrl+B for the sidebar and Shift+Ctrl+B to clear the clipboard (D-045).
QHash<QString, QStringList> firstKeys()
{
    return {
        {QStringLiteral("quit"), {QStringLiteral("Ctrl+Q")}},
        {QStringLiteral("archive"), {QStringLiteral("Shift+Backspace")}},
        {QStringLiteral("moveToTrash"), {QStringLiteral("Backspace"), QStringLiteral("Del")}},
        {QStringLiteral("deletePermanently"), {QStringLiteral("Shift+Del")}},
        {QStringLiteral("copyUsername"), {QStringLiteral("Shift+Ctrl+U")}},
        {QStringLiteral("copyEmail"), {QStringLiteral("Shift+Ctrl+E")}},
        {QStringLiteral("copyPassword"), {QStringLiteral("Shift+Ctrl+P")}},
        {QStringLiteral("showPasswords"), {QStringLiteral("Shift+Ctrl+H")}},
        {QStringLiteral("copyUrl"), {QStringLiteral("Shift+Ctrl+R")}},
        {QStringLiteral("copyOtp"), {QStringLiteral("Shift+Ctrl+T")}},
        {QStringLiteral("launchUrl"), {QStringLiteral("Shift+Ctrl+L")}},
        {QStringLiteral("lock"), {QStringLiteral("Ctrl+L")}},
        {QStringLiteral("syncNow"), {QStringLiteral("Ctrl+J")}},
        {QStringLiteral("clearClipboard"), {QStringLiteral("Shift+Ctrl+B")}},
        {QStringLiteral("generatePassword"), {QStringLiteral("Ctrl+G")}},
        {QStringLiteral("about"), {QStringLiteral("F1")}},
        {QStringLiteral("sidebar"), {QStringLiteral("Ctrl+B")}},
    };
}

} // namespace

ProgramShortcuts::ProgramShortcuts(QSettings* settings) : CCommandKeys(commands, firstKeys(), settings)
{
    // Read again: only now isReserved() is the one below.
    if (settings != nullptr) {
        load(*settings);
    }
}

bool ProgramShortcuts::isReserved(const QString& /*id*/, const QKeySequence& key) const
{
    return !key.isEmpty() && key[0].key() == Qt::Key_Escape;
}

} // namespace chrono_vault
