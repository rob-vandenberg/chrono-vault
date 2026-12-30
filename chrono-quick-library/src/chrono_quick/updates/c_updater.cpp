// SPDX-License-Identifier: AGPL-3.0-only
//
// CUpdater, the update of every Chrono program.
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


#include "chrono_quick/updates/c_updater.h"

#include <QCoreApplication>
#include <QDateTime>
#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMessage>
#include <QDBusObjectPath>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusReply>
#endif
#include <QDesktopServices>
#include <QDir>
#include <QFileInfo>
#include <QJsonDocument>
#include <QNetworkProxy>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QProcess>
#include <QStandardPaths>
#include <QUrl>
#include <QtConcurrent/QtConcurrentRun>

#include <utility>

// --- Version ------------------------------------------------------------
// c_updater.cpp 0.0.10

// --- Version history ----------------------------------------------------
// v0.0.10: A text of C++ shown in QML follows a change of language at once
// v0.0.2: Taken over from the library made with Qt Widgets


namespace chrono_quick {

namespace {

constexpr qint64 kLargestAnswerBytes = 4 * 1024 * 1024;
constexpr int kHourMilliseconds = 60 * 60 * 1000;
constexpr int kFirstCheckMilliseconds = 10 * 1000;
constexpr int kWaitMilliseconds = 30 * 1000;
constexpr uint kPackageKitSuccess = 1;

// Names a machine reads, so deliberately not translatable.
const QString kPackageKit = QStringLiteral("org.freedesktop.PackageKit");
const QString kHowOften = QStringLiteral("update/how_often_to_check");
const QString kLastAnswered = QStringLiteral("update/when_the_last_check_was_answered");
const QString kSkippedVersion = QStringLiteral("update/the_skipped_version");

QNetworkRequest githubRequest(const QUrl &address, const CUpdater::Program &program)
{
    QNetworkRequest request(address);
    // Nothing about the user: the program's name and version only.
    request.setHeader(QNetworkRequest::UserAgentHeader,
                      QStringLiteral("%1/%2").arg(QString(program.name).replace(QLatin1Char(' '), QLatin1Char('-')), program.version));
    request.setRawHeader("Accept", "application/vnd.github+json");
    request.setTransferTimeout(kWaitMilliseconds);
    return request;
}

} // namespace

using namespace CUpdateCheck;

CUpdater::CUpdater(const Program &program, QSettings &records, QObject *parent)
    : QObject(parent)
    , m_program(program)
    , m_records(records)
{
    connect(this, &CUpdater::stateChanged, this, &CUpdater::textsChanged);
    findTheInstallKind();
    connect(&m_fingerprinting, &QFutureWatcher<QString>::finished, this, &CUpdater::installTheCheckedFile);
    m_hourly.setInterval(kHourMilliseconds);
    // The requests to GitHub never go through a proxy (cpp-application-requirements.md, section 11.3 item 7).
    m_network.setProxy(QNetworkProxy::NoProxy);
    connect(&m_hourly, &QTimer::timeout, this, [this] { check(false); });
    // It lives as long as the program, so nothing deletes it at the end.
    connect(qApp, &QCoreApplication::aboutToQuit, this, &CUpdater::letGo);
}

CUpdater::~CUpdater()
{
    m_fingerprinting.waitForFinished();
    letGo();
}

void CUpdater::letGo()
{
    // Quit while a check or a download runs: the reply is let go without its
    // answer being read, so nothing is written or said during the teardown,
    // and a half-saved package is not left in Downloads.
    if (m_reply) {
        disconnect(m_reply, nullptr, this, nullptr);
        m_reply->abort();
    }
    if (m_partFile.isOpen()) {
        m_partFile.close();
        m_partFile.remove();
    }
}

QString CUpdater::newVersion() const
{
    return m_offer ? versionText(m_offer->release.version) : QString();
}

QString CUpdater::releasePage() const
{
    const QString page = m_offer ? m_offer->release.page : QString();
    return page.startsWith(QStringLiteral("https://github.com/%1/releases/").arg(m_program.repository)) ? page : QString();
}

CUpdater::HowOften CUpdater::howOften() const
{
    return CUpdateCheck::howOftenFromName(m_records.value(kHowOften).toString(), HowOften::Daily);
}

void CUpdater::setHowOften(HowOften how)
{
    m_records.setValue(kHowOften, CUpdateCheck::nameOf(how));
    m_records.sync();
}

bool CUpdater::hasCheckAnswer() const
{
    return m_state == State::Checking || m_state == State::Current || m_state == State::Unreachable
           || m_state == State::NotInstalled;
}

QString CUpdater::packageName() const
{
    return m_program.repository.section(QLatin1Char('/'), -1);
}

QString CUpdater::installFolder() const
{
    return QStringLiteral("/opt/") + packageName();
}

QString CUpdater::installedProgramFile() const
{
#ifndef Q_OS_WIN
    if (QDir::cleanPath(QCoreApplication::applicationDirPath()) == installFolder())
        return installFolder() + QLatin1Char('/') + packageName();
#endif
    return QCoreApplication::applicationFilePath();
}

void CUpdater::setInstallKindForTests(InstallKind kind)
{
    m_kind = kind;
    m_kindKnown = true;
    emit stateChanged();
}

QString CUpdater::downloadFolder() const
{
    return m_downloadedPath.isEmpty() ? QString()
                                      : QDir::toNativeSeparators(QFileInfo(m_downloadedPath).absolutePath());
}

void CUpdater::startAutomaticChecks()
{
    QTimer::singleShot(kFirstCheckMilliseconds, this, [this] { check(false); });
    m_hourly.start();
}

void CUpdater::checkNow()
{
    check(true);
}

CUpdater::Text CUpdater::availableText() const
{
    return [this] { return tr("Version %1 is available. You have version %2.").arg(newVersion(), m_program.version); };
}

CUpdater::Text CUpdater::downloadedText() const
{
    return [this] {
        return tr("Version %1 was downloaded and verified.")
            .arg(newVersion());
    };
}

void CUpdater::setState(State state, const Text &message, const Text &problem)
{
    m_state = state;
    m_message = message;
    m_problem = problem;
    emit stateChanged();
}

void CUpdater::check(bool byHand)
{
    if (m_state == State::Checking) {
        // An automatic check is under way: asked for by hand, its answer is
        // shown as a check by hand.
        if (byHand && !m_checkByHand) {
            m_checkByHand = true;
            setState(State::Checking, [] { return tr("Looking for a newer version…"); });
        }
        return;
    }
    if (m_state == State::Available || m_state == State::Downloading || m_state == State::Downloaded
        || m_state == State::Installing || m_state == State::Installed) {
        // An update found earlier waits: asked for by hand, it comes forward again. Installed and left with Later, any
        // later check, by hand or automatic, brings Restart back without downloading again (11.4 step 4 item 4).
        if (byHand) {
            emit offered(true);
        } else if (m_state == State::Installed && automaticCheckIsDue()) {
            // GitHub was not asked, so its answer's time stays as it was: the reminder keeps its own.
            m_lastReminder = QDateTime::currentDateTime();
            emit offered(false);
        }
        return;
    }
    if (!m_kindKnown) {
        // The system's package records have not answered yet: a check asked for by hand waits for them, and an
        // automatic one is tried again later.
        if (byHand) {
            m_checkWhenKnown = true;
            setState(State::Checking, [] { return tr("Looking for a newer version…"); });
        }
        return;
    }
    if (m_kind == InstallKind::None) {
        // Never updated this way, and it says so when asked.
        if (byHand) {
            setState(State::NotInstalled, [this] { return notInstalledText(); });
        }
        return;
    }
    if (!byHand && !automaticCheckIsDue())
        return;
    m_checkByHand = byHand;
    setState(State::Checking, byHand ? Text([] { return tr("Looking for a newer version…"); }) : Text());
    QNetworkReply *answer = m_network.get(githubRequest(
        QUrl(QStringLiteral("https://api.github.com/repos/%1/releases?per_page=30").arg(m_program.repository)), m_program));
    m_reply = answer;
    connect(answer, &QNetworkReply::finished, this, [this, answer] {
        answer->deleteLater();
        const bool asked = m_checkByHand;
        const QByteArray body = answer->read(kLargestAnswerBytes + 1);
        const int status = answer->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        // Not GitHub's list of releases (a network's sign-in page, for one)
        // counts as not reached.
        const bool list = QJsonDocument::fromJson(body).isArray();
        if (answer->error() != QNetworkReply::NoError || body.size() > kLargestAnswerBytes || !list) {
            // An automatic check says nothing and is tried again later.
            const Text why = [status] {
                return status >= 400 ? tr("GitHub did not answer the question (error %1). Try again later.").arg(status)
                       : status > 0  ? tr("GitHub could not be reached: the answer was not GitHub's. Try again later.")
                                     : tr("GitHub could not be reached. Is this computer connected to the internet?");
            };
            setState(asked ? State::Unreachable : State::Idle, asked ? why : Text());
            return;
        }
        answered(body, asked);
    });
}

bool CUpdater::automaticCheckIsDue() const
{
    const QDateTime answered = QDateTime::fromString(m_records.value(kLastAnswered).toString(), Qt::ISODate);
    const QDateTime last = m_lastReminder.isValid() && (!answered.isValid() || m_lastReminder > answered) ? m_lastReminder
                                                                                                         : answered;
    return CUpdateCheck::isDue(howOften(), last, QDateTime::currentDateTime());
}

void CUpdater::rememberTheCheck()
{
    // With the part of the world it was written in, so a clock that moves is still read the same way.
    const QDateTime now = QDateTime::currentDateTime();
    m_records.setValue(kLastAnswered, now.toOffsetFromUtc(now.offsetFromUtc()).toString(Qt::ISODate));
    m_records.sync();
}

void CUpdater::checkAutomaticallyForTests()
{
    check(false);
}

void CUpdater::answered(const QByteArray &body, bool byHand)
{
    rememberTheCheck();
    const Version running = parseVersion(m_program.version).value_or(Version{0, 0, 0});
    const Version skipped = parseVersion(m_records.value(kSkippedVersion).toString()).value_or(Version{});
    // A skipped version is only kept from the automatic check.
    m_offer = newestUpdate(parseReleases(body), m_kind, running, byHand ? Version{} : skipped);
    if (m_offer) {
        setState(State::Available, availableText());
        emit offered(byHand);
    } else {
        setState(byHand ? State::Current : State::Idle,
                 byHand ? Text([this] { return tr("You have the newest version, %1.").arg(m_program.version); }) : Text());
    }
}

void CUpdater::answerForTests(const QByteArray &releasesJson, bool byHand)
{
    answered(releasesJson, byHand);
}

void CUpdater::skipThisVersion()
{
    if (m_offer) {
        m_records.setValue(kSkippedVersion, newVersion());
        m_records.sync();
    }
    putAside();
}

void CUpdater::putAside()
{
    if (m_state == State::Installing || m_state == State::Installed)
        return;
    stopDownload();
    m_offer.reset();
    setState(State::Idle, {});
}

void CUpdater::download()
{
    if (!m_offer || (m_state != State::Available && m_state != State::Downloaded))
        return;
    QString folder = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
    if (folder.isEmpty())
        folder = QDir::homePath();
    QDir().mkpath(folder);
    m_downloadedPath = QDir(folder).filePath(m_offer->file.name);
    m_partFile.setFileName(m_downloadedPath + QStringLiteral(".part"));
    if (!m_partFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        const QString shown = QDir::toNativeSeparators(folder);
        setState(State::Available, m_message,
                 [shown] { return tr("The update could not be saved in %1. Choose Update to try again.").arg(shown); });
        return;
    }
    m_hasher.reset();
    m_brokenOff = false;
    m_isStopped = false;
    m_progress = 0;
    emit progressChanged();
    setState(State::Downloading, [this] { return tr("Downloading version %1").arg(newVersion()); });

    QNetworkReply *file = m_network.get(githubRequest(QUrl(m_offer->file.address), m_program));
    m_reply = file;
    connect(file, &QNetworkReply::readyRead, this, [this, file] {
        if (!m_offer)
            return; // put aside (Cancel) while the download ran
        const QByteArray chunk = file->readAll();
        if (m_partFile.pos() + chunk.size() > m_offer->file.size || m_partFile.write(chunk) != chunk.size()) {
            m_brokenOff = true; // larger than GitHub said, or the disk is full
            file->abort();
            return;
        }
        m_hasher.addData(chunk);
        m_progress = double(m_partFile.pos()) / double(m_offer->file.size);
        emit progressChanged();
    });
    connect(file, &QNetworkReply::finished, this, &CUpdater::finishDownload);
}

void CUpdater::stopDownload()
{
    if (m_reply && m_state == State::Downloading) {
        m_isStopped = true;
        m_reply->abort();
    }
}

void CUpdater::finishDownload()
{
    auto *file = qobject_cast<QNetworkReply *>(sender());
    if (file == nullptr)
        return;
    file->deleteLater();
    if (!m_offer) {
        m_partFile.close();
        QFile::remove(m_partFile.fileName());
        return; // put aside (Cancel) while the download ran
    }
    // A connection that stands still too long ends with the same error as Stop.
    const bool stopped = m_isStopped;
    // The last part is only on the disk after this.
    if (!m_partFile.flush())
        m_brokenOff = true;
    const bool complete = !m_brokenOff && file->error() == QNetworkReply::NoError && m_partFile.pos() == m_offer->file.size;
    m_partFile.close();
    const Text offered = availableText();
    if (!complete) {
        QFile::remove(m_partFile.fileName());
        // The offer stays: Download can be tried again.
        const Text problem = [stopped, brokenOff = m_brokenOff] {
            // A download stopped by the person is said in its own box.
            return stopped     ? QString()
                   : brokenOff ? tr("The download did not complete: the update could not be written, so check the free "
                                    "space in your Downloads folder. Nothing was installed. Choose Update to try again.")
                               : tr("The download did not complete. Nothing was installed. Choose Update to try again.");
        };
        setState(State::Available, offered, problem);
        return;
    }
    // A file that does not match is never kept or installed.
    if (QString::fromLatin1(m_hasher.result().toHex()) != m_offer->file.sha256) {
        QFile::remove(m_partFile.fileName());
        setState(State::Available, offered, [] {
            return tr("The downloaded file does not match GitHub's fingerprint, so it was not kept and nothing was "
                      "installed.");
        });
        return;
    }
    QFile::remove(m_downloadedPath);
    if (!QFile::rename(m_partFile.fileName(), m_downloadedPath)) {
        QFile::remove(m_partFile.fileName());
        setState(State::Available, offered,
                 [] { return tr("The update could not be saved. Nothing was installed. Choose Update to try again."); });
        return;
    }
    m_progress = 1;
    emit progressChanged();
    setState(State::Downloaded, downloadedText());
}

void CUpdater::downloadingForTests(double progress)
{
    setState(State::Downloading, [this] { return tr("Downloading version %1").arg(newVersion()); });
    m_progress = progress;
    emit progressChanged();
}

void CUpdater::downloadFailedForTests()
{
    setState(State::Available, availableText(),
             [] { return tr("The download did not complete. Nothing was installed. Choose Update to try again."); });
}

void CUpdater::downloadedForTests(const QString &path)
{
    m_downloadedPath = path;
    setState(State::Downloaded, m_offer ? downloadedText() : Text());
}

void CUpdater::install()
{
    if (m_state != State::Downloaded || !m_offer || m_fingerprinting.isRunning())
        return;
    // **Still exactly the file that was checked**, read away from the thread
    // that draws the window: a package is tens of megabytes.
    m_fingerprinting.setFuture(QtConcurrent::run(&CUpdater::fingerprintOf, m_downloadedPath));
}

void CUpdater::installTheCheckedFile()
{
    if (m_state != State::Downloaded || !m_offer)
        return;
    if (m_fingerprinting.result() != m_offer->file.sha256) {
        setState(State::Available, availableText(), [] {
            return tr("The update has changed since it was checked, so it was not installed. Choose Update to "
                      "download it again.");
        });
        return;
    }
#ifdef Q_OS_WIN
    // Windows: the setup starts through Windows itself, which asks
    // for an administrator where needed; then the program closes, and the
    // setup starts the new version. A setup that does not start leaves the
    // program running, with the checked file kept.
    if (!QDesktopServices::openUrl(QUrl::fromLocalFile(m_downloadedPath))) {
        setState(State::Downloaded, m_message, [] {
            return tr("The setup could not be started. It is still in its folder; choose Install to try again.");
        });
        return;
    }
    // **The step stays Downloaded**: its box can be closed, so the program can. When the person keeps the program open,
    // with Cancel on a question about unsaved work, Install is there to be chosen again.
    emit quitRequested();
#elif defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
    QDBusInterface service(kPackageKit, QStringLiteral("/org/freedesktop/PackageKit"), kPackageKit,
                           QDBusConnection::systemBus());
    const QDBusReply<QDBusObjectPath> transaction = service.call(QStringLiteral("CreateTransaction"));
    if (!transaction.isValid()) {
        // The checked file stays: Install can be tried again without a new
        // download.
        setState(State::Downloaded, m_message, [error = transaction.error().message()] {
            return tr("This system's software installer could not be reached: %1. Choose Install to try again.")
                .arg(error);
        });
        return;
    }
    const QString path = transaction.value().path();
    watchPackageKit(path);
    QDBusInterface work(kPackageKit, path, kPackageKit + QStringLiteral(".Transaction"), QDBusConnection::systemBus());
    work.call(QStringLiteral("SetHints"), QStringList{QStringLiteral("interactive=true")});
    m_packageKitDetails.clear();
    m_transaction = path;
    forgetTheInstaller();
    setState(State::Installing, [this] { return tr("Installing version %1.").arg(newVersion()); });
    // The installer reports the outcome with its Finished signal; a request
    // it refuses outright is answered with an error instead, which ends it
    // too.
    auto *call = new QDBusPendingCallWatcher(
        work.asyncCall(QStringLiteral("InstallFiles"), quint64(0), QStringList{m_downloadedPath}), this);
    connect(call, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *answer) {
        answer->deleteLater();
        const QDBusPendingReply<> reply = *answer;
        if (reply.isError())
            installed(false, reply.error().message());
    });
#endif
}

