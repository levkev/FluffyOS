#include "bottles.h"
#include "games.h"
#include "jobs.h"
#include "payload.h"
#include "translations.h"
#include "windowsfile.h"

#include <QApplication>
#include <QCloseEvent>
#include <QComboBox>
#include <QCommandLineParser>
#include <QDesktopServices>
#include <QDialog>
#include <QDir>
#include <QFile>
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
#include <QScrollArea>
#include <QUrl>
#include <QLockFile>
#include <QVBoxLayout>
#include <QtConcurrentRun>

#include <functional>
#include <memory>

using namespace Bridge;

namespace
{
CommandResult runOwnedFile(const QString &id, const QJsonObject &record)
{
    const auto path = ownedFile(id, record);
    if (!record.value(QStringLiteral("payload")).toArray().isEmpty()) {
        const auto directory = verifiedPayloadDirectory(id, record);
        if (path.isEmpty() || directory.isEmpty()) {
            return {false, {}, QObject::tr("The saved installer files no longer match the approved set.")};
        }
        return Bottles::runMultipart(bottleName(id), path, directory);
    }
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

class BridgeWindow : public QDialog
{
    Q_OBJECT

public:
    BridgeWindow()
    {
        setWindowTitle(tr("Fluffy Bridge"));
        resize(570, 425);
        auto *frame = new QVBoxLayout(this);
        frame->setContentsMargins(0, 0, 0, 0);
        auto *scroll = new QScrollArea(this);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setWidgetResizable(true);
        frame->addWidget(scroll);
        auto *content = new QWidget;
        auto *layout = new QVBoxLayout(content);
        scroll->setWidget(content);

        details = new QLabel(content);
        details->setWordWrap(true);
        details->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
        details->setTextFormat(Qt::PlainText);
        details->setTextInteractionFlags(Qt::TextSelectableByMouse);
        layout->addWidget(details);

        name = new QLineEdit(content);
        name->setPlaceholderText(tr("Application name"));
        name->setAccessibleName(tr("Application name"));
        name->setMaxLength(100);
        layout->addWidget(name);

        mode = new QComboBox(content);
        mode->setAccessibleName(tr("Application type"));
        mode->addItem(tr("Portable application"));
        mode->addItem(tr("Installer"));
        layout->addWidget(mode);

        auto *choose = new QPushButton(tr("Choose Windows file…"), content);
        layout->addWidget(choose);
        pickCompanions = new QPushButton(content);
        clearCompanions = new QPushButton(tr("Clear companion files"), content);
        layout->addWidget(pickCompanions);
        layout->addWidget(clearCompanions);
        connect(pickCompanions, &QPushButton::clicked, this, [this] { chooseCompanions(); });
        connect(clearCompanions, &QPushButton::clicked, this, [this] {
            companions.clear();
            allowCompanions();
        });
        start = new QPushButton(tr("Create environment and run"), content);
        layout->addWidget(start);
        gameLauncher = new QPushButton(tr("Choose game launcher…"), content);
        layout->addWidget(gameLauncher);
        connect(gameLauncher, &QPushButton::clicked, this, [this] { routeGame(); });
        openManager = new QPushButton(tr("Open Bottles"), content);
        layout->addWidget(openManager);
        savedApps = new QPushButton(tr("Manage Windows applications…"), content);
        layout->addWidget(savedApps);
        connect(savedApps, &QPushButton::clicked, this, [this] { manageApplications(); });
        auto *statusLog = new QPushButton(tr("Show log"), content);
        layout->addWidget(statusLog);

        progress = new QLabel(content);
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
        connect(start, &QPushButton::clicked, this, [this] {
            if (detectedOwner == GameOwner::Unknown) {
                begin();
            } else {
                routeGame();
            }
        });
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
            entry->setAccessibleName(tr("Fluffy Bridge log"));
            logLayout->addWidget(entry);
            logWindow.exec();
        });
        select({});
    }

