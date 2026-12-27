#pragma once
#include <QWidget>
class QTableWidget;
class ModuleDocument;

class PlannerView : public QWidget {
    Q_OBJECT
public:
    explicit PlannerView(ModuleDocument* doc, QWidget* parent = nullptr);
private:
    ModuleDocument* m_doc;
    QTableWidget* m_table;
};