#include "libraryclient.h"

#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusServiceWatcher>
#include <QTimer>

namespace
{
const auto service = QStringLiteral("org.fluffyos.Gaming");
const auto path = QStringLiteral("/org/fluffyos/Gaming");

QDBusPendingCall request(const QString &method, const QVariantList &arguments = {})
{
    auto call = QDBusMessage::createMethodCall(service, path, service, method);
    call.setArguments(arguments);
    return QDBusConnection::sessionBus().asyncCall(call, 5000);
}
}

LibraryClient::LibraryClient(QObject *parent) : QObject(parent)
{
    auto connection = QDBusConnection::sessionBus();
    connection.connect(service, path, service, QStringLiteral("LibraryChanged"),
                       this, SLOT(receive(QVariantMap)));
    auto *availability = new QDBusServiceWatcher(service, connection,
        QDBusServiceWatcher::WatchForUnregistration, this);
    connect(availability, &QDBusServiceWatcher::serviceUnregistered, this, [this] {
        m_ready = false;
        m_scanning = false;
        m_entries.clear();
        m_message = tr("Game library disconnected.");
        emit changed();
    });
    QTimer::singleShot(0, this, [this] {
        auto *watcher = new QDBusPendingCallWatcher(request(QStringLiteral("GetLibrary")), this);
        connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher] {
            const QDBusPendingReply<QVariantMap> reply = *watcher;
            watcher->deleteLater();
            if (!reply.isError()) {
                receive(reply.value());
                return;
            }
            m_scanning = false;
            m_message = tr("Game library unavailable.");
            emit changed();
        });
    });
}

void LibraryClient::receive(const QVariantMap &state)
{
    QVariantList entries;
    const auto items = qdbus_cast<QVariantList>(state.value(QStringLiteral("entries")));
    for (const auto &item : items) {
        const auto row = qdbus_cast<QVariantMap>(item);
        if (!row.isEmpty()) {
            entries.append(row);
        }
    }
    m_entries = entries;
    m_ready = state.value(QStringLiteral("ready")).toBool();
    m_scanning = state.value(QStringLiteral("scanning")).toBool();
    m_steamReadable = state.value(QStringLiteral("steamReadable")).toBool();
    emit changed();
}

void LibraryClient::refresh()
{
    m_message.clear();
    m_scanning = true;
    emit changed();
    auto *watcher = new QDBusPendingCallWatcher(request(QStringLiteral("RefreshLibrary")), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher] {
        const QDBusPendingReply<> reply = *watcher;
        watcher->deleteLater();
        if (reply.isError()) {
            m_scanning = false;
            m_message = tr("Could not refresh the game library.");
            emit changed();
        }
    });
}

void LibraryClient::perform(const QString &method, const QVariantList &arguments,
                            const QString &success, const QString &failure)
{
    auto *watcher = new QDBusPendingCallWatcher(request(method, arguments), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher, success, failure] {
        const QDBusPendingReply<bool> reply = *watcher;
        watcher->deleteLater();
        m_message = !reply.isError() && reply.value() ? success : failure;
        emit changed();
    });
}

void LibraryClient::launch(const QString &id)
{
    perform(QStringLiteral("LaunchGame"), {id}, tr("Launch requested."),
        tr("Could not open the game. Refresh the library or open its launcher."));
}

void LibraryClient::setFavorite(const QString &id, bool favorite)
{
    perform(QStringLiteral("SetFavorite"), {id, favorite}, {},
        tr("Could not save the favorite."));
}
