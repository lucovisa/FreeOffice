#pragma once
#include <QWidget>
class QTabWidget;
class QComboBox;
class QFontComboBox;

class Ribbon : public QWidget {
    Q_OBJECT
public:
    explicit Ribbon(QWidget* parent = nullptr);
    void setContext(const QString& docType);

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
    void fontChanged(const QString& family, int size);
    void pageFormatChanged(const QString& format);

private:
    QWidget* makeDocumentTab();
    QWidget* makeInsertTab();
    QWidget* makeLayoutTab();
    QWidget* makeReviewTab();
    QWidget* makeViewTab();

    QTabWidget* m_tabs = nullptr;
    QFontComboBox* m_fontCombo = nullptr;
    QComboBox* m_sizeCombo = nullptr;
    QComboBox* m_pageCombo = nullptr;
    int m_docTabIndex = 0;
};