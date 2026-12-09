#include <QFile>
#include <QJSEngine>
#include <QtTest>

class WallpaperCropTest : public QObject
{
    Q_OBJECT

private slots:
    void cropCoversDifferentDisplayShapes()
    {
        QFile file(QStringLiteral(":/desktop/wallpapers/org.fluffyos.focalimage/contents/ui/crop.js"));
        QVERIFY(file.open(QIODevice::ReadOnly));
        QJSEngine engine;
        const auto script = engine.evaluate(QString::fromUtf8(file.readAll()));
        QVERIFY2(!script.isError(), qPrintable(script.toString()));

        const auto evaluate = [&engine](const QString &expression) {
            return engine.evaluate(expression).toNumber();
        };
        QCOMPARE(evaluate(QStringLiteral("coverScale(1280, 800, 1920, 960)")), 800.0 / 960.0);
        QCOMPARE(evaluate(QStringLiteral("coverScale(800, 1280, 1920, 960)")), 1280.0 / 960.0);
        QCOMPARE(evaluate(QStringLiteral("focalOffset(1280, 1600, 0)")), 0.0);
        QCOMPARE(evaluate(QStringLiteral("focalOffset(1280, 1600, 50)")), -160.0);
        QCOMPARE(evaluate(QStringLiteral("focalOffset(1280, 1600, 100)")), -320.0);
        QCOMPARE(evaluate(QStringLiteral("focalOffset(1280, 1600, 45)")), -80.0);
        QCOMPARE(evaluate(QStringLiteral("focalOffset(1280, 1600, -20)")), 0.0);
        QCOMPARE(evaluate(QStringLiteral("focalOffset(1280, 1600, 200)")), -320.0);
        QCOMPARE(evaluate(QStringLiteral("focalOffset(800, 800, 99)")), 0.0);
        QCOMPARE(evaluate(QStringLiteral("focalOffset(800, 0, 50)")), 0.0);
        QCOMPARE(evaluate(QStringLiteral("coverScale(1280, 800, 0, 0)")), 0.0);
    }
};

QTEST_GUILESS_MAIN(WallpaperCropTest)
#include "wallpaper-crop-test.moc"
