#include "desktopservices.h"

#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

class DesktopServicesTest : public QObject
{
    Q_OBJECT

private slots:
    void opensCouchWithTheNativeSetupModules()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        qputenv("PATH", directory.path().toUtf8());
        QFile log(directory.filePath("launch.log"));
        qputenv("FLUFFY_TEST_LAUNCH_LOG", log.fileName().toUtf8());

        DesktopServices services;
        services.activate("steam-big-picture");
        QVERIFY(!services.error().isEmpty());
        const QStringList executables{QStringLiteral("fluffy-hub"), QStringLiteral("systemsettings"), QStringLiteral("steam")};
        for (const auto &name : executables) {
            QFile executable(directory.filePath(name));
            QVERIFY(executable.open(QIODevice::WriteOnly));
            QVERIFY(executable.write("#!/bin/sh\nprintf '%s:%s\\n' \"${0##*/}\" \"$*\" >> \"$FLUFFY_TEST_LAUNCH_LOG\"\n") > 0);
            QVERIFY(executable.setPermissions(QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner));
        }

        const QList<QPair<QString, QByteArray>> launches{
            {QStringLiteral("couch"), "fluffy-hub:--page couch\n"},
            {QStringLiteral("kde-bluetooth"), "systemsettings:kcm_bluetooth\n"},
            {QStringLiteral("kde-controller"), "systemsettings:kcm_gamecontroller\n"},
            {QStringLiteral("kde-audio"), "systemsettings:kcm_pulseaudio\n"},
            {QStringLiteral("kde-fonts"), "systemsettings:kcm_fonts\n"},
            {QStringLiteral("steam-big-picture"), "steam:steam://open/bigpicture\n"}
        };
        QByteArray expected;
        for (const auto &[action, arguments] : launches) {
            services.activate(action);
            QVERIFY(services.error().isEmpty());
            expected.append(arguments);
            QTRY_COMPARE(log.size(), expected.size());
        }
        QVERIFY(log.open(QIODevice::ReadOnly));
        QCOMPARE(log.readAll(), expected);
    }

    void installsKnownLaunchersInSystemScopeAndCanRetry()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        qputenv("PATH", directory.path().toUtf8());
        qputenv("FLUFFY_TEST_LOG", directory.filePath("commands").toUtf8());
        qputenv("FLUFFY_TEST_APPS", directory.filePath("apps").toUtf8());

        QFile flatpak(directory.filePath("flatpak"));
        QVERIFY(flatpak.open(QIODevice::WriteOnly));
        QVERIFY(flatpak.write(R"(#!/bin/sh
printf '%s\n' "$*" >> "$FLUFFY_TEST_LOG"
case "$1" in
list)
    [ ! -f "$FLUFFY_TEST_APPS" ] || /bin/cat "$FLUFFY_TEST_APPS"
    ;;
remote-add)
    if [ "$FLUFFY_TEST_MODE" = remote-error ]; then
        echo 'Invalid remote arguments' >&2
        exit 2
    fi
    if [ "$FLUFFY_TEST_MODE" = offline ]; then
        printf '%s\n' 'Connection unavailable' >&2
        exit 1
    fi
    if [ "$FLUFFY_TEST_MODE" = unauthorized ]; then
        printf '%s\n' 'Flatpak system operation ConfigureRemote not allowed for user' >&2
        exit 1
    fi
    ;;
remotes)
    url=https://dl.flathub.org/repo/
    [ "$FLUFFY_TEST_MODE" != other-remote ] || url=https://example.invalid/repo/
    printf 'flathub\t%s\n' "$url"
    ;;
