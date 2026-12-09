#include "jobs.h"

#include <QFile>
#include <QFileInfo>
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
