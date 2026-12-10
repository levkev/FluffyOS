#include "screenlockstate.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusServiceWatcher>

namespace
{
const auto service = QStringLiteral("org.freedesktop.ScreenSaver");
const auto path = QStringLiteral("/ScreenSaver");
}

ScreenLockState::ScreenLockState(QObject *parent) : QObject(parent)
{
    auto bus = QDBusConnection::sessionBus();
    bus.connect(service, path, service, QStringLiteral("ActiveChanged"), this, SLOT(updateFromSignal(bool)));
    auto *watcher = new QDBusServiceWatcher(service, bus, QDBusServiceWatcher::WatchForOwnerChange, this);
    connect(watcher, &QDBusServiceWatcher::serviceOwnerChanged, this,
            [this](const QString &, const QString &, const QString &owner) {
        ++m_generation;
        setUnlocked(false);
        if (!owner.isEmpty()) {
            refresh();
        }
    });
    refresh();
}

void ScreenLockState::updateFromSignal(bool active)
{
    ++m_generation;
    setUnlocked(!active);
}

void ScreenLockState::refresh()
{
    const auto generation = ++m_generation;
    const auto message = QDBusMessage::createMethodCall(service, path, service, QStringLiteral("GetActive"));
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(message, 3000), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher, generation] {
        const QDBusPendingReply<bool> reply = *watcher;
        watcher->deleteLater();
        // A more recent lock signal or owner change takes precedence over this reply.
        if (generation == m_generation && !reply.isError()) {
            setUnlocked(!reply.value());
        }
    });
}

void ScreenLockState::setUnlocked(bool unlocked)
{
    if (m_unlocked != unlocked) {
        m_unlocked = unlocked;
        emit unlockedChanged();
    }
}
