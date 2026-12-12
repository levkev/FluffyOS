#include "appearance.h"
#include "desktopservices.h"
#include "gamingclient.h"
#include "libraryclient.h"
#include "screenlockstate.h"
#include "translations.h"

#include <QQmlExtensionPlugin>
#include <qqml.h>

class DesktopPlugin : public QQmlExtensionPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlExtensionInterface_iid)

public:
    void initializeEngine(QQmlEngine *engine, const char *uri) override
    {
        QQmlExtensionPlugin::initializeEngine(engine, uri);
        installFluffyTranslations(*QCoreApplication::instance());
    }

    void registerTypes(const char *uri) override
    {
        qmlRegisterType<AppearanceSettings>(uri, 1, 0, "AppearanceSettings");
        qmlRegisterType<DesktopServices>(uri, 1, 0, "DesktopServices");
        qmlRegisterType<GamingClient>(uri, 1, 0, "GamingClient");
        qmlRegisterType<LibraryClient>(uri, 1, 0, "LibraryClient");
        qmlRegisterSingletonType<ScreenLockState>(uri, 1, 0, "ScreenLockState",
            [](QQmlEngine *, QJSEngine *) -> QObject * { return new ScreenLockState; });
    }
};

#include "desktopplugin.moc"
