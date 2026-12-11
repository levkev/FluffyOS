#include "desktopservices.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QStandardPaths>
#include <QTimer>

#include <pwd.h>
#include <unistd.h>

namespace
{
QString flatpakId(const QString &launcher)
{
    if (launcher == QStringLiteral("heroic")) {
        return QStringLiteral("com.heroicgameslauncher.hgl");
    }
    if (launcher == QStringLiteral("bottles")) {
        return QStringLiteral("com.usebottles.bottles");
    }
    return {};
}
}

QString DesktopServices::profileName() const
{
    const auto *account = getpwuid(getuid());
    if (account) {
        const auto name = QString::fromLocal8Bit(account->pw_gecos).section(u',', 0, 0).trimmed();
        return name.isEmpty() ? QString::fromLocal8Bit(account->pw_name) : name;
    }
    return tr("Local user");
}

QString DesktopServices::profileIcon() const
{
    const auto face = QDir::home().filePath(QStringLiteral(".face.icon"));
    return QFileInfo(face).isFile() ? face : QStringLiteral("user-identity");
}

QString DesktopServices::error() const
{
    return m_error;
}

void DesktopServices::setError(const QString &error)
{
    if (m_error != error) {
        m_error = error;
        emit errorChanged();
    }
}

bool DesktopServices::steamInstalled() const
{
    return m_steamInstalled;
}

bool DesktopServices::inspectingLaunchers() const
{
    return m_launcherProbe != nullptr;
}

bool DesktopServices::flatpakStatusKnown() const
{
    return m_flatpakStatusKnown;
}

bool DesktopServices::flatpakLauncherInstalled(const QString &launcher) const
{
    return m_flatpakApps.contains(flatpakId(launcher));
}

void DesktopServices::refreshLaunchers()
{
    if (m_launcherProbe) {
        return;
    }

    m_steamInstalled = !QStandardPaths::findExecutable(QStringLiteral("steam")).isEmpty();
    m_flatpakApps.clear();
    const QString flatpak = QStandardPaths::findExecutable(QStringLiteral("flatpak"));
    m_flatpakStatusKnown = flatpak.isEmpty();
    if (flatpak.isEmpty()) {
        emit launchersChanged();
        return;
    }

    auto *probe = new QProcess(this);
    m_launcherProbe = probe;
    const auto complete = [this, probe](bool success) {
        m_flatpakStatusKnown = success;
        if (success) {
            m_flatpakApps = QString::fromUtf8(probe->readAllStandardOutput())
                .split(u'\n', Qt::SkipEmptyParts);
        }
        m_launcherProbe = nullptr;
        probe->deleteLater();
        emit launchersChanged();
    };
    connect(probe, &QProcess::finished, this,
            [complete](int code, QProcess::ExitStatus status) {
        complete(status == QProcess::NormalExit && code == 0);
    });
    connect(probe, &QProcess::errorOccurred, this, [complete](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            complete(false);
        }
    });
    QTimer::singleShot(4000, probe, [probe] { probe->kill(); });
    emit launchersChanged();
    probe->start(flatpak, {QStringLiteral("list"), QStringLiteral("--app"),
                          QStringLiteral("--columns=application")});
}

bool DesktopServices::installingLauncher() const
{
    return m_installProcess != nullptr;
}

QString DesktopServices::launcherInstallStatus() const
{
    return m_installStatus;
}

QString DesktopServices::launcherInstallDetails() const
{
    return m_installDetails;
}

void DesktopServices::installLauncher(const QString &launcher)
{
    const QString id = flatpakId(launcher);
    if (installingLauncher() || id.isEmpty()) {
        return;
    }

    QFile file(QStringLiteral(":/fluffyos/package-plan.json"));
    QJsonObject plan;
    if (file.open(QIODevice::ReadOnly)) {
        plan = QJsonDocument::fromJson(file.readAll()).object()
                   .value(QStringLiteral("gaming")).toObject().value(QStringLiteral("flatpak")).toObject();
    }
    QString branch;
    for (const auto &application : plan.value(QStringLiteral("applications")).toArray()) {
        const auto entry = application.toObject();
        if (entry.value(QStringLiteral("id")).toString() == id) {
            branch = entry.value(QStringLiteral("branch")).toString();
            break;
        }
    }

    m_installDetails.clear();
    m_installRemote = plan.value(QStringLiteral("remote")).toString();
    m_installRepository = plan.value(QStringLiteral("repository")).toString();
    m_installExecutable = QStandardPaths::findExecutable(QStringLiteral("flatpak"));
    if (branch.isEmpty() || m_installRemote.isEmpty() || m_installRepository.isEmpty()
        || plan.value(QStringLiteral("scope")).toString() != QStringLiteral("system")
        || m_installExecutable.isEmpty()) {
        finishLauncherInstall(tr("Flathub setup is unavailable."));
        return;
    }

    m_installId = id;
    m_installBranch = branch;
    m_cancelInstall = false;
    runInstallStep(InstallStep::CheckInstalled);
}

