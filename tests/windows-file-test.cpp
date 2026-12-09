#include "windowsfile.h"

#include <QFile>
#include <QTemporaryDir>
#include <QtEndian>
#include <QtTest>

using namespace Bridge;

class WindowsFileTest : public QObject
{
    Q_OBJECT

private slots:
    void checksContentBeforeRecognisingAnExecutable()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        const auto path = directory.filePath(QStringLiteral("Résumé & notes.exe"));
        QFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        QCOMPARE(file.write("not a Windows binary"), 20);
        file.close();
        QCOMPARE(inspectWindowsFile(path).type, FileType::Unknown);

        QByteArray header(90, '\0');
        header[0] = 'M';
        header[1] = 'Z';
        qToLittleEndian<quint32>(64, header.data() + 60);
        header[64] = 'P';
        header[65] = 'E';
        qToLittleEndian<quint16>(2, header.data() + 64 + 22);
        qToLittleEndian<quint16>(0x20b, header.data() + 64 + 24);
        QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Truncate));
        QCOMPARE(file.write(header), header.size());
        file.close();
        const auto result = inspectWindowsFile(path);
        QCOMPARE(result.type, FileType::Executable);
        QCOMPARE(result.name, QStringLiteral("Résumé & notes.exe"));

        qToLittleEndian<quint16>(0x2002, header.data() + 64 + 22);
        QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Truncate));
        QCOMPARE(file.write(header), header.size());
        file.close();
        QCOMPARE(inspectWindowsFile(path).type, FileType::Unknown);
    }

    void rejectsRenamedTextAndDirectories()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        QFile msi(directory.filePath(QStringLiteral("fake.msi")));
        QVERIFY(msi.open(QIODevice::WriteOnly));
        QCOMPARE(msi.write("plain text"), 10);
        msi.close();
        QCOMPARE(inspectWindowsFile(msi.fileName()).type, FileType::Unknown);
        QCOMPARE(inspectWindowsFile(directory.path()).type, FileType::Unknown);
        QCOMPARE(inspectWindowsFile(directory.filePath(QStringLiteral("missing.exe"))).type, FileType::Unknown);
    }
};

QTEST_GUILESS_MAIN(WindowsFileTest)
#include "windows-file-test.moc"
