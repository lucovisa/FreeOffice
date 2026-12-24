#pragma once
#include <QWidget>
class QListWidget;

class StartPage : public QWidget {
    Q_OBJECT
public:
    explicit StartPage(QWidget* parent = nullptr);
signals:
    void openRequested(const QString& path);
    void newWriterRequested();
    void newCalcRequested();
    void newImpressRequested();
private:
    QListWidget* m_recent;
};