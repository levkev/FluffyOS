#include "windowsfile.h"

#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QtEndian>

#include <sys/stat.h>

namespace Bridge
{
WindowsFile inspectWindowsFile(const QString &path)
{
    const QFileInfo supplied(path);
    const QString canonical = supplied.canonicalFilePath();
    WindowsFile result{canonical, supplied.fileName()};
    if (canonical.isEmpty()) {
        return result;
    }

    const QFileInfo source(canonical);
    if (!source.isFile() || !source.isReadable()) {
        return result;
    }

    const QString suffix = source.suffix().toLower();
    if (suffix == QStringLiteral("msi")) {
        QProcess detector;
        detector.start(QStringLiteral("/usr/bin/file"), {
            QStringLiteral("--brief"), QStringLiteral("--mime-type"), QStringLiteral("--"), canonical
        });
        if (detector.waitForFinished(2500) && detector.exitStatus() == QProcess::NormalExit
            && detector.exitCode() == 0 && detector.readAllStandardOutput().trimmed() == "application/x-msi") {
            result.type = FileType::Installer;
        }
        if (detector.state() != QProcess::NotRunning) {
            detector.kill();
            detector.waitForFinished();
        }
        return result;
    }

    QFile file(canonical);
    if (suffix != QStringLiteral("exe") || !file.open(QIODevice::ReadOnly)) {
        return result;
    }
    struct stat metadata {};
    if (fstat(file.handle(), &metadata) != 0 || !S_ISREG(metadata.st_mode)) {
        return result;
    }
    const QByteArray dosHeader = file.read(64);
    if (dosHeader.size() != 64 || !dosHeader.startsWith("MZ")) {
        return result;
    }
    const auto peOffset = qFromLittleEndian<quint32>(dosHeader.constData() + 60);
    if (peOffset < 64 || peOffset > file.size() - 24 || !file.seek(peOffset)) {
        return result;
    }
    const QByteArray peHeader = file.read(26);
    if (peHeader.size() != 26 || !peHeader.startsWith(QByteArrayLiteral("PE\0\0"))) {
        return result;
    }
    const auto characteristics = qFromLittleEndian<quint16>(peHeader.constData() + 22);
    const auto optionalMagic = qFromLittleEndian<quint16>(peHeader.constData() + 24);
    if ((characteristics & 0x0002) && !(characteristics & 0x2000)
        && (optionalMagic == 0x10b || optionalMagic == 0x20b)) {
        result.type = FileType::Executable;
    }
    return result;
}
}
