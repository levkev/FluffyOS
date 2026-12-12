#include "bottles.h"

#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

using Bridge::Bottles;

class BottlesTest : public QObject
{
    Q_OBJECT

private slots:
    void setupVerification_data()
    {
        QTest::addColumn<QByteArray>("createStatus");
        QTest::addColumn<QByteArray>("listingStatus");
        QTest::addColumn<QByteArray>("listingOutput");
        QTest::addColumn<bool>("expectedOk");
        QTest::addColumn<QString>("creationMessage");
        QTest::addColumn<QString>("listingMessage");
        const QByteArray present = R"({"FluffyBridge-test":{}})";
        QTest::newRow("confirmed") << QByteArray("0") << QByteArray("0") << present << true
                                  << QStringLiteral("creation command completed") << QStringLiteral("lists the saved");
        QTest::newRow("failed-with-existing-environment") << QByteArray("9") << QByteArray("0") << present << false
                                  << QStringLiteral("exited with status 9") << QStringLiteral("lists the saved");
        QTest::newRow("listing-failed") << QByteArray("0") << QByteArray("4") << present << false
                                  << QStringLiteral("creation command completed") << QStringLiteral("exited with status 4");
        QTest::newRow("invalid-listing") << QByteArray("0") << QByteArray("0") << QByteArray("[]") << false
                                  << QStringLiteral("creation command completed") << QStringLiteral("invalid environment list");
        QTest::newRow("missing-environment") << QByteArray("0") << QByteArray("0") << QByteArray("{}") << false
                                  << QStringLiteral("creation command completed") << QStringLiteral("missing from");
    }

    void setupVerification()
    {
        QFETCH(QByteArray, createStatus);
        QFETCH(QByteArray, listingStatus);
        QFETCH(QByteArray, listingOutput);
        QFETCH(bool, expectedOk);
        QFETCH(QString, creationMessage);
        QFETCH(QString, listingMessage);
        const QTemporaryDir fixture;
        QVERIFY(fixture.isValid());
        QFile runner(QDir(fixture.path()).filePath(QStringLiteral("flatpak")));
        QVERIFY(runner.open(QIODevice::WriteOnly));
        QVERIFY(runner.write(R"(#!/bin/sh
case "$4" in
    new) printf 'dependency output\n'; printf 'creation stderr\n' >&2; exit "$TEST_CREATE_STATUS" ;;
    --json) printf '%s\n' "$TEST_LIST_OUTPUT"; printf 'listing stderr\n' >&2; exit "$TEST_LIST_STATUS" ;;
    *) exit 127 ;;
esac
)") > 0);
        runner.close();
        QVERIFY(runner.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner));
        const QByteArray path = qgetenv("PATH");
        qputenv("PATH", QFile::encodeName(fixture.path()));
        qputenv("TEST_CREATE_STATUS", createStatus);
        qputenv("TEST_LIST_STATUS", listingStatus);
        qputenv("TEST_LIST_OUTPUT", listingOutput);
        const auto result = Bottles::create(QStringLiteral("FluffyBridge-test"));
        qputenv("PATH", path);
        qunsetenv("TEST_CREATE_STATUS");
        qunsetenv("TEST_LIST_STATUS");
        qunsetenv("TEST_LIST_OUTPUT");
        QCOMPARE(result.ok, expectedOk);
        QVERIFY2(result.log.contains(creationMessage), qPrintable(result.log));
        QVERIFY2(result.log.contains(listingMessage), qPrintable(result.log));
        QVERIFY2(result.log.contains(QStringLiteral("creation stderr")), qPrintable(result.log));
        QVERIFY2(result.log.contains(QStringLiteral("listing stderr")), qPrintable(result.log));
    }
};

QTEST_GUILESS_MAIN(BottlesTest)
#include "bridge-bottles-test.moc"
