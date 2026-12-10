#pragma once

#include <QObject>
#include <QVariantList>

class GamingReadiness : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool checking READ checking NOTIFY changed)
    Q_PROPERTY(QVariantList rows READ rows NOTIFY changed)
    Q_PROPERTY(QString connectivity READ connectivity NOTIFY changed)
    Q_PROPERTY(bool restartRequired READ restartRequired NOTIFY changed)

public:
    using QObject::QObject;
    bool checking() const { return m_checking; }
    QVariantList rows() const { return m_rows; }
    QString connectivity() const { return m_connectivity; }
    bool restartRequired() const { return m_restartRequired; }
    Q_INVOKABLE void refresh();

signals:
    void changed();

private:
    bool m_checking = false;
    QVariantList m_rows;
    QString m_connectivity;
    bool m_restartRequired = false;
};
