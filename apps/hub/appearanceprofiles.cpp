#include "appearanceprofiles.h"

#include "appearance.h"
#include "nativeprofilesettings.h"

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusReply>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QLockFile>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QStringList>
#include <QUuid>
#include <algorithm>

namespace
{
constexpr qsizetype maximumBytes = 16384;
const QStringList paletteKeys{QStringLiteral("primary"), QStringLiteral("secondary"),
                              QStringLiteral("tertiary"), QStringLiteral("gradient")};
const QStringList cardKeys{QStringLiteral("material"), QStringLiteral("cardOpacity"), QStringLiteral("cardRadius")};
const QString tint = QStringLiteral("cardTint");
const QString density = QStringLiteral("density");
const QString presence = QStringLiteral("presence");
const QString systemTint = QStringLiteral("system");
const QString wallpaper = QStringLiteral("wallpaper");
const QString layout = QStringLiteral("layout");
const QString artwork = QStringLiteral("artwork");
const QString placement = QStringLiteral("placement");
const QString preset = QStringLiteral("fluffy-neon");

QJsonObject select(const QJsonObject &values, const QStringList &keys)
{
    QJsonObject result;
    for (const auto &key : keys) {
        if (const auto value = values.value(key); !value.isUndefined()) {
            result.insert(key, value);
        }
    }
    return result;
}

QJsonObject combine(QJsonObject values, const QJsonObject &additional)
{
    for (auto entry = additional.constBegin(); entry != additional.constEnd(); ++entry) {
        values.insert(entry.key(), entry.value());
    }
    return values;
}

bool validGroup(const QJsonObject &group, const QStringList &keys)
{
    return group.size() == keys.size() && select(group, keys) == group
        && AppearanceSettings::validProfileValues(group);
}

bool validName(const QString &name)
{
    if (name.isEmpty() || name != name.trimmed() || name.size() > 64) {
        return false;
    }
    return std::none_of(name.cbegin(), name.cend(), [](QChar character) {
        const auto category = character.category();
        return category == QChar::Other_Control || category == QChar::Other_Format
            || category == QChar::Separator_Line || category == QChar::Separator_Paragraph;
    });
}

bool validVersion(const QJsonValue &value, bool allowEmpty = false)
{
    if (!value.isString()) {
        return false;
    }
    const QString version = value.toString();
    static const QRegularExpression pattern(QStringLiteral("^[0-9]+(?:[.+~-][A-Za-z0-9]+)*$"));
    return (allowEmpty && version.isEmpty()) || (version.size() <= 40 && pattern.match(version).hasMatch());
}

QString plasmaVersion()
{
    auto message = QDBusMessage::createMethodCall(QStringLiteral("org.kde.plasmashell"),
        QStringLiteral("/PlasmaShell"), QStringLiteral("org.kde.PlasmaShell"), QStringLiteral("evaluateScript"));
    message.setArguments({QStringLiteral("print(applicationVersion)")});
    const QDBusReply<QString> reply = QDBusConnection::sessionBus().call(message, QDBus::Block, 750);
    const QString version = reply.isValid() ? reply.value().trimmed() : QString();
    return validVersion(version) ? version : QString();
}
}

AppearanceProfiles::AppearanceProfiles(AppearanceSettings &appearance, NativeProfileSettings *native, QObject *parent)
    : QObject(parent)
    , m_appearance(appearance)
    , m_native(native)
    , m_checkpointPath(QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
                           + QStringLiteral("/fluffyos/profile-native-restore.json"))
{
    connect(&m_appearance, &AppearanceSettings::changed, this, &AppearanceProfiles::changed);
    m_confirmation.setSingleShot(true);
    m_confirmation.setInterval(15000);
    connect(&m_confirmation, &QTimer::timeout, this, [this] { restore(m_appearance.revision()); });
    if (m_native && canRestoreLayout() && checkpoint().value(QStringLiteral("pending")).toBool()) {
        QTimer::singleShot(0, this, [this] { restore(m_appearance.revision()); });
    }
}

QVariantMap AppearanceProfiles::nativePreview() const
{
    return m_nativePreview.toVariantMap();
}

QUrl AppearanceProfiles::wallpaperPreview() const
{
    if (!m_nativePreview.contains(wallpaper)) {
        return {};
    }
    const QUrl url(NativeProfileSettings::bundledWallpaperUrl(m_nativePreview.value(wallpaper).toObject().value(artwork).toString()));
    return QFile::exists(url.toLocalFile()) ? url : QUrl();
}

