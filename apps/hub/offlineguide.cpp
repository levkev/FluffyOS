#include "offlineguide.h"

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusVariant>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSaveFile>
#include <QSysInfo>
#include <QVariantMap>
#include <algorithm>

namespace
{
QString readExperienceVersion(const QString &path)
{
    QFile record(path);
    if (path.isEmpty() || !QFileInfo(path).isFile() || !record.open(QIODevice::ReadOnly)) {
        return {};
    }
    const auto bytes = record.read(129);
    static const QRegularExpression version(QStringLiteral("\\A[0-9][A-Za-z0-9.+:~-]*\\n?\\z"));
    if (bytes.size() > 128 || !version.match(QString::fromLatin1(bytes)).hasMatch()) {
        return {};
    }
    return QString::fromLatin1(bytes).trimmed();
}

QString searchable(QString text)
{
    text = text.toCaseFolded().normalized(QString::NormalizationForm_D);
    text.remove(QRegularExpression(QStringLiteral("\\p{M}")));
    return text;
}
}

OfflineGuide::OfflineGuide(const QString &displayPlatform, const QString &experienceFile, QObject *parent)
    : QObject(parent)
    , m_experienceVersion(readExperienceVersion(experienceFile))
    , m_plasmaVersion(tr("Unavailable"))
{
    if (m_experienceVersion.isEmpty()) {
        m_experienceVersion = tr("Unavailable");
    }
    const auto topic = [this](const QString &title, const QString &body, const QString &action = {}) {
        m_topics.append(QVariantMap{{QStringLiteral("title"), title}, {QStringLiteral("body"), body},
                                   {QStringLiteral("action"), action}});
    };
    topic(tr("Find apps and manage windows"),
          tr("Press Alt+Space to open KRunner and type an application name. The dock switches between open applications. Right-click a dock icon for its actions and pinning options.\n\n"
             "To move or resize a desktop widget, right-click an empty area and choose Enter Edit Mode. The desktop cards have their own settings for visibility and order."));
    topic(tr("Personalise the desktop"),
          tr("Use Personalise in Fluffy Hub to preview accents and card material, then choose Apply. Use Undo last apply to go back. Appearance profiles can export a palette and card settings and optionally include supported Plasma settings.\n\n"
             "To change the wallpaper crop, open Desktop and Wallpaper on the display you want to adjust. Choose FluffyOS Focal Image, then use the focus sliders and confirm with OK."));
    topic(tr("High contrast and reduced motion"),
          tr("In Personalise, open Plasma colour schemes and choose Fluffy High Contrast for opaque cards and high-contrast colours. Your saved palette returns when you switch back to your previous system colour scheme.\n\n"
             "Use Motion settings to preview and apply Reduced motion. Plasma and apps that follow the system preference use it for new transitions. Use KDE System Settings to change font size or display scale."));
    topic(tr("Set up game launchers"),
          tr("Use the native Ubuntu Steam installer for Steam. To install Heroic or Bottles, connect to the internet and choose Install in Games in Fluffy Hub. Setup uses the system Flathub source and can be canceled and retried. First-run client downloads and account sign-ins happen in each launcher.\n\n"
             "Gaming readiness shows the renderer, Vulkan support and whether the 32-bit Vulkan loader is present. Loader presence alone does not confirm that a game will render."), QStringLiteral("discover"));
    topic(tr("Gaming mode and installed games"),
          tr("Game Library finds installed desktop games and Steam games in known libraries. Refresh after installing or removing a game. Pin favorites to make them easier to find.\n\n"
             "Automatic Gaming mode follows tracked launches. On keeps the FluffyOS GameMode request active, and Off releases it. For a Steam title, set its launch options to fluffy-track-game %command% to track that game's session."), QStringLiteral("games"));
    topic(tr("Play from the couch"),
          tr("Open Couch mode from Games or the desktop game library card. Use the Bluetooth, controller test and audio buttons to prepare your setup. Then open Steam Big Picture on the display you want to use. Steam handles its own sign-in and controller settings.\n\n"
             "To return to the desktop, open Steam’s menu, choose Power, then Exit Big Picture Mode. Before signing in, choose Minimize Steam or Exit Steam in the same menu."), QStringLiteral("games"));
    topic(tr("Open and recover Windows applications"),
          tr("Open a standalone EXE or MSI in Dolphin or Fluffy Bridge with Bottles installed. Choose Portable application or Installer for an EXE. For installers that need additional files, select the companion files from the same folder.\n\n"
             "If setup is interrupted, open Manage Windows applications in Bridge and resume the job after closing the earlier Windows process. Use Show log for errors. For a Steam, Heroic or Lutris game, open its helpers through the game launcher that owns the installation."), QStringLiteral("bridge"));
    topic(tr("Check for updates"),
          tr("Open Discover to check installed applications and system updates. Internet access is required to download packages. Read the restart prompt after an update and save your work before restarting. Steam and other storefronts manage their own games and runtimes."), QStringLiteral("discover"));
    topic(tr("Restore a usable desktop"),
          tr("If an imported profile is hard to use, open Personalise, choose Appearance profiles and use Restore previous profile. An unconfirmed dock move reverts automatically while Fluffy Hub is running.\n\n"
             "If the Hub is hard to read, open KDE System Settings through KRunner and choose a readable colour scheme under Colours & Themes. If a widget is in the way, use Plasma Edit Mode to move it. Applying a global theme with a layout reset replaces the active panel and widget arrangement, so use the individual recovery controls first."));
    topic(tr("Recover from a boot problem"),
          tr("If a kernel update causes a boot problem, reveal the GRUB menu at startup and choose the previous installed kernel under Advanced options. Keep the working kernel while you investigate.\n\n"
             "If you cannot start the installed system, boot the FluffyOS media and choose Try FluffyOS. The offline guide at /usr/share/fluffyos/recovery.md explains how to mount the installed ext4 partition read-only, inspect the package log and copy files to another drive."));
    topic(tr("Recover an interrupted package update"),
          tr("If Discover or automatic updates are running, wait for them to finish before retrying. Keep the package-manager lock files in place. If a source is unavailable, retry when it returns.\n\n"
             "Check available storage before resuming. The offline guide at /usr/share/fluffyos/recovery.md lists the checks and commands for completing pending package configuration."));
    m_report = tr("FluffyOS support report\nFluffyOS experience: %1\nFluffy Hub: %2\nBase system: %3\nArchitecture: %4\nQt version: %5\nDisplay platform: %6\n")
        .arg(m_experienceVersion, QCoreApplication::applicationVersion(), QSysInfo::prettyProductName(),
             QSysInfo::currentCpuArchitecture(), QString::fromLatin1(qVersion()), displayPlatform);
}

