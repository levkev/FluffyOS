#include "appearance.h"
#include "appearanceprofiles.h"

#include <QFile>
#include <QJsonDocument>
#include <QTemporaryDir>
#include <QtTest>

class AppearanceProfilesTest : public QObject
{
    Q_OBJECT

private slots:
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
