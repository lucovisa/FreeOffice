#pragma once
#include <QWidget>
class QTabWidget;

class Ribbon : public QWidget {
    Q_OBJECT
public:
    explicit Ribbon(QWidget* parent = nullptr);

signals:
    void newClicked();
    void openClicked();
    void saveClicked();
    void boldClicked();
    void italicClicked();
    void underlineClicked();
    void alignLeftClicked();
    void alignCenterClicked();
    void alignRightClicked();
    void insertTableClicked();
    void insertImageClicked();
    void insertLinkClicked();
    void newSlideClicked();
    void spellCheckClicked();
    void themeAutoClicked();
    void themeLightClicked();
    void themeDarkClicked();
    void languageChanged(const QString& code);

private:
    QWidget* makeHomeTab();
    QWidget* makeInsertTab();
    QWidget* makeLayoutTab();
    QWidget* makeReviewTab();
    QWidget* makeViewTab();
};