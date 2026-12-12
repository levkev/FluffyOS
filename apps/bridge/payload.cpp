#include "payload.h"
#include "jobs.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QRegularExpression>
#include <QSet>
#include <QTemporaryDir>

namespace
{
bool windowsName(const QString &name)
{
    static const QRegularExpression unsupported(QStringLiteral("[\\x00-\\x1f\\x7f/\\\\:<>?*\"|]"));
    return !name.isEmpty() && !name.endsWith(u'.') && !name.endsWith(u' ')
        && !name.contains(unsupported);
}

QStringList recordNames(const QJsonObject &record)
{
    const auto values = record.value(QStringLiteral("payload")).toArray();
    QStringList names;
    QSet<QString> insensitiveNames;
    for (const auto &value : values) {
        const QString name = value.toString();
        const QString key = name.toCaseFolded();
        if (!windowsName(name) || insensitiveNames.contains(key)) {
            return {};
        }
        names.append(name);
        insensitiveNames.insert(key);
    }
    return names;
}
}

namespace Bridge
{
QStringList payloadNames(const QString &source, const QStringList &companions)
{
    const QFileInfo main(source);
    if (!main.isFile() || main.isSymLink() || !main.isReadable()) {
        return {};
    }
    if (companions.isEmpty()) {
        // Standalone files are staged as source.exe or source.msi.
        return {main.fileName()};
    }

    const auto directory = main.canonicalPath();
    QStringList names;
    QSet<QString> insensitiveNames;
    const QStringList paths = QStringList{source} + companions;
    for (const auto &path : paths) {
        const QFileInfo part(path);
        const QString name = part.fileName();
        const QString key = name.toCaseFolded();
        if (!part.isFile() || part.isSymLink() || !part.isReadable() || part.canonicalPath() != directory
            || !windowsName(name) || insensitiveNames.contains(key)) {
            return {};
        }
        names.append(name);
        insensitiveNames.insert(key);
    }
    return names;
}

bool stagePayload(const QString &id, const QJsonObject &record, const QString &source,
                  const QStringList &companions)
{
    if (!validId(id)) {
        return false;
    }
    if (companions.isEmpty()) {
        const auto destination = ownedFile(id, record);
        return !destination.isEmpty() && QFile::copy(source, destination);
    }

    const auto names = payloadNames(source, companions);
    if (names.size() < 2 || names != recordNames(record)) {
        return false;
    }
    const auto parent = jobDirectory(id);
    QTemporaryDir working(parent + QStringLiteral("/incoming-XXXXXX"));
    if (!working.isValid()) {
        return false;
    }
    const QStringList paths = QStringList{source} + companions;
    for (qsizetype i = 0; i < paths.size(); ++i) {
        if (!QFile::copy(paths.at(i), working.filePath(names.at(i)))) {
            return false;
        }
    }
    return QDir(parent).rename(working.path(), QStringLiteral("payload"));
}

QString verifiedPayloadDirectory(const QString &id, const QJsonObject &record)
{
    if (!validId(id)) {
        return {};
    }
    const auto names = recordNames(record);
    if (names.size() < 2) {
        return {};
    }
    const QFileInfo scope(jobDirectory(id) + QStringLiteral("/payload"));
    if (!scope.isDir() || scope.isSymLink() || scope.canonicalPath() != QDir(jobDirectory(id)).canonicalPath()
        || scope.canonicalFilePath().contains(u':')) {
        return {};
    }
    const QDir directory(scope.canonicalFilePath());
    auto items = directory.entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System);
    if (items.size() != names.size()) {
        return {};
    }
    for (const auto &item : items) {
        if (!item.isFile() || item.isSymLink() || !names.contains(item.fileName())) {
            return {};
        }
    }
    return scope.canonicalFilePath();
}

void discardInstallerPayload(const QString &id, const QJsonObject &record)
{
    if (record.value(QStringLiteral("payload")).toArray().isEmpty()) {
        QFile::remove(ownedFile(id, record));
        return;
    }
    const auto scope = verifiedPayloadDirectory(id, record);
    if (scope.isEmpty()) {
        return;
    }
    const QDir directory(scope);
    for (const auto &name : recordNames(record)) {
        QFile::remove(directory.filePath(name));
    }
    QDir(jobDirectory(id)).rmdir(QStringLiteral("payload"));
}
}
