#include "nativeprofilesettings.h"

#include "motionsettings.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusReply>
#include <QFile>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QStringList>
#include <QUrl>
#include <algorithm>
#include <cmath>

namespace
{
const QString dock = QStringLiteral("dock");
const QString widgets = QStringLiteral("widgets");
const QString wallpaper = QStringLiteral("wallpaper");
const QString artwork = QStringLiteral("artwork");
const QString wallpaperDirectory = QStringLiteral("file:///usr/share/wallpapers/FluffyOSPresets/");
const QStringList wallpaperIds{QStringLiteral("cyber-ice"), QStringLiteral("sakura-night"),
                               QStringLiteral("midnight-stealth")};
const QString motion = QStringLiteral("motion");
const QString focal = QStringLiteral("org.fluffyos.focalimage");
const QString id = QStringLiteral("id");
const QString factor = QStringLiteral("factor");
const QString local = QStringLiteral("local");
const QString plugin = QStringLiteral("plugin");
const QString image = QStringLiteral("image");
const QString activity = QStringLiteral("activity");

bool integer(const QJsonValue &value, int first, int last)
{
    return value.isDouble() && value.toInt(-1) >= first && value.toInt(-1) <= last;
}

bool duration(const QJsonValue &value)
{
    return value.isDouble() && std::isfinite(value.toDouble()) && value.toDouble() >= 0 && value.toDouble() <= 8;
}

bool validDock(const QJsonObject &values)
{
    static const QStringList edges{QStringLiteral("bottom"), QStringLiteral("top"),
                                   QStringLiteral("left"), QStringLiteral("right")};
    return values.size() == 2 && edges.contains(values.value(QStringLiteral("edge")).toString())
        && integer(values.value(QStringLiteral("size")), 24, 96);
}

bool validWidgets(const QJsonObject &values)
{
    auto order = values.value(QStringLiteral("order")).toString().split(u',');
    order.sort();
    return values.size() == 4 && order == QStringList{QStringLiteral("games"), QStringLiteral("help"), QStringLiteral("system")}
        && values.value(QStringLiteral("system")).isBool() && values.value(QStringLiteral("games")).isBool()
        && values.value(QStringLiteral("help")).isBool();
}

bool validFocus(const QJsonObject &values)
{
    return integer(values.value(QStringLiteral("x")), 0, 100) && integer(values.value(QStringLiteral("y")), 0, 100);
}

bool validWallpaperSnapshot(const QJsonObject &values)
{
    static const QRegularExpression pluginName(QStringLiteral("^[A-Za-z0-9_.-]{1,128}$"));
    const QString localImage = values.value(image).toString();
    return values.size() == 5 && values.value(activity).isString() && !values.value(activity).toString().isEmpty()
        && pluginName.match(values.value(plugin).toString()).hasMatch() && values.value(image).isString()
        && (localImage.isEmpty() || (localImage.size() <= 4096 && QUrl(localImage).isLocalFile()
                                    && QUrl(localImage).host().isEmpty()))
        && validFocus(values);
}
}

NativeProfileSettings::NativeProfileSettings(MotionSettings &motionSettings)
    : m_motion(motionSettings)
{
}

bool NativeProfileSettings::validPortable(const QJsonObject &groups)
{
    for (auto entry = groups.constBegin(); entry != groups.constEnd(); ++entry) {
        const auto group = entry.key();
        const auto values = entry.value().toObject();
        const bool valid = (group == dock && validDock(values)) || (group == widgets && validWidgets(values))
            || (group == wallpaper && validFocus(values)
                && (values.size() == 2 || (values.size() == 3 && wallpaperIds.contains(values.value(artwork).toString()))))
            || (group == motion && values.size() == 1 && duration(values.value(factor)));
        if (!valid) {
            return false;
        }
    }
    return !groups.isEmpty();
}

QString NativeProfileSettings::bundledWallpaperUrl(const QString &identifier)
{
    if (identifier.isEmpty()) {
        return QStringLiteral("file:///usr/share/wallpapers/FluffyNeonCity/contents/images/1672x941.png");
    }
    return wallpaperIds.contains(identifier) ? wallpaperDirectory + identifier + QStringLiteral(".webp") : QString();
}

bool NativeProfileSettings::validSnapshot(const QJsonObject &groups)
{
    for (auto entry = groups.constBegin(); entry != groups.constEnd(); ++entry) {
        const auto group = entry.key();
        auto values = entry.value().toObject();
        if (group == motion) {
            if (values.size() != 2 || !duration(values.value(factor))
                || (!values.value(local).isNull() && !duration(values.value(local)))) {
                return false;
            }
            continue;
        }
        if (!integer(values.take(id), 0, 1000000000)) {
            return false;
        }
        if (!((group == dock && validDock(values)) || (group == widgets && validWidgets(values))
              || (group == wallpaper && validWallpaperSnapshot(values)))) {
            return false;
        }
    }
    return !groups.isEmpty();
}

