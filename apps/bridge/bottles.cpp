#include "bottles.h"

#include <QCoreApplication>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFileInfo>
#include <QProcess>
#include <QProcessEnvironment>
#include <QRegularExpression>
#include <QStandardPaths>

namespace
{
const auto appId = QStringLiteral("com.usebottles.bottles");

Bridge::CommandResult runFlatpak(const QStringList &args, int timeout)
{
    const QString flatpak = QStandardPaths::findExecutable(QStringLiteral("flatpak"));
    if (flatpak.isEmpty()) {
        return {false, {}, QStringLiteral("Flatpak is unavailable.")};
    }
    QProcess process;
    auto environment = QProcessEnvironment::systemEnvironment();
    environment.insert(QStringLiteral("NO_COLOR"), QStringLiteral("1"));
    environment.insert(QStringLiteral("TERM"), QStringLiteral("dumb"));
    process.setProcessEnvironment(environment);
    process.start(flatpak, args);
    if (!process.waitForStarted(5000)) {
        return {false, {}, process.errorString()};
    }
    if (!process.waitForFinished(timeout)) {
        process.terminate();
        if (!process.waitForFinished(1500)) {
            process.kill();
            process.waitForFinished();
        }
        return {false, {}, QStringLiteral("The Bottles or Flatpak operation timed out.")};
    }
    const QString output = QString::fromUtf8(process.readAllStandardOutput()).trimmed();
    const QString errors = QString::fromUtf8(process.readAllStandardError()).trimmed();
    const QString log = (output.right(6000) + u'\n' + errors.right(5000)).trimmed();
    if (process.exitStatus() != QProcess::NormalExit) {
        return {false, output, QCoreApplication::translate("Bottles", "Flatpak or Bottles stopped unexpectedly.")
                  + u'\n' + log};
    }
    if (process.exitCode() != 0) {
        return {false, output, QCoreApplication::translate("Bottles", "Flatpak or Bottles exited with status %1.")
                  .arg(process.exitCode()) + u'\n' + log};
    }
    return {true, output, log};
}
}

namespace Bridge
{
CommandResult Bottles::cli(const QStringList &arguments, int timeout)
{
    return runFlatpak(QStringList{QStringLiteral("run"), QStringLiteral("--command=bottles-cli"), appId}
        + arguments, timeout);
}

CommandResult Bottles::capabilities()
{
    return cli({QStringLiteral("--help")});
}

CommandResult Bottles::environments()
{
    auto result = cli({QStringLiteral("--json"), QStringLiteral("list"), QStringLiteral("bottles")});
    if (result.ok && !QJsonDocument::fromJson(result.output.toUtf8()).isObject()) {
        result.ok = false;
        result.log.prepend(QCoreApplication::translate("Bottles", "Bottles returned an invalid environment list.")
                           + u'\n');
    }
    return result;
}

CommandResult Bottles::create(const QString &environment)
{
    auto creation = cli({QStringLiteral("new"), QStringLiteral("--bottle-name"), environment,
                         QStringLiteral("--environment"), QStringLiteral("application")}, 900000);
    const auto listing = environments();
    const bool found = listing.ok && QJsonDocument::fromJson(listing.output.toUtf8()).object().contains(environment);
    const QString creationStatus = creation.ok
        ? QCoreApplication::translate("Bottles", "Bottles creation command completed.")
        : QCoreApplication::translate("Bottles", "Bottles creation command failed.");
    QString listingStatus;
    if (!listing.ok) {
        listingStatus = QCoreApplication::translate("Bottles", "Checking Bottles for the saved environment failed.");
    } else if (!found) {
        listingStatus = QCoreApplication::translate("Bottles", "The environment is missing from the Bottles list.");
    } else {
        listingStatus = QCoreApplication::translate("Bottles", "Bottles lists the saved environment.");
    }
    creation.log = (creationStatus + u'\n' + creation.log + QStringLiteral("\n\n")
                    + listingStatus + u'\n' + listing.log).trimmed();
    creation.ok = creation.ok && found;
    return creation;
}

CommandResult Bottles::programs(const QString &environment)
{
    return cli({QStringLiteral("--json"), QStringLiteral("programs"),
                QStringLiteral("--bottle"), environment});
}

CommandResult Bottles::addProgram(const QString &environment, const QString &name, const QString &path)
{
    return cli({QStringLiteral("add"), QStringLiteral("--bottle"), environment,
                QStringLiteral("--name=") + name, QStringLiteral("--path=") + path});
}

CommandResult Bottles::runFile(const QString &environment, const Document &document)
{
    return cli({QStringLiteral("run"), QStringLiteral("--bottle"), environment,
                QStringLiteral("--executable"), document.path}, -1);
}

CommandResult Bottles::runMultipart(const QString &environment, const QString &path, const QString &directory)
{
    return runFlatpak({QStringLiteral("run"), QStringLiteral("--filesystem=") + directory + QStringLiteral(":ro"),
        QStringLiteral("--command=bottles-cli"), appId, QStringLiteral("run"), QStringLiteral("--bottle"),
        environment, QStringLiteral("--executable"), path}, -1);
}

CommandResult Bottles::runProgram(const QString &environment, const QString &programId)
{
    return cli({QStringLiteral("run"), QStringLiteral("--bottle"), environment,
                QStringLiteral("--program-id"), programId}, -1);
}

CommandResult Bottles::manager()
{
    if (QProcess::startDetached(QStringLiteral("flatpak"), {QStringLiteral("run"), appId})) {
        return {true, {}, {}};
    }
    return {false, {}, QStringLiteral("Could not start Bottles.")};
}

CommandResult Bottles::uninstall(const QString &environment)
{
    return cli({QStringLiteral("tools"), QStringLiteral("--bottle"), environment,
                QStringLiteral("uninstaller")}, -1);
}

Document Bottles::grant(const QString &file, QString *log)
{
    const auto result = runFlatpak({QStringLiteral("document-export"), QStringLiteral("--unique"),
        QStringLiteral("--transient"), QStringLiteral("--app=") + appId, QStringLiteral("--allow-read"),
        QStringLiteral("--forbid-write"), QStringLiteral("--forbid-delete"),
        QStringLiteral("--forbid-grant-permission"), QStringLiteral("--"), file}, 15000);
    *log = result.log;
    if (!result.ok) {
        return {};
    }
    const QFileInfo document(result.output);
    const QString id = document.dir().dirName();
    static const QRegularExpression idPattern(QStringLiteral("^[a-f0-9]+$"));
    if (!document.isAbsolute() || !idPattern.match(id).hasMatch()
        || !document.dir().absolutePath().contains(QStringLiteral("/doc/"))) {
        return {};
    }
    return {document.absoluteFilePath(), id};
}

CommandResult Bottles::revoke(const QString &documentId)
{
    return runFlatpak({QStringLiteral("document-unexport"), QStringLiteral("--doc-id"),
                       QStringLiteral("--"), documentId}, 15000);
}
}
