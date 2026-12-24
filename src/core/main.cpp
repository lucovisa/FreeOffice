#include "Application.hpp"
#include "ui/MainWindow.hpp"
#include "io/FormatRegistry.hpp"
#include <QCommandLineParser>
#include <QDir>
#include <QCoreApplication>
#include <QFile>
#include <QFileInfo>
#include <QSettings>

static void enablePortableMode() {
    const QString appDir = QCoreApplication::applicationDirPath();
    const QString portable = appDir + "/.portable";

    if (!QFile::exists(portable) &&
        !qEnvironmentVariableIsSet("FREE_OFFICE_PORTABLE"))
        return;

    const QByteArray base = appDir.toUtf8();
    qputenv("XDG_CACHE_HOME",  base + "/cache");
    qputenv("XDG_CONFIG_HOME", base + "/config");
    qputenv("XDG_DATA_HOME",   base + "/data");
    qputenv("XDG_STATE_HOME",  base + "/state");
    qputenv("TMPDIR",          base + "/tmp");

    for (const char* sub : {"cache", "config", "data", "state", "tmp"})
        QDir(appDir).mkpath(sub);

    // автоочистка tmp при запуске если превышен лимит
    QSettings s(appDir + "/config/freeoffice.ini", QSettings::IniFormat);
    const bool autoClean = s.value("portable/tmpAutoClean", true).toBool();
    const qint64 limitMb = s.value("portable/tmpLimitMb", 10).toInt();

    if (autoClean) {
        QDir tmp(appDir + "/tmp");
        qint64 total = 0;
        for (const QFileInfo& fi : tmp.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot)) {
            if (fi.isFile()) total += fi.size();
        }
        if (total > limitMb * 1024 * 1024) {
            // чистим всё — просто и безопасно
            tmp.removeRecursively();
            QDir(appDir).mkpath("tmp");
        }
    }
}

int main(int argc, char** argv) {
    enablePortableMode();

    Application app(argc, argv);
    FormatRegistry::registerBuiltin();

    QCommandLineParser parser;
    parser.addPositionalArgument("files", "Files to open");
    parser.process(app);

    MainWindow win;
    win.show();

    for (const QString& f : parser.positionalArguments())
        win.openFile(f);

    return app.exec();
}