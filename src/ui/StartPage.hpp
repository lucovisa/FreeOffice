#pragma once
#include <QWidget>
#include <QListWidget>
#include <QStackedWidget>
class QComboBox;

class StartPage : public QWidget {
    Q_OBJECT
public:
    explicit StartPage(QWidget* parent = nullptr);

signals:
    void openRequested(const QString& path);
    void newDocumentRequested();
    void newSpreadsheetRequested();
    void newPresentationRequested();
    void newCalendarRequested();
    void newNoteRequested();
    void newServerRequested();
    void newFormsRequested();
    void newPlannerRequested();
    void newLoopRequested();
    void newListsRequested();
    void newMailRequested();
    void newPasswordManagerRequested();
    void themeChanged(const QString& name);
    void languageChanged(const QString& code);

private slots:
    void onOpenFileClicked();

private:
    QListWidget* m_recent = nullptr;
    QStackedWidget* m_contentStack = nullptr;
    QComboBox* m_langCombo = nullptr;
    QComboBox* m_themeCombo = nullptr;
};