// SPDX-License-Identifier: AGPL-3.0-only
//
// WebQtEngine, the method QtNetwork: Qt's own network in a thread of its own.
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

#include "chrono_quick/web/web_receiver.h"

#include <QObject>
#include <QThread>

// --- Version ------------------------------------------------------------
// web_qt_engine.h 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

class WebQtEngine final : public WebEngine
{
public:
    explicit WebQtEngine(const WebListener &listener);
    ~WebQtEngine() override;

    void start(quint64 number, const WebRequest &request) override;
    void stop(quint64 number) override;
    void forgetCookies() override;

private:
    class Worker;

    QThread m_thread;
    Worker *m_worker;  // lives in the thread, and goes with it
};

} // namespace chrono_quick
