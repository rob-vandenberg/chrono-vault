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

#include "system_tray.h"

#include "vault_controller.h"

#include <QAction>
#include <QIcon>
#include <QWindow>
#include <private/qguiapplication_p.h>
#include <qpa/qplatformmenu.h>
#include <qpa/qplatformsystemtrayicon.h>
#include <qpa/qplatformtheme.h>
#if defined(Q_OS_LINUX)
#include <private/qgenericunixtheme_p.h>
#endif

// --- Version ------------------------------------------------------------
// system_tray.cpp 2.0.154

// --- Version history ----------------------------------------------------
// v2.0.154: Its menu follows a change of language (D-091)
// v2.0.151: The icon and its menu straight from Qt's platform part, without Qt Widgets
// v0.8.124: The icon only while Keep Chrono Vault running in the system tray is on (D-019)
// v0.6.106: Lock while the key store is open (D-075)
// v0.6.96: One tray icon, the owner's, on every tray (D-064)
// v0.5.85: The vault as its icon, for a dark or a light tray (D-064)
// v0.0.4: Initial release

namespace chrono_vault {

namespace {

QPlatformSystemTrayIcon* newTrayIcon()
{
#if defined(Q_OS_LINUX)
    // Qt's own, on every desktop: the one KDE's plugin gives makes its menu with Qt Widgets, and ends a program without them.
    static const QGenericUnixTheme system;
    return system.createPlatformSystemTrayIcon();
#else
    QPlatformTheme* system = QGuiApplicationPrivate::platformTheme();
    return system ? system->createPlatformSystemTrayIcon() : nullptr;
#endif
}

} // namespace

SystemTray::SystemTray(VaultController* vaultController, QWindow* mainWindow, QObject* parent)
    : QObject(parent), controller(vaultController), window(mainWindow)
{
    show = new QAction(tr("Show Chrono Vault"), this);
    lock = new QAction(tr("Lock"), this);
    leave = new QAction(tr("Quit"), this);
    connect(show, &QAction::triggered, this, &SystemTray::showWindow);
    connect(lock, &QAction::triggered, this, &SystemTray::lockVault);
    connect(leave, &QAction::triggered, this, &SystemTray::quit);
    if (controller) {
        connect(controller, &VaultController::stateChanged, this, &SystemTray::updateLockAction);
        connect(controller, &VaultController::keptChanged, this, &SystemTray::updateLockAction);
        connect(controller, &VaultController::languageChanged, this, [this]() {
            show->setText(tr("Show Chrono Vault"));
            lock->setText(tr("Lock"));
            leave->setText(tr("Quit"));
        });
    }
    updateLockAction();
    if (!isAvailable()) {
        return;
    }
    icon.reset(newTrayIcon());
    makeMenu();
    connect(icon.get(), &QPlatformSystemTrayIcon::activated, this, [this](QPlatformSystemTrayIcon::ActivationReason reason) {
        if (reason == QPlatformSystemTrayIcon::Trigger || reason == QPlatformSystemTrayIcon::DoubleClick) {
            showWindow();
        }
    });
    // Only while "Keep Chrono Vault running in the system tray" is on (the
    // owner, D-019), following it at once.
    if (controller) {
        connect(controller, &VaultController::keepInTrayChanged, this, &SystemTray::followSetting);
    }
    followSetting();
}

SystemTray::~SystemTray()
{
    if (shown) {
        icon->cleanup();
    }
}

void SystemTray::makeMenu()
{
    menu.reset(icon->createMenu());
    if (!menu) {
        menu.reset(QGuiApplicationPrivate::platformTheme()->createPlatformMenu());
    }
    if (!menu) {
        return;
    }
    const auto add = [this](QAction* action) {
        QPlatformMenuItem* entry = menu->createMenuItem();
        if (!entry) {
            entry = QGuiApplicationPrivate::platformTheme()->createPlatformMenuItem();
        }
        if (!entry) {
            return;
        }
        entries.emplace_back(entry);
        entry->setVisible(true);
        entry->setIsSeparator(action == nullptr);
        if (action) {
            const auto follow = [this, action, entry]() {
                entry->setText(action->text());
                entry->setEnabled(action->isEnabled());
                menu->syncMenuItem(entry);
            };
            entry->setText(action->text());
            entry->setEnabled(action->isEnabled());
            connect(entry, &QPlatformMenuItem::activated, action, &QAction::trigger);
            connect(action, &QAction::changed, entry, follow);
        }
        menu->insertMenuItem(entry, nullptr);
    };
    add(show);
    add(lock);
    add(nullptr);
    add(leave);
}

void SystemTray::followSetting()
{
    const bool wanted = !controller || controller->keepInTray();
    if (wanted == shown) {
        return;
    }
    shown = wanted;
    if (!wanted) {
        icon->cleanup();
        return;
    }
    icon->init();
    icon->updateIcon(QIcon(iconFile()));
    icon->updateToolTip(tr("Chrono Vault %1").arg(controller ? controller->version() : QString()));
    icon->updateMenu(menu.get());
}

bool SystemTray::iconShown() const
{
    return shown;
}

bool SystemTray::isAvailable()
{
    const std::unique_ptr<QPlatformSystemTrayIcon> one(newTrayIcon());
    return one && one->isSystemTrayAvailable();
}

void SystemTray::showWindow()
{
    if (!window) {
        return;
    }
    window->setWindowStates(window->windowStates() & ~Qt::WindowMinimized);
    QMetaObject::invokeMethod(window, "showAgain");
}

void SystemTray::lockVault()
{
    if (controller) {
        controller->lock();
    }
}

void SystemTray::quit()
{
    if (window) {
        // The window asks about unsaved work first, as for every quit (D-016).
        QMetaObject::invokeMethod(window, "requestQuit");
    }
}

void SystemTray::updateLockAction()
{
    lock->setEnabled(controller && (controller->state() == VaultController::State::Unlocked || controller->keyStoreOpen()));
}

} // namespace chrono_vault
