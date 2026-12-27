#pragma once
#include <QWidget>
class QTextEdit;
class QLineEdit;
class ModuleDocument;

class LoopView : public QWidget {
    Q_OBJECT
public:
    explicit LoopView(ModuleDocument* doc, QWidget* parent = nullptr);
private:
    ModuleDocument* m_doc;
    QTextEdit* m_content;
    QLineEdit* m_page;
};