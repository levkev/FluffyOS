#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

class DesktopServices : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString profileName READ profileName CONSTANT)
    Q_PROPERTY(QString profileIcon READ profileIcon CONSTANT)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)

public:
    using QObject::QObject;

    QString profileName() const;
    QString profileIcon() const;
    QString error() const;

    Q_INVOKABLE void activate(const QString &action);
    Q_INVOKABLE bool hasExecutable(const QString &name) const;

signals:
    void errorChanged();

private:
    void setError(const QString &error);
    void start(const QString &program, const QStringList &arguments = {});
    void callSession(const QString &service, const QString &path, const QString &interface, const QString &method);

    QString m_error;
};
