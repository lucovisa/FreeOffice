#pragma once
#include <QMainWindow>
#include <QTabWidget>
#include <QHash>
class Document;
class StartPage;
class Ribbon;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    void openFile(const QString& path);

private slots:
    void newDocument();
    void newSpreadsheet();
    void newPresentation();
    void onOpen();
    void onSave();
    void onSaveAs();
    void onAbout();
    void onThemeAuto();
    void onThemeLight();
    void onThemeDark();
    void onFontChanged(const QString& family, int size);
    void onLanguageChanged(const QString& code);

private:
    QWidget* viewFor(Document* doc);
    void addTab(QWidget* view, Document* doc, const QString& title);
    Document* docFor(QWidget* view);

    QTabWidget* m_tabs = nullptr;
    StartPage*  m_start = nullptr;
    Ribbon*     m_ribbon = nullptr;
    QHash<QWidget*, Document*> m_viewToDoc;
};