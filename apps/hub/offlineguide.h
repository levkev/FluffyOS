#pragma once

#include <QObject>
#include <QString>
#include <QUrl>
#include <QVariantList>

class OfflineGuide : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString report READ report CONSTANT)
    Q_PROPERTY(QString experienceVersion READ experienceVersion CONSTANT)
    Q_PROPERTY(QString baseSupport READ baseSupport CONSTANT)
    Q_PROPERTY(QString plasmaVersion READ plasmaVersion NOTIFY plasmaVersionChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)

public:
    explicit OfflineGuide(const QString &displayPlatform, const QString &experienceFile = {}, QObject *parent = nullptr);

    QString experienceVersion() const { return m_experienceVersion; }
    QString baseSupport() const;
    QString plasmaVersion() const { return m_plasmaVersion; }
    Q_INVOKABLE void refreshPlasmaVersion();

    QString report() const;
    QString status() const;

    Q_INVOKABLE QVariantList search(const QString &query) const;
    Q_INVOKABLE bool saveReport(const QUrl &destination);
    Q_INVOKABLE void clearStatus();

signals:
    void statusChanged();
    void plasmaVersionChanged();

private:
    void setStatus(const QString &status);

    QVariantList m_topics;
    QString m_experienceVersion;
    QString m_plasmaVersion;
    QString m_report;
    QString m_status;
};
