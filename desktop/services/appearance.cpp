#include "appearance.h"

#include <KConfigGroup>
#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QJsonDocument>
#include <QLockFile>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QUuid>
#include <algorithm>
#include <cmath>

namespace
{
const QString primary = QStringLiteral("primary");
const QString accentKey = QStringLiteral("accent");
const QString secondary = QStringLiteral("secondary");
const QString tertiary = QStringLiteral("tertiary");
const QString material = QStringLiteral("material");
const QString tinted = QStringLiteral("tinted");
const QString solid = QStringLiteral("solid");
const QString gradient = QStringLiteral("gradient");
const QString opacity = QStringLiteral("cardOpacity");
const QString radius = QStringLiteral("cardRadius");
const QString tint = QStringLiteral("cardTint");
const QString density = QStringLiteral("density");
const QString presence = QStringLiteral("presence");
const QString quietKey = QStringLiteral("quiet");
const QString systemTint = QStringLiteral("system");
constexpr double cardTextTarget = 4.5;

double linearChannel(double channel)
{
    return channel <= 0.04045 ? channel / 12.92 : std::pow((channel + 0.055) / 1.055, 2.4);
}

double luminance(double red, double green, double blue)
{
    return 0.2126 * linearChannel(red) + 0.7152 * linearChannel(green) + 0.0722 * linearChannel(blue);
}

bool isAccent(const QString &key)
{
    return key == primary || key == secondary || key == tertiary;
}

bool validValue(const QString &key, const QJsonValue &value)
{
    if (key == opacity || key == radius) {
        const int minimum = key == opacity ? 82 : 0;
        const int maximum = key == opacity ? 100 : 24;
        return value.isDouble() && value.toInt(-1) >= minimum && value.toInt(-1) <= maximum;
    }
    if (!value.isString()) {
        return false;
    }
    const auto text = value.toString();
    if (key == material) {
        return text == tinted || text == solid;
    }
    if (key == tint) {
        return text == systemTint || text == QStringLiteral("ice")
            || text == QStringLiteral("plum") || text == QStringLiteral("graphite")
            || text == QStringLiteral("forest");
    }
    if (key == density) {
        return text == QStringLiteral("compact") || text == QStringLiteral("comfortable")
            || text == QStringLiteral("spacious");
    }
    if (key == presence) {
        return text == QStringLiteral("subtle") || text == QStringLiteral("signature")
            || text == QStringLiteral("showcase");
    }
    if (key == gradient) {
        return text == QStringLiteral("right") || text == QStringLiteral("left")
            || text == QStringLiteral("down") || text == QStringLiteral("up")
            || text == QStringLiteral("off");
    }
    static const QRegularExpression hex(QStringLiteral("^#[0-9a-fA-F]{6}$"));
    return isAccent(key) && hex.match(text).hasMatch();
}

bool validOverrides(const QJsonObject &overrides)
{
    for (auto entry = overrides.constBegin(); entry != overrides.constEnd(); ++entry) {
        if (!validValue(entry.key(), entry.value())) {
            return false;
        }
    }
    return true;
}

QJsonObject readPalette(const QString &resource)
{
    QFile preset(resource);
    if (!preset.open(QIODevice::ReadOnly)) {
        qFatal("A built-in FluffyOS palette is missing.");
    }
    const auto palette = QJsonDocument::fromJson(preset.readAll()).object();
    const auto values = palette.value(accentKey).toObject();
    if (values.size() != 3 || !values.contains(primary) || !values.contains(secondary) || !values.contains(tertiary)
        || !validOverrides(values)) {
        qFatal("A built-in FluffyOS accent palette is invalid.");
    }
    return palette;
}

QJsonObject presetDefaults()
{
    auto values = readPalette(QStringLiteral(":/fluffyos/fluffy-neon-palette.json")).value(accentKey).toObject();
    values.insert(material, tinted);
    values.insert(gradient, QStringLiteral("right"));
    values.insert(opacity, 89);
    values.insert(radius, 8);
    values.insert(tint, systemTint);
    values.insert(density, QStringLiteral("comfortable"));
    values.insert(presence, QStringLiteral("signature"));
    if (values.size() != 10 || !validOverrides(values)) {
        qFatal("The built-in Fluffy Neon palette is invalid.");
    }
    return values;
}

QVariantMap dawnOverrides()
{
    const auto palette = readPalette(QStringLiteral(":/fluffyos/fluffy-dawn-palette.json"));
    const auto paper = palette.value(QStringLiteral("surface")).toObject().value(QStringLiteral("base"));
    const auto ink = palette.value(QStringLiteral("text")).toObject().value(primary);
    if (!validValue(primary, paper) || !validValue(primary, ink)) {
        qFatal("The built-in Fluffy Dawn card colours are invalid.");
    }
    auto overrides = palette.value(accentKey).toObject().toVariantMap();
    overrides.insert(QStringLiteral("cardBackground"), paper.toString());
    overrides.insert(QStringLiteral("cardForeground"), ink.toString());
    return overrides;
}
}

