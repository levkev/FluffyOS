#pragma once

#include <QJsonObject>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QTimer>
#include <QUrl>
#include <QVariantMap>

class AppearanceSettings;
class NativeProfileSettings;

class AppearanceProfiles : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantMap preview READ preview NOTIFY changed)
    Q_PROPERTY(QVariantMap nativePreview READ nativePreview NOTIFY changed)
    Q_PROPERTY(QUrl wallpaperPreview READ wallpaperPreview NOTIFY changed)
    Q_PROPERTY(QStringList availableNativeGroups READ availableNativeGroups NOTIFY changed)
    Q_PROPERTY(bool canRestore READ canRestore NOTIFY changed)
    Q_PROPERTY(bool canRestoreLayout READ canRestoreLayout NOTIFY changed)
    Q_PROPERTY(bool pending READ pending NOTIFY changed)
    Q_PROPERTY(QString name READ name NOTIFY changed)
    Q_PROPERTY(QString message READ message NOTIFY changed)
    Q_PROPERTY(bool hasError READ hasError NOTIFY changed)

public:
    explicit AppearanceProfiles(AppearanceSettings &appearance, NativeProfileSettings *native = nullptr,
                                QObject *parent = nullptr);

    QVariantMap preview() const;
    QVariantMap nativePreview() const;
    QUrl wallpaperPreview() const;
    QStringList availableNativeGroups() const;
    bool canRestore() const;
    bool canRestoreLayout() const;
    bool pending() const;
    QString name() const;
    QString message() const;
    bool hasError() const;

    Q_INVOKABLE bool load(const QUrl &url);
    Q_INVOKABLE bool loadPreset(const QString &identifier, bool alternateWallpaper = false);
    Q_INVOKABLE bool loadLayout(const QString &identifier, bool showClassicWidgets);
    Q_INVOKABLE bool applyLayout();
    Q_INVOKABLE bool save(const QUrl &url, const QString &name, bool includeNative = false);
    Q_INVOKABLE bool apply(bool importPalette, bool importCards, const QStringList &nativeGroups = {},
                           bool importDensity = false, bool importPresence = false);
    Q_INVOKABLE bool restore(const QString &expectedRevision);
    Q_INVOKABLE void clear();
    Q_INVOKABLE void keep();

signals:
    void changed();

private:
    bool fail(const QString &message);
    void finish(const QString &message);
    void stage(const QString &name, const QJsonObject &palette, const QJsonObject &cards, const QJsonObject &native,
               const QJsonObject &preferences = {});

    QJsonObject checkpoint() const;
    bool writeCheckpoint(const QJsonObject &state);
    bool applyNative(const QJsonObject &values, const QJsonObject &nativeValues);

    AppearanceSettings &m_appearance;
    NativeProfileSettings *m_native;
    QString m_checkpointPath;
    QJsonObject m_nativePreview;
    QJsonObject m_nativeBefore;
    QTimer m_confirmation;
    QJsonObject m_palette;
    QJsonObject m_cards;
    QJsonObject m_preferences;
    QString m_name;
    QString m_revision;
    QString m_message;
    bool m_error = false;
};
