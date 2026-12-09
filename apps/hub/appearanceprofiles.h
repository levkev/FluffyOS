#pragma once

#include <QJsonObject>
#include <QObject>
#include <QString>
#include <QUrl>
#include <QVariantMap>

class AppearanceSettings;

class AppearanceProfiles : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantMap preview READ preview NOTIFY changed)
    Q_PROPERTY(QString name READ name NOTIFY changed)
    Q_PROPERTY(QString message READ message NOTIFY changed)
    Q_PROPERTY(bool hasError READ hasError NOTIFY changed)

public:
    explicit AppearanceProfiles(AppearanceSettings &appearance, QObject *parent = nullptr);

    QVariantMap preview() const;
    QString name() const;
    QString message() const;
    bool hasError() const;

    Q_INVOKABLE bool load(const QUrl &url);
    Q_INVOKABLE bool save(const QUrl &url, const QString &name);
    Q_INVOKABLE bool apply(bool importPalette, bool importCards);
    Q_INVOKABLE bool restore(const QString &expectedRevision);
    Q_INVOKABLE void clear();

signals:
    void changed();

private:
    bool fail(const QString &message);
    void finish(const QString &message);

    AppearanceSettings &m_appearance;
    QJsonObject m_palette;
    QJsonObject m_cards;
    QString m_name;
    QString m_revision;
    QString m_message;
    bool m_error = false;
};