QJsonObject NativeProfileSettings::plasma(const QJsonObject &operation) const
{
    QFile adapter(QStringLiteral(":/fluffyos/native-profile.js"));
    QFile dockScript(QStringLiteral(":/fluffyos/dock-layout.js"));
    if (!adapter.open(QIODevice::ReadOnly) || !dockScript.open(QIODevice::ReadOnly)) {
        return {};
    }
    auto message = QDBusMessage::createMethodCall(QStringLiteral("org.kde.plasmashell"),
        QStringLiteral("/PlasmaShell"), QStringLiteral("org.kde.PlasmaShell"), QStringLiteral("evaluateScript"));
    const QString arguments = QString::fromUtf8(QJsonDocument(operation).toJson(QJsonDocument::Compact));
    message.setArguments({QStringLiteral("print(JSON.stringify(%1(%2, %3)));")
        .arg(QString::fromUtf8(adapter.readAll()), QString::fromUtf8(dockScript.readAll()), arguments)});
    const QDBusReply<QString> reply = QDBusConnection::sessionBus().call(message, QDBus::Block, 2200);
    return reply.isValid() ? QJsonDocument::fromJson(reply.value().toUtf8()).object() : QJsonObject();
}

QJsonObject NativeProfileSettings::read()
{
    auto snapshot = plasma({}).value(QStringLiteral("values")).toObject();
    const auto speed = m_motion.profileState();
    if (!speed.isEmpty()) {
        snapshot.insert(motion, speed);
    }
    QJsonObject supported;
    for (auto entry = snapshot.constBegin(); entry != snapshot.constEnd(); ++entry) {
        const QJsonObject group{{entry.key(), entry.value()}};
        if (validSnapshot(group)) {
            supported.insert(entry.key(), entry.value());
        }
    }
    return supported;
}

QJsonObject NativeProfileSettings::portable(const QJsonObject &snapshot) const
{
    QJsonObject groups;
    for (auto entry = snapshot.constBegin(); entry != snapshot.constEnd(); ++entry) {
        auto values = entry.value().toObject();
        values.remove(id);
        if (entry.key() == wallpaper) {
            if (values.value(plugin) != QJsonValue(focal)) {
                continue;
            }
            const QString location = values.value(image).toString();
            if (!location.isEmpty()) {
                const auto matched = std::find_if(wallpaperIds.cbegin(), wallpaperIds.cend(), [&location](const QString &key) {
                    return bundledWallpaperUrl(key) == location;
                });
                if (matched == wallpaperIds.cend()) {
                    continue;
                }
                values.insert(artwork, *matched);
            }
            values.remove(plugin);
            values.remove(image);
            values.remove(activity);
        } else if (entry.key() == motion) {
            values.remove(local);
        }
        groups.insert(entry.key(), values);
    }
    return groups;
}

QJsonObject NativeProfileSettings::applyValues(const QJsonObject &portable, const QJsonObject &before) const
{
    QJsonObject result;
    for (auto entry = portable.constBegin(); entry != portable.constEnd(); ++entry) {
        auto values = entry.value().toObject();
        const auto original = before.value(entry.key()).toObject();
        if (original.isEmpty()) {
            return {};
        }
        if (entry.key() == motion) {
            values.insert(local, original.value(factor) == values.value(factor) ? original.value(local) : values.value(factor));
        } else {
            values.insert(id, original.value(id));
        }
        if (entry.key() == wallpaper) {
            const QString identifier = values.take(artwork).toString();
            const QString location = identifier.isEmpty() ? QString() : bundledWallpaperUrl(identifier);
            if (!identifier.isEmpty() && (location.isEmpty() || !QFile::exists(QUrl(location).toLocalFile()))) {
                return {};
            }
            values.insert(activity, original.value(activity));
            values.insert(plugin, focal);
            values.insert(image, location);
        }
        result.insert(entry.key(), values);
    }
    return result;
}

bool NativeProfileSettings::change(const QJsonObject &before, const QJsonObject &after)
{
    m_error.clear();
    if (!validSnapshot(before) || !validSnapshot(after) || before.keys() != after.keys()) {
        m_error = tr("The native settings snapshot is incomplete.");
        return false;
    }

    // Validate every target before writing. A rollback can resume if some values already match the destination.
    const auto live = read();
    QJsonObject expected;
    QJsonObject requested;
    for (auto entry = before.constBegin(); entry != before.constEnd(); ++entry) {
        const auto actual = live.value(entry.key());
        const auto desired = after.value(entry.key());
        if (actual != desired) {
            if (actual != entry.value()) {
                m_error = tr("A Plasma setting changed since the preview. Your newer setting was preserved.");
                return false;
            }
            expected.insert(entry.key(), actual);
            requested.insert(entry.key(), desired);
        }
    }

    const auto oldMotion = expected.take(motion).toObject();
    const auto newMotion = requested.take(motion).toObject();
    const auto send = [this](const QJsonObject &from, const QJsonObject &to) {
        return from.isEmpty() || plasma({{QStringLiteral("expected"), from}, {QStringLiteral("choice"), to}})
            .value(QStringLiteral("status")) == QJsonValue(QStringLiteral("ok"));
    };
    if (!send(expected, requested)) {
        m_error = tr("Plasma did not confirm the dock, widget or wallpaper change.");
        return false;
    }
    if (!oldMotion.isEmpty() && !m_motion.applyProfileState(oldMotion, newMotion)) {
        send(requested, expected);
        m_error = tr("Plasma did not confirm the animation speed change.");
        return false;
    }
    const auto observed = read();
    for (auto entry = after.constBegin(); entry != after.constEnd(); ++entry) {
        if (observed.value(entry.key()) != entry.value()) {
            m_error = tr("A native setting did not retain the requested value.");
            return false;
        }
    }
    return true;
}

QString NativeProfileSettings::error() const
{
    return m_error;
}
