// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono C++ library: the tests of the update check.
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

#include "chrono_quick/updates/c_update_check.h"
#include "chrono_quick/updates/c_updater.h"

#include <QCoreApplication>
#include <QFile>
#include <QSettings>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>

// --- Version ------------------------------------------------------------
// test_update_check.cpp 0.0.4

// --- Version history ----------------------------------------------------
// v0.0.4: A download that breaks off
// v0.0.2: Taken over from the library made with Qt Widgets
#include <QTimeZone>



using namespace chrono_quick::CUpdateCheck;
using namespace chrono_quick;

namespace {

CUpdater::Program theProgram()
{
    return {QStringLiteral("Chrono Example"), QStringLiteral("rob-vandenberg/chrono-example"), QStringLiteral("1.0.0")};
}

const QString kSomeFingerprint = QStringLiteral("0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef");

QByteArray asset(const QString &name, const QString &digest = QStringLiteral("sha256:") + kSomeFingerprint)
{
    return QStringLiteral("{\"name\":\"%1\",\"browser_download_url\":\"https://github.com/x/%1\",\"digest\":\"%2\","
                          "\"size\":1000}")
        .arg(name, digest)
        .toUtf8();
}

QByteArray release(const QString &tag, const QList<QByteArray> &assets)
{
    QByteArray files;
    for (const QByteArray &one : assets)
        files += (files.isEmpty() ? "" : ",") + one;
    return QStringLiteral("{\"tag_name\":\"%1\",\"html_url\":"
                          "\"https://github.com/rob-vandenberg/chrono-example/releases/tag/%1\",\"assets\":[")
               .arg(tag)
               .toUtf8()
           + files + "]}";
}

// GitHub's list with one release above every version this program will have
// for a long time, carrying both Linux packages.
QByteArray aNewerRelease(const QString &page = QStringLiteral(
                             "https://github.com/rob-vandenberg/chrono-example/releases/tag/99.0.0"))
{
    return "[" + QStringLiteral("{\"tag_name\":\"99.0.0\",\"html_url\":\"%1\",\"assets\":[").arg(page).toUtf8()
           + asset(QStringLiteral("chrono-example-99.0.0-amd64.deb")) + ","
           + asset(QStringLiteral("chrono-example-99.0.0-x86_64.rpm")) + "]}]";
}

} // namespace

class TestUpdateCheck : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void init();
    void cleanup();

    void how_often_is_written_and_read_back();
    void versions_are_three_numbers_compared_number_by_number();
    void the_newest_release_with_this_installs_package_is_offered();
    void the_windows_setup_is_found_and_other_names_are_not();
    void a_file_without_a_proper_fingerprint_is_left_out();
    void a_file_whose_name_is_a_path_is_left_out();
    void an_automatic_check_is_due_as_the_setting_says();
    void a_skipped_version_is_offered_only_to_a_check_by_hand();
    void a_release_page_outside_our_own_releases_is_never_offered();
    void a_copy_not_installed_by_an_installer_says_so_and_asks_nothing();
    void the_install_is_known_from_the_package_folder_only();
    void a_changed_file_is_never_installed();
    void a_refused_install_keeps_the_file_and_restart_closes_the_program();
    void a_cancelled_install_offers_the_install_again_without_a_problem();
    void a_download_that_breaks_off_can_be_tried_again();
    void no_text_names_the_program();
    void a_check_by_hand_waits_for_the_package_records();

private:
    QTemporaryDir m_folder;
};

void TestUpdateCheck::initTestCase()
{
    // The version the program has, as `main` sets it from the one place it
    // is written.
    QCoreApplication::setApplicationVersion(QStringLiteral("1.0.0"));
}

void TestUpdateCheck::init()
{
    // A settings file of its own, never the person's.
    QVERIFY(m_folder.isValid());
}

void TestUpdateCheck::cleanup()
{
    QFile::remove(m_folder.filePath(QStringLiteral("settings.ini")));
}

void TestUpdateCheck::how_often_is_written_and_read_back()
{
    for (const HowOften how : {HowOften::Daily, HowOften::Weekly, HowOften::Monthly,
                                      HowOften::Quarterly, HowOften::Never}) {
        QCOMPARE(howOftenFromName(nameOf(how)), how);
    }
    // Anything else falls back to what the caller says (13.8).
    QCOMPARE(howOftenFromName(QStringLiteral("when it rains")), HowOften::Daily);
    QCOMPARE(howOftenFromName(QString(), HowOften::Never), HowOften::Never);
}

