#include "readiness.h"

#include <QDir>
#include <QFileInfo>
#include <QFutureWatcher>
#include <QGuiApplication>
#include <QLocale>
#include <QProcess>
#include <QProcessEnvironment>
#include <QRegularExpression>
#include <QScreen>
#include <QStandardPaths>
#include <QStorageInfo>
#include <QSysInfo>
#include <QtConcurrentRun>

namespace
{
QString command(const QString &program, const QStringList &args)
{
    const QString executable = QStandardPaths::findExecutable(program);
    if (executable.isEmpty()) {
        return {};
    }
    QProcess process;
    auto environment = QProcessEnvironment::systemEnvironment();
    environment.insert(QStringLiteral("LC_ALL"), QStringLiteral("C"));
    process.setProcessEnvironment(environment);
    process.start(executable, args);
    if (!process.waitForStarted(2000)) {
        return {};
    }
    if (!process.waitForFinished(6000)) {
        process.kill();
        process.waitForFinished();
        return {};
    }
    if (process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0) {
        return {};
    }
    return QString::fromUtf8(process.readAllStandardOutput());
}

QString field(const QString &output, const QString &key)
{
    const QRegularExpression regex(QStringLiteral("^\\s*%1\\s*[:=]\\s*(\\S[^\\r\\n]*)")
        .arg(QRegularExpression::escape(key)), QRegularExpression::MultilineOption);
    return regex.match(output).captured(1).trimmed();
}

QVariantMap row(const QString &name, const QString &value)
{
    return {{QStringLiteral("name"), name}, {QStringLiteral("value"), value}};
}

struct ProbeResult {
    QVariantList rows;
    QString connectivity;
    bool restartRequired;
};

ProbeResult probe(QVariantList rows)
{
    const auto unavailable = QObject::tr("Unavailable");
    const QString vulkan = command(QStringLiteral("vulkaninfo"), {QStringLiteral("--summary")});
    const QString api = field(vulkan, QStringLiteral("apiVersion"));
    const QString renderer = field(vulkan, QStringLiteral("deviceName"));
    const QString driver = field(vulkan, QStringLiteral("driverName"));
    const QString type = field(vulkan, QStringLiteral("deviceType"));
    QString description = unavailable;
    if (!renderer.isEmpty()) {
        description = renderer;
        if (!driver.isEmpty() && !renderer.contains(driver, Qt::CaseInsensitive)) {
            description += QObject::tr(" (%1)").arg(driver);
        }
        if (!api.isEmpty()) {
            description += QObject::tr(" · Vulkan %1").arg(api);
        }
        if (type == QStringLiteral("PHYSICAL_DEVICE_TYPE_CPU")) {
            description += QObject::tr(" · Software rendering");
        }
    }
    rows.append(row(QObject::tr("Vulkan (first enumerated device)"), description));
    const auto gl = command(QStringLiteral("glxinfo"), {QStringLiteral("-B")});
    const auto glRenderer = field(gl, QStringLiteral("OpenGL renderer string"));
    rows.append(row(QObject::tr("OpenGL (GLX)"), glRenderer.isEmpty() ? unavailable : glRenderer));
    const auto cache = command(QStringLiteral("/usr/sbin/ldconfig"), {QStringLiteral("-p")});
    static const QRegularExpression vulkan32(QStringLiteral("\\blibvulkan\\.so\\.1\\s+\\(libc6\\)(?:[^\\n]*)=>[^\\n]*/i386-linux-gnu/"));
    rows.append(row(QObject::tr("32-bit Vulkan loader"), cache.isEmpty() ? unavailable
        : vulkan32.match(cache).hasMatch() ? QObject::tr("Installed · runtime untested") : QObject::tr("Missing from linker cache")));
    const auto network = command(QStringLiteral("nmcli"),
        {QStringLiteral("-t"), QStringLiteral("-f"), QStringLiteral("STATE,CONNECTIVITY"),
         QStringLiteral("general"), QStringLiteral("status")}).trimmed().split(u':');
    const QString state = network.value(0);
    QString connectivity = network.value(1);
    if (state == QStringLiteral("disconnected") || state == QStringLiteral("disconnecting")
        || state == QStringLiteral("asleep")) {
        connectivity = QStringLiteral("none");
    }
    return {rows, connectivity, QFileInfo::exists(QStringLiteral("/run/reboot-required"))};
}
}

void GamingReadiness::refresh()
{
    if (m_checking) {
        return;
    }
    m_checking = true;
    emit changed();
    QVariantList rows;
    rows.append(row(tr("Kernel"), QSysInfo::kernelVersion()));
    for (const auto *screen : QGuiApplication::screens()) {
        const auto resolution = screen->geometry().size();
        rows.append(row(tr("Display %1").arg(screen->name()),
            tr("%1 × %2 logical pixels · %3 Hz · scale %4").arg(resolution.width()).arg(resolution.height())
                .arg(QLocale().toString(screen->refreshRate(), 'f', 1))
                .arg(QLocale().toString(screen->devicePixelRatio(), 'f', 2))));
    }
    const QStorageInfo storage(QDir::homePath());
    if (storage.isReady()) {
        rows.append(row(tr("Home storage"),
            tr("%1 available · %2").arg(QLocale().formattedDataSize(storage.bytesAvailable()),
                                        QString::fromUtf8(storage.fileSystemType()))));
    }
    auto *watcher = new QFutureWatcher<ProbeResult>(this);
    connect(watcher, &QFutureWatcher<ProbeResult>::finished, this, [this, watcher] {
        const auto result = watcher->result();
        m_rows = result.rows;
        m_connectivity = result.connectivity;
        m_restartRequired = result.restartRequired;
        watcher->deleteLater();
        m_checking = false;
        emit changed();
    });
    watcher->setFuture(QtConcurrent::run(probe, rows));
}
