#pragma once

#include <QJsonObject>
#include <QString>
#include <QStringList>

namespace Bridge
{
QString stableId();
bool validId(const QString &id);
QString jobDirectory(const QString &id = {});
QString bottleName(const QString &id);
QStringList jobIds();
QJsonObject loadJob(const QString &id);
bool saveJob(const QString &id, const QJsonObject &record);
QString ownedFile(const QString &id, const QJsonObject &record);
QString launcherPath(const QString &id);
bool writeLauncher(const QString &id, QString name);
}
