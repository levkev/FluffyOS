#include "motionsettings.h"

#include <KConfigGroup>
#include <QDBusConnection>
#include <QDBusMessage>
#include <cmath>

namespace
{
const QString groupName = QStringLiteral("KDE");
const QString setting = QStringLiteral("AnimationDurationFactor");
}

MotionSettings::MotionSettings(QObject *parent)
    : MotionSettings(QStringLiteral("kdeglobals"), parent)
{
    m_notifyPlasma = true;
}

MotionSettings::MotionSettings(const QString &filename, QObject *parent)
    : QObject(parent)
    , m_config(KSharedConfig::openConfig(filename))
    , m_watcher(KConfigWatcher::create(m_config))
{
    connect(m_watcher.get(), &KConfigWatcher::configChanged, this,
            [this](const KConfigGroup &group, const QByteArrayList &keys) {
        if (group.name() == groupName && keys.contains(setting.toUtf8())) {
            refresh();
        }
    });
    refresh();
}

double MotionSettings::factor() const
{
    return m_speed.factor;
}

bool MotionSettings::writable() const
{
    return m_writable;
}

bool MotionSettings::canUndo() const
{
    return m_previous.has_value();
}

QString MotionSettings::error() const
{
    return m_error;
}

MotionSettings::Speed MotionSettings::read()
{
    m_config->reparseConfiguration();
    const KConfigGroup effective(m_config, groupName);
    const KConfig userConfig(m_config->name(), KConfig::SimpleConfig);
    const KConfigGroup user(&userConfig, groupName);
    const double duration = effective.readEntry(setting, 1.0);
    const bool valid = std::isfinite(duration) && duration >= 0;
    m_writable = valid && !effective.isEntryImmutable(setting) && m_config->isConfigWritable(false);
    return Speed{valid ? duration : 1.0,
                 user.hasKey(setting) ? std::optional(user.readEntry(setting, 1.0)) : std::nullopt};
}

void MotionSettings::refresh()
{
    const auto current = read();
    if (current != m_speed) {
        m_previous.reset();
        m_speed = current;
    }
    emit changed();
}

bool MotionSettings::apply(double expected, double factor)
{
    if (!std::isfinite(factor) || factor < 0 || factor > 8 || expected != m_speed.factor) {
        return false;
    }
    if (factor == expected) {
        return true;
    }
    return save(m_speed, factor, true);
}

bool MotionSettings::undo()
{
    if (!m_previous) {
        return false;
    }
    return save(m_speed, m_previous->localFactor, false);
}

QJsonObject MotionSettings::profileState()
{
    refresh();
    if (!m_writable) {
        return {};
    }
    return {{QStringLiteral("factor"), m_speed.factor},
            {QStringLiteral("local"), m_speed.localFactor ? QJsonValue(*m_speed.localFactor) : QJsonValue(QJsonValue::Null)}};
}

bool MotionSettings::applyProfileState(const QJsonObject &expected, const QJsonObject &desired)
{
    if (profileState() != expected || desired.isEmpty()) {
        return false;
    }
    if (expected == desired) {
        return true;
    }
    const auto local = desired.value(QStringLiteral("local"));
    const auto value = local.isNull() ? std::nullopt : std::optional(local.toDouble());
    return save(m_speed, value, false) && profileState() == desired;
}

bool MotionSettings::write(std::optional<double> localFactor)
{
    KConfigGroup settings(m_config, groupName);
    if (localFactor) {
        settings.writeEntry(setting, *localFactor, KConfig::Notify);
    } else {
        settings.revertToDefault(setting, KConfig::Notify);
    }
    return m_config->sync();
}

bool MotionSettings::save(const Speed &expected, std::optional<double> localFactor, bool remember)
{
    // Keep a value snapshot. Re-reading updates the state that QML bindings observe.
    const auto before = expected;
    m_speed = read();
    if (m_speed != before) {
        m_previous.reset();
        m_error = tr("The animation speed changed in System Settings. Review the current value.");
    } else if (!m_writable || !write(localFactor)) {
        m_error = tr("The Plasma animation speed could not be saved.");
    } else {
        m_speed = read();
        m_previous = remember ? std::optional(before) : std::nullopt;
        m_error.clear();
        if (m_notifyPlasma) {
            // Plasma's Animations module uses this signal to refresh KWin and the platform theme.
            auto notification = QDBusMessage::createSignal(QStringLiteral("/KGlobalSettings"),
                QStringLiteral("org.kde.KGlobalSettings"), QStringLiteral("notifyChange"));
            notification.setArguments({3, 0});
            QDBusConnection::sessionBus().send(notification);
        }
    }
    emit changed();
    return m_error.isEmpty();
}
