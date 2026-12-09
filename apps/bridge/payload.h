#pragma once

#include <QJsonObject>
#include <QStringList>

namespace Bridge
{
QStringList payloadNames(const QString &source, const QStringList &companions);
bool stagePayload(const QString &id, const QJsonObject &record, const QString &source,
                  const QStringList &companions);
QString verifiedPayloadDirectory(const QString &id, const QJsonObject &record);
void discardInstallerPayload(const QString &id, const QJsonObject &record);
}
