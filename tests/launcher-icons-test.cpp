#include <QImage>
#include <QtTest>

class LauncherIconsTest : public QObject
{
    Q_OBJECT

private slots:
    void sizeAndFeatures_data()
    {
        QTest::addColumn<int>("size");
        for (const int size : {16, 24, 32, 48, 64, 128}) {
            QTest::addRow("%d px", size) << size;
        }
    }

    void sizeAndFeatures()
    {
        QFETCH(int, size);
        const QImage icon(QStringLiteral(FLUFFYOS_LAUNCHER_ICON_DIR "/%1.png").arg(size));
        QCOMPARE(icon.size(), QSize(size, size));
        QVERIFY(icon.hasAlphaChannel());
        QCOMPARE(icon.pixelColor(0, 0).alpha(), 0);
        QCOMPARE(icon.pixelColor(size - 1, size - 1).alpha(), 0);

        const int starX = size * 28 / 32;
        const int starY = size * 4 / 32;
        const int muzzleX = size * 28 / 32;
        const int muzzleY = size * 18 / 32;
        QVERIFY(icon.pixelColor(starX, starY).alpha() >= 192);
        QVERIFY(icon.pixelColor(muzzleX, muzzleY).alpha() >= 128);
        QCOMPARE(icon.pixelColor(starX, size * 10 / 32).alpha(), 0);
    }
};

QTEST_GUILESS_MAIN(LauncherIconsTest)
#include "launcher-icons-test.moc"