QStringList AppearanceProfiles::availableNativeGroups() const
{
    return m_nativeBefore.keys();
}

bool AppearanceProfiles::canRestore() const
{
    return m_appearance.canRestoreProfile() || (m_native && QFile::exists(m_checkpointPath));
}

bool AppearanceProfiles::canRestoreLayout() const
{
    return m_native && checkpoint().value(QStringLiteral("after")).toObject().contains(layout);
}

bool AppearanceProfiles::pending() const
{
    return m_confirmation.isActive();
}

QVariantMap AppearanceProfiles::preview() const
{
    return combine(combine(m_palette, m_cards), m_preferences).toVariantMap();
}

QString AppearanceProfiles::name() const
{
    return m_name;
}

QString AppearanceProfiles::message() const
{
    return m_message;
}

bool AppearanceProfiles::hasError() const
{
    return m_error;
}

void AppearanceProfiles::clear()
{
    m_palette = {};
    m_cards = {};
    m_preferences = {};
    m_nativePreview = {};
    m_nativeBefore = {};
    m_name.clear();
    m_revision.clear();
    finish({});
}

bool AppearanceProfiles::fail(const QString &message)
{
    m_message = message;
    m_error = true;
    emit changed();
    return false;
}

void AppearanceProfiles::finish(const QString &message)
{
    m_message = message;
    m_error = false;
    emit changed();
}

bool AppearanceProfiles::load(const QUrl &url)
{
    clear();
    const QFileInfo info(url.toLocalFile());
    QFile file(info.absoluteFilePath());
    if (!url.isLocalFile() || !url.host().isEmpty() || info.isSymLink() || !info.isFile()
        || !file.open(QIODevice::ReadOnly)) {
        return fail(tr("Choose a readable local profile file."));
    }
    const QByteArray bytes = file.read(maximumBytes + 1);
    if (bytes.size() > maximumBytes || !file.atEnd()) {
        return fail(tr("The profile exceeds the allowed size."));
    }
    const auto root = QJsonDocument::fromJson(bytes).object();
    const auto source = root.value(QStringLiteral("source")).toObject();
    auto groups = root.value(QStringLiteral("groups")).toObject();
    const auto spacing = groups.take(density);
    const auto character = groups.take(presence);
    const auto palette = groups.value(QStringLiteral("palette")).toObject();
    const auto cards = groups.value(QStringLiteral("cards")).toObject();
    const auto displayName = root.value(QStringLiteral("displayName")).toString();
    const auto version = root.value(QStringLiteral("schemaVersion"));
    const auto native = groups.value(QStringLiteral("native")).toObject();
    const bool includesPlacement = version == QJsonValue(6);
    const bool includesPresence = version == QJsonValue(5) || includesPlacement;
    const bool includesDensity = version == QJsonValue(4) || includesPresence;
    const bool currentFormat = version == QJsonValue(3) || includesDensity;
    const bool validDensity = includesDensity ? validGroup(spacing.toObject(), {density}) : spacing.isUndefined();
    const bool validPresence = includesPresence ? validGroup(character.toObject(), {presence}) : character.isUndefined();
    const bool baseOnly = (version == QJsonValue(1) || currentFormat) && groups.size() == 2;
    const bool withNative = (version == QJsonValue(2) || currentFormat) && groups.size() == 3
        && NativeProfileSettings::validPortable(native)
        && (includesPlacement || !native.value(wallpaper).toObject().contains(placement))
        && (currentFormat || !native.value(wallpaper).toObject().contains(artwork));
    const auto expectedCards = currentFormat && cards.contains(tint) ? cardKeys + QStringList{tint} : cardKeys;
    if (root.size() != 6 || (!baseOnly && !withNative) || !validDensity || !validPresence
        || QUuid::fromString(root.value(QStringLiteral("profileId")).toString()).isNull()
        || root.value(QStringLiteral("presetId")) != QJsonValue(preset) || !validName(displayName)
        || source.size() != 2 || !validVersion(source.value(QStringLiteral("fluffyOS")))
        || !validVersion(source.value(QStringLiteral("plasma")), true)
        || !validGroup(palette, paletteKeys) || !validGroup(cards, expectedCards)) {
        return fail(tr("This file does not match a supported FluffyOS appearance profile."));
    }

    stage(displayName, palette, cards, withNative ? native : QJsonObject(), combine(spacing.toObject(), character.toObject()));
    return true;
}

