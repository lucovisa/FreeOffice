#pragma once
#include <QWidget>
class QVBoxLayout;
class ModuleDocument;

class FormsView : public QWidget {
    Q_OBJECT
public:
    explicit FormsView(ModuleDocument* doc, QWidget* parent = nullptr);
private:
    ModuleDocument* m_doc;
    QVBoxLayout* m_formLay;
};