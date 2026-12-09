#pragma once

#include <QJsonObject>
#include <QObject>
#include <QString>
#include <QTimer>
#include <QVariantMap>

class DockLayout : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantMap current READ current NOTIFY changed)
    Q_PROPERTY(int defaultSize READ defaultSize NOTIFY changed)
    Q_PROPERTY(bool pending READ pending NOTIFY changed)
    Q_PROPERTY(bool busy READ busy NOTIFY changed)
    Q_PROPERTY(bool canUndo READ canUndo NOTIFY changed)
    Q_PROPERTY(QString error READ error NOTIFY changed)

public:
    explicit DockLayout(QObject *parent = nullptr);

    QVariantMap current() const;
    int defaultSize() const;
    bool busy() const;
    bool pending() const;
    bool canUndo() const;
    QString error() const;

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void apply(const QString &edge, int size);
    Q_INVOKABLE void undo();
    Q_INVOKABLE void confirm();

signals:
    void changed();

private:
    enum class Operation { Read, Apply, Undo };
    void call(Operation operation, const QJsonObject &choice = {});
    void complete(Operation operation, const QJsonObject &before, const QJsonObject &result);

    QJsonObject m_current;
    QJsonObject m_previous;
    int m_defaultSize = 0;
    bool m_busy = false;
    QString m_error;
    QTimer m_confirmation;
};