void TestUpdateCheck::versions_are_three_numbers_compared_number_by_number()
{
    QCOMPARE(parseVersion(QStringLiteral("v0.0.10")), Version({0, 0, 10}));
    QVERIFY(*parseVersion(QStringLiteral("1.10.0")) > *parseVersion(QStringLiteral("1.9.0")));
    QVERIFY(*parseVersion(QStringLiteral("2.0.187")) > *parseVersion(QStringLiteral("1.3.186")));
    QVERIFY(!parseVersion(QStringLiteral("1.0")));
    QVERIFY(!parseVersion(QStringLiteral("1.0.x")));
    QVERIFY(!parseVersion(QStringLiteral("1.2.3.4")));
    QVERIFY(!parseVersion(QStringLiteral("1.2.-3")));
    QVERIFY(!parseVersion(QStringLiteral("1.2.3 ; rm -rf")));
    QCOMPARE(versionText({0, 1, 2}), QStringLiteral("0.1.2"));
}

void TestUpdateCheck::the_newest_release_with_this_installs_package_is_offered()
{
    const QByteArray json = "[" + release(QStringLiteral("1.2.71"), {asset(QStringLiteral("chrono-example-1.2.71-x86_64.rpm"))})
                            + "," + release(QStringLiteral("1.2.70"), {asset(QStringLiteral("chrono-example-1.2.70-amd64.deb")),
                                                                       asset(QStringLiteral("chrono-example-1.2.70-x86_64.rpm"))})
                            + "," + release(QStringLiteral("1.2.68"), {asset(QStringLiteral("chrono-example-1.2.68-amd64.deb"))})
                            + "]";
    const QList<Release> releases = parseReleases(json);
    QCOMPARE(releases.size(), 3);
    const Version running{1, 2, 69};
    const auto deb = newestUpdate(releases, InstallKind::Deb, running, {});
    QVERIFY(deb);
    QCOMPARE(deb->release.version, Version({1, 2, 70}));
    QCOMPARE(deb->file.name, QStringLiteral("chrono-example-1.2.70-amd64.deb"));
    QCOMPARE(deb->file.sha256, kSomeFingerprint);
    const auto rpm = newestUpdate(releases, InstallKind::Rpm, running, {});
    QVERIFY(rpm);
    QCOMPARE(rpm->release.version, Version({1, 2, 71}));
    // A skipped version is passed over; nothing newer, nothing offered; a
    // copy not from a package, never.
    QVERIFY(!newestUpdate(releases, InstallKind::Deb, running, {1, 2, 70}));
    // Skipping 1.2.71 never brings back the older 1.2.70.
    QVERIFY(!newestUpdate(releases, InstallKind::Deb, running, {1, 2, 71}));
    QVERIFY(!newestUpdate(releases, InstallKind::Rpm, {1, 2, 71}, {}));
    QVERIFY(!newestUpdate(releases, InstallKind::None, running, {}));
}

void TestUpdateCheck::the_windows_setup_is_found_and_other_names_are_not()
{
    const QByteArray json = "[" + release(QStringLiteral("1.2.72"), {asset(QStringLiteral("chrono-example_1.2.72_amd64.deb")),
                                                                     asset(QStringLiteral("chrono-example-1.2.72-x86_64.deb")),
                                                                     asset(QStringLiteral("chrono-example_1.2.72_x86_64.rpm")),
                                                                     asset(QStringLiteral("chrono-example_1.2.72_setup.exe"))})
                            + "," + release(QStringLiteral("1.2.71"), {asset(QStringLiteral("chrono-example-1.2.71-amd64.deb")),
                                                                       asset(QStringLiteral("chrono-example-1.2.71-x86_64.rpm")),
                                                                       asset(QStringLiteral("chrono-example-1.2.71-x64-setup.exe"))})
                            + "]";
    const QList<Release> releases = parseReleases(json);
    const Version running{1, 2, 68};
    // 1.2.72 carries only names that are not the packages' own: none of them
    // is taken, so 1.2.71 is offered (16.8.4.1).
    const auto setup = newestUpdate(releases, InstallKind::Setup, running, {});
    QVERIFY(setup);
    QCOMPARE(setup->file.name, QStringLiteral("chrono-example-1.2.71-x64-setup.exe"));
    QCOMPARE(newestUpdate(releases, InstallKind::Deb, running, {})->file.name,
             QStringLiteral("chrono-example-1.2.71-amd64.deb"));
    QCOMPARE(newestUpdate(releases, InstallKind::Rpm, running, {})->file.name,
             QStringLiteral("chrono-example-1.2.71-x86_64.rpm"));
}