#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
void CUpdater::watchPackageKit(const QString &transactionPath)
{
    const QString interface = kPackageKit + QStringLiteral(".Transaction");
    QDBusConnection::systemBus().connect(kPackageKit, transactionPath, interface, QStringLiteral("Finished"), this,
                                         SLOT(packageKitFinished(uint,uint)));
    QDBusConnection::systemBus().connect(kPackageKit, transactionPath, interface, QStringLiteral("ErrorCode"), this,
                                         SLOT(packageKitError(uint,QString)));
    QDBusConnection::systemBus().connect(kPackageKit, transactionPath, QStringLiteral("org.freedesktop.DBus.Properties"),
                                         QStringLiteral("PropertiesChanged"), this, SLOT(packageKitChanged(QString,QVariantMap)));
}
#endif

void CUpdater::packageKitError(uint code, const QString &details)
{
    Q_UNUSED(code);
    m_packageKitDetails = details;
}

void CUpdater::packageKitChanged(const QString &interface, const QVariantMap &changed)
{
    // From the moment it writes the package it can't be stopped without leaving it half installed, and it says so here.
    if (const auto allows = changed.constFind(QStringLiteral("AllowCancel"));
        m_state == State::Installing && interface == kPackageKit + QStringLiteral(".Transaction") && allows != changed.cend())
        setInstallerAllowsCancel(allows->toBool());
}

