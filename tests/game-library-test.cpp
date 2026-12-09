#include "library.h"
#include "game-library-test.h"

#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

using namespace Gaming;

void GameLibraryTest::scansInstalledAppsInExternalLibraries()
{
    QTemporaryDir scratch;
    QVERIFY(scratch.isValid());
    QDir base(scratch.path());
    QVERIFY(base.mkpath("Steam/steamapps"));
    QVERIFY(base.mkpath("External Library/steamapps/common/Installed Game"));
    QVERIFY(base.mkpath("External Library/steamapps/common/Download"));
    QVERIFY(base.mkpath("External Library/steamapps/common/Runtime"));
    QVERIFY(base.mkpath("External Library/steamapps/common/Damaged"));

    const QString metadata = QStringLiteral(R"vdf("libraryfolders"
    {
        "0" { "path" "%1" }
        "1" { "path" "%2" "apps" { "123" "123456" } }
        "2" { "path" "/missing/drive" }
    }
    )vdf").arg(base.filePath("Steam"), base.filePath("External Library"));
    QVERIFY(write(base.filePath("Steam/steamapps/libraryfolders.vdf"), metadata.toUtf8()));
    QDir apps(base.filePath("External Library/steamapps"));
    QVERIFY(write(apps.filePath("appmanifest_123.acf"),
        R"acf("AppState" { "appid" "123" "name" "Test \"quoted\" game"
            "installdir" "Installed Game" "StateFlags" "4" })acf"));
    QVERIFY(write(apps.filePath("appmanifest_234.acf"),
        R"acf("AppState" { "appid" "234" "name" "Still downloading"
            "installdir" "Download" "StateFlags" "2" })acf"));
    QVERIFY(write(apps.filePath("appmanifest_345.acf"),
        R"acf("AppState" { "appid" "345" "name" "Steam Linux Runtime 3.0"
            "installdir" "Runtime" "StateFlags" "4" })acf"));
    QVERIFY(write(apps.filePath("appmanifest_456.acf"),
        R"acf("AppState" { "appid" "456" "name" "Missing game files"
             "installdir" "Absent" "StateFlags" "4" })acf"));
    QVERIFY(write(apps.filePath("appmanifest_567.acf"),
        R"acf("AppState" { "appid" "567" "name" "Malformed"
             "installdir" "Damaged" "StateFlags" "4")acf"));

    const auto scan = scanSteam({base.filePath("Steam")});
    QVERIFY(scan.steamReadable);
    QCOMPARE(scan.entries.size(), 1);
    QCOMPARE(scan.entries.first().title, QStringLiteral("Test \"quoted\" game"));
    QCOMPARE(scan.entries.first().id, QStringLiteral("steam:123"));
    QCOMPARE(scan.entries.first().launchTarget, QStringLiteral("123"));
}

void GameLibraryTest::distinguishesMissingAndEmptySteamLibraries()
{
    QTemporaryDir scratch;
    QVERIFY(scratch.isValid());
    QVERIFY(!scanSteam({scratch.path()}).steamReadable);
    QVERIFY(QDir(scratch.path()).mkpath("steamapps"));
    const auto found = scanSteam({scratch.path()});
    QVERIFY(found.steamReadable);
    QVERIFY(found.entries.isEmpty());
}

bool GameLibraryTest::write(const QString &path, const QByteArray &contents)
{
    QFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(contents) == contents.size();
}
QTEST_GUILESS_MAIN(GameLibraryTest)
