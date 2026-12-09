#include "bottles.h"
#include "windowsfile.h"

#include <QApplication>
#include <QCloseEvent>
#include <QComboBox>
#include <QCommandLineParser>
#include <QDesktopServices>
#include <QDialog>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QFutureWatcher>
#include <QInputDialog>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QUrl>
#include <QUuid>
#include <QVBoxLayout>
#include <QtConcurrentRun>

#include <functional>

using namespace Bridge;

namespace
{
QString stableId()
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

bool validId(const QString &id)
{
    static const QRegularExpression pattern(
        QStringLiteral("^[a-f0-9]{8}(?:-[a-f0-9]{4}){3}-[a-f0-9]{12}$"));
    return pattern.match(id).hasMatch();
}

QString jobDirectory(const QString &id)
{
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation)
        + QStringLiteral("/jobs/") + id;
}

QString bottleName(const QString &id)
{
    return QStringLiteral("FluffyBridge-") + id;
}

QJsonObject loadJob(const QString &id)
{
    if (!validId(id)) {
        return {};
    }
    QFile file(jobDirectory(id) + QStringLiteral("/application.json"));
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    const auto record = QJsonDocument::fromJson(file.read(65536)).object();
    return record.value(QStringLiteral("version")).toInt() == Bottles::adapterVersion ? record : QJsonObject{};
}

bool saveJob(const QString &id, const QJsonObject &record)
{
    const auto directory = jobDirectory(id);
    if (!QDir().mkpath(directory)) {
        return false;
    }
    QSaveFile file(directory + QStringLiteral("/application.json"));
    const auto bytes = QJsonDocument(record).toJson();
    return file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size() && file.commit();
}

QString ownedFile(const QString &id, const QJsonObject &record)
{
    const auto suffix = record.value(QStringLiteral("suffix")).toString();
    if (suffix != QStringLiteral("exe") && suffix != QStringLiteral("msi")) {
        return {};
    }
    return jobDirectory(id) + QStringLiteral("/source.") + suffix;
}

CommandResult runOwnedFile(const QString &id, const QString &path)
{
    QString log;
    const auto grant = Bottles::grant(path, &log);
    if (grant.path.isEmpty()) {
        return {false, {}, QObject::tr("Could not share the selected file with Bottles.\n%1").arg(log)};
    }
    auto result = Bottles::runFile(bottleName(id), grant);
    const auto revoke = Bottles::revoke(grant.id);
    if (!revoke.ok) {
        result.log += u'\n' + QObject::tr("Could not revoke document %1. %2").arg(grant.id, revoke.log);
    }
    return result;
}

bool writeLauncher(const QString &id, QString name)
{
    const QString applications = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)
        + QStringLiteral("/applications");
    if (!QDir().mkpath(applications)) {
        return false;
    }
    name.remove(QRegularExpression(QStringLiteral("[\\x00-\\x1f\\x7f]")));
    name.replace(u'\\', QStringLiteral("\\\\"));
    QSaveFile launcher(applications + QStringLiteral("/org.fluffyos.Bridge.") + id + QStringLiteral(".desktop"));
    const auto entry = QStringLiteral("[Desktop Entry]\nType=Application\nName=%1\n"
        "Exec=fluffy-bridge --launch %2\nIcon=org.fluffyos.Hub\nCategories=Utility;\n")
        .arg(name, id).toUtf8();
    return launcher.open(QIODevice::WriteOnly) && launcher.write(entry) == entry.size() && launcher.commit();
}