void CUpdater::packageKitFinished(uint exit, uint runtime)
{
    Q_UNUSED(runtime);
    installed(exit == kPackageKitSuccess, m_packageKitDetails);
}

void CUpdater::installAnsweredForTests(bool succeeded, const QString &details)
{
    m_state = State::Installing;
    installed(succeeded, details);
}

void CUpdater::installed(bool succeeded, const QString &details)
{
    if (m_state != State::Installing)
        return;
    if (!succeeded) {
        // A cancelled password prompt is a normal event: the checked file
        // stays, and Install can be tried again.
        // Cancel was clicked: its own box says so.
        if (m_installCancelled) {
            m_installCancelled = false;
            setState(State::Downloaded, downloadedText());
            return;
        }
        setState(State::Downloaded, downloadedText(), [details] {
            return details.isEmpty() ? tr("The update was not installed. Choose Install to try again.")
                                     : tr("The update was not installed: %1. Choose Install to try again.").arg(details);
        });
        return;
    }
    setState(State::Installed,
             [this] { return tr("Version %1 has been installed.\nRestart to use the new version.").arg(newVersion()); });
}

void CUpdater::forgetTheInstaller()
{
    m_installerAllowsCancel = true;
    m_cancelWasRefused = false;
    m_installCancelled = false;
}

