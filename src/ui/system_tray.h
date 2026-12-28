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

#pragma once

#include <QObject>
#include <QPointer>

#include <memory>
#include <vector>

class QAction;
class QPlatformMenu;
class QPlatformMenuItem;
class QPlatformSystemTrayIcon;
class QWindow;

// --- Version ------------------------------------------------------------
// system_tray.h 2.0.151

// --- Version history ----------------------------------------------------
// v2.0.151: The icon and its menu straight from Qt's platform part, without Qt Widgets
// v0.8.124: The icon only while Keep Chrono Vault running in the system tray is on (D-019)
// v0.6.96: One tray icon, the owner's, on every tray (D-064)
// v0.5.85: The vault as its icon, for a dark or a light tray (D-064)
// v0.0.4: Initial release

namespace chrono_vault {

class VaultController;

// Chrono Vault in the system tray (D-019): its icon, a click that shows the
// window, and a menu with Show, Lock and Quit.
class SystemTray : public QObject
{
    Q_OBJECT

public:
    SystemTray(VaultController* controller, QWindow* window, QObject* parent = nullptr);
    ~SystemTray() override;

    [[nodiscard]] static bool isAvailable();

    // What the menu's entries do; tests call them directly.
    void showWindow();
    void lockVault();
    void quit();

    [[nodiscard]] static QString iconFile() { return QStringLiteral(":/icons/chrono-vault-tray.svg"); }
    [[nodiscard]] QAction* lockAction() const { return lock; }
    [[nodiscard]] bool iconShown() const;

private:
    void updateLockAction();
    void makeMenu();
    void followSetting();

    QPointer<VaultController> controller;
    QPointer<QWindow> window;
    // In this order: the icon goes first, then its menu, then the entries.
    std::vector<std::unique_ptr<QPlatformMenuItem>> entries;
    std::unique_ptr<QPlatformMenu> menu;
    std::unique_ptr<QPlatformSystemTrayIcon> icon;
    bool shown = false;
    QAction* show = nullptr;
    QAction* lock = nullptr;
    QAction* leave = nullptr;
};

} // namespace chrono_vault
