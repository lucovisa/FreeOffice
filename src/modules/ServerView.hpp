#pragma once
#include <QWidget>
class QLineEdit;
class QTextEdit;
class ModuleDocument;

class ServerView : public QWidget {
    Q_OBJECT
public:
    explicit ServerView(ModuleDocument* doc, QWidget* parent = nullptr);
private:
    ModuleDocument* m_doc;
    QLineEdit* m_host;
    QLineEdit* m_port;
    QTextEdit* m_log;
};