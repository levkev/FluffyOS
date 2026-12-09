#include "jobs.h"
#include "bottles.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QUuid>

namespace Bridge
{
QString stableId()
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

bool validId(const QString &id)
{
    static const QRegularExpression pattern(
        QStringLiteral("^[a-f0-9]{8}(?:-[a-f0-9]{4}){3}-[a-f0-9]{12}$"));
    return pattern.match(id).hasMatch();
}

QString jobDirectory(const QString &id)
{
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation)
        + QStringLiteral("/jobs/") + id;
}

QString bottleName(const QString &id)
{
    return QStringLiteral("FluffyBridge-") + id;
}

QJsonObject loadJob(const QString &id)
{
    if (!validId(id)) {
        return {};
    }
    QFile file(jobDirectory(id) + QStringLiteral("/application.json"));
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    const auto record = QJsonDocument::fromJson(file.read(65536)).object();
    return record.value(QStringLiteral("version")).toInt() == Bottles::adapterVersion ? record : QJsonObject{};
}

bool saveJob(const QString &id, const QJsonObject &record)
{
    if (!validId(id)) {
        return false;
    }
    const auto directory = jobDirectory(id);
    if (!QDir().mkpath(directory)) {
        return false;
    }
    QSaveFile file(directory + QStringLiteral("/application.json"));
    const auto bytes = QJsonDocument(record).toJson();
    return bytes.size() <= 65536 && file.open(QIODevice::WriteOnly)
        && file.write(bytes) == bytes.size() && file.commit();
}

QString ownedFile(const QString &id, const QJsonObject &record)
{
    const auto suffix = record.value(QStringLiteral("suffix")).toString();
    if (!validId(id) || (suffix != QStringLiteral("exe") && suffix != QStringLiteral("msi"))) {
        return {};
    }
    const auto multipart = record.value(QStringLiteral("payload")).toArray();
    if (!multipart.isEmpty()) {
        const auto original = multipart.first().toString();
        if (QFileInfo(original).fileName() != original || !original.endsWith(u'.' + suffix, Qt::CaseInsensitive)
            || original.contains(u'\\')) {
            return {};
        }
        return jobDirectory(id) + QStringLiteral("/payload/") + original;
    }
    return jobDirectory(id) + QStringLiteral("/source.") + suffix;
}

QStringList jobIds()
{
    return QDir(jobDirectory()).entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Time);
}

QString launcherPath(const QString &id)
{
    if (!validId(id)) {
        return {};
    }
    return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)
        + QStringLiteral("/applications/org.fluffyos.Bridge.") + id + QStringLiteral(".desktop");
}

bool writeLauncher(const QString &id, QString name)
{
    const auto path = launcherPath(id);
    if (path.isEmpty() || !QDir().mkpath(QFileInfo(path).absolutePath())) {
        return false;
    }
    name.remove(QRegularExpression(QStringLiteral("[\\x00-\\x1f\\x7f]")));
    name.replace(u'\\', QStringLiteral("\\\\"));
    QSaveFile launcher(path);
    const auto entry = QStringLiteral("[Desktop Entry]\nType=Application\nName=%1\n"
        "Exec=fluffy-bridge --launch %2\nIcon=org.fluffyos.Hub\nCategories=Utility;\n")
        .arg(name, id).toUtf8();
    return launcher.open(QIODevice::WriteOnly) && launcher.write(entry) == entry.size() && launcher.commit();
}

}
