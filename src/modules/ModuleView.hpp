#pragma once
#include <QWidget>
#include <QJsonObject>
class ModuleDocument;
class QListWidget;
class QTextEdit;
class QLineEdit;
class QPushButton;

class ModuleView : public QWidget {
    Q_OBJECT
public:
    explicit ModuleView(ModuleDocument* doc, QWidget* parent = nullptr);
private slots:
    void onDataChanged();
private:
    ModuleDocument* m_doc;
    QListWidget* m_items = nullptr;
    QTextEdit* m_content = nullptr;
    QLineEdit* m_input = nullptr;
    QPushButton* m_add = nullptr;
};