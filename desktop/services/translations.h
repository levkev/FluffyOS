#pragma once

#include <QCoreApplication>
#include <QLocale>
#include <QTranslator>

inline bool installFluffyTranslations(QCoreApplication &app, const QLocale &locale = QLocale::system(),
                                      const QString &directory = QStringLiteral(FLUFFYOS_TRANSLATION_DIR))
{
    const auto name = QStringLiteral("fluffyos-translator");
    if (app.findChild<QTranslator *>(name, Qt::FindDirectChildrenOnly)) {
        return true;
    }

    auto *translator = new QTranslator(&app);
    for (const QString &language : locale.uiLanguages()) {
        const QLocale preferred(language);
        if (preferred.language() == QLocale::English) {
            break; // English text is built into the application.
        }
        if (translator->load(preferred, QStringLiteral("fluffyos"), QStringLiteral("_"), directory)
            && app.installTranslator(translator)) {
            translator->setObjectName(name);
            return true;
        }
    }
    delete translator;
    return false;
}
