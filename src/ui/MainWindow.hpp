#pragma once
#include <QMainWindow>
#include <QTabWidget>
#include <QStackedWidget>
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
    void newCalendar();
    void newNote();
    void newServer();
    void newForms();
    void newPlanner();
    void newLoop();
    void newLists();
    void newMail();
    void newPasswordManager();
    void onOpen();
    void onSave();
    void onSaveAs();
    void onAbout();
    void onThemeChanged(const QString& name);
    void onFontChanged(const QString& family, int size);
    void onLanguageChanged(const QString& code);

private:
    QWidget* viewFor(Document* doc);
    void addTab(QWidget* view, Document* doc, const QString& title);
    Document* docFor(QWidget* view);
    void openModule(const QString& kind, const QString& title);
    bool confirmClose(Document* doc);
    void updateTabBarVisibility();

    QStackedWidget* m_root = nullptr;
    StartPage*      m_start = nullptr;
    QTabWidget*     m_tabs = nullptr;
    Ribbon*         m_ribbon = nullptr;
    QHash<QWidget*, Document*> m_viewToDoc;
};