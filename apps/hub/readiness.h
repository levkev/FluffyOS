#pragma once

#include <QObject>
#include <QVariantList>

class GamingReadiness : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool checking READ checking NOTIFY changed)
    Q_PROPERTY(QVariantList rows READ rows NOTIFY changed)

public:
    using QObject::QObject;
    bool checking() const { return m_checking; }
    QVariantList rows() const { return m_rows; }
    Q_INVOKABLE void refresh();

signals:
    void changed();

private:
    bool m_checking = false;
    QVariantList m_rows;
};
