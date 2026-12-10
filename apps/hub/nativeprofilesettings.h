#pragma once

#include <QCoreApplication>
#include <QJsonObject>
#include <QString>

class MotionSettings;

class NativeProfileSettings
{
    Q_DECLARE_TR_FUNCTIONS(NativeProfileSettings)

public:
    explicit NativeProfileSettings(MotionSettings &motion);

    static bool validPortable(const QJsonObject &groups);
    static bool validSnapshot(const QJsonObject &groups);
    static QString bundledWallpaperUrl(const QString &identifier);
    static QJsonObject layoutChoice(const QJsonObject &before, const QString &preset, bool showClassicCards);
    QJsonObject read();
    QJsonObject portable(const QJsonObject &snapshot) const;
    QJsonObject applyValues(const QJsonObject &portable, const QJsonObject &before) const;
    bool change(const QJsonObject &before, const QJsonObject &after);
    bool needsRollback() const;
    QString error() const;

private:
    QJsonObject plasma(const QJsonObject &operation) const;

    MotionSettings &m_motion;
    QString m_error;
    bool m_needsRollback = false;
};