QString OfflineGuide::baseSupport() const
{
    if (QSysInfo::productType() != QStringLiteral("ubuntu") || QSysInfo::productVersion() != QStringLiteral("26.04")) {
        return {};
    }
    return tr("Kubuntu 26.04 desktop support runs through April 2029. Ubuntu 26.04 Main receives standard security maintenance through May 2031.");
}

void OfflineGuide::refreshPlasmaVersion()
{
    auto request = QDBusMessage::createMethodCall(QStringLiteral("org.kde.plasmashell"),
        QStringLiteral("/MainApplication"), QStringLiteral("org.freedesktop.DBus.Properties"), QStringLiteral("Get"));
    request.setAutoStartService(false);
    request << QStringLiteral("org.qtproject.Qt.QCoreApplication") << QStringLiteral("applicationVersion");
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(request, 750), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher] {
        const QDBusPendingReply<QDBusVariant> reply = *watcher;
        watcher->deleteLater();
        const QString value = reply.isValid() ? reply.value().variant().toString() : QString();
        static const QRegularExpression version(QStringLiteral("^[0-9][0-9A-Za-z.+~-]{0,39}$"));
        m_plasmaVersion = version.match(value).hasMatch() ? value : tr("Unavailable");
        emit plasmaVersionChanged();
    });
}

QVariantList OfflineGuide::search(const QString &query) const
{
    const auto terms = searchable(query.left(120)).split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
    if (terms.isEmpty()) {
        return m_topics;
    }
    QVariantList results;
    for (const auto &entry : m_topics) {
        const auto item = entry.toMap();
        const auto text = searchable(item.value(QStringLiteral("title")).toString() + u' '
                                     + item.value(QStringLiteral("body")).toString());
        if (std::all_of(terms.cbegin(), terms.cend(), [&text](const auto &term) { return text.contains(term); })) {
            results.append(entry);
        }
    }
    return results;
}

QString OfflineGuide::report() const
{
    return m_report;
}

QString OfflineGuide::status() const
{
    return m_status;
}

void OfflineGuide::setStatus(const QString &status)
{
    if (m_status != status) {
        m_status = status;
        emit statusChanged();
    }
}

void OfflineGuide::clearStatus()
{
    setStatus({});
}

bool OfflineGuide::saveReport(const QUrl &destination)
{
    if (!destination.isLocalFile() || !destination.host().isEmpty()) {
        setStatus(tr("Choose a local filename for the report."));
        return false;
    }
    const QFileInfo info(destination.toLocalFile());
    if (info.isSymLink() || (info.exists() && !info.isFile())) {
        setStatus(tr("Choose a regular file for the report."));
        return false;
    }
    QSaveFile file(info.absoluteFilePath());
    const auto bytes = m_report.toUtf8();
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit()) {
        setStatus(tr("The support report could not be saved."));
        return false;
    }
    setStatus(tr("Support report saved."));
    return true;
}
