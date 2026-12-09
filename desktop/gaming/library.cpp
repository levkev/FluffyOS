#include "library.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QProcess>
#include <QRegularExpression>
#include <QSet>
#include <QStandardPaths>

#pragma push_macro("signals")
#undef signals
#include <gio/gdesktopappinfo.h>
#pragma pop_macro("signals")

#include <algorithm>
#include <memory>

namespace
{
enum class TokenType { Word, Open, Close, End, Invalid };

struct Token
{
    TokenType type;
    QString word;
};

using Fields = QHash<QString, QVariant>;

class KeyValues
{
public:
    explicit KeyValues(QString contents) : m_contents(std::move(contents)) {}

    Fields read()
    {
        const Token root = next();
        if (root.type != TokenType::Word || next().type != TokenType::Open) {
            return {};
        }
        const Fields children = block(0);
        return m_valid && next().type == TokenType::End
            ? Fields{{root.word.toCaseFolded(), children}} : Fields{};
    }

private:
    Token next()
    {
        while (m_offset < m_contents.size()) {
            const QChar current = m_contents.at(m_offset);
            if (current.isSpace() || current == QChar::ByteOrderMark) {
                ++m_offset;
            } else if (current == u'/' && m_contents.sliced(m_offset).startsWith(QStringLiteral("//"))) {
                const auto end = m_contents.indexOf(u'\n', m_offset);
                m_offset = end < 0 ? m_contents.size() : end + 1;
            } else {
                break;
            }
        }
        if (m_offset == m_contents.size()) {
            return {TokenType::End, {}};
        }
        const QChar start = m_contents.at(m_offset++);
        if (start == u'{' || start == u'}') {
            return {start == u'{' ? TokenType::Open : TokenType::Close, {}};
        }
        if (start != u'"') {
            const auto beginning = m_offset - 1;
            while (m_offset < m_contents.size() && !m_contents.at(m_offset).isSpace()
                && m_contents.at(m_offset) != u'{' && m_contents.at(m_offset) != u'}') {
                ++m_offset;
            }
            return {TokenType::Word, m_contents.mid(beginning, m_offset - beginning)};
        }
        QString value;
        while (m_offset < m_contents.size()) {
            const QChar character = m_contents.at(m_offset++);
            if (character == u'"') {
                return {TokenType::Word, value};
            }
            if (character == u'\\' && m_offset < m_contents.size()
                && (m_contents.at(m_offset) == u'"' || m_contents.at(m_offset) == u'\\')) {
                value.append(m_contents.at(m_offset++));
            } else {
                value.append(character);
            }
        }
        return {TokenType::Invalid, {}};
    }

    Fields block(int depth)
    {
        Fields result;
        if (depth > 32) {
            m_valid = false;
            return {};
        }
        while (m_valid) {
            const auto key = next();
            if (key.type == TokenType::Close) {
                return result;
            }
            if (key.type != TokenType::Word) {
                break;
            }
            const auto value = next();
            if (value.type == TokenType::Open) {
                result.insert(key.word.toCaseFolded(), block(depth + 1));
            } else if (value.type == TokenType::Word) {
                result.insert(key.word.toCaseFolded(), value.word);
            } else {
                break;
            }
        }
        m_valid = false;
        return {};
    }

