#include <QCoreApplication>
#include <QDebug>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QSysInfo>
#include <QTimer>
#include <QVariant>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Fluffy Hub"));
    app.setOrganizationName(QStringLiteral("FluffyOS"));

    QQmlApplicationEngine engine;
    const QString platform = QGuiApplication::platformName();
    engine.setInitialProperties({
        {QStringLiteral("baseName"), QSysInfo::prettyProductName()},
        {QStringLiteral("architecture"), QSysInfo::currentCpuArchitecture()},
        {QStringLiteral("qtVersion"), QString::fromLatin1(qVersion())},
        {QStringLiteral("displayPlatform"), platform},
    });
    engine.loadFromModule("FluffyOS.Hub", "Main");
    if (engine.rootObjects().isEmpty()) {
        return 1;
    }

    if (app.arguments().contains(QStringLiteral("--smoke-test"))) {
        auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
        if (!window) {
            return 1;
        }
        QObject::connect(window, &QQuickWindow::frameSwapped, &app, [&app, platform] {
            qInfo().noquote() << "Fluffy Hub rendered on" << platform;
            app.quit();
        }, Qt::QueuedConnection);
        QTimer::singleShot(10000, &app, [&app] {
            qCritical() << "Fluffy Hub did not render a frame within 10 seconds";
            app.exit(1);
        });
    }
    return app.exec();
}
