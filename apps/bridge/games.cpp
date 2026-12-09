#include "games.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QRegularExpression>
#include <QStandardPaths>

namespace
{
constexpr auto steam = "steam";
constexpr auto flatpak = "flatpak";

bool starts(const QString &program, const QStringList &args = {})
{
    const auto executable = QStandardPaths::findExecutable(program);
    return !executable.isEmpty() && QProcess::startDetached(executable, args);
}

Bridge::CommandResult openSteamMod(const QString &path)
{
    const auto executable = QStandardPaths::findExecutable(QStringLiteral("protontricks-launch"));
    if (executable.isEmpty() || !QFileInfo(path).isAbsolute()) {
        return {false, {}, QStringLiteral("Protontricks or the selected file is unavailable.")};
    }
    QProcess process;
    process.setProcessChannelMode(QProcess::MergedChannels);
    process.start(executable, {path});
    if (!process.waitForStarted(5000) || !process.waitForFinished(-1)) {
        return {false, {}, process.errorString()};
    }
    return {process.exitStatus() == QProcess::NormalExit && process.exitCode() == 0,
            {}, QString::fromUtf8(process.readAll()).right(16000).trimmed()};
}

bool startFlatpak(const QString &id)
{
    const auto executable = QStandardPaths::findExecutable(QString::fromLatin1(flatpak));
    if (executable.isEmpty()) {
        return false;
    }
    QProcess process;
    process.start(executable, {QStringLiteral("info"), id});
    if (!process.waitForFinished(5000)) {
        process.kill();
        process.waitForFinished();
        return false;
    }
    return process.exitStatus() == QProcess::NormalExit && process.exitCode() == 0
        && QProcess::startDetached(executable, {QStringLiteral("run"), id});
}
}

namespace Bridge
{
GameOwner gameOwnerFor(const QString &path)
{
    const auto canonical = QFileInfo(path).canonicalFilePath();
    const auto home = QDir::homePath();
    if (canonical.startsWith(home + QStringLiteral("/.var/app/com.heroicgameslauncher.hgl/"))) {
        return GameOwner::Heroic;
    }
    if (canonical.startsWith(home + QStringLiteral("/.var/app/net.lutris.Lutris/"))
        || canonical.startsWith(home + QStringLiteral("/.local/share/lutris/"))) {
        return GameOwner::Lutris;
    }
    const auto steamIndex = canonical.lastIndexOf(QStringLiteral("/steamapps/"));
    if (steamIndex >= 0) {
        const QDir library(canonical.left(steamIndex) + QStringLiteral("/steamapps"));
        const auto relative = library.relativeFilePath(canonical);
        const auto folder = relative.section(u'/', 1, 1);
        if (relative.startsWith(QStringLiteral("compatdata/"))) {
            static const QRegularExpression appId(QStringLiteral("^[0-9]+$"));
            if (appId.match(folder).hasMatch() && library.exists(QStringLiteral("appmanifest_%1.acf").arg(folder))) {
                return GameOwner::Steam;
            }
        }
        if (relative.startsWith(QStringLiteral("common/"))) {
            static const QRegularExpression installDir(
                QStringLiteral(R"acf("installdir"\s+"([^"]+)")acf"), QRegularExpression::CaseInsensitiveOption);
            for (const auto &name : library.entryList({QStringLiteral("appmanifest_*.acf")}, QDir::Files)) {
                QFile manifest(library.filePath(name));
                if (manifest.open(QIODevice::ReadOnly)
                    && installDir.match(QString::fromUtf8(manifest.read(65536))).captured(1) == folder) {
                    return GameOwner::Steam;
                }
            }
        }
    }
    return GameOwner::Unknown;
}

bool hasSteamModLauncher()
{
    return !QStandardPaths::findExecutable(QStringLiteral("protontricks-launch")).isEmpty();
}

CommandResult openGameManager(GameOwner owner, const QString &steamMod)
{
    bool opened = false;
    switch (owner) {
    case GameOwner::Steam:
        if (steamMod.isEmpty()) {
            opened = starts(QString::fromLatin1(steam));
        } else {
            return openSteamMod(steamMod);
        }
        break;
    case GameOwner::Heroic:
        opened = startFlatpak(QStringLiteral("com.heroicgameslauncher.hgl"))
            || starts(QStringLiteral("heroic"));
        break;
    case GameOwner::Lutris:
        opened = starts(QStringLiteral("lutris")) || startFlatpak(QStringLiteral("net.lutris.Lutris"));
        break;
    case GameOwner::Unknown:
        break;
    }
    return {opened, {}, {}};
}
}
