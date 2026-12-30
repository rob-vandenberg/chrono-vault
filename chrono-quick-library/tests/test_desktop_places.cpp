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

#include "chrono_quick/files/desktop_places.h"

#include <QtCore/QDir>
#include <QtCore/QTemporaryDir>
#include <QtTest/QTest>

// --- Version ------------------------------------------------------------
// test_desktop_places.cpp 0.0.4

// --- Version history ----------------------------------------------------
// v0.0.4: Initial release

using namespace chrono_quick;

// The places of the desktop's file manager, as its own file has them.
class TestDesktopPlaces : public QObject
{
    Q_OBJECT

private slots:
    void theirNamesAndOrderWithoutTheHiddenAndTheRemoteOnes();
    void aDamagedFileGivesWhatWasReadBefore();
    void noFileGivesNone();
};

namespace {

QString written(const QTemporaryDir& folder, const QByteArray& text)
{
    const QString path = folder.filePath(QStringLiteral("places.xbel"));
    QFile file(path);
    if (file.open(QIODevice::WriteOnly))
        file.write(text);
    return path;
}

} // namespace

void TestDesktopPlaces::theirNamesAndOrderWithoutTheHiddenAndTheRemoteOnes()
{
    QTemporaryDir folder;
    const QList<DesktopPlace> places = desktopPlacesIn(written(folder, "<xbel>"
        "<bookmark href=\"file:///srv/music\"><title>My music</title><info><metadata><x>1</x></metadata></info></bookmark>"
        "<bookmark href=\"file:///srv/secret\"><title>Hidden</title><info><metadata><IsHidden>true</IsHidden></metadata></info></bookmark>"
        "<bookmark href=\"trash:/\"><title>Trash</title></bookmark>"
        "<bookmark href=\"file:///srv/music/\"><title>Twice</title></bookmark>"
        "<bookmark href=\"file:///srv/a%20b\"/></xbel>"));
    QCOMPARE(places.size(), 2);
    QCOMPARE(places[0].name, QStringLiteral("My music"));
    QCOMPARE(places[0].path, QStringLiteral("/srv/music"));
    QCOMPARE(places[1].name, QStringLiteral("a b"));
}

void TestDesktopPlaces::aDamagedFileGivesWhatWasReadBefore()
{
    QTemporaryDir folder;
    const QList<DesktopPlace> places = desktopPlacesIn(written(folder, "<xbel><bookmark href=\"file:///srv/music\"><title>Music</title></bookmark><bookmark href="));
    QCOMPARE(places.size(), 1);
}

void TestDesktopPlaces::noFileGivesNone()
{
    QVERIFY(desktopPlacesIn(QStringLiteral("/no/such/file")).isEmpty());
}

QTEST_GUILESS_MAIN(TestDesktopPlaces)
#include "test_desktop_places.moc"
