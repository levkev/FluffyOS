#include "nativeprofilesettings.h"

#include "motionsettings.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusReply>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QMap>
#include <QRegularExpression>
#include <QStringList>
#include <QUrl>
#include <algorithm>
#include <cmath>

namespace
{
const QString dock = QStringLiteral("dock");
const QString layout = QStringLiteral("layout");
const QString statusPanel = QStringLiteral("status");
const QString pager = QStringLiteral("pager");
const QString widgets = QStringLiteral("widgets");
const QString wallpaper = QStringLiteral("wallpaper");
const QString artwork = QStringLiteral("artwork");
const QString placement = QStringLiteral("placement");
const QString wallpaperDirectory = QStringLiteral("file:///usr/share/wallpapers/FluffyOSPresets/");
const QMap<QString, QString> wallpaperFiles{
    {QStringLiteral("fluffy-neon-2"), QStringLiteral("bg-fluffy-neon-2.png")},
    {QStringLiteral("cyber-ice"), QStringLiteral("cyber-ice.webp")},
    {QStringLiteral("cyber-ice-2"), QStringLiteral("bg-cyber-ice-4.png")},
    {QStringLiteral("sakura-night"), QStringLiteral("sakura-night.webp")},
    {QStringLiteral("sakura-night-2"), QStringLiteral("bg-sakura-night-6.png")},
    {QStringLiteral("midnight-stealth"), QStringLiteral("midnight-stealth.webp")},
    {QStringLiteral("midnight-stealth-2"), QStringLiteral("bg-midnight-stealth-8.png")},
    {QStringLiteral("light"), QStringLiteral("bg-light-9.png")},
    {QStringLiteral("light-2"), QStringLiteral("bg-light-10.png")},
    {QStringLiteral("forest-green"), QStringLiteral("bg-foresty-green-11.png")},
    {QStringLiteral("forest-green-2"), QStringLiteral("bg-foresty-green-12.png")},
};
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

bool validWallpaperGeometry(const QJsonObject &values, int otherFields)
{
    const auto mode = values.value(placement);
    return values.size() == otherFields + (mode.isUndefined() ? 2 : 3)
        && (mode.isUndefined() || mode == QJsonValue(QStringLiteral("fit")) || mode == QJsonValue(QStringLiteral("centre")))
        && integer(values.value(QStringLiteral("x")), 0, 100) && integer(values.value(QStringLiteral("y")), 0, 100);
}

bool validWallpaperSnapshot(const QJsonObject &values)
{
    static const QRegularExpression pluginName(QStringLiteral("^[A-Za-z0-9_.-]{1,128}$"));
    const QString localImage = values.value(image).toString();
    return values.value(activity).isString() && !values.value(activity).toString().isEmpty()
        && pluginName.match(values.value(plugin).toString()).hasMatch() && values.value(image).isString()
        && (localImage.isEmpty() || (localImage.size() <= 4096 && QUrl(localImage).isLocalFile()
                                    && QUrl(localImage).host().isEmpty()))
        && validWallpaperGeometry(values, 3);
}

bool validId(const QJsonValue &value)
{
    return integer(value, 0, 1000000000);
}

bool validPanelSnapshot(const QJsonObject &panel)
{
    static const QStringList edges{QStringLiteral("top"), QStringLiteral("bottom"),
        QStringLiteral("left"), QStringLiteral("right")};
    static const QStringList lengths{QStringLiteral("fit"), QStringLiteral("fill"), QStringLiteral("custom")};
    static const QStringList alignments{QStringLiteral("left"), QStringLiteral("center"), QStringLiteral("right")};
    static const QStringList visibility{QStringLiteral("none"), QStringLiteral("autohide"),
        QStringLiteral("dodgewindows"), QStringLiteral("windowsgobelow")};
    const auto length = panel.value(QStringLiteral("length")).toString();
    const auto custom = panel.value(QStringLiteral("custom"));
    const auto bounds = custom.toObject();
    const auto minimum = bounds.value(QStringLiteral("minimum"));
    const auto maximum = bounds.value(QStringLiteral("maximum"));
    const bool validBounds = length == QStringLiteral("custom")
        ? bounds.size() == 2 && integer(minimum, 1, 32768) && integer(maximum, minimum.toInt(), 32768)
        : custom.isNull();
    return panel.size() == 9 && validId(panel.value(id)) && edges.contains(panel.value(QStringLiteral("edge")).toString())
        && lengths.contains(length) && alignments.contains(panel.value(QStringLiteral("alignment")).toString())
        && visibility.contains(panel.value(QStringLiteral("hiding")).toString()) && validBounds
        && panel.value(QStringLiteral("floating")).isBool() && integer(panel.value(QStringLiteral("size")), 1, 1024)
        && integer(panel.value(QStringLiteral("offset")), -32768, 32768);
}

bool validLayoutSnapshot(const QJsonObject &values)
{
    const auto widgetStates = values.value(widgets).toObject();
    if (values.size() != 10 || !values.value(widgets).isObject() || !validPanelSnapshot(values.value(dock).toObject())
        || !validPanelSnapshot(values.value(statusPanel).toObject())
        || values.value(activity).toString().isEmpty() || !integer(values.value(QStringLiteral("screen")), 0, 128)
        || !integer(values.value(QStringLiteral("grid")), 1, 128)) {
        return false;
    }
    for (const auto &key : {pager, QStringLiteral("customPager")}) {
        if (!values.value(key).isBool()) return false;
    }
    for (const auto &key : {QStringLiteral("dockWidgets"), QStringLiteral("statusWidgets")}) {
        const auto list = values.value(key).toArray();
        if (!values.value(key).isArray() || !std::all_of(list.cbegin(), list.cend(), validId)) return false;
    }
    const QStringList known{QStringLiteral("navigation"), QStringLiteral("identity"), QStringLiteral("cards")};
    for (auto entry = widgetStates.constBegin(); entry != widgetStates.constEnd(); ++entry) {
        const auto widget = entry.value().toObject();
        if (!known.contains(entry.key()) || widget.size() != 2 || !validId(widget.value(id))
            || !widget.value(QStringLiteral("hidden")).isBool()) return false;
    }
    return true;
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
            || (group == wallpaper && validWallpaperGeometry(values, values.contains(artwork) ? 1 : 0)
                && (!values.contains(artwork) || wallpaperFiles.contains(values.value(artwork).toString())))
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
    const auto file = wallpaperFiles.value(identifier);
    return file.isEmpty() ? QString() : wallpaperDirectory + file;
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
              || (group == wallpaper && validWallpaperSnapshot(values)) || (group == layout && validLayoutSnapshot(values)))) {
            return false;
        }
    }
    return !groups.isEmpty();
}

