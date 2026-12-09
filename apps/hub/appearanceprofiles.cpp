#include "appearanceprofiles.h"

#include "appearance.h"

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusReply>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStringList>
#include <QUuid>
#include <algorithm>

namespace
{
constexpr qsizetype maximumBytes = 16384;
const QStringList paletteKeys{QStringLiteral("primary"), QStringLiteral("secondary"),
                              QStringLiteral("tertiary"), QStringLiteral("gradient")};
const QStringList cardKeys{QStringLiteral("material"), QStringLiteral("cardOpacity"), QStringLiteral("cardRadius")};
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

AppearanceProfiles::AppearanceProfiles(AppearanceSettings &appearance, QObject *parent)
    : QObject(parent)
    , m_appearance(appearance)
{
}

QVariantMap AppearanceProfiles::preview() const
{
    return combine(m_palette, m_cards).toVariantMap();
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
    const auto groups = root.value(QStringLiteral("groups")).toObject();
    const auto palette = groups.value(QStringLiteral("palette")).toObject();
    const auto cards = groups.value(QStringLiteral("cards")).toObject();
    const auto displayName = root.value(QStringLiteral("displayName")).toString();
    if (root.size() != 6 || root.value(QStringLiteral("schemaVersion")) != QJsonValue(1)
        || QUuid::fromString(root.value(QStringLiteral("profileId")).toString()).isNull()
        || root.value(QStringLiteral("presetId")) != QJsonValue(preset) || !validName(displayName)
        || source.size() != 2 || !validVersion(source.value(QStringLiteral("fluffyOS")))
        || !validVersion(source.value(QStringLiteral("plasma")), true)
        || groups.size() != 2 || !validGroup(palette, paletteKeys) || !validGroup(cards, cardKeys)) {
        return fail(tr("This file does not match a supported FluffyOS appearance profile."));
    }

    m_palette = palette;
    m_cards = cards;
    m_name = displayName;
    m_revision = m_appearance.revision();
    finish({});
    return true;
}

bool AppearanceProfiles::save(const QUrl &url, const QString &name)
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
    const QJsonObject groups{{QStringLiteral("palette"), select(values, paletteKeys)},
                             {QStringLiteral("cards"), select(values, cardKeys)}};
    const QJsonObject data{{QStringLiteral("schemaVersion"), 1},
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

bool AppearanceProfiles::apply(bool importPalette, bool importCards)
{
    if (m_name.isEmpty() || (!importPalette && !importCards)) {
        return fail(tr("Open a profile and select at least one group."));
    }
    const auto values = combine(importPalette ? m_palette : QJsonObject(),
                                importCards ? m_cards : QJsonObject());
    if (!m_appearance.applyProfile(m_revision, values)) {
        return fail(m_appearance.error());
    }
    clear();
    finish(tr("Profile applied."));
    return true;
}

bool AppearanceProfiles::restore(const QString &expectedRevision)
{
    if (!m_appearance.canRestoreProfile()) {
        return fail(tr("There is no previous profile to restore."));
    }
    if (!m_appearance.restoreProfile(expectedRevision)) {
        return fail(m_appearance.error());
    }
    clear();
    finish(tr("Previous profile restored."));
    return true;
}
