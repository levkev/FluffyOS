#include <QColor>
#include <QFile>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRegularExpression>
#include <QTranslator>
#include <QWheelEvent>
#include <QtTest>
#include <QtQml/qqml.h>
#include <functional>
#include <memory>

class TestSensor : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool enabled MEMBER m_enabled NOTIFY enabledChanged)
    Q_PROPERTY(QVariant value MEMBER m_value NOTIFY valueChanged)
    Q_PROPERTY(Status status MEMBER m_status)
    Q_PROPERTY(int updateRateLimit MEMBER m_updateRateLimit)

public:
    enum Status { Ready };
    Q_ENUM(Status)

signals:
    void enabledChanged();
    void valueChanged();

private:
    bool m_enabled = true;
    QVariant m_value;
    Status m_status = Ready;
    int m_updateRateLimit = 0;
};

class WidgetViewportTest : public QObject
{
    Q_OBJECT

private slots:
    void sensorRefreshKeepsReadingUntilExpiry()
    {
        qmlRegisterType<TestSensor>("FluffyOSTest.Sensors", 1, 0, "Sensor");
        QQmlEngine engine;
        const auto resource = QStringLiteral(
            ":/desktop/widgets/org.fluffyos.desktopcards/contents/ui/PercentSensor.qml");
        QFile qml(resource);
        QVERIFY(qml.open(QIODevice::ReadOnly));
        QByteArray source = qml.readAll();
        QVERIFY(source.contains("import org.kde.ksysguard.sensors as Sensors"));
        source.replace("import org.kde.ksysguard.sensors as Sensors", "import FluffyOSTest.Sensors as Sensors");
        QQmlComponent component(&engine);
        component.setData(source, QUrl(QStringLiteral("qrc") + resource));
        std::unique_ptr<QObject> sensor(component.create());
        QVERIFY2(sensor, qPrintable(component.errorString()));

        QObject *expiry = sensor->property("expiry").value<QObject *>();
        QVERIFY(expiry);
        QCOMPARE(expiry->property("interval").toInt(), 7000);
        QCOMPARE(sensor->property("updateRateLimit").toInt(), 2000);
        QVERIFY(expiry->setProperty("interval", 100));
        const auto reading = [&] { return sensor->property("reading"); };
        QSignalSpy readingChanged(sensor.get(), SIGNAL(readingChanged()));
        QVERIFY(readingChanged.isValid());
        QVERIFY(!reading().isValid());

        QVERIFY(sensor->setProperty("value", 14.2));
        QCOMPARE(reading().toDouble(), 14.2);
        readingChanged.clear();
        QVERIFY(sensor->setProperty("value", 15.1));
        QCOMPARE(reading().toDouble(), 15.1);
        QCOMPARE(readingChanged.count(), 1);
        QTRY_VERIFY_WITH_TIMEOUT(!reading().isValid(), 1000);

        QVERIFY(sensor->setProperty("value", 17.0));
        QCOMPARE(reading().toDouble(), 17.0);
        QVERIFY(sensor->setProperty("enabled", false));
        QVERIFY(!reading().isValid());
        QVERIFY(sensor->setProperty("enabled", true));
        QVERIFY(!reading().isValid());
        QVERIFY(sensor->setProperty("value", 101.0));
        QVERIFY(!reading().isValid());
        QVERIFY(sensor->setProperty("value", 18.0));
        QCOMPARE(reading().toDouble(), 18.0);
    }