void TestUpdateCheck::a_file_without_a_proper_fingerprint_is_left_out()
{
    // The answer is a stranger's writing (14.10, 16.8.4.3).
    const QByteArray json = "[" + release(QStringLiteral("1.2.70"),
                                          {asset(QStringLiteral("chrono-example-1.2.70-amd64.deb"), QString()),
                                           asset(QStringLiteral("chrono-example-1.2.70-x86_64.rpm"),
                                                 QStringLiteral("sha256:XYZ"))})
                            + "]";
    const QList<Release> releases = parseReleases(json);
    QCOMPARE(releases.size(), 1);
    QVERIFY(releases.first().files.isEmpty());
    QVERIFY(parseReleases("not json").isEmpty());
    QVERIFY(parseReleases(R"({"tag_name":"99.0.0"})").isEmpty());
    QVERIFY(parseReleases(R"([{"tag_name":"latest"},{"tag_name":"99.0.0","draft":true}])").isEmpty());
}

void TestUpdateCheck::a_file_whose_name_is_a_path_is_left_out()
{
    // The name becomes a file in Downloads, so it is never a path (14.10).
    const QByteArray json = "[" + release(QStringLiteral("1.2.70"),
                                          {asset(QStringLiteral("../chrono-example-1.2.70-amd64.deb")),
                                           asset(QStringLiteral("sub/chrono-example-1.2.70-amd64.deb")),
                                           asset(QStringLiteral("sub\\\\chrono-example-1.2.70-amd64.deb")),
                                           asset(QStringLiteral(".chrono-example-1.2.70-amd64.deb")),
                                           asset(QStringLiteral("chrono-example-1.2.70-x86_64.rpm"))})
                            + "]";
    const QList<Release> releases = parseReleases(json);
    QCOMPARE(releases.size(), 1);
    QCOMPARE(releases.first().files.size(), 1);
    QCOMPARE(releases.first().files.first().name, QStringLiteral("chrono-example-1.2.70-x86_64.rpm"));
}

void TestUpdateCheck::an_automatic_check_is_due_as_the_setting_says()
{
    const QDateTime now(QDate(2026, 11, 30), QTime(12, 0), QTimeZone::UTC);
    QVERIFY(isDue(HowOften::Daily, QDateTime(), now));
    QVERIFY(!isDue(HowOften::Never, QDateTime(), now));
    QVERIFY(!isDue(HowOften::Never, now.addDays(-1000), now));
    QVERIFY(!isDue(HowOften::Daily, now.addSecs(-3600), now));
    QVERIFY(isDue(HowOften::Daily, now.addDays(-1), now));
    QVERIFY(!isDue(HowOften::Weekly, now.addDays(-6), now));
    QVERIFY(isDue(HowOften::Weekly, now.addDays(-7), now));
    QVERIFY(!isDue(HowOften::Monthly, now.addDays(-20), now));
    QVERIFY(isDue(HowOften::Monthly, now.addMonths(-1), now));
    // Quarterly: three calendar months (cpp-application-requirements.md 11.1).
    QVERIFY(!isDue(HowOften::Quarterly, now.addMonths(-2), now));
    QVERIFY(isDue(HowOften::Quarterly, now.addMonths(-3), now));
    // Answered "in the future": the clock was turned back, so it checks.
    QVERIFY(isDue(HowOften::Monthly, now.addDays(5), now));
}

