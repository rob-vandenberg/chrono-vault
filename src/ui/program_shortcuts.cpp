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
// program_shortcuts.cpp 2.0.154

// --- Version history ----------------------------------------------------
// v2.0.154: The commands come into the catalogs (D-091)
// v2.0.151: Initial release: the commands and their first keys, from the vault controller, for the library's Keyboard Shortcuts

namespace chrono_vault {

namespace {

// Asked with tr() itself: only that is found when the texts are gathered for the translations.
struct Words
{
    Q_DECLARE_TR_FUNCTIONS(ProgramShortcuts)
};

// In the order of the menus, with the words of the menus.
QList<chrono_quick::CShortcutProgram::Action> commands()
{
    return {
        {QStringLiteral("newVault"), Words::tr("File"), Words::tr("New vault")},
        {QStringLiteral("openVault"), Words::tr("File"), Words::tr("Open vault")},
        {QStringLiteral("lock"), Words::tr("File"), Words::tr("Lock vault")},
        {QStringLiteral("changeMasterPassword"), Words::tr("File"), Words::tr("Change Master Password")},
        {QStringLiteral("import"), Words::tr("File"), Words::tr("Import")},
        {QStringLiteral("export"), Words::tr("File"), Words::tr("Export")},
        {QStringLiteral("quit"), Words::tr("File"), Words::tr("Quit")},
        {QStringLiteral("showItemCounts"), Words::tr("View"), Words::tr("Show Item Counts")},
        {QStringLiteral("hideSidebar"), Words::tr("View"), Words::tr("Hide Sidebar")},
        {QStringLiteral("sidebar"), Words::tr("View"), Words::tr("Collapse or expand the sidebar")},
        {QStringLiteral("hideSensitive"), Words::tr("View"), Words::tr("Hide Sensitive")},
        {QStringLiteral("showCategories"), Words::tr("View"), Words::tr("Categories")},
        {QStringLiteral("showTags"), Words::tr("View"), Words::tr("Tags")},
        {QStringLiteral("showAudit"), Words::tr("View"), Words::tr("Audit")},
        {QStringLiteral("showOthers"), Words::tr("View"), Words::tr("Others")},
        {QStringLiteral("archive"), Words::tr("Item"), Words::tr("Archive")},
        {QStringLiteral("moveToTrash"), Words::tr("Item"), Words::tr("Move to Trash")},
        {QStringLiteral("deletePermanently"), Words::tr("Item"), Words::tr("Delete Permanently…")},
        {QStringLiteral("copyUsername"), Words::tr("Item"), Words::tr("Copy Username")},
        {QStringLiteral("copyEmail"), Words::tr("Item"), Words::tr("Copy E-mail")},
        {QStringLiteral("copyPassword"), Words::tr("Item"), Words::tr("Copy Password")},
        {QStringLiteral("showPasswords"), Words::tr("Item"), Words::tr("Show Passwords")},
        {QStringLiteral("copyUrl"), Words::tr("Item"), Words::tr("Copy URL")},
        {QStringLiteral("copyOtp"), Words::tr("Item"), Words::tr("Copy OTP")},
        {QStringLiteral("launchUrl"), Words::tr("Item"), Words::tr("Launch URL")},
        {QStringLiteral("syncNow"), Words::tr("Tools"), Words::tr("Sync Now")},
        {QStringLiteral("clearClipboard"), Words::tr("Tools"), Words::tr("Clear Clipboard")},
        {QStringLiteral("generatePassword"), Words::tr("Tools"), Words::tr("Generate Password")},
        {QStringLiteral("preferences"), Words::tr("Tools"), Words::tr("Options")},
        {QStringLiteral("checkUpdates"), Words::tr("Help"), Words::tr("Check for updates")},
        {QStringLiteral("supportWebsite"), Words::tr("Help"), Words::tr("Support website")},
        {QStringLiteral("shortcuts"), Words::tr("Help"), Words::tr("Keyboard shortcuts…")},
        {QStringLiteral("about"), Words::tr("Help"), Words::tr("About")},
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
