#include "Application.hpp"
#include "ui/MainWindow.hpp"
#include "io/FormatRegistry.hpp"
#include <QCommandLineParser>
#include <QDir>
#include <QCoreApplication>
#include <QFile>
#include <QFileInfo>
#include <QSettings>
#include <QPluginLoader>
#include <QJsonDocument>
#include <QJsonObject>

// получаем директорию бинарника без QApplication
static QString appDirFromArgv(const char* argv0) {
    QFileInfo fi(QFile::decodeName(argv0));
    QString abs = fi.canonicalFilePath();
    if (abs.isEmpty()) abs = fi.absoluteFilePath();
    return QFileInfo(abs).absolutePath();
}

static void enablePortableMode(const QString& appDir) {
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

    for (const char* sub : {"cache", "config", "data", "state", "tmp", "mods"})
        QDir(appDir).mkpath(sub);

    QSettings s(appDir + "/config/freeoffice.ini", QSettings::IniFormat);
    const bool autoClean = s.value("portable/tmpAutoClean", true).toBool();
    const qint64 limitMb = s.value("portable/tmpLimitMb", 10).toInt();

    if (autoClean) {
        QDir tmp(appDir + "/tmp");
        qint64 total = 0;
        for (const QFileInfo& fi : tmp.entryInfoList(QDir::Files))
            total += fi.size();
        if (total > limitMb * 1024 * 1024) {
            tmp.removeRecursively();
            QDir(appDir).mkpath("tmp");
        }
    }
}

// сканируем mods/ — каждый мод это папка с mod.json и точкой входа
static void loadMods(const QString& appDir) {
    QDir mods(appDir + "/mods");
    if (!mods.exists()) return;
    for (const QFileInfo& fi : mods.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot)) {
        QFile meta(fi.absoluteFilePath() + "/mod.json");
        if (!meta.open(QIODevice::ReadOnly)) continue;
        const auto json = QJsonDocument::fromJson(meta.readAll()).object();
        const QString name = json.value("name").toString(fi.fileName());
        const QString entry = json.value("entry").toString();
        qInfo() << "[mod]" << name << "entry:" << entry;
        // здесь позже будет загрузка so/скриптов
    }
}

int main(int argc, char** argv) {
    // appDir до QApplication — через argv[0]
    const QString appDir = appDirFromArgv(argv[0]);
    enablePortableMode(appDir);

    Application app(argc, argv);
    app.setApplicationDir(appDir);
    FormatRegistry::registerBuiltin();
    loadMods(appDir);

    QCommandLineParser parser;
    parser.addPositionalArgument("files", "Files to open");
    parser.process(app);

    MainWindow win;
    win.show();

    for (const QString& f : parser.positionalArguments())
        win.openFile(f);

    return app.exec();
}