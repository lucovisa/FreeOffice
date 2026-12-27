#pragma once
#include <QWidget>
class QTextEdit;
class QListWidget;
class ModuleDocument;

class NoteView : public QWidget {
    Q_OBJECT
public:
    explicit NoteView(ModuleDocument* doc, QWidget* parent = nullptr);
private:
    ModuleDocument* m_doc;
    QListWidget* m_list;
    QTextEdit* m_editor;
};