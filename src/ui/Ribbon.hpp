#pragma once
#include <QWidget>
class QTabWidget;
class QComboBox;
class QFontComboBox;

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
    void fontChanged(const QString& family, int size);
    void languageChanged(const QString& code);

private:
    QWidget* makeHomeTab();
    QWidget* makeInsertTab();
    QWidget* makeLayoutTab();
    QWidget* makeReviewTab();
    QWidget* makeViewTab();
    QTabWidget* m_tabs = nullptr;
};