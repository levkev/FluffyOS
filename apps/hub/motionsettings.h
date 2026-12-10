#pragma once

#include <KConfigWatcher>
#include <QJsonObject>
#include <KSharedConfig>
#include <QObject>
#include <optional>

class MotionSettings : public QObject
{
    Q_OBJECT
    Q_PROPERTY(double factor READ factor NOTIFY changed)
    Q_PROPERTY(bool writable READ writable NOTIFY changed)
    Q_PROPERTY(bool canUndo READ canUndo NOTIFY changed)
    Q_PROPERTY(QString error READ error NOTIFY changed)

public:
    explicit MotionSettings(QObject *parent = nullptr);
    explicit MotionSettings(const QString &filename, QObject *parent = nullptr);

    double factor() const;
    bool writable() const;
    bool canUndo() const;
    QString error() const;
    QJsonObject profileState();
    bool applyProfileState(const QJsonObject &expected, const QJsonObject &desired);

    Q_INVOKABLE void refresh();
    Q_INVOKABLE bool apply(double expected, double factor);
    Q_INVOKABLE bool undo();

signals:
    void changed();

private:
    struct Speed {
        double factor = 1.0;
        std::optional<double> localFactor;
        bool operator!=(const Speed &other) const
        {
            return factor != other.factor || localFactor != other.localFactor;
        }
    };

    Speed read();
    bool write(std::optional<double> localFactor);
    bool save(const Speed &expected, std::optional<double> localFactor, bool remember);

    KSharedConfig::Ptr m_config;
    KConfigWatcher::Ptr m_watcher;
    Speed m_speed;
    std::optional<Speed> m_previous;
    QString m_error;
    bool m_writable = false;
    bool m_notifyPlasma = false;
};
