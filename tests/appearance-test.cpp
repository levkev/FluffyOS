#include "appearance.h"

#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

class AppearanceTest : public QObject
{
    Q_OBJECT

private slots:
    void appliesAcrossInstancesAndUndoesAfterRestart()
    {
        QTemporaryDir config;
        QVERIFY(config.isValid());
        AppearanceSettings first(config.path());
        AppearanceSettings observer(config.path());
        const auto defaults = first.current();
        QVERIFY(!first.canUndo());
        auto selected = defaults;
        selected.insert(QStringLiteral("primary"), QStringLiteral("#ffc86a"));
        selected.insert(QStringLiteral("secondary"), QStringLiteral("#62e4ac"));
        selected.insert(QStringLiteral("tertiary"), QStringLiteral("#33afdf"));
        selected.insert(QStringLiteral("material"), QStringLiteral("solid"));

        QVERIFY(first.apply(first.revision(), selected));
        selected.insert(QStringLiteral("primary"), QStringLiteral("#FFC86A"));
        selected.insert(QStringLiteral("secondary"), QStringLiteral("#62E4AC"));
        selected.insert(QStringLiteral("tertiary"), QStringLiteral("#33AFDF"));
        QTRY_COMPARE(observer.current(), selected);
        QCOMPARE(observer.revision(), first.revision());
        QVERIFY(observer.canUndo());

        AppearanceSettings reopened(config.path());
        QCOMPARE(reopened.current(), selected);
        QVERIFY(reopened.undo(reopened.revision()));
        QTRY_COMPARE(first.current(), defaults);
        QTRY_COMPARE(observer.current(), defaults);
        QVERIFY(!reopened.canUndo());
    }

    void rejectsInvalidAndConflictingEdits()
    {
        QTemporaryDir config;
        AppearanceSettings first(config.path());
        const auto oldRevision = first.revision();
        auto selected = first.current();
        selected[QStringLiteral("secondary")] = QStringLiteral("#ff00");
        QVERIFY(!first.apply(oldRevision, selected));
        QCOMPARE(first.revision(), oldRevision);
        QVERIFY(!QFile::exists(QDir(config.path()).filePath(QStringLiteral("appearance.json"))));

        selected = first.current();
        selected[QStringLiteral("material")] = QStringLiteral("solid");
        QVERIFY(first.apply(oldRevision, selected));
        QVERIFY(!first.apply(oldRevision, first.defaults()));
        QCOMPARE(first.current(), selected);

        const auto appliedRevision = first.revision();
        QVERIFY(first.apply(appliedRevision, selected));
        QCOMPARE(first.revision(), appliedRevision);
        QVERIFY(first.canUndo());
    }

    void leavesUnknownVersionsUntouched()
    {
        QTemporaryDir config;
        QFile file(QDir(config.path()).filePath(QStringLiteral("appearance.json")));
        const QByteArray future = "{\"schemaVersion\":2,\"overrides\":{\"material\":\"future\"}}";
        QVERIFY(file.open(QIODevice::WriteOnly));
        QCOMPARE(file.write(future), future.size());
        file.close();

        AppearanceSettings appearance(config.path());
        QCOMPARE(appearance.current(), appearance.defaults());
        QVERIFY(!appearance.apply(appearance.revision(), appearance.defaults()));
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), future);
    }
};

QTEST_GUILESS_MAIN(AppearanceTest)
#include "appearance-test.moc"