void TestUpdateCheck::a_skipped_version_is_offered_only_to_a_check_by_hand()
{
    QSettings settings(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    CUpdater updater(theProgram(), settings);
    updater.setInstallKindForTests(InstallKind::Deb);
    QSignalSpy offered(&updater, &CUpdater::offered);

    updater.answerForTests(aNewerRelease(), false);
    QCOMPARE(updater.state(), CUpdater::State::Available);
    QCOMPARE(updater.newVersion(), QStringLiteral("99.0.0"));
    QVERIFY(updater.message().contains(QStringLiteral("99.0.0")));
    QVERIFY(updater.message().contains(QStringLiteral("1.0.0")));
    QCOMPARE(offered.count(), 1);
    QCOMPARE(offered.first().first().toBool(), false);
    // An answered check is remembered, so the next one is counted from it.
    QVERIFY(settings.contains(QStringLiteral("update/when_the_last_check_was_answered")));

    // Skip this update: kept in the settings, and the automatic check never
    // offers it again (16.8.5.1)...
    updater.skipThisVersion();
    QCOMPARE(settings.value(QStringLiteral("update/the_skipped_version")).toString(), QStringLiteral("99.0.0"));
    QCOMPARE(updater.state(), CUpdater::State::Idle);
    updater.answerForTests(aNewerRelease(), false);
    QCOMPARE(updater.state(), CUpdater::State::Idle);
    QCOMPARE(offered.count(), 1);

    // ...while a check by hand does.
    updater.answerForTests(aNewerRelease(), true);
    QCOMPARE(updater.state(), CUpdater::State::Available);
    QCOMPARE(offered.count(), 2);
    QCOMPARE(offered.last().first().toBool(), true);

    // Cancel puts it aside until the next check.
    updater.putAside();
    QCOMPARE(updater.state(), CUpdater::State::Idle);
    QVERIFY(updater.newVersion().isEmpty());

    // Nothing newer, asked by hand: it says so.
    updater.answerForTests("[]", true);
    QCOMPARE(updater.state(), CUpdater::State::Current);
    QVERIFY(updater.message().contains(QStringLiteral("1.0.0")));
}

void TestUpdateCheck::a_release_page_outside_our_own_releases_is_never_offered()
{
    QSettings settings(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    CUpdater updater(theProgram(), settings);
    updater.setInstallKindForTests(InstallKind::Rpm);
    updater.answerForTests(aNewerRelease(), true);
    QCOMPARE(updater.releasePage(), QStringLiteral("https://github.com/rob-vandenberg/chrono-example/releases/tag/99.0.0"));

    updater.putAside();
    updater.answerForTests(aNewerRelease(QStringLiteral("https://example.invalid/releases/tag/99.0.0")), true);
    QCOMPARE(updater.state(), CUpdater::State::Available);
    QVERIFY(updater.releasePage().isEmpty());
}

void TestUpdateCheck::a_copy_not_installed_by_an_installer_says_so_and_asks_nothing()
{
    // A copy run from a build folder is never updated this way, and says so
    // when asked (16.8.4.2). It asks GitHub nothing at all: the state goes
    // straight to its answer, with no check in between.
    QSettings settings(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    settings.setValue(QStringLiteral("update/how_often_to_check"), QStringLiteral("daily"));
    CUpdater updater(theProgram(), settings);
    QSignalSpy changed(&updater, &CUpdater::stateChanged);
    updater.checkNow();
    QCOMPARE(updater.state(), CUpdater::State::NotInstalled);
    QCOMPARE(changed.count(), 1);
    QVERIFY(updater.message().contains(QStringLiteral("not installed from a package")));
    QVERIFY(!settings.contains(QStringLiteral("update/when_the_last_check_was_answered")));
}

void TestUpdateCheck::the_install_is_known_from_the_package_folder_only()
{
    // The folder is the repository's own name under /opt.
    QSettings settings(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    const CUpdater updater(theProgram(), settings);
    const QString packaged = QStringLiteral("/opt/chrono-example");
    QCOMPARE(updater.installKindFrom(packaged, true, false), InstallKind::Deb);
    QCOMPARE(updater.installKindFrom(packaged, false, true), InstallKind::Rpm);
    QCOMPARE(updater.installKindFrom(packaged, false, false), InstallKind::None);
    QCOMPARE(updater.installKindFrom(QStringLiteral("/home/someone/build"), true, false), InstallKind::None);
    QCOMPARE(packageEnding(InstallKind::Deb), QStringLiteral("-amd64.deb"));
    QCOMPARE(packageEnding(InstallKind::Rpm), QStringLiteral("-x86_64.rpm"));
    QCOMPARE(packageEnding(InstallKind::Setup), QStringLiteral("-x64-setup.exe"));
    QVERIFY(packageEnding(InstallKind::None).isEmpty());
}

void TestUpdateCheck::a_changed_file_is_never_installed()
{
    // A file that is no longer the one checked is never installed (16.8.6.1).
    QSettings settings(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    CUpdater updater(theProgram(), settings);
    updater.setInstallKindForTests(InstallKind::Deb);
    updater.answerForTests(aNewerRelease(), true);
    const QString path = m_folder.filePath(QStringLiteral("chrono-example-99.0.0-amd64.deb"));
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("other");
    file.close();
    QVERIFY(CUpdater::fingerprintOf(path) != kSomeFingerprint);
    updater.downloadedForTests(path);
    updater.install();
    QTRY_COMPARE(updater.state(), CUpdater::State::Available);
    QVERIFY(updater.problem().contains(QStringLiteral("not installed")));
    QVERIFY(QFile::remove(path));
}

void TestUpdateCheck::a_refused_install_keeps_the_file_and_restart_closes_the_program()
{
    QSettings settings(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    CUpdater updater(theProgram(), settings);
    updater.setInstallKindForTests(InstallKind::Rpm);
    updater.answerForTests(aNewerRelease(), true);

    // A refused password is a normal event: the checked file stays, and
    // Install can be tried again.
    updater.installAnsweredForTests(false, QStringLiteral("Not authorized"));
    QCOMPARE(updater.state(), CUpdater::State::Downloaded);
    QVERIFY(updater.problem().contains(QStringLiteral("Not authorized")));

    // Installed: nothing closes until Restart (16.8.7.1, 16.8.7.2).
    QSignalSpy restart(&updater, &CUpdater::restartRequested);
    updater.installAnsweredForTests(true, QString());
    QCOMPARE(updater.state(), CUpdater::State::Installed);
    QCOMPARE(updater.message(), QStringLiteral("Version 99.0.0 has been installed.\nRestart to use the new version."));
    QCOMPARE(restart.count(), 0);
    updater.putAside(); // Close: the update stays installed
    QCOMPARE(updater.state(), CUpdater::State::Installed);

    // A check by hand brings the window back with Restart.
    QSignalSpy offered(&updater, &CUpdater::offered);
    updater.checkNow();
    QCOMPARE(offered.count(), 1);

    // Restart goes through the one restart (cpp-application-requirements.md 11.5).
    updater.restart();
    QCOMPARE(restart.count(), 1);
}

void TestUpdateCheck::a_download_that_breaks_off_can_be_tried_again()
{
    QSettings settings(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    CUpdater updater(theProgram(), settings);
    updater.setInstallKindForTests(InstallKind::Deb);
    updater.answerForTests(aNewerRelease(), true);
    updater.downloadingForTests(0.4);
    QCOMPARE(updater.state(), CUpdater::State::Downloading);
    updater.downloadFailedForTests();
    QCOMPARE(updater.state(), CUpdater::State::Available);
    QVERIFY(!updater.problem().isEmpty());
    QCOMPARE(updater.newVersion(), QStringLiteral("99.0.0"));
}

void TestUpdateCheck::a_cancelled_install_offers_the_install_again_without_a_problem()
{
    // Cancel while it installs: its own box says so, so the update box has
    // nothing more to say (cpp-application-requirements.md 11.4 step 3).
    QSettings settings(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    CUpdater updater(theProgram(), settings);
    updater.setInstallKindForTests(InstallKind::Deb);
    updater.answerForTests(aNewerRelease(), true);
    updater.installCancelledForTests();
    QCOMPARE(updater.state(), CUpdater::State::Downloaded);
    QCOMPARE(updater.message(), QStringLiteral("Version 99.0.0 was downloaded and verified."));
    QVERIFY(updater.problem().isEmpty());
}

void TestUpdateCheck::no_text_names_the_program()
{
    // The texts of 11.7 never name the program.
    QSettings settings(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    CUpdater updater(theProgram(), settings);
    updater.setInstallKindForTests(InstallKind::Deb);
    updater.answerForTests(aNewerRelease(), true);
    QCOMPARE(updater.message(), QStringLiteral("Version 99.0.0 is available. You have version %1.")
                                    .arg(QStringLiteral("1.0.0")));
    QVERIFY(!updater.notInstalledText().contains(QStringLiteral("Chrono")));
    updater.installAnsweredForTests(false, QString());
    QCOMPARE(updater.problem(), QStringLiteral("The update was not installed. Choose Install to try again."));
}

void TestUpdateCheck::a_check_by_hand_waits_for_the_package_records()
{
    // Asked for before the system's package records answered: it never says "not installed", it waits for them.
    QSettings settings(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
    CUpdater updater(theProgram(), settings);
    updater.installKindAskedForTests();
    updater.checkNow();
    QCOMPARE(updater.state(), CUpdater::State::Checking);
    QCOMPARE(updater.message(), QStringLiteral("Looking for a newer version…"));
    // They say it is no package: now it says so.
    updater.installKindAnsweredForTests(InstallKind::None);
    QCOMPARE(updater.state(), CUpdater::State::NotInstalled);
    QCOMPARE(updater.message(), updater.notInstalledText());
}

QTEST_MAIN(TestUpdateCheck)

#include "test_update_check.moc"
