#pragma once

#include <QString>
#include <QStringList>

namespace Bridge
{
struct CommandResult
{
    bool ok = false;
    QString output;
    QString log;
};

struct Document
{
    QString path;
    QString id;
};

class Bottles
{
public:
    static constexpr int adapterVersion = 1;

    static CommandResult capabilities();
    static CommandResult environments();
    static CommandResult create(const QString &environment);
    static CommandResult programs(const QString &environment);
    static CommandResult addProgram(const QString &environment, const QString &name, const QString &path);
    static CommandResult runFile(const QString &environment, const Document &document);
    static CommandResult runMultipart(const QString &environment, const QString &path, const QString &directory);
    static CommandResult runProgram(const QString &environment, const QString &programId);
    static CommandResult manager();
    static CommandResult uninstall(const QString &environment);
    static Document grant(const QString &file, QString *log);
    static CommandResult revoke(const QString &documentId);

private:
    static CommandResult cli(const QStringList &arguments, int timeout = 15000);
};
}