bool AppearanceProfiles::loadPreset(const QString &identifier, bool alternateWallpaper)
{
    clear();
    QFile file(QStringLiteral(":/fluffyos/appearance-presets.json"));
    if (!file.open(QIODevice::ReadOnly)) {
        return fail(tr("This appearance preset is unavailable."));
    }
    const auto definition = QJsonDocument::fromJson(file.readAll()).object().value(identifier).toObject();
    const auto name = definition.value(QStringLiteral("name")).toString();
    const auto values = identifier == preset ? QJsonObject::fromVariantMap(m_appearance.defaults())
                                             : definition.value(QStringLiteral("values")).toObject();
    const auto palette = select(values, paletteKeys);
    const auto cards = select(values, cardKeys + QStringList{tint});
    QJsonObject focus{{QStringLiteral("x"), 50}, {QStringLiteral("y"), 50}};
    if (alternateWallpaper || identifier != preset) {
        focus.insert(artwork, alternateWallpaper ? identifier + QStringLiteral("-2") : identifier);
    }
    const QJsonObject native{{wallpaper, focus}};
    if (!validName(name) || !validGroup(palette, paletteKeys)
        || !validGroup(cards, cardKeys + QStringList{tint}) || !NativeProfileSettings::validPortable(native)) {
        return fail(tr("This appearance preset is unavailable."));
    }
    stage(name, palette, cards, native);
    return true;
}

bool AppearanceProfiles::loadLayout(const QString &identifier, bool showClassicWidgets)
{
    if (pending()) {
        return false;
    }
    clear();
    const auto before = m_native ? m_native->read().value(layout).toObject() : QJsonObject();
    const auto choice = NativeProfileSettings::layoutChoice(before, identifier, showClassicWidgets);
    if (choice.isEmpty()) {
        return fail(tr("This layout is unavailable for the current Plasma panels."));
    }
    m_name = identifier;
    m_revision = m_appearance.revision();
    m_nativePreview = {{layout, choice}};
    m_nativeBefore = {{layout, before}};
    finish({});
    return true;
}

bool AppearanceProfiles::applyLayout()
{
    if (!m_nativePreview.contains(layout)) {
        return false;
    }
    if (m_nativePreview.value(layout) == m_nativeBefore.value(layout)) {
        finish(tr("This layout is already in use."));
        return true;
    }
    return apply(false, false, {layout});
}

void AppearanceProfiles::stage(const QString &name, const QJsonObject &palette, const QJsonObject &cards,
                               const QJsonObject &native, const QJsonObject &preferences)
{
    m_nativePreview = native;
    if (m_native && !native.isEmpty()) {
        m_nativeBefore = select(m_native->read(), native.keys());
        if (native.contains(wallpaper) && wallpaperPreview().isEmpty()) {
            m_nativeBefore.remove(wallpaper);
        }
    }
    m_palette = palette;
    m_cards = cards;
    m_preferences = preferences;
    if (!m_cards.contains(tint)) {
        m_cards.insert(tint, systemTint);
    }
    m_name = name;
    m_revision = m_appearance.revision();
    finish({});
}

bool AppearanceProfiles::save(const QUrl &url, const QString &name, bool includeNative)
{
    const auto displayName = name.trimmed();
    if (!validName(displayName)) {
        return fail(tr("Enter a profile name of 1 to 64 characters."));
    }
    if (!m_appearance.error().isEmpty()) {
        return fail(m_appearance.error());
    }
    const QFileInfo info(url.toLocalFile());
    if (!url.isLocalFile() || !url.host().isEmpty() || info.isSymLink() || (info.exists() && !info.isFile())) {
        return fail(tr("Choose a local file to save the profile."));
    }
    const auto values = QJsonObject::fromVariantMap(m_appearance.current());
    const auto version = QCoreApplication::applicationVersion();
    const QJsonObject source{{QStringLiteral("fluffyOS"), validVersion(version) ? version : QStringLiteral("0")},
                             {QStringLiteral("plasma"), plasmaVersion()}};
    auto cards = select(values, cardKeys);
    const auto selectedTint = values.value(tint);
    if (selectedTint != QJsonValue(systemTint)) {
        cards.insert(tint, selectedTint);
    }
    QJsonObject groups{{QStringLiteral("palette"), select(values, paletteKeys)}, {QStringLiteral("cards"), cards},
                       {density, select(values, {density})}, {presence, select(values, {presence})}};
    if (includeNative && m_native) {
        const auto selected = m_native->portable(m_native->read());
        if (!selected.isEmpty()) {
            groups.insert(QStringLiteral("native"), selected);
        }
    }
    // Keep older readers compatible when the default Fill mode is in use.
    const auto picture = groups.value(QStringLiteral("native")).toObject().value(wallpaper).toObject();
    const QJsonObject data{{QStringLiteral("schemaVersion"), picture.contains(placement) ? 6 : 5},
                           {QStringLiteral("profileId"), QUuid::createUuid().toString(QUuid::WithoutBraces)},
                           {QStringLiteral("displayName"), displayName},
                           {QStringLiteral("presetId"), preset},
                           {QStringLiteral("source"), source},
                           {QStringLiteral("groups"), groups}};
    const auto bytes = QJsonDocument(data).toJson();
    QSaveFile file(info.absoluteFilePath());
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit()) {
        return fail(tr("The profile could not be saved."));
    }
    finish(tr("Profile saved."));
    return true;
}