    QString m_contents;
    qsizetype m_offset = 0;
    bool m_valid = true;
};

Fields readKeyValues(const QString &path)
{
    QFile file(path);
    constexpr qint64 limit = 8 * 1024 * 1024;
    if (!QFileInfo(path).isFile() || !file.open(QIODevice::ReadOnly) || file.size() > limit) {
        return {};
    }
    const QByteArray content = file.read(limit + 1);
    return content.size() <= limit ? KeyValues(QString::fromUtf8(content)).read() : Fields{};
}

QSet<QString> steamFolders(const QStringList &roots)
{
    QSet<QString> steamApps;
    static const QRegularExpression indexPattern(QStringLiteral("^[0-9]+$"));
    for (const auto &root : roots) {
        const auto data = QDir(root).filePath(QStringLiteral("steamapps"));
        if (!QFileInfo(data).isDir()) {
            continue;
        }
        steamApps.insert(QDir(data).canonicalPath());
        const Fields libraries = readKeyValues(QDir(data).filePath(QStringLiteral("libraryfolders.vdf")))
            .value(QStringLiteral("libraryfolders")).value<Fields>();
        for (auto it = libraries.cbegin(); it != libraries.cend(); ++it) {
            if (!indexPattern.match(it.key()).hasMatch()) {
                continue;
            }
            const auto child = it.value().value<Fields>();
            const QString location = child.isEmpty() ? it.value().toString()
                : child.value(QStringLiteral("path")).toString();
            if (!QDir::isAbsolutePath(location)) {
                continue;
            }
            const auto external = QDir(location).filePath(QStringLiteral("steamapps"));
            if (QFileInfo(external).isDir()) {
                steamApps.insert(QDir(external).canonicalPath());
            }
        }
    }
    steamApps.remove(QString());
    return steamApps;
}

Gaming::LibraryEntry steamGame(const QDir &steamApps, const QString &filename)
{
    static const QRegularExpression manifestName(QStringLiteral("^appmanifest_([0-9]+)\\.acf$"));
    const QString id = manifestName.match(filename).captured(1);
    if (id.isEmpty()) {
        return {};
    }
    const auto manifest = readKeyValues(steamApps.filePath(filename))
        .value(QStringLiteral("appstate")).value<Fields>();
    const auto title = manifest.value(QStringLiteral("name")).toString().trimmed();
    const auto folder = manifest.value(QStringLiteral("installdir")).toString();
    bool parsed = false;
    const uint flags = manifest.value(QStringLiteral("stateflags")).toUInt(&parsed);
    constexpr uint fullyInstalled = 4;
    if (manifest.value(QStringLiteral("appid")).toString() != id || title.isEmpty() || !parsed
        || !(flags & fullyInstalled) || folder.isEmpty() || folder == QStringLiteral(".")
        || folder == QStringLiteral("..") || QFileInfo(folder).fileName() != folder || folder.contains(u'\\')
        || !QFileInfo(steamApps.filePath(QStringLiteral("common/") + folder)).isDir()) {
        return {};
    }

    // Steam shares this manifest format between games and its runtime packages.
    if (title.startsWith(QStringLiteral("Steam Linux Runtime"))
        || title.startsWith(QStringLiteral("Proton "))
        || title == QStringLiteral("Steamworks Common Redistributables")) {
        return {};
    }
    return {QStringLiteral("steam:") + id, title, QStringLiteral("steam"),
            QStringLiteral("applications-games"), id};
}

QString desktopIcon(GAppInfo *app)
{
    GIcon *icon = g_app_info_get_icon(app);
    if (icon && G_IS_THEMED_ICON(icon)) {
        const auto names = g_themed_icon_get_names(G_THEMED_ICON(icon));
        if (names && names[0]) {
            return QString::fromUtf8(names[0]);
        }
    }
    return QStringLiteral("applications-games");
}

bool isDesktopGame(GAppInfo *app)
{
    if (!G_IS_DESKTOP_APP_INFO(app) || !g_app_info_should_show(app)) {
        return false;
    }
    const auto id = QString::fromUtf8(g_app_info_get_id(app));
    const auto commandLine = QString::fromUtf8(g_app_info_get_commandline(app));
    const QStringList managers{QStringLiteral("steam.desktop"), QStringLiteral("com.valvesoftware.Steam.desktop"),
        QStringLiteral("com.heroicgameslauncher.hgl.desktop"), QStringLiteral("net.lutris.Lutris.desktop"),
        QStringLiteral("lutris.desktop"), QStringLiteral("com.usebottles.bottles.desktop")};
    const auto categories = QString::fromUtf8(g_desktop_app_info_get_categories(G_DESKTOP_APP_INFO(app)));
    return categories.split(u';').contains(QStringLiteral("Game")) && !managers.contains(id)
        && !id.startsWith(QStringLiteral("steam_app_")) && !commandLine.contains(QStringLiteral("steam://"));
}

QList<Gaming::LibraryEntry> localGames()
{
    QList<Gaming::LibraryEntry> result;
    GList *applications = g_app_info_get_all();
    for (GList *node = applications; node; node = node->next) {
        auto *app = G_APP_INFO(node->data);
        if (!isDesktopGame(app)) {
            continue;
        }
        const auto desktopId = QString::fromUtf8(g_app_info_get_id(app));
        const auto name = QString::fromUtf8(g_app_info_get_display_name(app));
        if (!desktopId.isEmpty() && !name.isEmpty()) {
            result.append({QStringLiteral("desktop:") + desktopId, name,
                QStringLiteral("desktop"), desktopIcon(app), desktopId});
        }
    }
    g_list_free_full(applications, g_object_unref);
    return result;
}
}

namespace Gaming
{
LibraryScan scanSteam(const QStringList &steamRoots)
{
    LibraryScan result;
    const auto folders = steamFolders(steamRoots);
    result.steamReadable = !folders.isEmpty();
    QSet<QString> seen;
    for (const auto &folder : folders) {
        const QDir apps(folder);
        for (const auto &filename : apps.entryList({QStringLiteral("appmanifest_*.acf")}, QDir::Files)) {
            const auto entry = steamGame(apps, filename);
            if (!entry.id.isEmpty() && !seen.contains(entry.id)) {
                result.entries.append(entry);
                seen.insert(entry.id);
            }
        }
    }
    return result;
}

LibraryScan scanLibrary()
{
    const auto home = QDir::home();
    auto steam = scanSteam({
        home.filePath(QStringLiteral(".steam/steam")),
        home.filePath(QStringLiteral(".steam/debian-installation")),
        home.filePath(QStringLiteral(".local/share/Steam"))
    });
    steam.entries.append(localGames());
    std::sort(steam.entries.begin(), steam.entries.end(), [](const auto &left, const auto &right) {
        const int order = QString::localeAwareCompare(left.title, right.title);
        return order == 0 ? left.id < right.id : order < 0;
    });
    return steam;
}

bool launchEntry(const LibraryEntry &entry)
{
    if (entry.provider == QStringLiteral("steam")) {
        const auto steam = QStandardPaths::findExecutable(QStringLiteral("steam"));
        return !steam.isEmpty() && QProcess::startDetached(steam,
            {QStringLiteral("steam://rungameid/") + entry.launchTarget});
    }
    const auto desktopId = entry.launchTarget.toUtf8();
    const std::unique_ptr<GDesktopAppInfo, decltype(&g_object_unref)> app(
        g_desktop_app_info_new(desktopId.constData()), g_object_unref);
    if (!app || !isDesktopGame(G_APP_INFO(app.get()))) {
        return false;
    }
    const auto path = QString::fromUtf8(g_desktop_app_info_get_filename(app.get()));
    const auto tracker = QStandardPaths::findExecutable(QStringLiteral("fluffy-track-game"));
    const auto gio = QStandardPaths::findExecutable(QStringLiteral("gio"));
    return !path.isEmpty() && !tracker.isEmpty() && !gio.isEmpty()
        && QProcess::startDetached(tracker, {gio, QStringLiteral("launch"), path});
}
}
