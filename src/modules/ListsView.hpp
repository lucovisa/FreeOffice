#pragma once
#include <QWidget>
class QListWidget;
class QLineEdit;
class ModuleDocument;

class ListsView : public QWidget {
    Q_OBJECT
public:
    explicit ListsView(ModuleDocument* doc, QWidget* parent = nullptr);
private:
    ModuleDocument* m_doc;
    QListWidget* m_list;
    QLineEdit* m_input;
};