QJsonObject AppearanceProfiles::checkpoint() const
{
    QFile file(m_checkpointPath);
    if (!file.open(QIODevice::ReadOnly) || file.size() > maximumBytes) {
        return {};
    }
    const auto data = QJsonDocument::fromJson(file.readAll()).object();
    const auto before = data.value(QStringLiteral("before")).toObject();
    const auto after = data.value(QStringLiteral("after")).toObject();
    if (data.size() != 4 || !NativeProfileSettings::validSnapshot(before)
        || !NativeProfileSettings::validSnapshot(after) || before.keys() != after.keys()
        || !data.value(QStringLiteral("appearance")).isBool()
        || !data.value(QStringLiteral("pending")).isBool()) {
        return {};
    }
    return data;
}

bool AppearanceProfiles::writeCheckpoint(const QJsonObject &state)
{
    if (state.isEmpty()) {
        return !QFile::exists(m_checkpointPath) || QFile::remove(m_checkpointPath);
    }
    QSaveFile file(m_checkpointPath);
    const auto bytes = QJsonDocument(state).toJson(QJsonDocument::Compact);
    return bytes.size() <= maximumBytes && file.open(QIODevice::WriteOnly)
        && file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner)
        && file.write(bytes) == bytes.size() && file.commit();
}

bool AppearanceProfiles::applyNative(const QJsonObject &values, const QJsonObject &nativeValues)
{
    if (!values.isEmpty() && m_appearance.revision() != m_revision) {
        return fail(tr("Appearance settings changed since the preview. Open the profile again."));
    }
    const auto before = select(m_nativeBefore, nativeValues.keys());
    const auto after = m_native ? m_native->applyValues(nativeValues, before) : QJsonObject();
    if (after.isEmpty()) {
        return fail(tr("A selected group is unavailable in this Plasma session."));
    }

    if (!QDir().mkpath(QFileInfo(m_checkpointPath).absolutePath())) {
        return fail(tr("The profile recovery folder is unavailable."));
    }
    QLockFile lock(m_checkpointPath + QStringLiteral(".lock"));
    if (!lock.tryLock(0)) {
        return fail(tr("Another window is applying a profile."));
    }
    const auto previous = checkpoint();
    if (QFile::exists(m_checkpointPath) && (previous.isEmpty() || previous.value(QStringLiteral("pending")).toBool())) {
        return fail(tr("Restore the interrupted profile before applying another one."));
    }
    QJsonObject state{{QStringLiteral("before"), before}, {QStringLiteral("after"), after},
                      {QStringLiteral("appearance"), false}, {QStringLiteral("pending"), true}};
    if (!writeCheckpoint(state)) {
        return fail(tr("The profile recovery checkpoint could not be saved."));
    }
    if (!m_native->change(before, after)) {
        const auto error = m_native->error();
        if ((!m_native->needsRollback() || m_native->change(after, before)) && !writeCheckpoint(previous)) {
            return fail(tr("The profile recovery checkpoint could not be saved."));
        }
        return fail(error);
    }
    if (!values.isEmpty() && !m_appearance.applyProfile(m_revision, values)) {
        if (m_native->change(after, before)) {
            writeCheckpoint(previous);
        }
        return fail(m_appearance.error());
    }

    const bool waitForConfirmation = after.value(QStringLiteral("dock")) != before.value(QStringLiteral("dock"))
        || after.value(layout) != before.value(layout);
    state.insert(QStringLiteral("appearance"), !values.isEmpty() && m_appearance.revision() != m_revision);
    state.insert(QStringLiteral("pending"), waitForConfirmation);
    if (!writeCheckpoint(state)) {
        if (state.value(QStringLiteral("appearance")).toBool()) {
            m_appearance.restoreProfile(m_appearance.revision());
        }
        if (m_native->change(after, before)) {
            writeCheckpoint(previous);
        }
        return fail(tr("The applied profile could not be recorded."));
    }
    if (waitForConfirmation) {
        m_confirmation.start();
    }
    return true;
}

