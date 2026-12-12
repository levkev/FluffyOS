#pragma once

#include <QObject>

class ScreenLockState : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool unlocked READ unlocked NOTIFY unlockedChanged)

public:
    explicit ScreenLockState(QObject *parent = nullptr);
    bool unlocked() const { return m_unlocked; }

signals:
    void unlockedChanged();

private slots:
    void updateFromSignal(bool active);

private:
    void refresh();
    void setUnlocked(bool unlocked);

    quint64 m_generation = 0;
    bool m_unlocked = false;
};
