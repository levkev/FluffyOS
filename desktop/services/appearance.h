#pragma once

#include <KConfigWatcher>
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
    Q_PROPERTY(bool highContrast READ highContrast NOTIFY changed)
    Q_PROPERTY(QVariantMap defaults READ defaults CONSTANT)
    Q_PROPERTY(QString revision READ revision NOTIFY changed)
    Q_PROPERTY(bool canUndo READ canUndo NOTIFY changed)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)

public:
    explicit AppearanceSettings(QObject *parent = nullptr);
    explicit AppearanceSettings(const QString &directory, QObject *parent = nullptr);

    AppearanceSettings(const QString &directory, const QString &schemeConfig, QObject *parent = nullptr);

    QVariantMap current() const;
    QVariantMap effective() const;
    bool highContrast() const;
    QVariantMap defaults() const;
    QString revision() const;
    bool canUndo() const;
    QString error() const;

    Q_INVOKABLE bool apply(const QString &expectedRevision, const QVariantMap &choice);
    Q_INVOKABLE bool undo(const QString &expectedRevision);
    Q_INVOKABLE void clearError();

signals:
    void changed();
    void errorChanged();

private:
    struct State {
        QString revision = QStringLiteral("defaults");
        QJsonObject overrides;
        std::optional<QJsonObject> previous;
    };

    std::optional<State> read() const;
    bool change(const QString &expectedRevision, const std::optional<QJsonObject> &choice);
    void reload();
    void reloadScheme();
    void accept(const State &state);
    void setError(const QString &message);

    QString m_directory;
    QString m_file;
    QJsonObject m_defaults;
    QJsonObject m_contrastAccent;
    KConfigWatcher::Ptr m_schemeWatcher;
    bool m_highContrast = false;
    State m_state;
    QFileSystemWatcher m_watcher;
    QString m_error;
};