AppearanceSettings::AppearanceSettings(QObject *parent)
    : AppearanceSettings(QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
                             + QStringLiteral("/fluffyos"), parent)
{
}

AppearanceSettings::AppearanceSettings(const QString &directory, QObject *parent)
    : AppearanceSettings(directory, QStringLiteral("kdeglobals"), parent)
{
}

AppearanceSettings::AppearanceSettings(const QString &directory, const QString &schemeConfig, QObject *parent)
    : QObject(parent)
    , m_directory(directory)
    , m_file(QDir(directory).filePath(QStringLiteral("appearance.json")))
    , m_defaults(presetDefaults())
    , m_contrastAccent(readPalette(QStringLiteral(":/fluffyos/fluffy-high-contrast-palette.json")).value(accentKey).toObject())
    , m_lightOverrides(dawnOverrides())
    , m_schemeWatcher(KConfigWatcher::create(KSharedConfig::openConfig(schemeConfig)))
{
    connect(m_schemeWatcher.get(), &KConfigWatcher::configChanged, this,
            [this](const KConfigGroup &group, const QByteArrayList &keys) {
        if (group.name() == QStringLiteral("General") && keys.contains("ColorScheme")) {
            reloadScheme();
        }
    });
    if (auto *app = qobject_cast<QGuiApplication *>(QCoreApplication::instance())) {
        connect(app, &QGuiApplication::paletteChanged, this, &AppearanceSettings::reloadScheme);
    }
    reloadScheme();
    connect(&m_watcher, &QFileSystemWatcher::directoryChanged, this, &AppearanceSettings::reload);
    if (QDir().mkpath(m_directory)) {
        m_watcher.addPath(m_directory);
    }
    reload();
}

QVariantMap AppearanceSettings::current() const
{
    auto effective = m_defaults;
    for (auto entry = m_state.overrides.constBegin(); entry != m_state.overrides.constEnd(); ++entry) {
        effective.insert(entry.key(), entry.value());
    }
    return effective.toVariantMap();
}

QVariantMap AppearanceSettings::effective() const
{
    auto values = current();
    if (quiet()) {
        values.insert(presence, QStringLiteral("subtle"));
    }
    const auto overrides = schemeOverrides();
    for (auto entry = overrides.constBegin(); entry != overrides.constEnd(); ++entry) {
        values.insert(entry.key(), entry.value());
    }
    return values;
}

QVariantMap AppearanceSettings::schemeOverrides() const
{
    if (lightScheme()) {
        return m_lightOverrides;
    }
    if (highContrast()) {
        auto overrides = m_contrastAccent.toVariantMap();
        overrides.insert(material, solid);
        overrides.insert(tint, systemTint);
        overrides.insert(gradient, QStringLiteral("off"));
        return overrides;
    }
    return {};
}

QVariantMap AppearanceSettings::cardTextStyle(const QColor &text, const QColor &surface) const
{
    const double opacity = surface.alphaF();
    const double red = surface.redF() * opacity;
    const double green = surface.greenF() * opacity;
    const double blue = surface.blueF() * opacity;
    const double backdrop = 1.0 - opacity;
    // Black and white bound the luminance of every sRGB backdrop after blending.
    const double darkest = luminance(red, green, blue);
    const double lightest = luminance(red + backdrop, green + backdrop, blue + backdrop);
    const auto minimumContrast = [darkest, lightest](const QColor &foreground) {
        const double ink = luminance(foreground.redF(), foreground.greenF(), foreground.blueF());
        const double background = std::clamp(ink, darkest, lightest);
        return (std::max(ink, background) + 0.05) / (std::min(ink, background) + 0.05);
    };

    QColor foreground = text;
    foreground.setAlpha(255);
    double ratio = minimumContrast(foreground);
    if (ratio < cardTextTarget) {
        const double darkText = minimumContrast(Qt::black);
        const double lightText = minimumContrast(Qt::white);
        foreground = darkText >= lightText ? Qt::black : Qt::white;
        ratio = std::max(darkText, lightText);
    }
    return {{QStringLiteral("foreground"), foreground},
            {QStringLiteral("ratio"), ratio},
            {QStringLiteral("meetsTarget"), ratio >= cardTextTarget}};
}

