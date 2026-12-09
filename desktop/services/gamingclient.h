#pragma once

#include <QObject>
#include <QVariantMap>

class GamingClient : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantMap state READ state NOTIFY stateChanged)
    Q_PROPERTY(bool serviceAvailable READ serviceAvailable NOTIFY stateChanged)
    Q_PROPERTY(QString error READ error NOTIFY stateChanged)

public:
    explicit GamingClient(QObject *parent = nullptr);
    QVariantMap state() const { return m_state; }
    bool serviceAvailable() const { return !m_state.isEmpty(); }
    QString error() const { return m_error; }

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void setPolicy(int policy);

signals:
    void stateChanged();

private slots:
    void receive(const QVariantMap &state);

private:
    QVariantMap m_state;
    QString m_error;
    bool m_requestPending = false;
};
