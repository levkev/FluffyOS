#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QtTest>
#include <functional>
#include <memory>

class WidgetViewportTest : public QObject
{
    Q_OBJECT

private slots:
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