bool AppearanceProfiles::apply(bool importPalette, bool importCards, const QStringList &nativeGroups,
                               bool importDensity, bool importPresence)
{
    if (pending() || m_name.isEmpty() || (importDensity && !m_preferences.contains(density))
        || (importPresence && !m_preferences.contains(presence))
        || (!importPalette && !importCards && !importDensity && !importPresence && nativeGroups.isEmpty())) {
        return fail(tr("Open a profile and select at least one group."));
    }
    auto values = combine(importPalette ? m_palette : QJsonObject(), importCards ? m_cards : QJsonObject());
    if (importDensity) {
        values.insert(density, m_preferences.value(density));
    }
    if (importPresence) {
        values.insert(presence, m_preferences.value(presence));
    }
    const auto selected = select(m_nativePreview, nativeGroups);
    if (!nativeGroups.isEmpty()) {
        if (selected.size() != nativeGroups.size() || !validName(m_name)
            || (selected.contains(wallpaper) && wallpaperPreview().isEmpty())) {
            return fail(tr("The selected profile groups are unavailable."));
        }
        if (!applyNative(values, selected)) {
            return false;
        }
    } else {
        QLockFile lock(m_checkpointPath + QStringLiteral(".lock"));
        if (m_native && !lock.tryLock(0)) {
            return fail(tr("Another window is applying a profile."));
        }
        if (m_native && QFile::exists(m_checkpointPath)) {
            const auto prior = checkpoint();
            if (prior.isEmpty() || prior.value(QStringLiteral("pending")).toBool()) {
                return fail(tr("Restore the interrupted profile before applying another one."));
            }
        }
        if (!m_appearance.applyProfile(m_revision, values)) {
            return fail(m_appearance.error());
        }
        if (m_native && !writeCheckpoint({})) {
            return fail(tr("The older native profile checkpoint could not be cleared."));
        }
    }
    clear();
    if (pending()) {
        finish(selected.contains(layout) ? tr("Confirm within 15 seconds or the previous layout will return.")
                                         : tr("Keep these changes within 15 seconds or the previous profile will return."));
    } else {
        finish(tr("Profile applied."));
    }
    return true;
}

void AppearanceProfiles::keep()
{
    QLockFile lock(m_checkpointPath + QStringLiteral(".lock"));
    if (!pending() || !lock.tryLock(0)) {
        return;
    }
    auto state = checkpoint();
    if (state.isEmpty() || !state.value(QStringLiteral("pending")).toBool()) {
        return;
    }
    state.insert(QStringLiteral("pending"), false);
    if (!writeCheckpoint(state)) {
        fail(tr("The profile confirmation could not be saved."));
        return;
    }
    m_confirmation.stop();
    finish(state.value(QStringLiteral("after")).toObject().contains(layout) ? tr("Layout saved.") : tr("Profile applied."));
}

bool AppearanceProfiles::restore(const QString &expectedRevision)
{
    m_confirmation.stop();
    bool restoringLayout = false;
    if (m_native && QFile::exists(m_checkpointPath)) {
        QLockFile lock(m_checkpointPath + QStringLiteral(".lock"));
        if (!lock.tryLock(0)) {
            return fail(tr("Another window is applying a profile."));
        }
        const auto state = checkpoint();
        if (state.isEmpty()) {
            return fail(tr("The native profile recovery checkpoint could not be read."));
        }
        const auto before = state.value(QStringLiteral("before")).toObject();
        const auto after = state.value(QStringLiteral("after")).toObject();
        restoringLayout = after.contains(layout);
        if (!m_native->change(after, before)) {
            return fail(m_native->error());
        }
        if (state.value(QStringLiteral("appearance")).toBool() && m_appearance.canRestoreProfile()
            && !m_appearance.restoreProfile(expectedRevision)) {
            return fail(m_appearance.error());
        }
        if (!writeCheckpoint({})) {
            return fail(tr("The restored profile checkpoint could not be cleared."));
        }
    } else {
        if (!m_appearance.canRestoreProfile()) {
            return fail(tr("There is no previous profile to restore."));
        }
        if (!m_appearance.restoreProfile(expectedRevision)) {
            return fail(m_appearance.error());
        }
    }
    clear();
    finish(restoringLayout ? tr("Previous layout restored.") : tr("Previous profile restored."));
    return true;
}
