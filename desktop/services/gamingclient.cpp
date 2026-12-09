#include "gamingclient.h"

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

QDBusPendingCall makeRequest(const QString &method, const QVariantList &arguments = {})
{
    auto message = QDBusMessage::createMethodCall(service, path, service, method);
    message.setArguments(arguments);
    return QDBusConnection::sessionBus().asyncCall(message, 5000);
}
}

GamingClient::GamingClient(QObject *parent) : QObject(parent)
{
    auto connection = QDBusConnection::sessionBus();
    connection.connect(service, path, service, QStringLiteral("StateChanged"),
                       this, SLOT(receive(QVariantMap)));
    auto *serviceWatcher = new QDBusServiceWatcher(service, connection,
        QDBusServiceWatcher::WatchForUnregistration, this);
    connect(serviceWatcher, &QDBusServiceWatcher::serviceUnregistered, this, [this] {
        m_state.clear();
        m_error = tr("Gaming service disconnected.");
        emit stateChanged();
    });
    QTimer::singleShot(0, this, &GamingClient::refresh);
}

void GamingClient::receive(const QVariantMap &state)
{
    if (state.isEmpty()) {
        return;
    }
    if (m_state != state || !m_error.isEmpty()) {
        m_state = state;
        m_error.clear();
        emit stateChanged();
    }
}

void GamingClient::refresh()
{
    if (m_requestPending) {
        return;
    }
    m_requestPending = true;
    auto *watcher = new QDBusPendingCallWatcher(makeRequest(QStringLiteral("GetState")), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher] {
        const QDBusPendingReply<QVariantMap> reply = *watcher;
        watcher->deleteLater();
        m_requestPending = false;
        if (reply.isError()) {
            m_state.clear();
            m_error = tr("Gaming service unavailable.");
            emit stateChanged();
        } else {
            receive(reply.value());
        }
    });
}

void GamingClient::setPolicy(int policy)
{
    auto *watcher = new QDBusPendingCallWatcher(makeRequest(QStringLiteral("SetPolicy"), {policy}), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher] {
        const QDBusPendingReply<bool> reply = *watcher;
        watcher->deleteLater();
        if (reply.isError() || !reply.value()) {
            m_error = tr("Could not save the gaming policy.");
            emit stateChanged();
        }
    });
}
