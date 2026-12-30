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

#pragma once

#include "chrono_quick/updates/c_update_check.h"

#include <QCryptographicHash>
#include <QFile>
#include <QFutureWatcher>
#include <QNetworkAccessManager>
#include <QObject>
#include <QPointer>
#include <QSettings>
#include <QTimer>
#include <QtQml/qqmlregistration.h>

#include <functional>
#include <optional>

class QNetworkReply;

// --- Version ------------------------------------------------------------
// c_updater.h 0.0.10

// --- Version history ----------------------------------------------------
// v0.0.10: textsChanged()
// v0.0.2: Taken over from the library made with Qt Widgets


namespace chrono_quick {

// **The update** (cpp-application-requirements.md, section 11): it knows how this copy was installed, looks on GitHub for
// a newer release carrying that package (by itself as Preferences > General says, or when asked), downloads it into the
// Downloads folder, checks it against GitHub's SHA-256 fingerprint, installs it through the system's software
// installer, and asks for the restart. Nothing of it waits on the thread that draws the windows.
class CUpdater : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("The program's updater is CProgram.updater")

    Q_PROPERTY(State state READ state NOTIFY stateChanged)
    Q_PROPERTY(bool canUpdate READ canUpdateItself NOTIFY stateChanged)
    Q_PROPERTY(bool isChecking READ isChecking NOTIFY stateChanged)
    // The answer of a check that stands beside Check Now or Check for Update.
    Q_PROPERTY(QString answer READ answer NOTIFY textsChanged)
    Q_PROPERTY(QString notInstalledWords READ notInstalledText NOTIFY textsChanged)
    Q_PROPERTY(QString newVersion READ newVersion NOTIFY stateChanged)
    Q_PROPERTY(QString message READ message NOTIFY textsChanged)
    Q_PROPERTY(QString problem READ problem NOTIFY textsChanged)
    Q_PROPERTY(QString releasePage READ releasePage NOTIFY stateChanged)
    Q_PROPERTY(QString downloadFolder READ downloadFolder CONSTANT)
    Q_PROPERTY(double progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(bool canCancelInstall READ canCancelInstall NOTIFY canCancelInstallChanged)

public:
    using HowOften = CUpdateCheck::HowOften;
    using InstallKind = CUpdateCheck::InstallKind;

    // What a program hands in. The package's name is the repository's own name ("owner/chrono-example" gives
    // chrono-example), installed in /opt/<package>/<package>.
    struct Program {
        QString name;        // the display name, as in "Chrono Example"
        QString repository;  // on GitHub, as in "owner/name"
        QString version;     // without "v" in front
    };

    enum class State { Idle, Checking, Current, Unreachable, NotInstalled, Available, Downloading, Downloaded, Installing, Installed };
    Q_ENUM(State)

    // `records` keeps how often it looks, when GitHub last answered and the skipped version, under "update/". It
    // must outlive the updater.
    CUpdater(const Program &program, QSettings &records, QObject *parent = nullptr);
    ~CUpdater() override;

    const Program &program() const { return m_program; }
    State state() const { return m_state; }
    bool isChecking() const { return m_state == State::Checking; }
    QString answer() const { return hasCheckAnswer() ? message() : QString(); }

    // Preferences > General > Check for updates; Daily when nothing was chosen.
    HowOften howOften() const;
    void setHowOften(HowOften how);

    // What the state says to the user; empty for an automatic check that found nothing. Both in the language in use
    // when they are read, also after a change of language.
    QString message() const { return m_message ? m_message() : QString(); }
    // What went wrong with the last download or install; empty otherwise.
    QString problem() const { return m_problem ? m_problem() : QString(); }
    // Whether message() is an answer of a check that stands beside Check Now or Check for Update: checking, up to
    // date, GitHub not reached, not installed from a package. A found update is offered in its own window instead.
    bool hasCheckAnswer() const;
    QString newVersion() const;
    // The new version's release notes on GitHub; empty unless it is a page of this program's own releases.
    QString releasePage() const;
    // 0 to 1 while downloading.
    double progress() const { return m_progress; }
    // The folder the update is saved in, as the system writes it.
    QString downloadFolder() const;
    // The program file the restart starts: the installed one, whose running copy the install replaced.
    QString installedProgramFile() const;

    // The automatic checks: one shortly after the start when one is due, then a look every hour.
    Q_INVOKABLE void startAutomaticChecks();
    // Looks on GitHub now (Check Now, Check for Update), whatever the setting.
    Q_INVOKABLE void checkNow();
    // The offered version is not offered again by the automatic check.
    Q_INVOKABLE void skipThisVersion();
    // Cancel: the offer is put aside until the next check, a download under way stops.
    Q_INVOKABLE void putAside();
    Q_INVOKABLE void download();
    Q_INVOKABLE void stopDownload();
    // Installs the downloaded update through the system's software installer, which asks for the password.
    Q_INVOKABLE void install();
    // Cancel while the system installs: false when it has gone too far, and from then on it can't be cancelled.
    Q_INVOKABLE bool cancelInstall();
    // Whether the system's installer lets this install be cancelled now; yes until it says otherwise.
    bool canCancelInstall() const { return m_installerAllowsCancel && !m_cancelWasRefused; }
    // After the install: asks the program for the restart (restartRequested).
    Q_INVOKABLE void restart();

    // Whether this copy was installed from a package, and so can update itself; and what is said when it was not.
    // While the system's package records have not answered yet, the copy counts as installed.
    bool canUpdateItself() const { return !m_kindKnown || m_kind != InstallKind::None; }
    QString notInstalledText() const;
    // How this copy was installed, from the folder it runs from and what the system's package records say.
    InstallKind installKindFrom(const QString &programFolder, bool debRecordExists, bool rpmRecordExists) const;
    // The SHA-256 fingerprint of a file, in lower-case hexadecimal; empty when it cannot be read.
    static QString fingerprintOf(const QString &path);

    // Tests only: GitHub's answer instead of a request; how this copy counts as installed; the offered update counts
    // as downloaded to this file; the system's installer answers an install that is running. No test ever reaches
    // the network or installs anything.
    void answerForTests(const QByteArray &releasesJson, bool byHand);
    void setInstallKindForTests(InstallKind kind);
    // The package records are asked, and answer with `kind`.
    void installKindAskedForTests() { m_kindKnown = false; }
    void installKindAnsweredForTests(InstallKind kind);
    void downloadingForTests(double progress);
    void downloadFailedForTests();
    void downloadedForTests(const QString &path);
    void installAnsweredForTests(bool succeeded, const QString &details);
    void installCancelledForTests();
    // The system's installer runs, and says whether it can be cancelled.
    void installingForTests();
    void installerAllowsCancelForTests(bool isAllowed);
    // The hourly automatic check comes.
    void checkAutomaticallyForTests();
signals:
    void stateChanged();
    // What it says is another text: of another state, or in another language.
    void textsChanged();
    void progressChanged();
    void canCancelInstallChanged();
    // A newer version was found: by an automatic check, or by hand.
    void offered(bool byHand);
    // The Windows setup has started: the program should close.
    void quitRequested();
    // Restart was clicked after the install. The program stops its busy work, calls
    // CProgramRestart::ask({}, installedProgramFile()) and ends; its main() calls CProgramRestart::run().
    void restartRequested();

private:
    // A text made again in the language in use each time it is read; empty when there is none.
    using Text = std::function<QString()>;

    void setState(State state, const Text &message, const Text &problem = {});
    Text availableText() const;
    Text downloadedText() const;
    void check(bool byHand);
    // How often to check allows an automatic check now.
    bool automaticCheckIsDue() const;
    // The time GitHub answered, so the next automatic check waits as long as How often says.
    void rememberTheCheck();
    void answered(const QByteArray &body, bool byHand);
    void finishDownload();
    void findTheInstallKind();
    // The package records have answered; a check asked for meanwhile runs now.
    void knowTheInstallKind();
    void installTheCheckedFile();
    // An install begins: nothing is known of it yet.
    void forgetTheInstaller();
    void setCancelRefused();
    void setInstallerAllowsCancel(bool isAllowed);
    void installed(bool succeeded, const QString &details);
    QString packageName() const;
    QString installFolder() const;
#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
    void watchPackageKit(const QString &transactionPath);
#endif

private slots:
    void packageKitFinished(uint exit, uint runtime);
    void packageKitError(uint code, const QString &details);
    void packageKitChanged(const QString &interface, const QVariantMap &changed);

private:
    void letGo();
    Program m_program;
    QSettings &m_records;
    InstallKind m_kind = InstallKind::None;
    bool m_kindKnown = true;
    State m_state = State::Idle;
    Text m_message;
    Text m_problem;
    std::optional<CUpdateCheck::Offer> m_offer;
    QNetworkAccessManager m_network;
    QPointer<QNetworkReply> m_reply;
    QFile m_partFile;
    QCryptographicHash m_hasher{QCryptographicHash::Sha256};
    QString m_downloadedPath;
    QFutureWatcher<QString> m_fingerprinting;
    double m_progress = 0;
    QTimer m_hourly;
    QString m_packageKitDetails;
    QString m_transaction;            // the system installer's work under way
    bool m_installerAllowsCancel = true;
    bool m_cancelWasRefused = false;  // a click on Cancel the installer refused
    bool m_installCancelled = false;  // Cancel was clicked while it installed
    bool m_brokenOff = false;         // the download was broken off by the program, not by Stop
    bool m_isStopped = false; // by the person
    bool m_checkByHand = false;       // the check under way was asked for, or joined, by hand
    bool m_checkWhenKnown = false;    // asked for by hand before the package records answered
    QDateTime m_lastReminder;         // when an automatic check last brought Restart back
};

} // namespace chrono_quick
