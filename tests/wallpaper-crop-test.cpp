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
        QCOMPARE(evaluate(QStringLiteral("imageScale(1280, 800, 1920, 960)")), 800.0 / 960.0);
        QCOMPARE(evaluate(QStringLiteral("imageScale(800, 1280, 1920, 960)")), 1280.0 / 960.0);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(1280, 1600, 0)")), 0.0);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(1280, 1600, 50)")), -160.0);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(1280, 1600, 100)")), -320.0);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(1280, 1600, 45)")), -80.0);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(1280, 1600, -20)")), 0.0);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(1280, 1600, 200)")), -320.0);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(800, 800, 99)")), 0.0);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(800, 0, 50)")), 0.0);
        QCOMPARE(evaluate(QStringLiteral("imageScale(1280, 800, 0, 0)")), 0.0);

        // Fit letterboxes portrait displays and pillarboxes wide displays.
        QCOMPARE(evaluate(QStringLiteral("imageScale(800, 1280, 1920, 960, 'fit')")), 800.0 / 1920.0);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(1280, 400, 0, 'fit')")), 440.0);
        QCOMPARE(evaluate(QStringLiteral("imageScale(1920, 1080, 600, 1200, 'fit')")), 0.9);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(1920, 540, 100, 'fit')")), 690.0);

        // Centre ignores focal points and preserves the same crop in a scaled preview.
        QCOMPARE(evaluate(QStringLiteral("imageScale(800, 600, 1000, 400, 'centre', 1)")), 1.0);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(800, 1000, 0, 'centre')")), -100.0);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(600, 400, 100, 'centre')")), 100.0);
        QCOMPARE(evaluate(QStringLiteral("imageScale(200, 150, 1000, 400, 'centre', 0.25)")), 0.25);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(200, 250, 100, 'centre')")), -25.0);
        QCOMPARE(evaluate(QStringLiteral("imageScale(800, 600, 1000, 400, 'fill')")), 1.5);
        QCOMPARE(evaluate(QStringLiteral("imageOffset(800, 1500, 100, 'fill')")), -700.0);
    }
};

QTEST_GUILESS_MAIN(WallpaperCropTest)
#include "wallpaper-crop-test.moc"