*) exit 2 ;;
esac
)") > 0);
        QVERIFY(flatpak.setPermissions(QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner));
        flatpak.close();

        QFile installer(directory.filePath("fluffyos-flatpak-install"));
        QVERIFY(installer.open(QIODevice::WriteOnly));
        QVERIFY(installer.write(R"(#!/bin/sh
printf '%s\n' "install $*" >> "$FLUFFY_TEST_LOG"
case "$FLUFFY_TEST_MODE" in
denied) exit 2 ;;
dismissed) exit 3 ;;
wait) printf '%s\n' authorized; exec /bin/sleep 30 ;;
esac
printf '%s\n' authorized
printf '%s\n' "$2" >> "$FLUFFY_TEST_APPS"
)") > 0);
        QVERIFY(installer.setPermissions(QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner));
        installer.close();

        DesktopServices services;
        services.installLauncher("unknown");
        QVERIFY(!services.installingLauncher());

        qputenv("FLUFFY_TEST_MODE", "offline");
        services.installLauncher("heroic");
        QTRY_VERIFY(!services.installingLauncher());
        QCOMPARE(services.launcherInstallDetails(), QStringLiteral("Connection unavailable"));
        QVERIFY(!services.flatpakLauncherInstalled("heroic"));

        const QString failedStatus = services.launcherInstallStatus();
        QCOMPARE(failedStatus, QStringLiteral("Setup did not finish. Review the details and try again."));

        qputenv("FLUFFY_TEST_MODE", "unauthorized");
        services.installLauncher("heroic");
        QTRY_VERIFY(!services.installingLauncher());
        QCOMPARE(services.launcherInstallStatus(), failedStatus);
        QCOMPARE(services.launcherInstallDetails(),
                 QStringLiteral("Flatpak system operation ConfigureRemote not allowed for user"));
        QVERIFY(!services.flatpakLauncherInstalled("heroic"));

        qputenv("FLUFFY_TEST_MODE", "remote-error");
        services.installLauncher("heroic");
        QTRY_VERIFY(!services.installingLauncher());
        QCOMPARE(services.launcherInstallStatus(), failedStatus);
        QCOMPARE(services.launcherInstallDetails(), QStringLiteral("Invalid remote arguments"));

        qputenv("FLUFFY_TEST_MODE", "other-remote");
        services.installLauncher("heroic");
        QTRY_VERIFY(!services.installingLauncher());
        QVERIFY(services.launcherInstallStatus().contains("different settings"));
        QVERIFY(!services.flatpakLauncherInstalled("heroic"));

        qputenv("FLUFFY_TEST_MODE", "denied");
        services.installLauncher("bottles");
        QTRY_VERIFY(!services.installingLauncher());
        QCOMPARE(services.launcherInstallStatus(),
                 QStringLiteral("Installation stopped without administrator approval. You can retry from Games."));
        QVERIFY(services.launcherInstallDetails().isEmpty());
        QVERIFY(!services.flatpakLauncherInstalled("bottles"));

        qputenv("FLUFFY_TEST_MODE", "dismissed");
        services.installLauncher("bottles");
        QTRY_VERIFY(!services.installingLauncher());
        QVERIFY(services.launcherInstallStatus().contains("canceled"));
        QVERIFY(services.launcherInstallDetails().isEmpty());
        QVERIFY(!services.flatpakLauncherInstalled("bottles"));

        qputenv("FLUFFY_TEST_MODE", "wait");
        services.installLauncher("heroic");
        QTRY_VERIFY(services.launcherInstallStatus().startsWith("Installing"));
        services.installLauncher("bottles");
        services.cancelLauncherInstall();
        QTRY_VERIFY(!services.installingLauncher());
        QVERIFY(services.launcherInstallStatus().contains("canceled"));
        QVERIFY(!services.flatpakLauncherInstalled("heroic"));

        qunsetenv("FLUFFY_TEST_MODE");
        services.installLauncher("heroic");
        QTRY_VERIFY(!services.installingLauncher());
        QTRY_VERIFY(services.flatpakLauncherInstalled("heroic"));
        services.installLauncher("heroic");
        QTRY_VERIFY(!services.installingLauncher());
        QVERIFY(services.launcherInstallStatus().contains("already installed"));

        services.installLauncher("bottles");
        QTRY_VERIFY(!services.installingLauncher());
        QTRY_VERIFY(services.flatpakLauncherInstalled("bottles"));
        QFile log(directory.filePath("commands"));
        QVERIFY(log.open(QIODevice::ReadOnly));
        const auto commands = log.readAll();
        QCOMPARE(commands.count("install flathub com.heroicgameslauncher.hgl stable\n"), 2);
        QCOMPARE(commands.count("install flathub com.usebottles.bottles stable\n"), 3);
    }

    void detectsAndOpensSupportedLaunchers()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        qputenv("PATH", directory.path().toUtf8());
        qputenv("FLUFFY_TEST_LAUNCH_LOG", (directory.path() + "/launch.log").toUtf8());
        DesktopServices services;
        services.refreshLaunchers();
        QVERIFY(!services.steamInstalled());
        QVERIFY(services.flatpakStatusKnown());
        QVERIFY(!services.flatpakLauncherInstalled("bottles"));

        QFile steam(directory.filePath("steam"));
        QVERIFY(steam.open(QIODevice::WriteOnly));
        QVERIFY(steam.write("#!/bin/sh\nexit 0\n") > 0);
        QVERIFY(steam.setPermissions(QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner));
        steam.close();

        QFile flatpak(directory.filePath("flatpak"));
        QVERIFY(flatpak.open(QIODevice::WriteOnly));
        QVERIFY(flatpak.write(R"(#!/bin/sh
if [ "$1" = list ] && [ "$2" = --app ] && [ "$3" = --columns=application ]; then
    printf '%s\n' com.heroicgameslauncher.hgl com.usebottles.bottles
elif [ "$1" = run ]; then
    printf '%s\n' "$2" >> "$FLUFFY_TEST_LAUNCH_LOG"
else
    exit 2
fi
)") > 0);
        QVERIFY(flatpak.setPermissions(QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner));
        flatpak.close();

        services.refreshLaunchers();
        QTRY_VERIFY(!services.inspectingLaunchers());
        QVERIFY(services.steamInstalled());
        QVERIFY(services.flatpakStatusKnown());
        QVERIFY(services.flatpakLauncherInstalled("heroic"));
        QVERIFY(services.flatpakLauncherInstalled("bottles"));
        QVERIFY(!services.flatpakLauncherInstalled("unknown"));

        QFile log(directory.filePath("launch.log"));
        services.activate("heroic");
        const QByteArray heroic("com.heroicgameslauncher.hgl\n");
        QTRY_COMPARE(log.size(), heroic.size());
        services.activate("bottles");
        const QByteArray expected = heroic + "com.usebottles.bottles\n";
        QTRY_COMPARE(log.size(), expected.size());
        QVERIFY(log.open(QIODevice::ReadOnly));
        QCOMPARE(log.readAll(), expected);

        QVERIFY(flatpak.open(QIODevice::WriteOnly | QIODevice::Truncate));
        QVERIFY(flatpak.write("#!/bin/sh\nexit 2\n") > 0);
        flatpak.close();
        services.refreshLaunchers();
        QTRY_VERIFY(!services.inspectingLaunchers());
        QVERIFY(!services.flatpakStatusKnown());
        services.activate("bottles");
        QVERIFY(!services.error().isEmpty());
    }
};

QTEST_GUILESS_MAIN(DesktopServicesTest)
#include "desktop-services-test.moc"