class BridgeWindow : public QDialog
{
public:
    BridgeWindow()
    {
        setWindowTitle(tr("Fluffy Bridge"));
        resize(570, 425);
        auto *layout = new QVBoxLayout(this);
        details = new QLabel(this);
        details->setWordWrap(true);
        details->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
        details->setTextFormat(Qt::PlainText);
        details->setTextInteractionFlags(Qt::TextSelectableByMouse);
        layout->addWidget(details);

        name = new QLineEdit(this);
        name->setPlaceholderText(tr("Application name"));
        name->setAccessibleName(tr("Application name"));
        name->setMaxLength(100);
        layout->addWidget(name);

        mode = new QComboBox(this);
        mode->setAccessibleName(tr("Application type"));
        mode->addItem(tr("Portable application"));
        mode->addItem(tr("Installer"));
        layout->addWidget(mode);

        auto *choose = new QPushButton(tr("Choose Windows file…"), this);
        layout->addWidget(choose);
        start = new QPushButton(tr("Create environment and run"), this);
        layout->addWidget(start);
        openManager = new QPushButton(tr("Open Bottles"), this);
        layout->addWidget(openManager);
        auto *statusLog = new QPushButton(tr("Show log"), this);
        layout->addWidget(statusLog);

        progress = new QLabel(this);
        progress->setTextFormat(Qt::PlainText);
        progress->setWordWrap(true);
        progress->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
        layout->addWidget(progress);
        layout->addStretch();

        connect(choose, &QPushButton::clicked, this, [this] {
            if (busy) {
                return;
            }
            const auto path = QFileDialog::getOpenFileName(this, tr("Choose a Windows application"), {},
                tr("Windows files (*.exe *.EXE *.msi *.MSI)"));
            if (!path.isEmpty()) {
                select(path);
            }
        });
        connect(start, &QPushButton::clicked, this, [this] { begin(); });
        connect(openManager, &QPushButton::clicked, this, [this] {
            const auto result = Bottles::manager();
            if (!result.ok) {
                progress->setText(result.log);
            }
        });
        connect(statusLog, &QPushButton::clicked, this, [this] {
            QDialog logWindow(this);
            logWindow.setWindowTitle(tr("Fluffy Bridge log"));
            logWindow.resize(650, 350);
            auto *logLayout = new QVBoxLayout(&logWindow);
            auto *entry = new QPlainTextEdit(log, &logWindow);
            entry->setReadOnly(true);
            logLayout->addWidget(entry);
            logWindow.exec();
        });
        select({});
    }

    void select(const QString &path)
    {
        source = inspectWindowsFile(path);
        start->setEnabled(source.type != FileType::Unknown);
        progress->clear();
        name->setText(QFileInfo(source.name).completeBaseName());
        mode->setCurrentIndex(source.type == FileType::Installer ? 1 : 0);
        mode->setEnabled(source.type == FileType::Executable);
        if (path.isEmpty()) {
            details->setText(tr("Choose a standalone Windows application or installer. Use its own launcher for a Steam, Heroic or Lutris game."));
        } else if (source.type == FileType::Unknown) {
            details->setText(tr("%1\nChoose a valid Windows executable (.exe) or a Windows Installer package (.msi).")
                .arg(QFileInfo(path).fileName()));
        } else {
            const auto type = source.type == FileType::Installer ? tr("Windows Installer package") : tr("Windows executable");
            details->setText(tr("%1\nLocation: %2\nDetected type: %3\nCompatibility unknown")
                .arg(source.name, QFileInfo(source.path).absolutePath(), type));
        }
    }

    void relaunch(const QString &id)
    {
        const auto record = loadJob(id);
        const QString programId = record.value(QStringLiteral("program")).toString();
        const QString path = ownedFile(id, record);
        if (record.value(QStringLiteral("state")).toString() != QStringLiteral("ready")) {
            progress->setText(tr("This launcher record is missing or incomplete. Open Bottles to inspect the environment."));
            return;
        }
        details->setText(record.value(QStringLiteral("name")).toString());
        work(tr("Starting the application in its existing Bottles environment…"),
            [id, path, programId] {
                if (!programId.isEmpty()) {
                    return Bottles::runProgram(bottleName(id), programId);
                }
                if (inspectWindowsFile(path).type != FileType::Executable) {
                    return CommandResult{false, {}, QObject::tr("The saved portable application could not be read.")};
                }
                return runOwnedFile(id, path);
            }, [this](const auto &result) {
                if (result.ok) {
                    accept();
                } else {
                    progress->setText(tr("The application could not be opened. Check the log or open Bottles."));
                }
            });
    }

protected:
    void closeEvent(QCloseEvent *event) override
    {
        if (busy) {
            event->ignore();
        } else {
            QDialog::closeEvent(event);
        }
    }

