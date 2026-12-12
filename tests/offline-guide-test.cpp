#include "offlineguide.h"

#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

class OfflineGuideTest : public QObject
{
    Q_OBJECT

private slots:
    void searchMatchesAllTermsAndHandlesNoResults()
    {
        OfflineGuide guide(QStringLiteral("wayland"));
        QVERIFY(guide.search(QString()).size() >= 8);
        QCOMPARE(guide.search(QStringLiteral("   ")), guide.search(QString()));
        const auto results = guide.search(QStringLiteral("RECOVERY   PROFILE"));
        QCOMPARE(results.size(), 1);
        QCOMPARE(results.first().toMap().value(QStringLiteral("title")).toString(),
                 QStringLiteral("Restore a usable desktop"));
        QVERIFY(!guide.search(QStringLiteral("fluffy-track-game steam")).isEmpty());
        const auto couch = guide.search(QStringLiteral("couch bluetooth"));
        QCOMPARE(couch.size(), 1);
        QCOMPARE(couch.first().toMap().value(QStringLiteral("action")).toString(), QStringLiteral("games"));
        QVERIFY(guide.search(QStringLiteral("unknownqwerty")).isEmpty());
    }

    void reportExportMatchesPreview()
    {
        QTemporaryDir folder;
        QVERIFY(folder.isValid());
        const auto metadata = folder.filePath(QStringLiteral("experience-version"));
        QFile version(metadata);
        QVERIFY(version.open(QIODevice::WriteOnly));
        const QByteArray record("0.1.0~dev65+qa286.1\n");
        QCOMPARE(version.write(record), record.size());
        version.close();
        const auto previous = QCoreApplication::applicationVersion();
        QCoreApplication::setApplicationVersion(QStringLiteral("0.1.0~dev66"));
        OfflineGuide guide(QStringLiteral("wayland"), metadata);
        QCoreApplication::setApplicationVersion(previous);
        QCOMPARE(guide.experienceVersion(), QStringLiteral("0.1.0~dev65+qa286.1"));
        QVERIFY(guide.report().contains(QStringLiteral("FluffyOS experience: 0.1.0~dev65+qa286.1\nFluffy Hub: 0.1.0~dev66\n")));
        QVERIFY(guide.report().contains(QSysInfo::prettyProductName()));
        const auto local = QUrl::fromLocalFile(folder.filePath(QStringLiteral("support.txt")));
        QVERIFY(!guide.saveReport(QUrl(QStringLiteral("https://example.invalid/report.txt"))));
        QVERIFY(guide.saveReport(local));
        QFile report(local.toLocalFile());
        QVERIFY(report.open(QIODevice::ReadOnly));
        QCOMPARE(report.readAll(), guide.report().toUtf8());
        QVERIFY(guide.report().contains(QStringLiteral("Display platform: wayland")));
    }

    void rejectsMissingOrMalformedExperienceVersion()
    {
        QTemporaryDir folder;
        QVERIFY(folder.isValid());
        const auto path = folder.filePath(QStringLiteral("experience-version"));
        OfflineGuide missing(QStringLiteral("wayland"), path);
        QCOMPARE(missing.experienceVersion(), QStringLiteral("Unavailable"));
        for (const auto &bytes : {QByteArray(), QByteArray("0.1.0\nextra"), QByteArray("0.1.0\n\n"),
                                  QByteArray("unknown"), QByteArray(129, '9')}) {
            QFile file(path);
            QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Truncate));
            QCOMPARE(file.write(bytes), bytes.size());
            file.close();
            OfflineGuide guide(QStringLiteral("wayland"), path);
            QCOMPARE(guide.experienceVersion(), QStringLiteral("Unavailable"));
            QVERIFY(guide.report().contains(QStringLiteral("FluffyOS experience: Unavailable\n")));
        }
    }

    void findsOfflineRecoveryInstructions()
    {
        OfflineGuide guide(QStringLiteral("wayland"));
        for (const auto &query : {QStringLiteral("boot kernel ext4"),
                                  QStringLiteral("interrupted lock package")}) {
            const auto matches = guide.search(query);
            QCOMPARE(matches.size(), 1);
            const auto topic = matches.first().toMap();
            QVERIFY(topic.value(QStringLiteral("body")).toString().contains(
                QStringLiteral("/usr/share/fluffyos/recovery.md")));
        }
    }
};

QTEST_GUILESS_MAIN(OfflineGuideTest)
#include "offline-guide-test.moc"