    void wheelOverCardSliderScrollsViewport()
    {
        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData(R"(
            import QtQuick
            import QtQuick.Controls
            import "."

            ApplicationWindow {
                width: 320
                height: 180
                WidgetViewport {
                    id: scroll
                    objectName: "viewport"
                    anchors.fill: parent
                    contentHeight: 600
                    CardSlider {
                        viewport: scroll
                        objectName: "slider"
                        width: 280
                        y: 95
                        from: 0
                        to: 100
                        value: 89
                    }
                }
            }
        )", QUrl(QStringLiteral("qrc:/desktop/services/CardScrollTest.qml")));
        std::unique_ptr<QObject> root(component.create());
        QVERIFY2(root, qPrintable(component.errorString()));
        auto *window = qobject_cast<QQuickWindow *>(root.get());
        QVERIFY(window);
        window->show();
        QVERIFY(QTest::qWaitForWindowExposed(window));
        auto *viewport = window->findChild<QQuickItem *>(QStringLiteral("viewport"));
        auto *slider = window->findChild<QQuickItem *>(QStringLiteral("slider"));
        QVERIFY(viewport && slider);
        const auto point = slider->mapToScene(slider->boundingRect().center());
        QWheelEvent wheel(point, window->mapToGlobal(point.toPoint()), {}, QPoint(0, -120),
                          Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
        QCoreApplication::sendEvent(window, &wheel);
        QTRY_VERIFY(viewport->property("contentY").toReal() > 0);
        QCOMPARE(slider->property("value").toReal(), 89.0);

        const auto offset = viewport->property("contentY").toReal();
        const auto moved = slider->mapToScene(slider->boundingRect().center());
        QWheelEvent reverse(moved, window->mapToGlobal(moved.toPoint()), QPoint(0, 10), QPoint(0, 30),
                            Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
        QCoreApplication::sendEvent(window, &reverse);
        QCOMPARE(viewport->property("contentY").toReal(), qMax(0.0, offset - 10));
        QCOMPARE(slider->property("value").toReal(), 89.0);

        slider->forceActiveFocus();
        QTest::keyClick(window, Qt::Key_Right);
        QCOMPARE(slider->property("value").toReal(), 90.0);
    }

    void cardColourStaysDefinedWhenChangingTint()
    {
        QQmlEngine engine;
        QQmlComponent component(&engine);
        QTest::failOnWarning(QRegularExpression(QStringLiteral(".*Unable to assign.*QColor.*")));
        component.setData(R"(
            import QtQuick
            import org.kde.kirigami as Kirigami
            import "."

            CardSurface {
                property color themeBackground: Kirigami.Theme.backgroundColor
                choice: ({cardTint: "forest", cardForeground: "white", cardRadius: 13,
                          cardOpacity: 85, material: "tinted"})
                appearance: QtObject {
                    function cardTextStyle(foreground, background) { return {} }
                }
            }
        )", QUrl(QStringLiteral("qrc:/desktop/services/CardSurfaceTest.qml")));
        std::unique_ptr<QObject> surface(component.create());
        QVERIFY2(surface, qPrintable(component.errorString()));

        const auto baseColor = [&] { return surface->property("baseColor").value<QColor>(); };
        const auto minimumOpacity = [&] { return surface->property("minimumOpacity").toInt(); };
        QCOMPARE(baseColor(), QColor(QStringLiteral("#12291e")));
        QCOMPARE(minimumOpacity(), 90);

        QVariantMap choice{{QStringLiteral("cardTint"), QStringLiteral("system")},
                           {QStringLiteral("cardForeground"), QColor(Qt::white)},
                           {QStringLiteral("cardRadius"), 13}, {QStringLiteral("cardOpacity"), 85},
                           {QStringLiteral("material"), QStringLiteral("tinted")}};
        QVERIFY(surface->setProperty("choice", choice));
        QCOMPARE(baseColor(), surface->property("themeBackground").value<QColor>());
        QCOMPARE(minimumOpacity(), 82);

        choice.insert(QStringLiteral("cardTint"), QStringLiteral("forest"));
        choice.insert(QStringLiteral("cardForeground"), QColor(Qt::black));
        choice.insert(QStringLiteral("cardBackground"), QColor(Qt::white));
        QVERIFY(surface->setProperty("choice", choice));
        QCOMPARE(baseColor(), QColor(QStringLiteral("#dceedd")));
        QCOMPARE(minimumOpacity(), 82);

        choice.insert(QStringLiteral("cardTint"), QStringLiteral("system"));
        QVERIFY(surface->setProperty("choice", choice));
        QCOMPARE(baseColor(), QColor(Qt::white));
    }

    void gameLibraryKeepsSearchAndActionsInsideNarrowViewport()
    {
        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData(R"(
            import QtQuick
            import QtQuick.Controls
            import "."

            ApplicationWindow {
                width: 350
                height: 350
                font.pointSize: 18
                GameLibraryView {
                    objectName: "library"
                    width: parent.width
                    library: ({
                        entries: [{
                            id: "test-game", title: "A long testing title for the game library",
                            icon: "applications-games", provider: "steam", favorite: true, recent: 0
                        }],
                        ready: true, scanning: false, steamReadable: true, message: ""
                    })
                }
            }
        )", QUrl(QStringLiteral("qrc:/desktop/services/LibraryTest.qml")));
        std::unique_ptr<QObject> root(component.create());
        QVERIFY2(root, qPrintable(component.errorString()));
        auto *window = qobject_cast<QQuickWindow *>(root.get());
        QVERIFY(window);
        window->show();
        auto *library = window->findChild<QQuickItem *>(QStringLiteral("library"));
        QVERIFY(library);

        const std::function<QQuickItem *(QQuickItem *, const char *, const QString &)> find =
            [&find](QQuickItem *item, const char *property, const QString &value) -> QQuickItem * {
                if (item->property(property).toString() == value) {
                    return item;
                }
                for (auto *child : item->childItems()) {
                    if (auto *match = find(child, property, value)) {
                        return match;
                    }
                }
                return nullptr;
            };
        QTRY_VERIFY(find(library, "text", QStringLiteral("Open in Steam")));
        auto *search = find(library, "placeholderText", QStringLiteral("Search installed games"));
        QVERIFY(search);
        QTRY_COMPARE(search->width(), library->width());
        for (const auto &label : {QStringLiteral("Remove favorite"), QStringLiteral("Open in Steam")}) {
            auto *action = find(library, "text", label);
            QVERIFY(action);
            QTRY_VERIFY(action->width() > 0);
            QTRY_VERIFY(action->mapRectToItem(library, action->boundingRect()).left() >= 0);
            QTRY_VERIFY(action->mapRectToItem(library, action->boundingRect()).right() <= library->width());
        }
    }

    void enlargedGermanMotionDialogKeepsLabelAndActionsVisible()
    {
        QTranslator translator;
        QVERIFY(translator.load(QCoreApplication::applicationDirPath() + QStringLiteral("/fluffyos_de.qm")));
        QVERIFY(QCoreApplication::installTranslator(&translator));
        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData(R"(
            import QtQuick
            import QtQuick.Controls
            import "."

            ApplicationWindow {
                width: 400
                height: 340
                MotionEditor {
                    objectName: "motion"
                    font.pointSize: 22
                    motion: QtObject {
                        property real factor: 1
                        property bool writable: true
                        property bool canUndo: false
                        property string error: ""
                        function refresh() {}
                    }
                    desktopActions: QtObject {}
                }
            }
        )", QUrl(QStringLiteral("qrc:/desktop/services/MotionDialogTest.qml")));
        std::unique_ptr<QObject> root(component.create());
        QVERIFY2(root, qPrintable(component.errorString()));
        auto *window = qobject_cast<QQuickWindow *>(root.get());
        QVERIFY(window);
        window->show();
        window->requestActivate();

        auto *dialog = window->findChild<QObject *>(QStringLiteral("motion"));
        QVERIFY(dialog);
        QVERIFY(QMetaObject::invokeMethod(dialog, "open"));
        auto *viewport = dialog->property("contentItem").value<QQuickItem *>();
        auto *footer = dialog->property("footer").value<QQuickItem *>();
        QVERIFY(viewport && footer);
        QTRY_VERIFY(viewport->height() > 0);
        QTRY_VERIFY(viewport->property("contentHeight").toReal() > viewport->height());

        const std::function<QQuickItem *(QQuickItem *, const char *, const QString &)> find =
            [&find](QQuickItem *item, const char *property, const QString &value) -> QQuickItem * {
                if (item->property(property).toString() == value) {
                    return item;
                }
                for (auto *child : item->childItems()) {
                    if (auto *match = find(child, property, value)) {
                        return match;
                    }
                }
                return nullptr;
            };
        auto *label = find(viewport, "text", QStringLiteral("Animationsgeschwindigkeit"));
        auto *choices = find(viewport, "currentText", QStringLiteral("Normal"));
        auto *plasmaAction = find(viewport, "text", QStringLiteral("Plasma-Animationen"));
        QVERIFY(label && choices && plasmaAction);
        const auto rectInViewport = [viewport](QQuickItem *item) {
            return item->mapRectToItem(viewport, item->boundingRect());
        };
        QTRY_VERIFY(label->height() >= label->implicitHeight());
        QTRY_VERIFY(rectInViewport(label).bottom() <= rectInViewport(choices).top());
        QTRY_VERIFY(rectInViewport(label).right() <= viewport->width());
        QTRY_VERIFY(rectInViewport(choices).right() <= viewport->width());
        QTRY_VERIFY(footer->mapToScene(QPointF()).y()
                    >= viewport->mapToScene(QPointF(0, viewport->height())).y());

        plasmaAction->forceActiveFocus(Qt::TabFocusReason);
        QTRY_VERIFY(plasmaAction->hasActiveFocus());
        QTRY_VERIFY(rectInViewport(plasmaAction).top() >= 0);
        QTRY_VERIFY(rectInViewport(plasmaAction).bottom() <= viewport->height() + 1);
    }

    void bringsTheFocusedActionIntoViewAfterShrinking()
    {
        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData(R"(
            import QtQuick
            import QtQuick.Controls
            import "."

            Window {
                width: 220
                height: 260

                WidgetViewport {
                    id: viewport
                    objectName: "viewport"
                    keyboardScrolling: true
                    anchors.fill: parent
                    contentHeight: column.implicitHeight

                    Column {
                        id: column
                        width: viewport.viewportWidth
                        Button { objectName: "first"; text: "First"; height: 60 }
                        Button { text: "Middle"; height: 80 }
                        Button { objectName: "last"; text: "Last"; height: 60 }
                    }
                }
            }
        )", QUrl(QStringLiteral("qrc:/desktop/services/ViewportTest.qml")));
        std::unique_ptr<QObject> root(component.create());
        QVERIFY2(root, qPrintable(component.errorString()));
        auto *window = qobject_cast<QQuickWindow *>(root.get());
        QVERIFY(window);
        window->show();
        window->requestActivate();

        auto *viewport = window->findChild<QQuickItem *>(QStringLiteral("viewport"));
        auto *first = window->findChild<QQuickItem *>(QStringLiteral("first"));
        auto *last = window->findChild<QQuickItem *>(QStringLiteral("last"));
        QVERIFY(viewport && first && last);
        QTRY_COMPARE(viewport->height(), 260.0);
        last->forceActiveFocus();
        QTRY_VERIFY(last->hasActiveFocus());
        QTRY_COMPARE(viewport->property("contentY").toReal(), 0.0);

        window->setHeight(110);
        QTRY_COMPARE(viewport->property("contentY").toReal(), 90.0);
        first->forceActiveFocus();
        QTRY_COMPARE(viewport->property("contentY").toReal(), 0.0);
        viewport->forceActiveFocus();
        QTest::keyClick(window, Qt::Key_End);
        QTRY_COMPARE(viewport->property("contentY").toReal(), 90.0);
        QTest::keyClick(window, Qt::Key_Home);
        QTRY_COMPARE(viewport->property("contentY").toReal(), 0.0);
    }
};

QTEST_MAIN(WidgetViewportTest)
#include "widget-viewport-test.moc"
