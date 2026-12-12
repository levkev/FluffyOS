#include <Branding.h>
#include <QApplication>
#include <QPluginLoader>
#include <QRadioButton>
#include <QVBoxLayout>
#include <locale/Translation.h>
#include <utils/PluginFactory.h>
#include <utils/Retranslator.h>
#include <viewpages/ViewStep.h>

#include <iostream>
#include <memory>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    if (argc != 3) {
        std::cerr << "Usage: calamares-package-selection-language MODULE BRANDING_DESCRIPTOR\n";
        return 2;
    }

    Calamares::Branding branding(QString::fromLocal8Bit(argv[2]));
    QPluginLoader loader(QString::fromLocal8Bit(argv[1]));
    auto* factory = qobject_cast<CalamaresPluginFactory*>(loader.instance());
    if (!factory) {
        std::cerr << loader.errorString().toStdString() << '\n';
        return 1;
    }

    QWidget window;
    auto* layout = new QVBoxLayout(&window);
    const std::unique_ptr<Calamares::ViewStep> step(factory->create<Calamares::ViewStep>());
    if (!step) {
        std::cerr << "Cannot create the installer view step\n";
        return 1;
    }
    layout->addWidget(step->widget());
    const auto minimal = step->widget()->findChild<QRadioButton*>("minimal_button");
    const auto normal = step->widget()->findChild<QRadioButton*>("normal_button");
    if (!minimal || !normal) {
        return 1;
    }
    window.show();
    minimal->setChecked(true);
    const QString catalog = branding.translationsDirectory();
    for (const QString& locale : {QStringLiteral("en"), QStringLiteral("de"), QStringLiteral("en")}) {
        Calamares::installTranslator({locale}, catalog);
        step->onActivate();
        app.processEvents();
        const bool german = locale == "de";
        if (step->prettyName() != (german ? "Anpassen" : "Customize")
            || minimal->text() != (german ? "Minimale Installation" : "Minimal Installation")
            || normal->text() != (german ? "Normale Installation" : "Normal Installation")
            || !minimal->isChecked()) {
            std::cerr << locale.toStdString() << ": " << step->prettyName().toStdString() << ", "
                      << minimal->text().toStdString() << ", " << normal->text().toStdString() << '\n';
            return 1;
        }
        std::cout << locale.toStdString() << ": " << step->prettyName().toStdString() << ", "
                  << minimal->text().toStdString() << ", selection retained\n";
    }
}
