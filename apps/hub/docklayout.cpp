#include "docklayout.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QFile>
#include <QJsonDocument>
#include <QStringList>

DockLayout::DockLayout(QObject *parent)
    : QObject(parent)
{
    m_confirmation.setSingleShot(true);
    m_confirmation.setInterval(15000);
    connect(&m_confirmation, &QTimer::timeout, this, &DockLayout::undo);
}

QVariantMap DockLayout::current() const
{
    return m_current.toVariantMap();
}

int DockLayout::defaultSize() const
{
    return m_defaultSize;
}

bool DockLayout::busy() const
{
    return m_busy;
}

bool DockLayout::pending() const
{
    return m_confirmation.isActive();
}

bool DockLayout::canUndo() const
{
    return !m_previous.isEmpty();
}

void DockLayout::confirm()
{
    m_confirmation.stop();
    emit changed();
}

QString DockLayout::error() const
{
    return m_error;
}

void DockLayout::refresh()
{
    if (!pending()) {
        call(Operation::Read);
    }
}

void DockLayout::apply(const QString &edge, int size)
{
    static const QStringList edges{QStringLiteral("bottom"), QStringLiteral("top"),
                                   QStringLiteral("left"), QStringLiteral("right")};
    if (!pending() && !m_current.isEmpty() && edges.contains(edge) && size >= 24 && size <= 96) {
        call(Operation::Apply, {{QStringLiteral("edge"), edge}, {QStringLiteral("size"), size}});
    }
}

void DockLayout::undo()
{
    if (canUndo()) {
        m_confirmation.stop();
        call(Operation::Undo, m_previous);
    }
}

void DockLayout::call(Operation operation, const QJsonObject &choice)
{
    if (m_busy) {
        return;
    }

    QFile script(QStringLiteral(":/fluffyos/dock-layout.js"));
    if (!script.open(QIODevice::ReadOnly)) {
        m_error = tr("The FluffyOS dock controls are unavailable.");
        emit changed();
        return;
    }

    const auto before = m_current;
    QJsonObject request;
    if (operation != Operation::Read) {
        request.insert(QStringLiteral("expected"), before);
        request.insert(QStringLiteral("choice"), choice);
    }
    const QString arguments = QString::fromUtf8(QJsonDocument(request).toJson(QJsonDocument::Compact));
    auto message = QDBusMessage::createMethodCall(QStringLiteral("org.kde.plasmashell"),
        QStringLiteral("/PlasmaShell"), QStringLiteral("org.kde.PlasmaShell"), QStringLiteral("evaluateScript"));
    message.setArguments({QStringLiteral("print(JSON.stringify(%1(%2)));")
                              .arg(QString::fromUtf8(script.readAll()), arguments)});
    m_busy = true;
    m_error.clear();
    emit changed();
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(message, 2500), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, operation, before, watcher] {
        const QDBusPendingReply<QString> reply = *watcher;
        const auto result = reply.isError() ? QJsonObject()
            : QJsonDocument::fromJson(reply.value().toUtf8()).object();
        watcher->deleteLater();
        complete(operation, before, result);
    });
}

void DockLayout::complete(Operation operation, const QJsonObject &before, const QJsonObject &result)
{
    m_busy = false;
    const auto status = result.value(QStringLiteral("status")).toString();
    const auto observed = result.value(QStringLiteral("current")).toObject();
    if (status == QStringLiteral("ok")) {
        if (operation == Operation::Apply && observed != before) {
            m_previous = before;
            m_confirmation.start();
        } else if (operation == Operation::Undo || observed != before) {
            m_previous = {};
        }
    } else if (status == QStringLiteral("conflict")) {
        m_previous = {};
        m_error = tr("The dock changed in Plasma. Review its current settings before applying again.");
    } else if (status == QStringLiteral("rejected")) {
        m_error = tr("Plasma could not apply that dock placement and size.");
    } else {
        m_previous = {};
        m_error = status == QStringLiteral("ambiguous")
            ? tr("More than one panel matches the FluffyOS dock. Use Plasma Edit Mode to select one.")
            : tr("The FluffyOS dock is unavailable in this Plasma session.");
    }
    m_current = observed;
    m_defaultSize = result.value(QStringLiteral("defaultSize")).toInt();
    emit changed();
}
