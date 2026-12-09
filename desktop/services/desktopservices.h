#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

class QProcess;

class DesktopServices : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString profileName READ profileName CONSTANT)
    Q_PROPERTY(QString profileIcon READ profileIcon CONSTANT)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)
    Q_PROPERTY(bool steamInstalled READ steamInstalled NOTIFY launchersChanged)
    Q_PROPERTY(bool inspectingLaunchers READ inspectingLaunchers NOTIFY launchersChanged)
    Q_PROPERTY(bool flatpakStatusKnown READ flatpakStatusKnown NOTIFY launchersChanged)

public:
    using QObject::QObject;

    QString profileName() const;
    QString profileIcon() const;
    QString error() const;

    Q_INVOKABLE void activate(const QString &action);
    bool steamInstalled() const;
    bool inspectingLaunchers() const;
    bool flatpakStatusKnown() const;
    Q_INVOKABLE bool flatpakLauncherInstalled(const QString &launcher) const;
    Q_INVOKABLE void refreshLaunchers();

signals:
    void errorChanged();
    void launchersChanged();

private:
    void setError(const QString &error);
    void start(const QString &program, const QStringList &arguments = {});
    void callSession(const QString &service, const QString &path, const QString &interface, const QString &method);

    QString m_error;
    QStringList m_flatpakApps;
    QProcess *m_launcherProbe = nullptr;
    bool m_steamInstalled = false;
    bool m_flatpakStatusKnown = false;
};