void DesktopServices::runInstallStep(InstallStep step)
{
    QStringList arguments;
    QString executable = m_installExecutable;
    switch (step) {
    case InstallStep::CheckInstalled:
        m_installStatus = tr("Checking whether the application is installed…");
        arguments = {QStringLiteral("list"), QStringLiteral("--app"), QStringLiteral("--columns=application")};
        break;
    case InstallStep::AddRemote:
        m_installStatus = tr("Setting up Flathub for this system…");
        arguments = {QStringLiteral("remote-add"), QStringLiteral("--system"), QStringLiteral("--if-not-exists"),
                     m_installRemote, m_installRepository};
        break;
    case InstallStep::CheckRemote:
        arguments = {QStringLiteral("remotes"), QStringLiteral("--system"),
                     QStringLiteral("--columns=name,url,options")};
        break;
    case InstallStep::Install:
        m_installStatus = tr("Authorizing system installation…");
        executable = QStandardPaths::findExecutable(QStringLiteral("fluffyos-flatpak-install"));
        arguments = {m_installRemote, m_installId, m_installBranch};
        break;
    }

    auto *process = new QProcess(this);
    m_installProcess = process;
    connect(process, &QProcess::finished, this, [this, step](int code, QProcess::ExitStatus status) {
        if (step == InstallStep::Install && status == QProcess::NormalExit && code == 3) {
            m_cancelInstall = true;
        }
        if (step == InstallStep::Install && status == QProcess::NormalExit && code == 2) {
            m_installDetails = tr("An administrator must approve this system installation.");
        }
        completeInstallStep(step, code == 0 && status == QProcess::NormalExit);
    });
    connect(process, &QProcess::errorOccurred, this, [this, step](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            completeInstallStep(step, false);
        }
    });
    if (step == InstallStep::Install) {
        connect(process, &QProcess::readyReadStandardOutput, this, [this, process] {
            while (process->canReadLine()) {
                if (process->readLine().trimmed() == "authorized" && !m_cancelInstall) {
                    m_installStatus = tr("Installing from Flathub. Downloads can take several minutes…");
                    emit launcherInstallChanged();
                }
            }
        });
    }
    process->start(executable, arguments);
    process->closeWriteChannel();
    emit launcherInstallChanged();
}

void DesktopServices::completeInstallStep(InstallStep step, bool success)
{
    auto *process = m_installProcess;
    const QString output = QString::fromUtf8(process->readAllStandardOutput());
    const QString diagnostics = QString::fromUtf8(process->readAllStandardError().right(2048)).trimmed();
    process->deleteLater();
    m_installProcess = nullptr;

    if (m_cancelInstall) {
        finishLauncherInstall(tr("Installation canceled. You can retry from Games."));
        return;
    }
    if (!success) {
        if (m_installDetails.isEmpty()) {
            m_installDetails = diagnostics.isEmpty() ? process->errorString() : diagnostics;
        }
        finishLauncherInstall(tr("Setup did not finish. Review the details and try again."));
        return;
    }

    switch (step) {
    case InstallStep::CheckInstalled:
        if (output.split(u'\n').contains(m_installId)) {
            finishLauncherInstall(tr("The application is already installed."));
        } else {
            runInstallStep(InstallStep::AddRemote);
        }
        break;
    case InstallStep::AddRemote:
        runInstallStep(InstallStep::CheckRemote);
        break;
    case InstallStep::CheckRemote: {
        const auto rows = output.split(u'\n', Qt::SkipEmptyParts);
        for (const auto &row : rows) {
            const auto fields = row.split(u'\t');
            const auto options = fields.value(2).split(u',');
            if (fields.size() >= 2 && fields[0] == m_installRemote
                && (fields[1] == QStringLiteral("https://dl.flathub.org/repo/")
                    || fields[1] == QStringLiteral("https://flathub.org/repo/"))
                && !options.contains(QStringLiteral("no-gpg-verify"))
                && !options.contains(QStringLiteral("disabled"))) {
                runInstallStep(InstallStep::Install);
                return;
            }
        }
        finishLauncherInstall(tr("The system Flathub source is unavailable or has different settings."));
        break;
    }
    case InstallStep::Install:
        finishLauncherInstall(tr("Installation finished."));
        break;
    }
}

void DesktopServices::finishLauncherInstall(const QString &status)
{
    m_installStatus = status;
    refreshLaunchers();
    emit launcherInstallChanged();
}

void DesktopServices::cancelLauncherInstall()
{
    if (auto *process = m_installProcess) {
        m_cancelInstall = true;
        m_installStatus = tr("Canceling installation…");
        process->terminate();
        QTimer::singleShot(2000, process, [process] { process->kill(); });
        emit launcherInstallChanged();
    }
}

void DesktopServices::start(const QString &program, const QStringList &arguments)
{
    const QString executable = QStandardPaths::findExecutable(program);
    if (executable.isEmpty() || !QProcess::startDetached(executable, arguments)) {
        setError(tr("Could not open %1.").arg(program));
    }
}

