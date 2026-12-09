#include "policy.h"
#include "library.h"

#include <QCoreApplication>
#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusObjectPath>
#include <QDBusReply>
#include <QDBusVariant>
#include <QFutureWatcher>
#include <QSettings>
#include <QTimer>
#include <QVariantMap>
#include <QtConcurrentRun>

namespace
{
const auto gameMode = QStringLiteral("com.feralinteractive.GameMode");
const auto gameModePath = QStringLiteral("/com/feralinteractive/GameMode");

QDBusMessage call(const QString &service, const QString &path, const QString &interface,
                  const QString &method, const QVariantList &arguments = {})
{
    auto request = QDBusMessage::createMethodCall(service, path, interface, method);
    request.setArguments(arguments);
    return QDBusConnection::sessionBus().call(request, QDBus::Block, 1500);
}

int trackedGameCount()
{
    const auto response = call(QStringLiteral("org.freedesktop.systemd1"),
        QStringLiteral("/org/freedesktop/systemd1"), QStringLiteral("org.freedesktop.systemd1.Manager"),
        QStringLiteral("ListUnitsByPatterns"), {
            QStringList{QStringLiteral("active"), QStringLiteral("deactivating")},
            QStringList{QStringLiteral("fluffyos-game-*.scope")}
        });
    if (response.type() != QDBusMessage::ReplyMessage || response.arguments().size() != 1) {
        return -1;
    }
    const auto units = qvariant_cast<QDBusArgument>(response.arguments().first());
    if (units.currentSignature() != QStringLiteral("a(ssssssouso)")) {
        return -1;
    }

    int count = 0;
    units.beginArray();
    while (!units.atEnd()) {
        QString name, description, load, active, sub, following, jobType;
        QDBusObjectPath unit, job;
        uint jobId = 0;
        units.beginStructure();
        units >> name >> description >> load >> active >> sub >> following >> unit >> jobId >> jobType >> job;
        units.endStructure();
        if (sub == QStringLiteral("running") || sub == QStringLiteral("abandoned")) {
            ++count;
        }
    }
    units.endArray();
    return count;
}

int currentGameModeStatus(int pid)
{
    const QDBusReply<int> result = call(gameMode, gameModePath, gameMode, QStringLiteral("QueryStatus"), {pid});
    return result.isValid() ? result.value() : -1;
}

int gameModeClients()
{
    const QDBusReply<QDBusVariant> result = call(gameMode, gameModePath,
        QStringLiteral("org.freedesktop.DBus.Properties"), QStringLiteral("Get"),
        {gameMode, QStringLiteral("ClientCount")});
    return result.isValid() ? result.value().variant().toInt() : -1;
}

class GamingService final : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.fluffyos.Gaming")

public:
    GamingService()
    {
        const QSettings settings;
        const int saved = settings.value(QStringLiteral("policy"), static_cast<int>(Gaming::Policy::Auto)).toInt();
        if (saved >= static_cast<int>(Gaming::Policy::Off) && saved <= static_cast<int>(Gaming::Policy::On)) {
            m_policy = static_cast<Gaming::Policy>(saved);
        }
        m_refresh.setInterval(2000);
        connect(&m_refresh, &QTimer::timeout, this, &GamingService::refresh);
    }

    void start()
    {
        QTimer::singleShot(0, this, &GamingService::refresh);
        m_refresh.start();
    }

public slots:
    QVariantMap GetState() const { return m_state; }

    QVariantMap GetLibrary()
    {
        if (!m_libraryScanned) {
            RefreshLibrary();
        }
        return libraryState();
    }

    void RefreshLibrary()
    {
        if (m_scan) {
            return;
        }
        auto *scan = new QFutureWatcher<Gaming::LibraryScan>(this);
        m_scan = scan;
        connect(scan, &QFutureWatcher<Gaming::LibraryScan>::finished, this, [this, scan] {
            m_library = scan->result();
            scan->deleteLater();
            m_scan = nullptr;
            m_libraryScanned = true;
            emit LibraryChanged(libraryState());
        });
        scan->setFuture(QtConcurrent::run(Gaming::scanLibrary));
        emit LibraryChanged(libraryState());
    }

    bool LaunchGame(const QString &id)
    {
        const auto *entry = game(id);
        if (!entry || !Gaming::launchEntry(*entry)) {
            return false;
        }
        QSettings settings;
        auto history = settings.value(QStringLiteral("library/recent")).toStringList();
        history.removeAll(id);
        history.prepend(id);
        while (history.size() > 30) {
            history.removeLast();
        }
        settings.setValue(QStringLiteral("library/recent"), history);
        emit LibraryChanged(libraryState());
        return true;
    }

