#pragma once

#include <QObject>
#include <QString>
#include <QUrl>
#include <QVariantList>

class OfflineGuide : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString report READ report CONSTANT)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)

public:
    explicit OfflineGuide(const QString &displayPlatform, QObject *parent = nullptr);

    QString report() const;
    QString status() const;

    Q_INVOKABLE QVariantList search(const QString &query) const;
    Q_INVOKABLE bool saveReport(const QUrl &destination);
    Q_INVOKABLE void clearStatus();

signals:
    void statusChanged();

private:
    void setStatus(const QString &status);

    QVariantList m_topics;
    QString m_report;
    QString m_status;
};
