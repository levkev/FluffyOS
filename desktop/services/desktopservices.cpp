#include "desktopservices.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDir>
#include <QFileInfo>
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
            setError(tr("This launcher is not available. Check its installation in Discover."));
        }
    }
}
