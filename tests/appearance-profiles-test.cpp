#include "appearance.h"
#include "appearanceprofiles.h"
#include "nativeprofilesettings.h"
#include "motionsettings.h"

#include <QFile>
#include <QJSEngine>
#include <QJsonArray>
#include <QJsonDocument>
#include <QTemporaryDir>
#include <QtTest>

class AppearanceProfilesTest : public QObject
{
    Q_OBJECT

private slots:
    void roundTripsDensityAndPresenceIndependently()
    {
        QTemporaryDir temporary;
        QVERIFY(temporary.isValid());
        AppearanceSettings appearance(temporary.path());
        AppearanceProfiles profiles(appearance);
        const QString density = QStringLiteral("density");
        const QString presence = QStringLiteral("presence");
        auto spacious = appearance.current();
        spacious.insert(density, QStringLiteral("spacious"));
        spacious.insert(presence, QStringLiteral("showcase"));
        QVERIFY(appearance.apply(appearance.revision(), spacious));
        QVERIFY(appearance.setQuiet(appearance.revision(), true));
        const auto url = QUrl::fromLocalFile(temporary.filePath(QStringLiteral("density.fluffyprofile")));
        QVERIFY(profiles.save(url, QStringLiteral("Spacious")));
        QVERIFY(appearance.undo(appearance.revision()));
        QCOMPARE(appearance.current().value(density).toString(), QStringLiteral("comfortable"));

        QVERIFY(profiles.load(url));
        QCOMPARE(profiles.preview().value(density).toString(), QStringLiteral("spacious"));
        QCOMPARE(profiles.preview().value(presence).toString(), QStringLiteral("showcase"));
        auto expected = appearance.current();
        expected.insert(density, QStringLiteral("spacious"));
        QVERIFY(profiles.apply(false, false, {}, true));
        QCOMPARE(appearance.current(), expected);

        QVERIFY(profiles.load(url));
        QVERIFY(profiles.apply(false, false, {}, false, true));
        QCOMPARE(appearance.current(), spacious);
        QVERIFY(appearance.quiet());
        QCOMPARE(appearance.effective().value(presence).toString(), QStringLiteral("subtle"));

        QFile file(url.toLocalFile());
        QVERIFY(file.open(QIODevice::ReadOnly));
        auto data = QJsonDocument::fromJson(file.readAll()).object();
        file.close();
        QCOMPARE(data.value(QStringLiteral("schemaVersion")).toInt(), 5);
        auto legacyGroups = data.value(QStringLiteral("groups")).toObject();
        legacyGroups.remove(presence);
        data.insert(QStringLiteral("schemaVersion"), 4);
        data.insert(QStringLiteral("groups"), legacyGroups);
        QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Truncate));
        QVERIFY(file.write(QJsonDocument(data).toJson()) > 0);
        file.close();
        QVERIFY(profiles.load(url));
        QVERIFY(!profiles.preview().contains(presence));
        QVERIFY(!profiles.apply(false, false, {}, false, true));
        QVERIFY(profiles.apply(true, true));
        QCOMPARE(appearance.current().value(density).toString(), QStringLiteral("spacious"));
        QCOMPARE(appearance.current().value(presence).toString(), QStringLiteral("showcase"));
    }

    void plansLayoutPresetsWithoutReplacingWidgets()
    {
        const auto initial = QJsonDocument::fromJson(R"({
            "id":126,"activity":"test","screen":0,"grid":18,
            "dock":{"id":127,"edge":"bottom","alignment":"center","length":"fit","floating":true,
                    "hiding":"none","size":54,"offset":0,"custom":null},
            "status":{"id":130,"edge":"top","alignment":"right","length":"fit","floating":true,
                      "hiding":"none","size":36,"offset":0,"custom":null},
            "widgets":{"cards":{"id":149,"hidden":false},"navigation":{"id":148,"hidden":false}},
            "dockWidgets":[128,129],"statusWidgets":[131,146],"pager":false,"customPager":false
        })").object();
        const QString layout = QStringLiteral("layout");
        const QString dock = QStringLiteral("dock");
        const QString cards = QStringLiteral("cards");
        const QString hidden = QStringLiteral("hidden");
        const QString widgets = QStringLiteral("widgets");
        const QString statusWidgets = QStringLiteral("statusWidgets");
        QVERIFY(NativeProfileSettings::validSnapshot({{layout, initial}}));
        QVERIFY(!NativeProfileSettings::validPortable({{layout, initial}}));
        const auto classic = NativeProfileSettings::layoutChoice(initial, QStringLiteral("classic"), false);
        QVERIFY(NativeProfileSettings::validSnapshot({{layout, classic}}));
        QCOMPARE(classic.value(dock).toObject().value(QStringLiteral("length")).toString(), QStringLiteral("fill"));
        QCOMPARE(classic.value(statusWidgets), initial.value(statusWidgets));
        QCOMPARE(classic.value(QStringLiteral("status")).toObject().value(QStringLiteral("edge")).toString(),
                 QStringLiteral("bottom"));
        QVERIFY(classic.value(widgets).toObject().value(cards).toObject().value(hidden).toBool());
        const auto studio = NativeProfileSettings::layoutChoice(initial, QStringLiteral("studio"), true);
        QVERIFY(studio.value(QStringLiteral("pager")).toBool());
        const auto minimal = NativeProfileSettings::layoutChoice(initial, QStringLiteral("minimal"), true);
        QCOMPARE(minimal.value(dock), initial.value(dock));
        QVERIFY(minimal.value(widgets).toObject().value(cards).toObject().value(hidden).toBool());
        const auto restored = NativeProfileSettings::layoutChoice(minimal, QStringLiteral("fluffy"), true);
        QCOMPARE(restored, initial);

        auto userStatus = initial;
        userStatus.insert(statusWidgets, QJsonArray{131, 146, 250});
        QCOMPARE(NativeProfileSettings::layoutChoice(userStatus, QStringLiteral("classic"), true).value(statusWidgets),
                 userStatus.value(statusWidgets));
        userStatus.insert(QStringLiteral("customPager"), true);
        const auto existingPager = NativeProfileSettings::layoutChoice(userStatus, QStringLiteral("studio"), true);
        QVERIFY(!existingPager.value(QStringLiteral("pager")).toBool());
        QCOMPARE(existingPager.value(statusWidgets), userStatus.value(statusWidgets));
    }

    void stagesBuiltInPresetsAndRoundTripsCardTint()
    {
        QTemporaryDir temp;
        QVERIFY(temp.isValid());
        AppearanceSettings appearance(temp.path());
        AppearanceProfiles profiles(appearance);
        const auto initial = appearance.current();
        for (const QString &identifier : {QStringLiteral("cyber-ice"), QStringLiteral("sakura-night"),
                                          QStringLiteral("midnight-stealth")}) {
            QVERIFY2(profiles.loadPreset(identifier), qPrintable(profiles.message()));
            QCOMPARE(appearance.current(), initial);
            QCOMPARE(profiles.nativePreview().value(QStringLiteral("wallpaper")).toMap()
                         .value(QStringLiteral("artwork")).toString(), identifier);
            QCOMPARE(profiles.availableNativeGroups(), QStringList());
        }

        QVERIFY(profiles.apply(false, true));
        QCOMPARE(appearance.current().value(QStringLiteral("primary")), initial.value(QStringLiteral("primary")));
        QCOMPARE(appearance.current().value(QStringLiteral("cardTint")).toString(), QStringLiteral("graphite"));
        const auto url = QUrl::fromLocalFile(temp.filePath(QStringLiteral("Stealth.fluffyprofile")));
        QVERIFY(profiles.save(url, QStringLiteral("Stealth")));
        QVERIFY(profiles.restore(appearance.revision()));
        QCOMPARE(appearance.current(), initial);
        QVERIFY(profiles.load(url));
        QCOMPARE(profiles.preview().value(QStringLiteral("cardTint")).toString(), QStringLiteral("graphite"));
        QVERIFY(profiles.loadPreset(QStringLiteral("fluffy-neon")));
        auto preset = initial;
        preset.remove(QStringLiteral("density"));
        preset.remove(QStringLiteral("presence"));
        QCOMPARE(profiles.preview(), preset);
        QVERIFY(!profiles.loadPreset(QStringLiteral("file:///home/someone/private.png")));
    }

    void stagesBothWallpapersForEveryPreset()
    {
        QTemporaryDir temp;
        QVERIFY(temp.isValid());
        AppearanceSettings appearance(temp.path());
        AppearanceProfiles profiles(appearance);
        struct PresetWallpapers {
            QString preset;
            QString first;
            QString second;
        };
        const PresetWallpapers wallpapers[]{
            {QStringLiteral("fluffy-neon"), QStringLiteral("1672x941.png"), QStringLiteral("bg-fluffy-neon-2.png")},
            {QStringLiteral("cyber-ice"), QStringLiteral("cyber-ice.webp"), QStringLiteral("bg-cyber-ice-4.png")},
            {QStringLiteral("sakura-night"), QStringLiteral("sakura-night.webp"), QStringLiteral("bg-sakura-night-6.png")},
            {QStringLiteral("midnight-stealth"), QStringLiteral("midnight-stealth.webp"), QStringLiteral("bg-midnight-stealth-8.png")},
            {QStringLiteral("light"), QStringLiteral("bg-light-9.png"), QStringLiteral("bg-light-10.png")},
            {QStringLiteral("forest-green"), QStringLiteral("bg-foresty-green-11.png"), QStringLiteral("bg-foresty-green-12.png")},
        };
        const auto initial = appearance.current();
        for (const auto &entry : wallpapers) {
            for (const bool alternate : {false, true}) {
                QVERIFY2(profiles.loadPreset(entry.preset, alternate), qPrintable(profiles.message()));
                const auto wallpaperGroup = profiles.nativePreview().value(QStringLiteral("wallpaper")).toMap();
                const auto identifier = wallpaperGroup.value(QStringLiteral("artwork")).toString();
                const auto url = QUrl(NativeProfileSettings::bundledWallpaperUrl(identifier));
                QCOMPARE(url.fileName(), alternate ? entry.second : entry.first);
                QCOMPARE(appearance.current(), initial);
            }
        }
        QCOMPARE(profiles.preview().value(QStringLiteral("cardTint")).toString(), QStringLiteral("forest"));
        QVERIFY(profiles.apply(true, true));
        QCOMPARE(appearance.current().value(QStringLiteral("primary")).toString(), QStringLiteral("#90DE94"));
        const auto saved = QUrl::fromLocalFile(temp.filePath(QStringLiteral("Forest.fluffyprofile")));
        QVERIFY(profiles.save(saved, QStringLiteral("Forest")));
        QVERIFY(profiles.restore(appearance.revision()));
        QVERIFY(profiles.load(saved));
        QCOMPARE(profiles.preview().value(QStringLiteral("cardTint")).toString(), QStringLiteral("forest"));
    }

    void roundTripsAndRestoresOnlyTheImportedGroups()
    {
        QTemporaryDir temp;
        QVERIFY(temp.isValid());
        AppearanceSettings source(temp.filePath(QStringLiteral("source")));
        auto custom = source.current();
        custom[QStringLiteral("primary")] = QStringLiteral("#4DE0BC");
        custom[QStringLiteral("secondary")] = QStringLiteral("#458CF4");
        custom[QStringLiteral("tertiary")] = QStringLiteral("#B5E57B");
        custom[QStringLiteral("gradient")] = QStringLiteral("up");
        custom[QStringLiteral("material")] = QStringLiteral("solid");
        custom[QStringLiteral("cardRadius")] = 22;
        QVERIFY(source.apply(source.revision(), custom));

        const auto url = QUrl::fromLocalFile(temp.filePath(QStringLiteral("Ocean.fluffyprofile")));
        AppearanceProfiles exporter(source);
        QVERIFY2(exporter.save(url, QStringLiteral("Ocean")), qPrintable(exporter.message()));

        const auto targetDir = temp.filePath(QStringLiteral("clean"));
        AppearanceSettings target(targetDir);
        const auto defaults = target.current();
        const auto initialRevision = target.revision();
        AppearanceProfiles importer(target);
        QVERIFY2(importer.load(url), qPrintable(importer.message()));
        QCOMPARE(importer.preview(), custom);
        QCOMPARE(target.revision(), initialRevision);

        QVERIFY(importer.apply(true, false));
        QCOMPARE(target.current().value(QStringLiteral("primary")), custom.value(QStringLiteral("primary")));
        QCOMPARE(target.current().value(QStringLiteral("material")), defaults.value(QStringLiteral("material")));
        QVERIFY(target.canRestoreProfile());

        auto current = target.current();
        current[QStringLiteral("cardOpacity")] = 82;
        QVERIFY(target.apply(target.revision(), current));

        AppearanceSettings reopened(targetDir);
        AppearanceProfiles reopenedProfiles(reopened);
        QVERIFY(reopened.canRestoreProfile());
        QVERIFY(reopenedProfiles.restore(reopened.revision()));
        auto restored = defaults;
        restored[QStringLiteral("cardOpacity")] = 82;
        QCOMPARE(reopened.current(), restored);
        QVERIFY(!reopened.canRestoreProfile());

        QVERIFY(reopenedProfiles.load(url));
        QVERIFY(reopenedProfiles.apply(true, true));
        QCOMPARE(reopened.current(), custom);
        QVERIFY(reopenedProfiles.restore(reopened.revision()));
        QCOMPARE(reopened.current(), restored);
    }

    void ignoresOnlyThePagerScheduledForRemoval()
    {
        QFile script(QStringLiteral(":/apps/hub/layout-presets.js"));
        QVERIFY(script.open(QIODevice::ReadOnly));
        QJSEngine engine;
        const auto result = engine.evaluate(QStringLiteral(R"(
            var gridUnit = 18;
            var clock = {id: 146, type: "org.kde.plasma.digitalclock"};
            var tray = {id: 131, type: "org.kde.plasma.systemtray"};
            var custom = {id: 191, type: "org.kde.plasma.pager", readConfig: () => ""};
            var owned = {id: 192, type: "org.kde.plasma.pager", readConfig: () => "workspace-pager",
                         remove: () => { owned.readConfig = () => ""; removed = true; }};
            var removed = false;
            var dock = {id: 127, screen: 0, widgets: () => [], widgetIds: []};
            var status = {id: 130, screen: 0, widgets: () => [clock, tray, custom, owned],
                          widgetIds: [146, 131, 191, 192], readConfig: () => "status", writeConfig: () => {}};
            var desktop = {id: 126, screen: 0, widgets: () => []};
            var currentActivity = () => "test";
            var panels = () => [dock, status];
            var panelById = () => dock;
            var layout = %1(() => ({status: "ok", current: {id: 127}}), desktop);
            var desired = layout.read();
            desired.pager = false;
            layout.apply(desired);
            var observed = layout.read();
            removed && !observed.pager && observed.customPager && observed.statusWidgets.join() === "131,146,191";
        )").arg(QString::fromUtf8(script.readAll())));
        QVERIFY2(!result.isError(), qPrintable(result.toString()));
        QVERIFY(result.toBool());
    }

    void roundTripsWallpaperPlacement()
    {
        QTemporaryDir temp;
        QVERIFY(temp.isValid());
        MotionSettings motion(temp.filePath(QStringLiteral("kdeglobals")));
        NativeProfileSettings native(motion);
        const QString wallpaper = QStringLiteral("wallpaper");
        const QString placement = QStringLiteral("placement");
        const QJsonObject fill{{QStringLiteral("id"), 12}, {QStringLiteral("activity"), QStringLiteral("test")},
            {QStringLiteral("plugin"), QStringLiteral("org.fluffyos.focalimage")}, {QStringLiteral("image"), QString()},
            {QStringLiteral("x"), 30}, {QStringLiteral("y"), 70}};
        const QJsonObject baseline{{wallpaper, fill}};
        QVERIFY(NativeProfileSettings::validSnapshot(baseline));
        for (const auto &mode : {QStringLiteral("fit"), QStringLiteral("centre")}) {
            auto picture = fill;
            picture.insert(placement, mode);
            const QJsonObject snapshot{{wallpaper, picture}};
            QVERIFY(NativeProfileSettings::validSnapshot(snapshot));
            const auto portable = native.portable(snapshot);
            QVERIFY(NativeProfileSettings::validPortable(portable));
            QCOMPARE(native.applyValues(portable, baseline), snapshot);
            QCOMPARE(native.applyValues(native.portable(baseline), snapshot), baseline);
            picture[QStringLiteral("image")] = QStringLiteral("file:///home/example/personal.png");
            QVERIFY(native.portable({{wallpaper, picture}}).isEmpty());
        }
    }

    void loadsWallpaperPlacementOnlyInNewProfiles()
    {
        QTemporaryDir temp;
        QVERIFY(temp.isValid());
        AppearanceSettings appearance(temp.path());
        AppearanceProfiles profiles(appearance);
        const auto url = QUrl::fromLocalFile(temp.filePath(QStringLiteral("placement.fluffyprofile")));
        QVERIFY(profiles.save(url, QStringLiteral("Landscape")));
        QFile file(url.toLocalFile());
        QVERIFY(file.open(QIODevice::ReadOnly));
        auto data = QJsonDocument::fromJson(file.readAll()).object();
        file.close();
        const QString wallpaper = QStringLiteral("wallpaper");
        const QString placement = QStringLiteral("placement");
        const auto load = [&](int version, const QJsonObject &picture) {
            auto groups = data.value(QStringLiteral("groups")).toObject();
            groups[QStringLiteral("native")] = QJsonObject{{wallpaper, picture}};
            data[QStringLiteral("groups")] = groups;
            data[QStringLiteral("schemaVersion")] = version;
            if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;
            const auto bytes = QJsonDocument(data).toJson();
            const auto written = file.write(bytes);
            file.close();
            return written == bytes.size() && profiles.load(url);
        };
        QJsonObject picture{{QStringLiteral("x"), 30}, {QStringLiteral("y"), 70},
                            {QStringLiteral("artwork"), QStringLiteral("forest-green-2")}};
        QVERIFY(load(5, picture));
        picture[placement] = QStringLiteral("fit");
        QVERIFY(!load(5, picture));
        QVERIFY(load(6, picture));
        QCOMPARE(profiles.nativePreview().value(wallpaper).toMap(), picture.toVariantMap());
        picture[placement] = QStringLiteral("invalid");
        QVERIFY(!load(6, picture));
    }

    void rejectsNonPortableNativeValues()
    {
        const QJsonObject choices{
            {QStringLiteral("dock"), QJsonObject{{QStringLiteral("edge"), QStringLiteral("left")},
                                                 {QStringLiteral("size"), 64}}},
            {QStringLiteral("wallpaper"), QJsonObject{{QStringLiteral("x"), 30}, {QStringLiteral("y"), 70}}},
            {QStringLiteral("motion"), QJsonObject{{QStringLiteral("factor"), 0}}}
        };
        QVERIFY(NativeProfileSettings::validPortable(choices));
        QVERIFY(!NativeProfileSettings::validSnapshot(choices));
        auto invalid = choices;
        const auto focus = choices.value(QStringLiteral("wallpaper")).toObject();
        auto named = focus;
        named.insert(QStringLiteral("artwork"), QStringLiteral("sakura-night"));
        invalid[QStringLiteral("wallpaper")] = named;
        QVERIFY(NativeProfileSettings::validPortable(invalid));
        named.insert(QStringLiteral("artwork"), QStringLiteral("../../private"));
        invalid[QStringLiteral("wallpaper")] = named;
        QVERIFY(!NativeProfileSettings::validPortable(invalid));
        invalid[QStringLiteral("wallpaper")] = QJsonObject{{QStringLiteral("x"), 30}, {QStringLiteral("y"), 70},
            {QStringLiteral("image"), QStringLiteral("file:///home/someone/private.png")}};
        QVERIFY(!NativeProfileSettings::validPortable(invalid));
        invalid = choices;
        invalid[QStringLiteral("dock")] = QJsonObject{{QStringLiteral("edge"), QStringLiteral("left")},
            {QStringLiteral("size"), 250}};
        QVERIFY(!NativeProfileSettings::validPortable(invalid));
    }

    void rollsBackPreviouslyAppliedPlasmaGroups()
    {
        QFile script(QStringLiteral(":/apps/hub/native-profile.js"));
        QVERIFY(script.open(QIODevice::ReadOnly));
        const auto adapter = QString::fromUtf8(script.readAll());
        QJSEngine engine;
        const auto result = engine.evaluate(QStringLiteral(R"(
            var entries = {};
            var picture = {};
            var cards = {
                id: 9, type: "org.fluffyos.desktopcards",
                readConfig: (key, fallback) => entries[key] ?? fallback,
                writeConfig: (key, value) => { entries[key] = value; },
                reloadConfig: () => {}
            };
            var desktop = {
                id: 4, screen: 0, wallpaperPlugin: "org.kde.image",
                widgets: () => [cards],
                readConfig: (key, fallback) => picture[key] ?? fallback,
                writeConfig: (key, value) => { picture[key] = key === "FocusX" && value === 14 ? 50 : value; },
                reloadConfig: () => {}
            };
            var currentActivity = () => "activity";
            var desktopsForActivity = () => [desktop];
            var dock = () => ({status: "missing"});
            var configure = %1;
            var baseline = configure(dock, {}).values;
            var next = {
                widgets: Object.assign({}, baseline.widgets, {order: "help,system,games", games: false}),
                wallpaper: Object.assign({}, baseline.wallpaper, {plugin: "org.fluffyos.focalimage", x: 14, placement: "centre"})
            };
            var applied = configure(dock, {expected: baseline, choice: next});
            [applied.status, JSON.stringify(baseline) === JSON.stringify(configure(dock, {}).values)]
        )").arg(adapter));
        QVERIFY2(!result.isError(), qPrintable(result.toString()));
        QCOMPARE(result.property(0).toString(), QStringLiteral("rejected"));
        QVERIFY(result.property(1).toBool());
    }

    void rejectsStalePreviewAndUnsupportedData()
    {
        QTemporaryDir temp;
        AppearanceSettings appearance(temp.filePath(QStringLiteral("settings")));
        AppearanceProfiles profiles(appearance);
        const auto url = QUrl::fromLocalFile(temp.filePath(QStringLiteral("profile.fluffyprofile")));
        QVERIFY(profiles.save(url, QStringLiteral("Stock")));

        QVERIFY(profiles.load(url));
        auto alternate = appearance.current();
        alternate[QStringLiteral("gradient")] = QStringLiteral("left");
        QVERIFY(appearance.apply(appearance.revision(), alternate));
        QVERIFY(!profiles.apply(true, true));
        QCOMPARE(appearance.current(), alternate);

        QFile file(url.toLocalFile());
        QVERIFY(file.open(QIODevice::ReadOnly));
        const auto original = QJsonDocument::fromJson(file.readAll()).object();
        file.close();
        auto data = original;
        data[QStringLiteral("schemaVersion")] = 99;
        QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Truncate));
        QVERIFY(file.write(QJsonDocument(data).toJson()) > 0);
        file.close();
        QVERIFY(!profiles.load(url));
        QVERIFY(profiles.preview().isEmpty());

        data = original;
        auto groups = data.value(QStringLiteral("groups")).toObject();
        auto palette = groups.value(QStringLiteral("palette")).toObject();
        palette[QStringLiteral("primary")] = QStringLiteral("../private");
        groups[QStringLiteral("palette")] = palette;
        data[QStringLiteral("groups")] = groups;
        QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Truncate));
        QVERIFY(file.write(QJsonDocument(data).toJson()) > 0);
        file.close();
        QVERIFY(!profiles.load(url));
        QCOMPARE(appearance.current(), alternate);
        QVERIFY(!appearance.canRestoreProfile());

        QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Truncate));
        const QByteArray oversized(16385, ' ');
        QCOMPARE(file.write(oversized), oversized.size());
        file.close();
        QVERIFY(!profiles.load(url));
        QCOMPARE(appearance.current(), alternate);
    }
};

QTEST_GUILESS_MAIN(AppearanceProfilesTest)
#include "appearance-profiles-test.moc"