void CUpdater::setInstallerAllowsCancel(bool isAllowed)
{
    m_installerAllowsCancel = isAllowed;
    emit canCancelInstallChanged();
}

void CUpdater::setCancelRefused()
{
    m_cancelWasRefused = true;
    emit canCancelInstallChanged();
}

bool CUpdater::cancelInstall()
{
    const auto refused = [this] {
        setCancelRefused();
        return false;
    };
#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
    if (m_state != State::Installing || m_transaction.isEmpty())
        return refused();
    // **Gone too far to be cancelled**: the system's installer refuses, and
    // Cancel can't be clicked again.
    QDBusInterface work(kPackageKit, m_transaction, kPackageKit + QStringLiteral(".Transaction"),
                        QDBusConnection::systemBus());
    const QDBusMessage answer = work.call(QStringLiteral("Cancel"));
    if (answer.type() == QDBusMessage::ErrorMessage)
        return refused();
    m_installCancelled = true;
    return true;
#else
    return refused();
#endif
}

void CUpdater::installingForTests()
{
    forgetTheInstaller();
    m_transaction.clear();
    setState(State::Installing, [this] { return tr("Installing version %1.").arg(newVersion()); });
}

void CUpdater::installerAllowsCancelForTests(bool isAllowed)
{
    setInstallerAllowsCancel(isAllowed);
}