    void reject() override
    {
        if (!busy) {
            QDialog::reject();
        }
    }

private:
    void begin()
    {
        const auto appName = name->text().trimmed();
        if (appName.isEmpty()) {
            progress->setText(tr("Enter a name for the application."));
            return;
        }
        const bool install = mode->currentIndex() == 1;
        const QString question = tr("Create a Windows environment for %1?\n\n"
            "Bottles may need to download a runner and other components. Fluffy Bridge will copy and share"
            " this one file with Bottles for this run. Multi-file installers can be opened through Bottles.")
            .arg(appName)
            + (install ? QString() : tr("\n\nThe launcher will use this managed copy. You can move or delete the original file."));
        if (QMessageBox::question(this, tr("Run standalone Windows application"), question,
            QMessageBox::Yes | QMessageBox::Cancel, QMessageBox::Cancel) != QMessageBox::Yes) {
            return;
        }
        const auto id = stableId();
        const auto selected = source;
        const QJsonObject record{
            {QStringLiteral("version"), Bottles::adapterVersion},
            {QStringLiteral("name"), appName},
            {QStringLiteral("suffix"), selected.type == FileType::Installer ? QStringLiteral("msi") : QStringLiteral("exe")},
            {QStringLiteral("state"), QStringLiteral("creating")}
        };
        work(tr("Checking Bottles and preparing the Windows environment. First-time downloads may take a few minutes…"),
            [id, selected, record] {
                const auto capability = Bottles::capabilities();
                if (!capability.ok) {
                    return capability;
                }
                if (!capability.output.contains(QStringLiteral("programs"))
                    || !capability.output.contains(QStringLiteral("add"))
                    || !capability.output.contains(QStringLiteral("new"))
                    || !capability.output.contains(QStringLiteral("run"))) {
                    return CommandResult{false, {}, QObject::tr("The installed Bottles CLI does not provide the required operations.")};
                }
                if (!saveJob(id, record) || !QFile::copy(selected.path, ownedFile(id, record))
                    || inspectWindowsFile(ownedFile(id, record)).type != selected.type) {
                    return CommandResult{false, {}, QObject::tr("Could not prepare a valid copy of the selected file.")};
                }
                auto result = Bottles::create(bottleName(id));
                const auto available = Bottles::environments();
                result.ok = result.ok && available.ok
                    && QJsonDocument::fromJson(available.output.toUtf8()).object().contains(bottleName(id));
                return result;
            }, [this, id, record, install](const auto &result) {
                if (!result.ok) {
                    progress->setText(tr("The environment could not be created. Check the log or continue in Bottles."));
                    return;
                }
                launchNew(id, record, install);
            });
    }

    void launchNew(const QString &id, QJsonObject record, bool install)
    {
        record.insert(QStringLiteral("state"), QStringLiteral("running"));
        if (!saveJob(id, record)) {
            progress->setText(tr("Could not save the application record."));
            return;
        }
        work(install ? tr("Starting the installer. Follow its prompts in the Windows window…")
                     : tr("Opening the portable application. Close it when you are ready to save its launcher…"),
            [id, record] { return runOwnedFile(id, ownedFile(id, record)); },
            [this, id, record, install](const auto &result) {
                if (!result.ok) {
                    progress->setText(tr("Bottles could not run the file. Check the log or continue in Bottles."));
                    return;
                }
                if (install) {
                    findPrograms(id, record);
                } else {
                    finish(id, record, {});
                }
            });
    }

    void findPrograms(const QString &id, QJsonObject record)
    {
        work(tr("Looking for application entries in Bottles…"), [id] { return Bottles::programs(bottleName(id)); },
            [this, id, record](const auto &result) {
                const auto entries = QJsonDocument::fromJson(result.output.toUtf8()).array();
                QStringList labels;
                QStringList paths;
                for (const auto &value : entries) {
                    const auto entry = value.toObject();
                    const QString label = entry.value(QStringLiteral("name")).toString();
                    const QString path = entry.value(QStringLiteral("path")).toString();
                    if (label.isEmpty() || !path.startsWith(QStringLiteral("C:\\"), Qt::CaseInsensitive)
                        || !path.endsWith(QStringLiteral(".exe"), Qt::CaseInsensitive)
                        || path.split(u'\\').contains(QStringLiteral(".."))) {
                        continue;
                    }
                    labels.append(tr("%1 · %2").arg(label, path));
                    paths.append(path);
                }
                if (paths.isEmpty()) {
                    progress->setText(tr("Bottles did not return a launchable program. Open Bottles to manage the installation."));
                    return;
                }

                bool accepted = false;
                const auto selected = QInputDialog::getItem(this, tr("Choose installed application"),
                    tr("Choose the launcher to add to your desktop:"), labels, 0, false, &accepted);
                if (accepted) {
                    registerProgram(id, record, paths.at(labels.indexOf(selected)));
                }
            });
    }

