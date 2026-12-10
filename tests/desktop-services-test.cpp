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
