#pragma once

#include <QStringList>
#include <QVariantMap>

namespace Gaming
{
struct LibraryEntry
{
    QString id;
    QString title;
    QString provider;
    QString icon;
    QString launchTarget;
};

struct LibraryScan
{
    QList<LibraryEntry> entries;
    bool steamReadable = false;
};

LibraryScan scanLibrary();
LibraryScan scanSteam(const QStringList &steamRoots);
bool launchEntry(const LibraryEntry &entry);
}
