#pragma once

#include <QObject>
#include <QVariantList>

class LibraryClient : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList entries READ entries NOTIFY changed)
    Q_PROPERTY(bool ready READ ready NOTIFY changed)
    Q_PROPERTY(bool scanning READ scanning NOTIFY changed)
    Q_PROPERTY(bool steamReadable READ steamReadable NOTIFY changed)
    Q_PROPERTY(QString message READ message NOTIFY changed)

public:
    explicit LibraryClient(QObject *parent = nullptr);
    QVariantList entries() const { return m_entries; }
    bool ready() const { return m_ready; }
    bool scanning() const { return m_scanning; }
    bool steamReadable() const { return m_steamReadable; }
    QString message() const { return m_message; }

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void launch(const QString &id);
    Q_INVOKABLE void setFavorite(const QString &id, bool favorite);

signals:
    void changed();

private slots:
    void receive(const QVariantMap &state);

private:
    void perform(const QString &method, const QVariantList &arguments,
                 const QString &success, const QString &failure);

    QVariantList m_entries;
    QString m_message;
    bool m_ready = false;
    bool m_steamReadable = false;
    bool m_scanning = true;
};