    bool SetFavorite(const QString &id, bool favorite)
    {
        if (!game(id)) {
            return false;
        }
        QSettings settings;
        auto favorites = settings.value(QStringLiteral("library/favorites")).toStringList();
        favorites.removeAll(id);
        if (favorite) {
            favorites.append(id);
        }
        settings.setValue(QStringLiteral("library/favorites"), favorites);
        settings.sync();
        if (settings.status() != QSettings::NoError) {
            return false;
        }
        emit LibraryChanged(libraryState());
        return true;
    }

    bool SetPolicy(int policy)
    {
        if (policy < static_cast<int>(Gaming::Policy::Off) || policy > static_cast<int>(Gaming::Policy::On)) {
            return false;
        }
        QSettings settings;
        settings.setValue(QStringLiteral("policy"), policy);
        settings.sync();
        if (settings.status() != QSettings::NoError) {
            return false;
        }
        m_policy = static_cast<Gaming::Policy>(policy);
        QTimer::singleShot(0, this, &GamingService::refresh);
        return true;
    }

signals:
    void StateChanged(const QVariantMap &state);
    void LibraryChanged(const QVariantMap &state);

private:
    const Gaming::LibraryEntry *game(const QString &id) const
    {
        for (const auto &entry : m_library.entries) {
            if (entry.id == id) {
                return &entry;
            }
        }
        return nullptr;
    }

    QVariantMap libraryState() const
    {
        const QSettings settings;
        const auto favorites = settings.value(QStringLiteral("library/favorites")).toStringList();
        const auto recent = settings.value(QStringLiteral("library/recent")).toStringList();
        QVariantList entries;
        for (const auto &entry : m_library.entries) {
            entries.append(QVariantMap{
                {QStringLiteral("id"), entry.id},
                {QStringLiteral("title"), entry.title},
                {QStringLiteral("provider"), entry.provider},
                {QStringLiteral("icon"), entry.icon},
                {QStringLiteral("favorite"), favorites.contains(entry.id)},
                {QStringLiteral("recent"), recent.indexOf(entry.id)}
            });
        }
        return {
            {QStringLiteral("entries"), entries},
            {QStringLiteral("ready"), m_libraryScanned},
            {QStringLiteral("scanning"), m_scan != nullptr},
            {QStringLiteral("steamReadable"), m_library.steamReadable}
        };
    }

    void refresh()
    {
        const int observed = trackedGameCount();
        if (observed >= 0) {
            m_tracked = observed;
        }
        const bool active = Gaming::wantsGameMode(m_policy, m_tracked);
        const int pid = static_cast<int>(QCoreApplication::applicationPid());
        int status = currentGameModeStatus(pid);
        bool failed = false;
        // Only register and unregister this service process. An external game's
        // registration remains owned by that game.
        if (status >= 0 && (status == 2) != active) {
            const auto method = active ? QStringLiteral("RegisterGame") : QStringLiteral("UnregisterGame");
            const QDBusReply<int> change = call(gameMode, gameModePath, gameMode, method, {pid});
            failed = !change.isValid() || change.value() != 0;
            status = currentGameModeStatus(pid);
        }
        const int clients = status >= 0 ? gameModeClients() : -1;
        const QVariantMap state{
            {QStringLiteral("policy"), static_cast<int>(m_policy)},
            {QStringLiteral("tracked"), observed},
            {QStringLiteral("effective"), active},
            {QStringLiteral("available"), status >= 0},
            {QStringLiteral("owned"), status == 2},
            {QStringLiteral("external"), status == 1 || (status == 2 && clients > 1)},
            {QStringLiteral("externalKnown"), status == 0 || status == 1 || (status == 2 && clients > 0)},
            {QStringLiteral("actionFailed"), failed || (status >= 0 && (status == 2) != active)}
        };
        if (m_state != state) {
            m_state = state;
            emit StateChanged(m_state);
        }
    }

    Gaming::LibraryScan m_library;
    QFutureWatcher<Gaming::LibraryScan> *m_scan = nullptr;
    bool m_libraryScanned = false;
    QTimer m_refresh;
    Gaming::Policy m_policy = Gaming::Policy::Auto;
    int m_tracked = 0;
    QVariantMap m_state;
};
}

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("FluffyOS"));
    app.setApplicationName(QStringLiteral("Gaming"));
    GamingService service;
    auto connection = QDBusConnection::sessionBus();
    if (!connection.registerObject(QStringLiteral("/org/fluffyos/Gaming"), &service,
            QDBusConnection::ExportAllSlots | QDBusConnection::ExportAllSignals)
        || !connection.registerService(QStringLiteral("org.fluffyos.Gaming"))) {
        return 1;
    }
    service.start();
    return app.exec();
}

#include "service.moc"