void CUpdater::installCancelledForTests()
{
    m_state = State::Installing;
    m_installCancelled = true;
    installed(false, QString());
}

void CUpdater::restart()
{
    if (m_state != State::Installed)
        return;
    // The program stops its busy work and asks for the one restart (CProgramRestart).
    emit restartRequested();
}

CUpdater::InstallKind CUpdater::installKindFrom(const QString &folder, bool debRecordExists, bool rpmRecordExists) const
{
    // Only the packaged program, never a build in a project folder.
    if (QDir::cleanPath(folder) != installFolder())
        return InstallKind::None;
    if (debRecordExists)
        return InstallKind::Deb;
    return rpmRecordExists ? InstallKind::Rpm : InstallKind::None;
}

QString CUpdater::notInstalledText() const
{
    return tr("This copy was not installed from a package, so it cannot update itself. It is version %1.")
        .arg(m_program.version);
}

void CUpdater::findTheInstallKind()
{
    const QString folder = QCoreApplication::applicationDirPath();
#ifdef Q_OS_WIN
    // Installed by the setup when its uninstaller stands beside the program.
    m_kind = QFileInfo::exists(folder + QStringLiteral("/unins000.exe")) ? InstallKind::Setup : InstallKind::None;
#elif defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
    m_kind = installKindFrom(folder, QFileInfo::exists(QStringLiteral("/var/lib/dpkg/info/%1.list").arg(packageName())), false);
    if (m_kind != InstallKind::None || QDir::cleanPath(folder) != installFolder())
        return;
    // **Asked of the system's package records without waiting for the
    // answer**: the window comes up meanwhile, and the answer is
    // there long before the first check, ten seconds after the start.
    // The answer is told when it comes, so an About box already open shows
    // it.
    m_kindKnown = false;
    auto *query = new QProcess(this);
    connect(query, &QProcess::finished, this, [this, query, folder](int exitCode, QProcess::ExitStatus status) {
        query->deleteLater();
        if (m_kind == InstallKind::None)
            m_kind = installKindFrom(folder, false, status == QProcess::NormalExit && exitCode == 0);
        knowTheInstallKind();
    });
    connect(query, &QProcess::errorOccurred, this, [this, query](QProcess::ProcessError error) {
        if (error != QProcess::FailedToStart)
            return;
        query->deleteLater();
        knowTheInstallKind();
    });
    query->start(QStringLiteral("rpm"), {QStringLiteral("-q"), QStringLiteral("--quiet"), packageName()});
#endif
}

void CUpdater::installKindAnsweredForTests(InstallKind kind)
{
    m_kind = kind;
    knowTheInstallKind();
}

void CUpdater::knowTheInstallKind()
{
    m_kindKnown = true;
    if (std::exchange(m_checkWhenKnown, false)) {
        m_state = State::Idle;
        check(true);
        return;
    }
    emit stateChanged();
}

QString CUpdater::fingerprintOf(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return QString();
    QCryptographicHash hash(QCryptographicHash::Sha256);
    if (!hash.addData(&file))
        return QString();
    return QString::fromLatin1(hash.result().toHex());
}

} // namespace chrono_quick