QJsonObject NativeProfileSettings::layoutChoice(const QJsonObject &before, const QString &preset, bool showClassicCards)
{
    const bool classic = preset == QStringLiteral("classic");
    const bool studio = preset == QStringLiteral("studio");
    const bool minimal = preset == QStringLiteral("minimal");
    if (!(classic || studio || minimal || preset == QStringLiteral("fluffy"))
        || !validSnapshot({{layout, before}})) {
        return {};
    }
    const int grid = before.value(QStringLiteral("grid")).toInt();
    const auto panel = [](QJsonObject values, const QString &edge, const QString &alignment,
                          bool fill, bool floating, int size) {
        values.insert(QStringLiteral("edge"), edge);
        values.insert(QStringLiteral("alignment"), alignment);
        values.insert(QStringLiteral("length"), fill ? QStringLiteral("fill") : QStringLiteral("fit"));
        values.insert(QStringLiteral("floating"), floating);
        values.insert(QStringLiteral("hiding"), QStringLiteral("none"));
        values.insert(QStringLiteral("size"), size);
        values.insert(QStringLiteral("offset"), 0);
        values.insert(QStringLiteral("custom"), QJsonValue::Null);
        return values;
    };
    auto choice = before;
    choice.insert(dock, panel(before.value(dock).toObject(), QStringLiteral("bottom"),
        classic ? QStringLiteral("left") : QStringLiteral("center"), classic, !classic,
        std::max(28, classic ? qRound(2.5 * grid) : grid * 3)));
    choice.insert(statusPanel, panel(before.value(statusPanel).toObject(),
        classic ? QStringLiteral("bottom") : QStringLiteral("top"),
        studio ? QStringLiteral("left") : QStringLiteral("right"), studio, !studio && !classic,
        classic ? choice.value(dock).toObject().value(QStringLiteral("size")).toInt()
                : std::max(24, studio ? qRound(1.5 * grid) : grid * 2)));
    choice.insert(pager, studio && !before.value(QStringLiteral("customPager")).toBool());
    auto desktopWidgets = before.value(widgets).toObject();
    for (const auto &key : desktopWidgets.keys()) {
        auto widget = desktopWidgets.value(key).toObject();
        widget.insert(QStringLiteral("hidden"), minimal || (classic && !showClassicCards));
        desktopWidgets.insert(key, widget);
    }
    choice.insert(widgets, desktopWidgets);
    return choice;
}

