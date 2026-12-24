#include "Application.hpp"
#include "ui/MainWindow.hpp"
#include "io/FormatRegistry.hpp"
#include <QCommandLineParser>

int main(int argc, char** argv) {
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