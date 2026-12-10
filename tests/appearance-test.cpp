#include "appearance.h"

#include <KConfigGroup>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QTemporaryDir>
#include <QtTest>

class AppearanceTest : public QObject
{
    Q_OBJECT

private slots:
    void quietRetainsLookAndUndoAcrossRestart()
    {
        QTemporaryDir config;
        QVERIFY(config.isValid());
        AppearanceSettings appearance(config.path());
        AppearanceSettings observer(config.path());
        const auto defaults = appearance.current();
        auto choice = defaults;
        choice.insert(QStringLiteral("presence"), QStringLiteral("showcase"));
        choice.insert(QStringLiteral("density"), QStringLiteral("compact"));
        choice.insert(QStringLiteral("material"), QStringLiteral("solid"));
        QVERIFY(appearance.apply(appearance.revision(), choice));
        QTRY_COMPARE(observer.current(), choice);
        const auto beforeQuiet = appearance.revision();
        QVERIFY(appearance.setQuiet(beforeQuiet, true));
        QTRY_VERIFY(observer.quiet());
        auto quietChoice = choice;
        quietChoice.insert(QStringLiteral("presence"), QStringLiteral("subtle"));
        QCOMPARE(observer.effective(), quietChoice);
        QCOMPARE(observer.current(), choice);

        AppearanceSettings reopened(config.path());
        QVERIFY(reopened.quiet());
        QCOMPARE(reopened.effective(), quietChoice);
        QVERIFY(reopened.canUndo());
        QVERIFY(!reopened.setQuiet(beforeQuiet, false));
        QVERIFY(reopened.quiet());
        QVERIFY(reopened.setQuiet(reopened.revision(), false));
        QCOMPARE(reopened.effective(), choice);
        QVERIFY(reopened.undo(reopened.revision()));
        QCOMPARE(reopened.current(), defaults);
    }

    void cardTextContrastAccountsForTintAndOpacity()
    {
        QTemporaryDir config;
        QVERIFY(config.isValid());
        AppearanceSettings settings(config.path());
        const auto card = [&settings](const QColor &text, const QColor &surface) {
            return settings.cardTextStyle(text, surface);
        };

        const QColor native(QStringLiteral("#a49ab9"));
        const QColor navy(QStringLiteral("#101c33"));
        const auto opaque = card(native, navy);
        QCOMPARE(opaque.value(QStringLiteral("foreground")).value<QColor>(), native);
        QVERIFY(opaque.value(QStringLiteral("meetsTarget")).toBool());
        QColor tint = navy;
        tint.setAlphaF(0.82);
        const auto translucent = card(Qt::white, tint);
        QVERIFY(translucent.value(QStringLiteral("ratio")).toDouble()
                < card(Qt::white, navy).value(QStringLiteral("ratio")).toDouble());
        QCOMPARE(card(native, tint).value(QStringLiteral("foreground")).value<QColor>(), QColor(Qt::white));

        const auto bright = card(Qt::white, Qt::white);
        QCOMPARE(bright.value(QStringLiteral("foreground")).value<QColor>(), QColor(Qt::black));
        QCOMPARE(bright.value(QStringLiteral("ratio")).toDouble(), 21.0);
        const auto dark = card(Qt::black, Qt::black);
        QCOMPARE(dark.value(QStringLiteral("foreground")).value<QColor>(), QColor(Qt::white));
        QCOMPARE(dark.value(QStringLiteral("ratio")).toDouble(), 21.0);

        const auto variable = card(QColor(QStringLiteral("#777777")), QColor(0, 0, 0, 0));
        QCOMPARE(variable.value(QStringLiteral("ratio")).toDouble(), 1.0);
        QVERIFY(!variable.value(QStringLiteral("meetsTarget")).toBool());
    }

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

        selected.insert(QStringLiteral("gradient"), QStringLiteral("up"));
        selected.insert(QStringLiteral("cardOpacity"), 82);
        selected.insert(QStringLiteral("cardRadius"), 24);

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

    void highContrastOverridesEffectiveAppearanceOnly()
    {
        QTemporaryDir config;
        QVERIFY(config.isValid());
        const auto schemePath = QDir(config.path()).filePath(QStringLiteral("kdeglobals"));
        KConfig native(schemePath, KConfig::SimpleConfig);
        native.group("General").writeEntry("ColorScheme", QStringLiteral("FluffyHighContrast"));
        QVERIFY(native.sync());

        AppearanceSettings selected(config.path(), schemePath);
        QVERIFY(selected.highContrast());
        QCOMPARE(selected.effective().value(QStringLiteral("material")).toString(), QStringLiteral("solid"));
        QCOMPARE(selected.effective().value(QStringLiteral("gradient")).toString(), QStringLiteral("off"));
        QCOMPARE(selected.effective().value(QStringLiteral("primary")).toString(), QStringLiteral("#FFDD73"));

        auto normal = selected.current();
        normal[QStringLiteral("primary")] = QStringLiteral("#DCDCFF");
        normal[QStringLiteral("cardOpacity")] = 83;
        QVERIFY(selected.apply(selected.revision(), normal));
        QCOMPARE(selected.current(), normal);
        QCOMPARE(selected.effective().value(QStringLiteral("primary")).toString(), QStringLiteral("#FFDD73"));

        native.group("General").writeEntry("ColorScheme", QStringLiteral("FluffyNeon"));
        QVERIFY(native.sync());
        AppearanceSettings restored(config.path(), schemePath);
        QVERIFY(!restored.highContrast());
        QCOMPARE(restored.effective(), normal);
    }