QJsonObject NativeProfileSettings::plasma(const QJsonObject &operation) const
{
    QFile adapter(QStringLiteral(":/fluffyos/native-profile.js"));
    QFile dockScript(QStringLiteral(":/fluffyos/dock-layout.js"));
    QFile layoutScript(QStringLiteral(":/fluffyos/layout-presets.js"));
    if (!adapter.open(QIODevice::ReadOnly) || !dockScript.open(QIODevice::ReadOnly) || !layoutScript.open(QIODevice::ReadOnly)) {
        return {};
    }
    auto message = QDBusMessage::createMethodCall(QStringLiteral("org.kde.plasmashell"),
        QStringLiteral("/PlasmaShell"), QStringLiteral("org.kde.PlasmaShell"), QStringLiteral("evaluateScript"));
    const QString arguments = QString::fromUtf8(QJsonDocument(operation).toJson(QJsonDocument::Compact));
    message.setArguments({QStringLiteral("print(JSON.stringify(%1(%2, %3, %4)));")
        .arg(QString::fromUtf8(adapter.readAll()), QString::fromUtf8(dockScript.readAll()), arguments,
             QString::fromUtf8(layoutScript.readAll()))});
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
        if (entry.key() == layout) continue;
        auto values = entry.value().toObject();
        values.remove(id);
        if (entry.key() == wallpaper) {
            if (values.value(plugin) != QJsonValue(focal)) {
                continue;
            }
            const QString location = values.value(image).toString();
            if (!location.isEmpty() && location != bundledWallpaperUrl(QString())) {
                if (!location.startsWith(wallpaperDirectory)) {
                    continue;
                }
                const auto identifier = wallpaperFiles.key(location.mid(wallpaperDirectory.size()));
                if (identifier.isEmpty()) {
                    continue;
                }
                values.insert(artwork, identifier);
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
    m_needsRollback = false;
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
        return from.isEmpty() ? QStringLiteral("ok")
            : plasma({{QStringLiteral("expected"), from}, {QStringLiteral("choice"), to}})
                  .value(QStringLiteral("status")).toString();
    };
    const auto result = send(expected, requested);
    if (result != QStringLiteral("ok")) {
        m_needsRollback = result != QStringLiteral("conflict") && result != QStringLiteral("rejected");
        m_error = tr("Plasma did not confirm the dock, widget or wallpaper change.");
        return false;
    }
    m_needsRollback = !requested.isEmpty() || !newMotion.isEmpty();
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

bool NativeProfileSettings::needsRollback() const
{
    return m_needsRollback;
}

QString NativeProfileSettings::error() const
{
    return m_error;
}
