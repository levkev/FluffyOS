#include "translations.h"

#include <QTest>

class LocalizationTest : public QObject
{
    Q_OBJECT

private slots:
    void preferEnglish()
    {
        QVERIFY(!installFluffyTranslations(*QCoreApplication::instance()));
        QCOMPARE(QCoreApplication::translate("Main", "Help"), QStringLiteral("Help"));
    }

    void languageFallback()
    {
        auto &app = *QCoreApplication::instance();
        QVERIFY(!installFluffyTranslations(app, QLocale(QStringLiteral("en_GB"))));
        QCOMPARE(QCoreApplication::translate("Main", "Help"), QStringLiteral("Help"));

        QVERIFY(installFluffyTranslations(app, QLocale(QStringLiteral("de_CH"))));
        QVERIFY(installFluffyTranslations(app, QLocale(QStringLiteral("de_CH"))));
        QCOMPARE(app.findChildren<QTranslator *>(QStringLiteral("fluffyos-translator")).size(), 1);
        QCOMPARE(QCoreApplication::translate("Main", "Help"), QStringLiteral("Hilfe"));
        QCOMPARE(QCoreApplication::translate("Main", "Continue setup"), QStringLiteral("Einrichtung fortsetzen"));
        QCOMPARE(QCoreApplication::translate("SetupPage", "Welcome to FluffyOS"), QStringLiteral("Willkommen bei FluffyOS"));
        QCOMPARE(QCoreApplication::translate("HelpPage", "About FluffyOS"), QStringLiteral("Über FluffyOS"));
        QCOMPARE(QCoreApplication::translate("OfflineGuide", "Check for updates"), QStringLiteral("Nach Updates suchen"));
        QCOMPARE(QCoreApplication::translate("BridgeWindow", "Change %n companion file(s)…", nullptr, 1),
                 QStringLiteral("1 Zusatzdatei ändern…"));
        QCOMPARE(QCoreApplication::translate("BridgeWindow", "Change %n companion file(s)…", nullptr, 2),
                 QStringLiteral("2 Zusatzdateien ändern…"));
        QCOMPARE(QCoreApplication::translate("config", "Center focal point"), QStringLiteral("Fokuspunkt zentrieren"));
        QCOMPARE(QCoreApplication::translate("configCards", "Visible cards"), QStringLiteral("Sichtbare Karten"));
    }
};

QTEST_GUILESS_MAIN(LocalizationTest)
#include "localization-test.moc"
