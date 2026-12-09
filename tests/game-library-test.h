#pragma once

#include <QObject>

class GameLibraryTest : public QObject
{
    Q_OBJECT

private slots:
    void scansInstalledAppsInExternalLibraries();
    void distinguishesMissingAndEmptySteamLibraries();

private:
    static bool write(const QString &path, const QByteArray &contents);
};
