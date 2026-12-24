#include "Application.hpp"
#include "ui/MainWindow.hpp"

Application::Application(int& argc, char** argv) : QApplication(argc, argv) {
    setApplicationName("FreeOffice");
    setOrganizationName("FreeOffice");
    setApplicationVersion("0.1.0");
    setDesktopFileName("freeoffice");
}

Application& Application::instance() {
    return *static_cast<Application*>(QCoreApplication::instance());
}