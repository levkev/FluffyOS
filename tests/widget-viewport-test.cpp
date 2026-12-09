#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QtTest>
#include <memory>

class WidgetViewportTest : public QObject
{
    Q_OBJECT

private slots:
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
    }
};

QTEST_MAIN(WidgetViewportTest)
#include "widget-viewport-test.moc"