void DesktopServices::callSession(const QString &service, const QString &path, const QString &interface, const QString &method)
{
    const auto message = QDBusMessage::createMethodCall(service, path, interface, method);
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(message), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher] {
        const QDBusPendingReply<> reply = *watcher;
        if (reply.isError()) {
            setError(tr("The Plasma action is unavailable."));
        }
        watcher->deleteLater();
    });
}

void DesktopServices::activate(const QString &action)
{
    setError({});
    if (action == QStringLiteral("home") || action == QStringLiteral("games")
        || action == QStringLiteral("tools") || action == QStringLiteral("settings")
        || action == QStringLiteral("help") || action == QStringLiteral("couch")) {
        start(QStringLiteral("fluffy-hub"), {QStringLiteral("--page"), action});
    } else if (action == QStringLiteral("apps")) {
        callSession(QStringLiteral("org.kde.krunner"), QStringLiteral("/App"),
                    QStringLiteral("org.kde.krunner.App"), QStringLiteral("display"));
    } else if (action == QStringLiteral("power")) {
        callSession(QStringLiteral("org.kde.LogoutPrompt"), QStringLiteral("/LogoutPrompt"),
                    QStringLiteral("org.kde.LogoutPrompt"), QStringLiteral("promptAll"));
    } else if (action == QStringLiteral("monitor")) {
        start(QStringLiteral("plasma-systemmonitor"));
    } else if (action == QStringLiteral("kde-settings")) {
        start(QStringLiteral("systemsettings"));
    } else if (action == QStringLiteral("kde-language")) {
        start(QStringLiteral("systemsettings"), {QStringLiteral("kcm_regionandlang")});
    } else if (action == QStringLiteral("kde-keyboard")) {
        start(QStringLiteral("systemsettings"), {QStringLiteral("kcm_keyboard")});
    } else if (action == QStringLiteral("kde-network")) {
        start(QStringLiteral("systemsettings"), {QStringLiteral("kcm_networkmanagement")});
    } else if (action == QStringLiteral("drivers")) {
        // The Kubuntu launcher opens the Qt tool through PolicyKit and Xwayland.
        const QString display = qEnvironmentVariable("DISPLAY");
        const QString cookie = qEnvironmentVariable("XAUTHORITY");
        if (display.isEmpty() || cookie.isEmpty()) {
            setError(tr("Additional Drivers needs Xwayland in this session."));
        } else {
            start(QStringLiteral("pkexec"), {QStringLiteral("/usr/bin/env"),
                QStringLiteral("DISPLAY=") + display, QStringLiteral("XAUTHORITY=") + cookie,
                QStringLiteral("QT_QPA_PLATFORM=xcb"), QStringLiteral("/usr/bin/software-properties-qt"),
                QStringLiteral("--open-tab=4")});
        }
    } else if (action == QStringLiteral("updates")) {
        start(QStringLiteral("plasma-discover"), {QStringLiteral("--mode"), QStringLiteral("Update")});
    } else if (action == QStringLiteral("kde-colours")) {
        start(QStringLiteral("systemsettings"), {QStringLiteral("kcm_colors")});
    } else if (action == QStringLiteral("kde-fonts")) {
        start(QStringLiteral("systemsettings"), {QStringLiteral("kcm_fonts")});
    } else if (action == QStringLiteral("kde-animations")) {
        start(QStringLiteral("systemsettings"), {QStringLiteral("kcm_animations")});
    } else if (action == QStringLiteral("kde-bluetooth")) {
        start(QStringLiteral("systemsettings"), {QStringLiteral("kcm_bluetooth")});
    } else if (action == QStringLiteral("kde-controller")) {
        start(QStringLiteral("systemsettings"), {QStringLiteral("kcm_gamecontroller")});
    } else if (action == QStringLiteral("kde-audio")) {
        start(QStringLiteral("systemsettings"), {QStringLiteral("kcm_pulseaudio")});
    } else if (action == QStringLiteral("discover")) {
        start(QStringLiteral("plasma-discover"));
    } else if (action == QStringLiteral("library")) {
        start(QStringLiteral("fluffy-hub"), {QStringLiteral("--open-game-library")});
    } else if (action == QStringLiteral("bridge")) {
        start(QStringLiteral("fluffy-bridge"));
    } else if (action == QStringLiteral("steam")) {
        start(QStringLiteral("steam"));
    } else if (action == QStringLiteral("steam-big-picture")) {
        start(QStringLiteral("steam"), {QStringLiteral("steam://open/bigpicture")});
    } else if (const QString id = flatpakId(action); !id.isEmpty()) {
        if (flatpakLauncherInstalled(action)) {
            start(QStringLiteral("flatpak"), {QStringLiteral("run"), id});
        } else {
            setError(tr("This launcher is not available. Check Games in Fluffy Hub."));
        }
    }
}
