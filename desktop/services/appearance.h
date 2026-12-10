#pragma once

#include <KConfigWatcher>
#include <QColor>
#include <QFileSystemWatcher>
#include <QJsonObject>
#include <QObject>
#include <QVariantMap>
#include <optional>

class AppearanceSettings : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantMap current READ current NOTIFY changed)
    Q_PROPERTY(QVariantMap effective READ effective NOTIFY changed)
    Q_PROPERTY(QVariantMap schemeOverrides READ schemeOverrides NOTIFY changed)
    Q_PROPERTY(bool highContrast READ highContrast NOTIFY changed)
    Q_PROPERTY(bool lightScheme READ lightScheme NOTIFY changed)
    Q_PROPERTY(bool quiet READ quiet NOTIFY changed)
    Q_PROPERTY(QVariantMap defaults READ defaults CONSTANT)
    Q_PROPERTY(QString revision READ revision NOTIFY changed)
    Q_PROPERTY(bool canUndo READ canUndo NOTIFY changed)
    Q_PROPERTY(bool canRestoreProfile READ canRestoreProfile NOTIFY changed)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)

public:
    explicit AppearanceSettings(QObject *parent = nullptr);
    explicit AppearanceSettings(const QString &directory, QObject *parent = nullptr);

    AppearanceSettings(const QString &directory, const QString &schemeConfig, QObject *parent = nullptr);

    QVariantMap current() const;
    QVariantMap effective() const;
    QVariantMap schemeOverrides() const;
    bool highContrast() const;
    bool lightScheme() const;
    bool quiet() const;
    QVariantMap defaults() const;
    QString revision() const;
    bool canUndo() const;
    bool canRestoreProfile() const;

    static bool validProfileValues(const QJsonObject &values);
    bool applyProfile(const QString &expectedRevision, const QJsonObject &values);
    bool restoreProfile(const QString &expectedRevision);
    QString error() const;

    Q_INVOKABLE bool apply(const QString &expectedRevision, const QVariantMap &choice);
    Q_INVOKABLE QVariantMap cardTextStyle(const QColor &text, const QColor &surface) const;
    Q_INVOKABLE bool undo(const QString &expectedRevision);
    Q_INVOKABLE bool setQuiet(const QString &expectedRevision, bool enabled);
    Q_INVOKABLE void clearError();

signals:
    void changed();
    void errorChanged();

private:
    struct State {
        QString revision = QStringLiteral("defaults");
        QJsonObject overrides;
        std::optional<QJsonObject> previous;
        std::optional<QJsonObject> previousProfile;
        bool quiet = false;
    };

    std::optional<State> read() const;
    enum class Change { Apply, Undo, ImportProfile, RestoreProfile, EnableQuiet, DisableQuiet };
    bool change(const QString &expectedRevision, Change mode, const QJsonObject &values = {});
    void setOverrides(QJsonObject &overrides, const QJsonObject &values) const;
    void reload();
    void reloadScheme();
    void accept(const State &state);
    void setError(const QString &message);

    QString m_directory;
    QString m_file;
    QJsonObject m_defaults;
    QJsonObject m_contrastAccent;
    QVariantMap m_lightOverrides;
    KConfigWatcher::Ptr m_schemeWatcher;
    enum class Scheme { Default, Dawn, HighContrast };
    Scheme m_scheme = Scheme::Default;
    State m_state;
    QFileSystemWatcher m_watcher;
    QString m_error;
};