    void registerProgram(const QString &id, const QJsonObject &record, const QString &path)
    {
        work(tr("Registering the selected program with Bottles…"), [id, path] {
            const QString alias = QStringLiteral("Fluffy Bridge ") + id;
            const auto environment = bottleName(id);
            auto result = Bottles::addProgram(environment, alias, path);
            if (!result.ok) {
                return result;
            }
            result = Bottles::programs(environment);
            const auto entries = QJsonDocument::fromJson(result.output.toUtf8()).array();
            for (const auto &value : entries) {
                const auto program = value.toObject();
                const QString key = program.value(QStringLiteral("id")).toString();
                if (program.value(QStringLiteral("name")).toString() == alias && validId(key)
                    && !program.value(QStringLiteral("auto_discovered")).toBool()) {
                    result.output = key;
                    return result;
                }
            }
            return CommandResult{false, {}, QObject::tr("Bottles did not return a saved program identifier.")};
        }, [this, id, record](const auto &result) {
            if (result.ok) {
                finish(id, record, result.output);
            } else {
                progress->setText(tr("Could not register the selected program. Check the log or open Bottles."));
            }
        });
    }

    void finish(const QString &id, QJsonObject record, const QString &programId)
    {
        record.insert(QStringLiteral("program"), programId);
        record.insert(QStringLiteral("state"), QStringLiteral("ready"));
        if (!saveJob(id, record) || !writeLauncher(id, record.value(QStringLiteral("name")).toString())) {
            progress->setText(tr("Could not save the desktop launcher. The application is available in Bottles."));
            return;
        }
        if (!programId.isEmpty()) {
            QFile::remove(ownedFile(id, record));
        }
        progress->setText(tr("Launcher added to the application menu."));
    }

    void work(const QString &message, std::function<CommandResult()> task,
              std::function<void(const CommandResult &)> complete)
    {
        busy = true;
        start->setEnabled(false);
        progress->setText(message);
        auto *watcher = new QFutureWatcher<CommandResult>(this);
        connect(watcher, &QFutureWatcher<CommandResult>::finished, this, [this, watcher, complete] {
            const auto result = watcher->result();
            watcher->deleteLater();
            log = (log + u'\n' + result.log).trimmed().right(32000);
            busy = false;
            start->setEnabled(source.type != FileType::Unknown);
            complete(result);
        });
        watcher->setFuture(QtConcurrent::run(std::move(task)));
    }

    QLabel *details;
    QLabel *progress;
    QLineEdit *name;
    QComboBox *mode;
    QPushButton *start;
    QPushButton *openManager;
    WindowsFile source;
    QString log;
    bool busy = false;
};
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("FluffyOS"));
    app.setApplicationName(QStringLiteral("Fluffy Bridge"));
    app.setDesktopFileName(QStringLiteral("org.fluffyos.Bridge"));
    QCommandLineParser parser;
    parser.addHelpOption();
    const QCommandLineOption launch(QStringLiteral("launch"), QStringLiteral("Open a saved application."), QStringLiteral("id"));
    parser.addOption(launch);
    parser.addPositionalArgument(QStringLiteral("file"), QStringLiteral("Standalone Windows application or installer."));
    parser.process(app);
    const auto arguments = parser.positionalArguments();
    if (arguments.size() > 1 || (parser.isSet(launch) && !arguments.isEmpty())) {
        parser.showHelp(2);
    }
    BridgeWindow window;
    if (parser.isSet(launch)) {
        window.relaunch(parser.value(launch));
    } else if (!arguments.isEmpty()) {
        window.select(arguments.first());
    }
    window.exec();
    return 0;
}
