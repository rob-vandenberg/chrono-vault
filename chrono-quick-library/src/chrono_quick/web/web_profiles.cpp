// SPDX-License-Identifier: AGPL-3.0-only
//
// WebProfiles, the browsers that the method Browser can be.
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

#include "chrono_quick/web/web_profiles.h"

#include <algorithm>

// --- Version ------------------------------------------------------------
// web_profiles.cpp 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick::WebProfiles {

const QList<WebProfile> &all()
{
    // curl-impersonate 2.5.0
    static const QList<WebProfile> profiles{
        {QStringLiteral("chrome154"), QStringLiteral("Chrome"), QStringLiteral("154"), QStringLiteral("macOS")},
        {QStringLiteral("chrome152"), QStringLiteral("Chrome"), QStringLiteral("152"), QStringLiteral("Windows")},
        {QStringLiteral("chrome152_macos"), QStringLiteral("Chrome"), QStringLiteral("152"), QStringLiteral("macOS")},
        {QStringLiteral("chrome151"), QStringLiteral("Chrome"), QStringLiteral("151"), QStringLiteral("Windows")},
        {QStringLiteral("chrome151_macos"), QStringLiteral("Chrome"), QStringLiteral("151"), QStringLiteral("macOS")},
        {QStringLiteral("chrome150"), QStringLiteral("Chrome"), QStringLiteral("150"), QStringLiteral("macOS")},
        {QStringLiteral("chrome146"), QStringLiteral("Chrome"), QStringLiteral("146"), QStringLiteral("macOS")},
        {QStringLiteral("chrome145"), QStringLiteral("Chrome"), QStringLiteral("145"), QStringLiteral("macOS")},
        {QStringLiteral("chrome142"), QStringLiteral("Chrome"), QStringLiteral("142"), QStringLiteral("macOS")},
        {QStringLiteral("chrome136"), QStringLiteral("Chrome"), QStringLiteral("136"), QStringLiteral("macOS")},
        {QStringLiteral("chrome133a"), QStringLiteral("Chrome"), QStringLiteral("133"), QStringLiteral("macOS")},
        {QStringLiteral("chrome131"), QStringLiteral("Chrome"), QStringLiteral("131"), QStringLiteral("macOS")},
        {QStringLiteral("chrome131_android"), QStringLiteral("Chrome"), QStringLiteral("131"), QStringLiteral("Android")},
        {QStringLiteral("chrome124"), QStringLiteral("Chrome"), QStringLiteral("124"), QStringLiteral("macOS")},
        {QStringLiteral("chrome123"), QStringLiteral("Chrome"), QStringLiteral("123"), QStringLiteral("macOS")},
        {QStringLiteral("chrome120"), QStringLiteral("Chrome"), QStringLiteral("120"), QStringLiteral("macOS")},
        {QStringLiteral("chrome119"), QStringLiteral("Chrome"), QStringLiteral("119"), QStringLiteral("macOS")},
        {QStringLiteral("chrome116"), QStringLiteral("Chrome"), QStringLiteral("116"), QStringLiteral("Windows")},
        {QStringLiteral("chrome110"), QStringLiteral("Chrome"), QStringLiteral("110"), QStringLiteral("Windows")},
        {QStringLiteral("chrome107"), QStringLiteral("Chrome"), QStringLiteral("107"), QStringLiteral("Windows")},
        {QStringLiteral("chrome104"), QStringLiteral("Chrome"), QStringLiteral("104"), QStringLiteral("Windows")},
        {QStringLiteral("chrome101"), QStringLiteral("Chrome"), QStringLiteral("101"), QStringLiteral("Windows")},
        {QStringLiteral("chrome100"), QStringLiteral("Chrome"), QStringLiteral("100"), QStringLiteral("Windows")},
        {QStringLiteral("chrome99"), QStringLiteral("Chrome"), QStringLiteral("99"), QStringLiteral("Windows")},
        {QStringLiteral("chrome99_android"), QStringLiteral("Chrome"), QStringLiteral("99"), QStringLiteral("Android")},
        {QStringLiteral("edge101"), QStringLiteral("Edge"), QStringLiteral("101"), QStringLiteral("Windows")},
        {QStringLiteral("edge99"), QStringLiteral("Edge"), QStringLiteral("99"), QStringLiteral("Windows")},
        {QStringLiteral("firefox160"), QStringLiteral("Firefox"), QStringLiteral("160"), QStringLiteral("Windows")},
        {QStringLiteral("firefox155"), QStringLiteral("Firefox"), QStringLiteral("155"), QStringLiteral("Windows")},
        {QStringLiteral("firefox154"), QStringLiteral("Firefox"), QStringLiteral("154"), QStringLiteral("Windows")},
        {QStringLiteral("firefox153"), QStringLiteral("Firefox"), QStringLiteral("153"), QStringLiteral("Windows")},
        {QStringLiteral("firefox147"), QStringLiteral("Firefox"), QStringLiteral("147"), QStringLiteral("macOS")},
        {QStringLiteral("firefox144"), QStringLiteral("Firefox"), QStringLiteral("144"), QStringLiteral("macOS")},
        {QStringLiteral("firefox135"), QStringLiteral("Firefox"), QStringLiteral("135"), QStringLiteral("macOS")},
        {QStringLiteral("firefox133"), QStringLiteral("Firefox"), QStringLiteral("133"), QStringLiteral("macOS")},
        {QStringLiteral("safari270"), QStringLiteral("Safari"), QStringLiteral("27.0"), QStringLiteral("macOS")},
        {QStringLiteral("safari270_ios"), QStringLiteral("Safari"), QStringLiteral("27.0"), QStringLiteral("iOS")},
        {QStringLiteral("safari2601"), QStringLiteral("Safari"), QStringLiteral("26.0.1"), QStringLiteral("macOS")},
        {QStringLiteral("safari260"), QStringLiteral("Safari"), QStringLiteral("26.0"), QStringLiteral("macOS")},
        {QStringLiteral("safari260_ios"), QStringLiteral("Safari"), QStringLiteral("26.0"), QStringLiteral("iOS")},
        {QStringLiteral("safari184"), QStringLiteral("Safari"), QStringLiteral("18.4"), QStringLiteral("macOS")},
        {QStringLiteral("safari184_ios"), QStringLiteral("Safari"), QStringLiteral("18.4"), QStringLiteral("iOS")},
        {QStringLiteral("safari180"), QStringLiteral("Safari"), QStringLiteral("18.0"), QStringLiteral("macOS")},
        {QStringLiteral("safari180_ios"), QStringLiteral("Safari"), QStringLiteral("18.0"), QStringLiteral("iOS")},
        {QStringLiteral("safari172_ios"), QStringLiteral("Safari"), QStringLiteral("17.2"), QStringLiteral("iOS")},
        {QStringLiteral("safari170"), QStringLiteral("Safari"), QStringLiteral("17.0"), QStringLiteral("macOS")},
        {QStringLiteral("safari155"), QStringLiteral("Safari"), QStringLiteral("15.5"), QStringLiteral("macOS")},
        {QStringLiteral("safari153"), QStringLiteral("Safari"), QStringLiteral("15.3"), QStringLiteral("macOS")},
        {QStringLiteral("tor145"), QStringLiteral("Tor Browser"), QStringLiteral("14.5"), QStringLiteral("macOS")},
        {QStringLiteral("okhttp4_android"), QStringLiteral("OkHttp"), QStringLiteral("4"), QStringLiteral("Android")},
    };
    return profiles;
}

QString first()
{
    const auto found = std::find_if(all().cbegin(), all().cend(), [](const WebProfile &each) {
        return each.browser == QLatin1String("Chrome") && each.system == QLatin1String("Windows");
    });
    return found == all().cend() ? QString() : found->name;
}

} // namespace chrono_quick::WebProfiles
