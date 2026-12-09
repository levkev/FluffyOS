#include "motionsettings.h"

#include <KConfigGroup>
#include <QTemporaryDir>
#include <QtTest>

class MotionSettingsTest : public QObject
{
    Q_OBJECT

private slots:
    void restoresExactCustomSpeedAndPreservesOtherKeys()
    {
        QTemporaryDir temporary;
        QVERIFY(temporary.isValid());
        const auto file = temporary.filePath(QStringLiteral("kdeglobals"));
        KConfig native(file, KConfig::SimpleConfig);
        native.group("KDE").writeEntry("AnimationDurationFactor", 0.75);
        native.group("KDE").writeEntry("SingleClick", true);
        native.group("General").writeEntry("ColorScheme", QStringLiteral("Custom"));
        QVERIFY(native.sync());

        MotionSettings motion(file);
        QCOMPARE(motion.factor(), 0.75);
        QVERIFY(motion.apply(0.75, 0.0));
        QCOMPARE(motion.factor(), 0.0);
        QVERIFY(motion.canUndo());
        MotionSettings reopened(file);
        QCOMPARE(reopened.factor(), 0.0);
        QVERIFY(motion.undo());
        QCOMPARE(motion.factor(), 0.75);
        QVERIFY(!motion.canUndo());

        native.reparseConfiguration();
        QVERIFY(native.group("KDE").readEntry("SingleClick", false));
        QCOMPARE(native.group("General").readEntry("ColorScheme", QString()), QStringLiteral("Custom"));
    }

    void removesOwnOverrideWhenUndoRestoresAnInheritedSetting()
    {
        QTemporaryDir temporary;
        QVERIFY(temporary.isValid());
        const auto file = temporary.filePath(QStringLiteral("motion-test"));
        MotionSettings motion(file);
        const auto original = motion.factor();
        QVERIFY(motion.apply(original, original == 0 ? 1.0 : 0.0));
        QVERIFY(motion.undo());
        QCOMPARE(motion.factor(), original);
        KConfig native(file, KConfig::SimpleConfig);
        QVERIFY(!native.group("KDE").hasKey("AnimationDurationFactor"));
    }

    void preservesAConcurrentSystemSettingsChange()
    {
        QTemporaryDir temporary;
        QVERIFY(temporary.isValid());
        const auto file = temporary.filePath(QStringLiteral("motion-test"));
        KConfig native(file, KConfig::SimpleConfig);
        native.group("KDE").writeEntry("AnimationDurationFactor", 1.0);
        QVERIFY(native.sync());

        MotionSettings motion(file);
        QVERIFY(motion.apply(1.0, 0.0));
        native.reparseConfiguration();
        native.group("KDE").writeEntry("AnimationDurationFactor", 2.0);
        QVERIFY(native.sync());

        QVERIFY(!motion.undo());
        QCOMPARE(motion.factor(), 2.0);
        QVERIFY(!motion.canUndo());
    }
};

QTEST_GUILESS_MAIN(MotionSettingsTest)
#include "motion-settings-test.moc"
