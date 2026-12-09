#include "desktopservices.h"

#include <QQmlExtensionPlugin>
#include <qqml.h>

class DesktopPlugin : public QQmlExtensionPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlExtensionInterface_iid)

public:
    void registerTypes(const char *uri) override
    {
        qmlRegisterType<DesktopServices>(uri, 1, 0, "DesktopServices");
    }
};

#include "desktopplugin.moc"
