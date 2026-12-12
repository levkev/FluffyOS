#include "appearance.h"
#include "appearanceprofiles.h"
#include "desktopservices.h"
#include "docklayout.h"
#include "gamingclient.h"
#include "libraryclient.h"
#include "motionsettings.h"
#include "nativeprofilesettings.h"
#include "offlineguide.h"
#include "readiness.h"
#include "translations.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QDebug>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QSysInfo>
#include <QTimer>
#include <QVariant>

int main(int argc, char *argv[])
{
    // Plasma's native file picker uses Qt Widgets, even when the caller is QML.
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Fluffy Hub"));
    app.setApplicationVersion(QStringLiteral(FLUFFYOS_VERSION));
    app.setOrganizationName(QStringLiteral("FluffyOS"));

    app.setDesktopFileName(QStringLiteral("org.fluffyos.Hub"));
    installFluffyTranslations(app);

    QCommandLineParser parser;
    parser.addHelpOption();
    const QCommandLineOption pageOption(QStringLiteral("page"), QStringLiteral("Open a Hub section."),
                                        QStringLiteral("section"), QStringLiteral("home"));
    const QCommandLineOption smokeOption(QStringLiteral("smoke-test"), QStringLiteral("Exit after rendering."));
    parser.addOption(pageOption);
    parser.addOption(smokeOption);
    const QCommandLineOption libraryOption(QStringLiteral("open-game-library"), QStringLiteral("Open the game library."));
    parser.addOption(libraryOption);
    parser.process(app);
    const bool openLibrary = parser.isSet(libraryOption);
    const QString page = openLibrary ? QStringLiteral("games") : parser.value(pageOption);
    const QStringList sections{QStringLiteral("home"), QStringLiteral("games"), QStringLiteral("tools"),
                               QStringLiteral("settings"), QStringLiteral("help"), QStringLiteral("couch"),
                               QStringLiteral("setup")};
    if (!sections.contains(page)) {
        qCritical().noquote() << "Unknown Hub section:" << page;
        return 1;
    }

    DesktopServices desktopActions;
    GamingClient gaming;
    LibraryClient library;
    GamingReadiness readiness;
    AppearanceSettings appearance;
    DockLayout dockLayout;
    MotionSettings motion;
    NativeProfileSettings nativeProfiles(motion);
    AppearanceProfiles profiles(appearance, &nativeProfiles);
    const QString platform = QGuiApplication::platformName();
    OfflineGuide guide(platform, QStringLiteral(FLUFFYOS_EXPERIENCE_FILE));
    QQmlApplicationEngine engine;
    engine.setInitialProperties({
        {QStringLiteral("baseName"), QSysInfo::prettyProductName()},
        {QStringLiteral("architecture"), QSysInfo::currentCpuArchitecture()},
        {QStringLiteral("qtVersion"), QString::fromLatin1(qVersion())},
        {QStringLiteral("displayPlatform"), platform},
        {QStringLiteral("initialSection"), page},
        {QStringLiteral("desktopActions"), QVariant::fromValue(&desktopActions)},
        {QStringLiteral("appearance"), QVariant::fromValue(&appearance)},
        {QStringLiteral("profiles"), QVariant::fromValue(&profiles)},
        {QStringLiteral("motion"), QVariant::fromValue(&motion)},
        {QStringLiteral("dockLayout"), QVariant::fromValue(&dockLayout)},
        {QStringLiteral("gaming"), QVariant::fromValue(&gaming)},
        {QStringLiteral("library"), QVariant::fromValue(&library)},
        {QStringLiteral("openLibrary"), openLibrary},
        {QStringLiteral("readiness"), QVariant::fromValue(&readiness)},
        {QStringLiteral("guide"), QVariant::fromValue(&guide)},
    });
    engine.loadFromModule("FluffyOS.Hub", "Main");
    if (engine.rootObjects().isEmpty()) {
        return 1;
    }

    if (parser.isSet(smokeOption)) {
        auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
        if (!window) {
            return 1;
        }
        QObject::connect(window, &QQuickWindow::frameSwapped, &app, [&app, platform] {
            qInfo().noquote() << "Fluffy Hub rendered on" << platform;
            app.quit();
        }, Qt::QueuedConnection);
        QTimer::singleShot(10000, &app, [&app] {
            qCritical() << "Fluffy Hub did not render a frame within 10 seconds";
            app.exit(1);
        });
    }
    return app.exec();
}