    void dawnUsesLightRolesWithoutReplacingSavedAppearance()
    {
        QTemporaryDir config;
        QVERIFY(config.isValid());
        const auto schemePath = config.filePath(QStringLiteral("kdeglobals"));
        KConfig native(schemePath, KConfig::SimpleConfig);
        AppearanceSettings selected(config.path(), schemePath);

        auto normal = selected.current();
        normal[QStringLiteral("primary")] = QStringLiteral("#4DE0BC");
        normal[QStringLiteral("cardTint")] = QStringLiteral("ice");
        normal[QStringLiteral("cardOpacity")] = 93;
        normal[QStringLiteral("density")] = QStringLiteral("compact");
        QVERIFY(selected.apply(selected.revision(), normal));

        native.group("General").writeEntry("ColorScheme", QStringLiteral("FluffyDawn"));
        QVERIFY(native.sync());
        AppearanceSettings light(config.path(), schemePath);
        QVERIFY(light.lightScheme());
        QVERIFY(!light.highContrast());
        QCOMPARE(light.current(), normal);
        auto expected = normal;
        expected[QStringLiteral("primary")] = QStringLiteral("#8B2471");
        expected[QStringLiteral("secondary")] = QStringLiteral("#593BA1");
        expected[QStringLiteral("tertiary")] = QStringLiteral("#17627D");
        expected[QStringLiteral("cardBackground")] = QStringLiteral("#F0E3EF");
        expected[QStringLiteral("cardForeground")] = QStringLiteral("#251B32");
        QCOMPARE(light.effective(), expected);
        QCOMPARE(light.revision(), selected.revision());

        native.group("General").writeEntry("ColorScheme", QStringLiteral("FluffyNeon"));
        QVERIFY(native.sync());
        AppearanceSettings restored(config.path(), schemePath);
        QVERIFY(!restored.lightScheme());
        QCOMPARE(restored.effective(), normal);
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

        for (const auto &invalid : QList<QPair<QString, QVariant>>{
                 {QStringLiteral("gradient"), QStringLiteral("diagonal")},
                 {QStringLiteral("cardOpacity"), 81},
                 {QStringLiteral("cardOpacity"), 89.5},
                 {QStringLiteral("cardOpacity"), QStringLiteral("89")},
                 {QStringLiteral("density"), QStringLiteral("unknown")},
                 {QStringLiteral("cardRadius"), 25}}) {
            auto invalidChoice = first.current();
            invalidChoice.insert(invalid.first, invalid.second);
            QVERIFY(!first.apply(oldRevision, invalidChoice));
            QCOMPARE(first.revision(), oldRevision);
        }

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

    void readsLegacySettingsAndPreservesUndoDuringMigration()
    {
        QTemporaryDir config;
        const QString path = QDir(config.path()).filePath(QStringLiteral("appearance.json"));
        QFile file(path);
        const QByteArray legacy = R"({
            "schemaVersion": 1,
            "presetId": "fluffy-neon",
            "revision": "83ab8c71-a780-4d69-b37b-d8387f58b4e1",
            "overrides": {"primary": "#FFC86A", "material": "solid"},
            "previous": {"primary": "#62E4AC"}
        })";
        QVERIFY(file.open(QIODevice::WriteOnly));
        QCOMPARE(file.write(legacy), legacy.size());
        file.close();

        AppearanceSettings appearance(config.path());
        const auto legacyChoice = appearance.current();
        QCOMPARE(legacyChoice.value(QStringLiteral("primary")).toString(), QStringLiteral("#FFC86A"));
        QCOMPARE(legacyChoice.value(QStringLiteral("material")).toString(), QStringLiteral("solid"));
        QCOMPARE(legacyChoice.value(QStringLiteral("gradient")).toString(), QStringLiteral("right"));
        QCOMPARE(legacyChoice.value(QStringLiteral("cardOpacity")).toInt(), 89);
        QCOMPARE(legacyChoice.value(QStringLiteral("cardRadius")).toInt(), 8);

        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), legacy);
        file.close();

        QVERIFY(appearance.undo(appearance.revision()));
        QCOMPARE(appearance.current().value(QStringLiteral("primary")).toString(), QStringLiteral("#62E4AC"));
        QCOMPARE(appearance.current().value(QStringLiteral("material")).toString(), QStringLiteral("tinted"));
        QVERIFY(!appearance.canUndo());

        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(QJsonDocument::fromJson(file.readAll()).object().value(QStringLiteral("schemaVersion")).toInt(), 2);
        file.close();

        AppearanceSettings reopened(config.path());
        QCOMPARE(reopened.current(), appearance.current());
    }

    void leavesUnknownVersionsUntouched()
    {
        QTemporaryDir config;
        QFile file(QDir(config.path()).filePath(QStringLiteral("appearance.json")));
        const QByteArray future = "{\"schemaVersion\":4,\"overrides\":{\"material\":\"future\"}}";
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