bool AppearanceSettings::highContrast() const
{
    return m_scheme == Scheme::HighContrast;
}

bool AppearanceSettings::lightScheme() const
{
    return m_scheme == Scheme::Dawn;
}

bool AppearanceSettings::quiet() const
{
    return m_state.quiet;
}

void AppearanceSettings::reloadScheme()
{
    const auto config = m_schemeWatcher->config();
    config->reparseConfiguration();
    const KConfigGroup general(config, QStringLiteral("General"));
    const auto name = general.readEntry("ColorScheme", QString());
    const auto scheme = name == QStringLiteral("FluffyDawn") ? Scheme::Dawn
        : name == QStringLiteral("FluffyHighContrast") ? Scheme::HighContrast : Scheme::Default;
    if (m_scheme != scheme) {
        m_scheme = scheme;
        emit changed();
    }
}

QVariantMap AppearanceSettings::defaults() const
{
    return m_defaults.toVariantMap();
}

QString AppearanceSettings::revision() const
{
    return m_state.revision;
}

bool AppearanceSettings::canUndo() const
{
    return m_state.previous.has_value();
}

bool AppearanceSettings::canRestoreProfile() const
{
    return m_state.previousProfile.has_value();
}

QString AppearanceSettings::error() const
{
    return m_error;
}

std::optional<AppearanceSettings::State> AppearanceSettings::read() const
{
    QFile file(m_file);
    if (!file.exists()) {
        return State{};
    }
    if (!file.open(QIODevice::ReadOnly) || file.size() > 16384) {
        return std::nullopt;
    }
    auto settings = QJsonDocument::fromJson(file.readAll()).object();
    const auto quiet = settings.take(quietKey);
    const auto version = settings.value(QStringLiteral("schemaVersion"));
    const auto preset = settings.value(QStringLiteral("presetId"));
    const auto revision = settings.value(QStringLiteral("revision")).toString();
    const auto overrides = settings.value(QStringLiteral("overrides"));
    const auto previous = settings.value(QStringLiteral("previous"));
    const bool hasProfile = version == QJsonValue(3);
    const auto previousProfile = settings.value(QStringLiteral("previousProfile"));
    if (settings.size() != (hasProfile ? 6 : 5)
        || (!quiet.isUndefined() && !quiet.isBool())
        || (!hasProfile && version != QJsonValue(1) && version != QJsonValue(2))
        || (hasProfile && (!previousProfile.isObject() || !validProfileValues(previousProfile.toObject())))
        || preset != QJsonValue(QStringLiteral("fluffy-neon"))
        || QUuid::fromString(revision).isNull() || !overrides.isObject()
        || !validOverrides(overrides.toObject()) || (!previous.isNull() && !previous.isObject())
        || (previous.isObject() && !validOverrides(previous.toObject()))) {
        return std::nullopt;
    }
    return State{revision, overrides.toObject(),
                 previous.isObject() ? std::optional(previous.toObject()) : std::nullopt,
                 hasProfile ? std::optional(previousProfile.toObject()) : std::nullopt, quiet.toBool()};
}

void AppearanceSettings::accept(const State &state)
{
    if (m_state.revision == state.revision && m_state.overrides == state.overrides
        && m_state.previous == state.previous && m_state.previousProfile == state.previousProfile
        && m_state.quiet == state.quiet) {
        return;
    }
    m_state = state;
    emit changed();
}

void AppearanceSettings::setError(const QString &message)
{
    if (m_error != message) {
        m_error = message;
        emit errorChanged();
    }
}

void AppearanceSettings::clearError()
{
    setError({});
}

void AppearanceSettings::reload()
{
    if (const auto state = read()) {
        accept(*state);
    } else {
        setError(tr("The saved appearance is unreadable or from an unsupported version."));
    }
}

bool AppearanceSettings::validProfileValues(const QJsonObject &values)
{
    return !values.isEmpty() && validOverrides(values);
}

bool AppearanceSettings::apply(const QString &expectedRevision, const QVariantMap &choice)
{
    const auto values = QJsonObject::fromVariantMap(choice);
    if (values.size() != m_defaults.size() || !validProfileValues(values)) {
        setError(tr("Check the accent colours, gradient direction and card settings."));
        return false;
    }
    return change(expectedRevision, Change::Apply, values);
}

