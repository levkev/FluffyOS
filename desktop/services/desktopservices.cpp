#include "desktopservices.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDir>
#include <QFileInfo>
#include <QProcess>
#include <QStandardPaths>

#include <pwd.h>
#include <unistd.h>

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

bool DesktopServices::hasExecutable(const QString &name) const
{
    return !QStandardPaths::findExecutable(name).isEmpty();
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
        || action == QStringLiteral("help")) {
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
    } else if (action == QStringLiteral("discover")) {
        start(QStringLiteral("plasma-discover"));
    } else if (action == QStringLiteral("steam")) {
        start(QStringLiteral("steam"));
    } else if (action == QStringLiteral("heroic")) {
        start(QStringLiteral("heroic"));
    }
}
