#pragma once
#include <QWidget>
#include <QListWidget>
#include <QStackedWidget>
#include <QComboBox>

class StartPage : public QWidget {
    Q_OBJECT
public:
    explicit StartPage(QWidget* parent = nullptr);

signals:
    void openRequested(const QString& path);
    void newDocumentRequested();
    void newSpreadsheetRequested();
    void newPresentationRequested();
    void themeAutoRequested();
    void themeLightRequested();
    void themeDarkRequested();
    void languageChanged(const QString& code);
    void aboutRequested();

private slots:
    void onOpenFileClicked();

private:
    QListWidget* m_recent = nullptr;
    QStackedWidget* m_contentStack = nullptr;
    QListWidget* m_fullRecent = nullptr;
    QComboBox* m_langCombo = nullptr;
    QComboBox* m_themeCombo = nullptr;
};