bool AppearanceSettings::undo(const QString &expectedRevision)
{
    return change(expectedRevision, Change::Undo);
}

bool AppearanceSettings::setQuiet(const QString &expectedRevision, bool enabled)
{
    return change(expectedRevision, enabled ? Change::EnableQuiet : Change::DisableQuiet);
}

bool AppearanceSettings::applyProfile(const QString &expectedRevision, const QJsonObject &values)
{
    if (!validProfileValues(values)) {
        setError(tr("The profile contains unsupported appearance settings."));
        return false;
    }
    return change(expectedRevision, Change::ImportProfile, values);
}

bool AppearanceSettings::restoreProfile(const QString &expectedRevision)
{
    return change(expectedRevision, Change::RestoreProfile);
}

void AppearanceSettings::setOverrides(QJsonObject &overrides, const QJsonObject &values) const
{
    for (auto entry = values.constBegin(); entry != values.constEnd(); ++entry) {
        const auto key = entry.key();
        const QJsonValue value = isAccent(key) ? QJsonValue(entry.value().toString().toUpper()) : entry.value();
        if (value == m_defaults.value(key)) {
            overrides.remove(key);
        } else {
            overrides.insert(key, value);
        }
    }
}

bool AppearanceSettings::change(const QString &expectedRevision, Change mode, const QJsonObject &values)
{
    setError({});
    if (!QDir().mkpath(m_directory)) {
        setError(tr("The FluffyOS configuration folder is unavailable."));
        return false;
    }
    if (!m_watcher.directories().contains(m_directory)) {
        m_watcher.addPath(m_directory);
    }
    QLockFile lock(m_file + QStringLiteral(".lock"));
    if (!lock.tryLock()) {
        setError(tr("Another window is saving appearance settings. Try again."));
        return false;
    }
    const auto stored = read();
    if (!stored) {
        setError(tr("The saved appearance is unreadable or from an unsupported version."));
        return false;
    }
    if (stored->revision != expectedRevision) {
        accept(*stored);
        setError(tr("Appearance settings changed in another window. Reload the preview before applying."));
        return false;
    }
    State next = *stored;
    switch (mode) {
    case Change::Apply:
        setOverrides(next.overrides, values);
        break;
    case Change::ImportProfile: {
        setOverrides(next.overrides, values);
        if (next.overrides != stored->overrides) {
            QJsonObject snapshot;
            for (auto entry = values.constBegin(); entry != values.constEnd(); ++entry) {
                const auto existing = stored->overrides.value(entry.key());
                snapshot.insert(entry.key(), existing.isUndefined() ? m_defaults.value(entry.key()) : existing);
            }
            next.previousProfile = snapshot;
        }
        break;
    }
    case Change::Undo:
        if (!stored->previous) {
            return true;
        }
        next.overrides = *stored->previous;
        next.previous.reset();
        break;
    case Change::RestoreProfile:
        if (!stored->previousProfile) {
            return true;
        }
        setOverrides(next.overrides, *stored->previousProfile);
        next.previousProfile.reset();
        break;
    case Change::EnableQuiet:
    case Change::DisableQuiet:
        next.quiet = mode == Change::EnableQuiet;
        break;
    }
    if (next.overrides == stored->overrides && next.previousProfile == stored->previousProfile
        && next.previous == stored->previous && next.quiet == stored->quiet) {
        return true;
    }
    if (mode != Change::Undo && next.overrides != stored->overrides) {
        next.previous = stored->overrides;
    }

    next.revision = QUuid::createUuid().toString(QUuid::WithoutBraces);
    QJsonObject data{{QStringLiteral("schemaVersion"), next.previousProfile ? 3 : 2},
                     {QStringLiteral("presetId"), QStringLiteral("fluffy-neon")},
                     {QStringLiteral("revision"), next.revision},
                     {QStringLiteral("overrides"), next.overrides},
                     {QStringLiteral("previous"), next.previous ? QJsonValue(*next.previous) : QJsonValue(QJsonValue::Null)}};
    if (next.previousProfile) {
        data.insert(QStringLiteral("previousProfile"), *next.previousProfile);
    }
    if (next.quiet) {
        data.insert(quietKey, true);
    }
    const auto bytes = QJsonDocument(data).toJson();
    QSaveFile file(m_file);
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit()) {
        setError(tr("Appearance settings could not be saved."));
        return false;
    }
    accept(next);
    return true;
}