    void select(const QString &path)
    {
        source = inspectWindowsFile(path);
        detectedOwner = source.type == FileType::Unknown ? GameOwner::Unknown : gameOwnerFor(source.path);
        companions.clear();
        allowCompanions();
        const bool launcherOwned = detectedOwner != GameOwner::Unknown;
        start->setEnabled(source.type != FileType::Unknown);
        start->setText(launcherOwned ? tr("Open owning game launcher…") : tr("Create environment and run"));
        gameLauncher->setVisible(!launcherOwned && source.type != FileType::Unknown);
        name->setVisible(!launcherOwned);
        mode->setVisible(!launcherOwned);
        pickCompanions->setVisible(!launcherOwned);
        clearCompanions->setVisible(!launcherOwned);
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
        if (loadJob(id).isEmpty() || !lock(id)) {
            progress->setText(tr("The application record is unavailable or already open."));
            return;
        }
        const auto record = loadJob(id);
        const QString programId = record.value(QStringLiteral("program")).toString();
        const QString path = ownedFile(id, record);
        if (record.value(QStringLiteral("state")).toString() != QStringLiteral("ready")) {
            progress->setText(tr("This launcher record is missing or incomplete. Open Bottles to inspect the environment."));
            return;
        }
        details->setText(record.value(QStringLiteral("name")).toString());
        work(tr("Starting the application in its existing Bottles environment…"),
            [id, record, path, programId] {
                if (!programId.isEmpty()) {
                    return Bottles::runProgram(bottleName(id), programId);
                }
                if (inspectWindowsFile(path).type != FileType::Executable) {
                    return CommandResult{false, {}, QObject::tr("The saved portable application could not be read.")};
                }
                return runOwnedFile(id, record);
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
    bool lock(const QString &id)
    {
        if (lockedId == id && jobLock) {
            return true;
        }
        if (!validId(id) || !QDir().mkpath(jobDirectory(id))) {
            progress->setText(tr("The application record is unavailable."));
            return false;
        }
        auto candidate = std::make_unique<QLockFile>(jobDirectory(id) + QStringLiteral("/operation.lock"));
        candidate->setStaleLockTime(0);
        if (!candidate->tryLock()) {
            progress->setText(tr("This application is already open in another Fluffy Bridge window."));
            return false;
        }
        jobLock = std::move(candidate);
        lockedId = id;
        return true;
    }

    void manageApplications()
    {
        QStringList labels;
        QStringList ids;
        for (const auto &id : jobIds()) {
            const auto record = loadJob(id);
            if (record.isEmpty()) {
                continue;
            }
            const auto appName = record.value(QStringLiteral("name")).toString();
            const bool ready = record.value(QStringLiteral("state")).toString() == QStringLiteral("ready");
            labels.append(tr("%1 (%2) · %3").arg(appName, ready ? tr("Saved") : tr("Incomplete"), id.left(8)));
            ids.append(id);
        }
        if (ids.isEmpty()) {
            progress->setText(tr("There are no saved or interrupted Windows applications."));
            return;
        }
        bool accepted = false;
        const auto label = QInputDialog::getItem(this, tr("Windows applications"),
            tr("Choose an application:"), labels, 0, false, &accepted);
        if (accepted) {
            manageJob(ids.at(labels.indexOf(label)));
        }
    }

    void manageJob(const QString &id)
    {
        if (!lock(id)) {
            return;
        }
        const auto record = loadJob(id);
        const bool ready = record.value(QStringLiteral("state")).toString() == QStringLiteral("ready");
        const bool installed = validId(record.value(QStringLiteral("program")).toString());
        const QString open = tr("Open application");
        const QString recover = tr("Resume interrupted setup");
        const QString repair = tr("Restore application menu entry");
        const QString remove = tr("Remove application menu entry");
        const QString files = tr("Open application files");
        const QString uninstall = tr("Open Windows uninstaller");
        QStringList actions{ready ? open : recover, files};
        if (ready) {
            actions << repair << remove;
        }
        if (installed) {
            actions << uninstall;
        }
        bool accepted = false;
        const auto choice = QInputDialog::getItem(this, tr("Manage Windows application"),
            tr("Choose an action:"), actions, 0, false, &accepted);
        if (!accepted) {
            jobLock.reset();
            return;
        }
        if (choice == open) {
            relaunch(id);
        } else if (choice == recover) {
            recoverJob(id, record);
        } else if (choice == files) {
            openFiles(id, installed);
        } else if (choice == repair) {
            progress->setText(writeLauncher(id, record.value(QStringLiteral("name")).toString())
                ? tr("Application menu entry restored.") : tr("The application menu entry could not be restored."));
        } else if (choice == remove) {
            const auto path = launcherPath(id);
            progress->setText(!QFileInfo::exists(path) || QFile::remove(path)
                ? tr("Application menu entry removed. The Windows environment and files remain available.")
                : tr("The application menu entry could not be removed."));
        } else if (choice == uninstall) {
            work(tr("Opening the Windows uninstaller. Choose the program in the Windows window."),
                [id] { return Bottles::uninstall(bottleName(id)); }, [this](const auto &result) {
                    progress->setText(result.ok ? tr("Windows uninstaller opened. Remove the menu entry separately if needed.")
                        : tr("Could not open the Windows uninstaller. Open Bottles and use its uninstall tool."));
                });
        }
        if (!busy) {
            jobLock.reset();
        }
    }

    void openFiles(const QString &id, bool installed)
    {
        if (!installed) {
            QDesktopServices::openUrl(QUrl::fromLocalFile(jobDirectory(id)));
            return;
        }
        work(tr("Locating application files through Bottles…"), [id] {
            const auto programId = loadJob(id).value(QStringLiteral("program")).toString();
            const auto result = Bottles::programs(bottleName(id));
            const auto programs = QJsonDocument::fromJson(result.output.toUtf8()).array();
            for (const auto &value : programs) {
                const auto program = value.toObject();
                if (program.value(QStringLiteral("id")).toString() == programId) {
                    QFileInfo folder(program.value(QStringLiteral("folder")).toString());
                    if (folder.isDir() && folder.isAbsolute()) {
                        return CommandResult{true, folder.canonicalFilePath(), {}};
                    }
                }
            }
            return CommandResult{false, {}, result.log};
        }, [this](const auto &result) {
            if (!result.ok || !QDesktopServices::openUrl(QUrl::fromLocalFile(result.output))) {
                progress->setText(tr("Could not open the installed program folder. Use Bottles to browse the environment."));
            }
        });
    }

    void recoverJob(const QString &id, const QJsonObject &record)
    {
        const auto phase = record.value(QStringLiteral("state")).toString();
        bool installer = record.value(QStringLiteral("installer")).toBool(
            record.value(QStringLiteral("suffix")).toString() == QStringLiteral("msi"));
        if (!installer && !record.contains(QStringLiteral("installer"))) {
            const QString portable = tr("Portable application");
            const QString installed = tr("Installer");
            bool accepted = false;
            const auto originalMode = QInputDialog::getItem(this, tr("Resume Windows application"),
                tr("What was the saved .exe used for?"), {portable, installed}, 0, false, &accepted);
            if (!accepted) {
                return;
            }
            installer = originalMode == installed;
        }
        if (phase == QStringLiteral("running") && !installer
            && QMessageBox::question(this, tr("Resume portable application"),
                tr("Close any earlier window from this program before running the saved copy again."),
                QMessageBox::Yes | QMessageBox::Cancel, QMessageBox::Cancel) != QMessageBox::Yes) {
            return;
        }
        if (phase == QStringLiteral("running") && installer) {
            const QString scan = tr("Find installed applications");
            const QString retry = tr("Run installer again");
            bool accepted = false;
            const auto choice = QInputDialog::getItem(this, tr("Resume installer"),
                tr("Close any earlier installer window before continuing."),
                {scan, retry}, 0, false, &accepted);
            if (!accepted) {
                return;
            }
            if (choice == scan) {
                findPrograms(id, record);
                return;
            }
        }
        const auto sourcePath = ownedFile(id, record);
        if (inspectWindowsFile(sourcePath).type == FileType::Unknown) {
            progress->setText(tr("The saved source is missing or invalid. Select the original file to begin again."));
            return;
        }
        work(tr("Checking the saved environment. Bottles may need to finish setup…"), [id, phase] {
            const auto available = Bottles::environments();
            if (!available.ok) {
                return available;
            }
            if (QJsonDocument::fromJson(available.output.toUtf8()).object().contains(bottleName(id))) {
                return available;
            }
            if (phase != QStringLiteral("creating")) {
                return CommandResult{false, {}, QObject::tr("The existing environment is missing. Check Bottles.")};
            }
            return Bottles::create(bottleName(id));
        }, [this, id, record, installer](const auto &result) {
            if (result.ok) {
                launchNew(id, record, installer);
            } else {
                progress->setText(tr("The saved environment could not be recovered. Check the log or open Bottles."));
            }
        });
    }

    void routeGame()
    {
        const QStringList owners{tr("Steam"), tr("Heroic"), tr("Lutris")};
        auto owner = detectedOwner;
        if (owner == GameOwner::Unknown) {
            bool accepted = false;
            const auto selection = QInputDialog::getItem(this, tr("Game launcher"),
                tr("Which launcher owns the game you want to modify?"), owners, 0, false, &accepted);
            if (!accepted) {
                return;
            }
            owner = static_cast<GameOwner>(owners.indexOf(selection) + 1);
        }

        const bool steamMod = owner == GameOwner::Steam && source.type == FileType::Executable
            && hasSteamModLauncher();
        QString directions;
        switch (owner) {
        case GameOwner::Steam:
            directions = steamMod
                ? tr("Protontricks will ask which existing Steam game should run this program.")
                : tr("Use the game’s supported mod workflow. Protontricks can open a Windows executable in an existing Proton game environment when installed.");
            break;
        case GameOwner::Heroic:
            directions = tr("Open the game’s settings, then use Wine → Run EXE in Prefix when the game supports it.");
            break;
        case GameOwner::Lutris:
            directions = tr("Select the game and use its Wine menu to run the executable in that game’s prefix, when available.");
            break;
        case GameOwner::Unknown:
            return;
        }
        const auto appName = owners.at(static_cast<int>(owner) - 1);
        QMessageBox confirm(QMessageBox::Question, tr("Open game launcher"),
            tr("This operation is for an existing game and may change its files.\n\n%1").arg(directions),
            QMessageBox::Open | QMessageBox::Cancel, this);
        confirm.setDefaultButton(QMessageBox::Cancel);
        if (confirm.exec() != QMessageBox::Open) {
            return;
        }
        const QString executable = steamMod ? source.path : QString();
        work(tr("Opening %1…").arg(steamMod ? tr("Protontricks") : appName),
            [owner, executable] { return openGameManager(owner, executable); },
            [this, appName, directions, steamMod](const auto &result) {
                if (steamMod) {
                    progress->setText(result.ok ? tr("Protontricks finished.")
                        : tr("Protontricks could not start the program. Check the log and verify the game is set up in Steam."));
                } else {
                    progress->setText(result.ok ? directions
                        : tr("Could not open the game launcher for %1. Check its installation in Discover.").arg(appName));
                }
            });
    }

    void chooseCompanions()
    {
        const auto files = QFileDialog::getOpenFileNames(this, tr("Choose companion files"),
            QFileInfo(source.path).absolutePath());
        if (files.isEmpty()) {
            return;
        }
        const auto names = payloadNames(source.path, files);
        if (names.isEmpty()) {
            progress->setText(tr("Choose readable files alongside the Windows program. Each filename must be unique."));
            return;
        }
        companions = files;
        allowCompanions();
    }

    void allowCompanions()
    {
        const bool available = !busy && source.type != FileType::Unknown && detectedOwner == GameOwner::Unknown;
        pickCompanions->setEnabled(available);
        clearCompanions->setEnabled(available && !companions.isEmpty());
        pickCompanions->setText(companions.isEmpty() ? tr("Choose companion files…")
            : tr("Change %n companion file(s)…", nullptr, companions.size()));
    }

    void begin()
    {
        const auto appName = name->text().trimmed();
        if (appName.isEmpty()) {
            progress->setText(tr("Enter a name for the application."));
            return;
        }
        const bool install = mode->currentIndex() == 1;
        const auto parts = companions;
        const auto files = payloadNames(source.path, parts);
        if (files.isEmpty()) {
            progress->setText(tr("The selected files changed. Choose the Windows file and its companions again."));
            return;
        }
        const auto scope = parts.isEmpty()
            ? tr("Bottles will have temporary read access to a copy of this one file.")
            : tr("Bottles will have temporary read access to the %n files you selected.", nullptr, files.size());
        const auto retention = install ? QString()
            : tr("\n\nThe launcher will use the saved copy. You can move or delete the original files.");
        QMessageBox confirm(QMessageBox::Question, tr("Run standalone Windows application"),
            tr("Create a Windows environment for %1?\n\n%2\nBottles may need to download a runner and other components.")
                .arg(appName, scope) + retention,
            QMessageBox::Yes | QMessageBox::Cancel, this);
        confirm.setTextFormat(Qt::PlainText);
        confirm.setDefaultButton(QMessageBox::Cancel);
        if (!parts.isEmpty()) {
            confirm.setDetailedText(files.join(u'\n'));
        }
        if (confirm.exec() != QMessageBox::Yes) {
            return;
        }
        const auto id = stableId();
        if (!lock(id)) {
            return;
        }
        const auto selected = source;
        QJsonObject record{
            {QStringLiteral("version"), Bottles::adapterVersion},
            {QStringLiteral("name"), appName},
            {QStringLiteral("suffix"), selected.type == FileType::Installer ? QStringLiteral("msi") : QStringLiteral("exe")},
            {QStringLiteral("installer"), install},
            {QStringLiteral("state"), QStringLiteral("creating")}
        };
        if (!parts.isEmpty()) {
            record.insert(QStringLiteral("payload"), QJsonArray::fromStringList(files));
        }
        work(tr("Checking Bottles and preparing the Windows environment. First-time downloads may take a few minutes…"),
            [id, selected, record, parts] {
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
                if (!saveJob(id, record) || !stagePayload(id, record, selected.path, parts)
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
            [id, record] { return runOwnedFile(id, record); },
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
            const auto readRegisteredId = [&environment, &alias, &path] {
                const auto result = Bottles::programs(environment);
                const auto entries = QJsonDocument::fromJson(result.output.toUtf8()).array();
                for (const auto &value : entries) {
                    const auto program = value.toObject();
                    const QString key = program.value(QStringLiteral("id")).toString();
                    if (program.value(QStringLiteral("name")).toString() == alias && validId(key)
                        && program.value(QStringLiteral("path")).toString().compare(path, Qt::CaseInsensitive) == 0
                        && !program.value(QStringLiteral("auto_discovered")).toBool()) {
                        return key;
                    }
                }
                return QString();
            };
            if (const auto key = readRegisteredId(); !key.isEmpty()) {
                return CommandResult{true, key, {}};
            }
            auto result = Bottles::addProgram(environment, alias, path);
            if (!result.ok) {
                return result;
            }
            result.output = readRegisteredId();
            if (result.output.isEmpty()) {
                return CommandResult{false, {}, QObject::tr("Bottles did not return a saved program identifier.")};
            }
            return result;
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
            discardInstallerPayload(id, record);
        }
        progress->setText(tr("Launcher added to the application menu."));
    }

    void work(const QString &message, std::function<CommandResult()> task,
              std::function<void(const CommandResult &)> complete)
    {
        busy = true;
        allowCompanions();
        savedApps->setEnabled(false);
        gameLauncher->setEnabled(false);
        start->setEnabled(false);
        progress->setText(message);
        auto *watcher = new QFutureWatcher<CommandResult>(this);
        connect(watcher, &QFutureWatcher<CommandResult>::finished, this, [this, watcher, complete] {
            const auto result = watcher->result();
            watcher->deleteLater();
            log = (log + u'\n' + result.log).trimmed().right(32000);
            busy = false;
            allowCompanions();
            savedApps->setEnabled(true);
            gameLauncher->setEnabled(true);
            start->setEnabled(source.type != FileType::Unknown);
            complete(result);
            if (!busy) {
                jobLock.reset();
            }
        });
        watcher->setFuture(QtConcurrent::run(std::move(task)));
    }

    QLabel *details;
    QLabel *progress;
    QLineEdit *name;
    QComboBox *mode;
    QPushButton *start;
    QPushButton *pickCompanions;
    QPushButton *clearCompanions;
    QPushButton *openManager;
    QPushButton *gameLauncher;
    QPushButton *savedApps;
    QString lockedId;
    std::unique_ptr<QLockFile> jobLock;
    WindowsFile source;
    GameOwner detectedOwner = GameOwner::Unknown;
    QStringList companions;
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
    installFluffyTranslations(app);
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

#include "main.moc"
