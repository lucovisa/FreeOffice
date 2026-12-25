#pragma once
#include <QApplication>
#include <QString>

class Application : public QApplication {
    Q_OBJECT
public:
    Application(int& argc, char** argv);
    static Application& instance();

    void setApplicationDir(const QString& dir) { m_appDir = dir; }
    QString applicationDir() const { return m_appDir; }

private:
    QString m_appDir;
};