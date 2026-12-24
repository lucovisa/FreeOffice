#pragma once
#include <QWidget>
class QToolBar;

class Ribbon : public QWidget {
    Q_OBJECT
public:
    explicit Ribbon(QWidget* parent = nullptr);
signals:
    void newClicked();
    void openClicked();
    void saveClicked();
private:
    QToolBar* m_bar;
};