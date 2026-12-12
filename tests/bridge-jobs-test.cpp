#include "games.h"
#include "jobs.h"
#include "payload.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QTemporaryDir>
#include <QtTest>

using namespace Bridge;

class BridgeJobsTest : public QObject
{
    Q_OBJECT

private slots:
    void preservesOldReadyRecordsWhenTheMenuEntryIsRemoved()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        qputenv("XDG_DATA_HOME", directory.path().toUtf8());
        const auto id = stableId();
        QVERIFY(validId(id));

        const QJsonObject record{
            {QStringLiteral("version"), 1},
            {QStringLiteral("name"), QStringLiteral("Résumé & notes")},
            {QStringLiteral("state"), QStringLiteral("ready")},
            {QStringLiteral("suffix"), QStringLiteral("exe")},
            {QStringLiteral("program"), QString()}
        };
        QVERIFY(saveJob(id, record));
        QFile copy(ownedFile(id, record));
        QVERIFY(copy.open(QIODevice::WriteOnly));
        QVERIFY(copy.write("managed copy") > 0);
        copy.close();

        QVERIFY(jobIds().contains(id));
        QCOMPARE(loadJob(id), record);
        QVERIFY(writeLauncher(id, record.value(QStringLiteral("name")).toString()));
        QFile shortcut(launcherPath(id));
        QVERIFY(shortcut.open(QIODevice::ReadOnly));
        QVERIFY(shortcut.readAll().contains((QStringLiteral("Exec=fluffy-bridge --launch ") + id).toUtf8()));
        shortcut.close();
        QVERIFY(shortcut.remove());

        QCOMPARE(loadJob(id), record);
        QVERIFY(QFileInfo::exists(copy.fileName()));
        QVERIFY(writeLauncher(id, record.value(QStringLiteral("name")).toString()));
        QVERIFY(QFileInfo::exists(shortcut.fileName()));
    }

    void stagesStandaloneFilesWithLinuxOnlyNames()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        qputenv("XDG_DATA_HOME", directory.path().toUtf8());
        const QString name = QStringLiteral("--Résumé \"quoted\" 'notes'.exe");
        const QString source = directory.filePath(name);
        const QString companion = directory.filePath(QStringLiteral("payload.cab"));
        for (const auto &path : {source, companion}) {
            QFile file(path);
            QVERIFY(file.open(QIODevice::WriteOnly));
            QCOMPARE(file.write("fixture"), qsizetype(7));
        }

        QCOMPARE(payloadNames(source, {}), QStringList{name});
        QVERIFY(payloadNames(source, {companion}).isEmpty());
        const auto id = stableId();
        const QJsonObject record{{QStringLiteral("suffix"), QStringLiteral("exe")}};
        QVERIFY(saveJob(id, record));
        QVERIFY(stagePayload(id, record, source, {}));
        QFile copy(ownedFile(id, record));
        QCOMPARE(QFileInfo(copy).fileName(), QStringLiteral("source.exe"));
        QVERIFY(copy.open(QIODevice::ReadOnly));
        QCOMPARE(copy.readAll(), QByteArray("fixture"));
        QVERIFY(QFileInfo::exists(source));
    }

    void stagesOnlyTheApprovedCompanionFiles()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        qputenv("XDG_DATA_HOME", directory.path().toUtf8());
        const QString source = directory.filePath(QStringLiteral("Setup.msi"));
        const QString companion = directory.filePath(QStringLiteral("payload & notes.cab"));
        const QString outside = directory.filePath(QStringLiteral("not selected.txt"));
        for (const auto &path : {source, companion, outside}) {
            QFile file(path);
            QVERIFY(file.open(QIODevice::WriteOnly));
            QVERIFY(file.write("fixture") > 0);
        }

        const auto names = payloadNames(source, {companion});
        QCOMPARE(names, QStringList({QStringLiteral("Setup.msi"), QStringLiteral("payload & notes.cab")}));
        QVERIFY(payloadNames(source, {companion, companion}).isEmpty());
        const auto id = stableId();
        const QJsonObject record{
            {QStringLiteral("version"), 1},
            {QStringLiteral("suffix"), QStringLiteral("msi")},
            {QStringLiteral("payload"), QJsonArray::fromStringList(names)}
        };
        QVERIFY(saveJob(id, record));
        QVERIFY(stagePayload(id, record, source, {companion}));
        const auto scope = verifiedPayloadDirectory(id, record);
        QVERIFY(!scope.isEmpty());
        QVERIFY(QFileInfo::exists(ownedFile(id, record)));
        QVERIFY(!QFileInfo::exists(QDir(scope).filePath(QFileInfo(outside).fileName())));

        QVERIFY(QFile::link(outside, QDir(scope).filePath(QStringLiteral("unexpected"))));
        QVERIFY(verifiedPayloadDirectory(id, record).isEmpty());
    }

    void recognisesOnlyTheSteamGameNamedByTheManifest()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        QDir library(directory.path());
        QVERIFY(library.mkpath(QStringLiteral("steamapps/common/Demo")));
        QVERIFY(library.mkpath(QStringLiteral("steamapps/common/Other")));
        for (const QString &file : {QStringLiteral("steamapps/common/Demo/game.exe"),
                                   QStringLiteral("steamapps/common/Other/game.exe")}) {
            QFile executable(library.filePath(file));
            QVERIFY(executable.open(QIODevice::WriteOnly));
        }
        QFile manifest(library.filePath(QStringLiteral("steamapps/appmanifest_12.acf")));
        QVERIFY(manifest.open(QIODevice::WriteOnly));
        QVERIFY(manifest.write(R"acf("AppState" { "appid" "12" "installdir" "Demo" })acf") > 0);
        manifest.close();

        QCOMPARE(gameOwnerFor(library.filePath(QStringLiteral("steamapps/common/Demo/game.exe"))), GameOwner::Steam);
        QCOMPARE(gameOwnerFor(library.filePath(QStringLiteral("steamapps/common/Other/game.exe"))), GameOwner::Unknown);
    }

    void rejectsInvalidIdentifiersAndDoesNotExposePathsForThem()
    {
        QVERIFY(!validId(QStringLiteral("../outside")));
        QVERIFY(loadJob(QStringLiteral("../outside")).isEmpty());
        QVERIFY(launcherPath(QStringLiteral("../outside")).isEmpty());
        QVERIFY(!writeLauncher(QStringLiteral("../outside"), QStringLiteral("Anything")));
        QVERIFY(!saveJob(QStringLiteral("../outside"), {}));
        QVERIFY(ownedFile(QStringLiteral("../outside"), {}).isEmpty());
    }
};

QTEST_GUILESS_MAIN(BridgeJobsTest)
#include "bridge-jobs-test.moc"
