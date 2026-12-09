#pragma once

#include <QString>

namespace Bridge
{
enum class FileType { Unknown, Executable, Installer };

struct WindowsFile
{
    QString path;
    QString name;
    FileType type = FileType::Unknown;
};

WindowsFile inspectWindowsFile(const QString &path);
}
