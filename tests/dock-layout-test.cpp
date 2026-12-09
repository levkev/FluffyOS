#include <QFile>
#include <QJSEngine>
#include <QtTest>

class DockLayoutTest : public QObject
{
    Q_OBJECT

private:
    void initEngine(QJSEngine &engine)
    {
        QFile script(QStringLiteral(":/apps/hub/dock-layout.js"));
        QVERIFY(script.open(QIODevice::ReadOnly));
        const QJSValue evaluate = engine.evaluate(QString::fromUtf8(script.readAll()));
        QVERIFY2(evaluate.isCallable(), qPrintable(evaluate.toString()));
        engine.globalObject().setProperty(QStringLiteral("configureDock"), evaluate);
        const auto fixture = engine.evaluate(QStringLiteral(R"(
            var gridUnit = 18;
            var launcher = {
                type: "org.kde.plasma.icontasks",
                readConfig: () => "applications:org.fluffyos.Hub.desktop,applications:org.kde.dolphin.desktop"
            };
            var dock = {
                id: 100, screen: 0, location: "bottom", height: 54, role: "",
                widgets: () => [launcher],
                readConfig() { return this.role; },
                writeConfig(key, role) { this.role = role; }
            };
            var otherPanel = {
                id: 103, screen: 0, location: "top", height: 36,
                widgets: () => [], readConfig: () => ""
            };
            var fixturePanels = [dock, otherPanel];
            var panels = () => fixturePanels;
        )"));
        QVERIFY2(!fixture.isError(), qPrintable(fixture.toString()));
    }

private slots:
    void appliesOnlyToDockAndRestoresOriginalState()
    {
        QJSEngine engine;
        initEngine(engine);
        const auto result = engine.evaluate(QStringLiteral(R"(
            const original = configureDock({});
            const applied = configureDock({expected: original.current, choice: {edge: "right", size: 68}});
            const pinned = dock.role;
            launcher.readConfig = () => "";
            const restored = configureDock({expected: applied.current, choice: original.current});
            [original, applied, pinned, restored, otherPanel.height]
        )"));
        QVERIFY2(!result.isError(), qPrintable(result.toString()));
        QCOMPARE(result.property(0).property("defaultSize").toInt(), 54);
        QCOMPARE(result.property(1).property("status").toString(), QStringLiteral("ok"));
        QCOMPARE(result.property(1).property("current").property("edge").toString(), QStringLiteral("right"));
        QCOMPARE(result.property(1).property("current").property("size").toInt(), 68);
        QCOMPARE(result.property(2).toString(), QStringLiteral("dock"));
        QCOMPARE(result.property(3).property("current").property("edge").toString(), QStringLiteral("bottom"));
        QCOMPARE(result.property(3).property("current").property("size").toInt(), 54);
        QCOMPARE(result.property(4).toInt(), 36);
    }

    void rejectsConflictingAndAmbiguousTargets()
    {
        QJSEngine engine;
        initEngine(engine);
        const auto result = engine.evaluate(QStringLiteral(R"(
            const before = configureDock({}).current;
            dock.height = 56;
            const conflict = configureDock({expected: before, choice: {edge: "right", size: 68}});
            const unchanged = dock.height;
            otherPanel.widgets = () => [launcher];
            const ambiguous = configureDock({});
            [conflict.status, unchanged, ambiguous.status]
        )"));
        QVERIFY2(!result.isError(), qPrintable(result.toString()));
        QCOMPARE(result.property(0).toString(), QStringLiteral("conflict"));
        QCOMPARE(result.property(1).toInt(), 56);
        QCOMPARE(result.property(2).toString(), QStringLiteral("ambiguous"));
    }
};

QTEST_GUILESS_MAIN(DockLayoutTest)
#include "dock-layout-test.moc"
