#pragma once
#include <QWidget>
class QTextEdit;
class WriterDocument;

class WriterView : public QWidget {
    Q_OBJECT
public:
    explicit WriterView(WriterDocument* doc, QWidget* parent = nullptr);

private slots:
    void onTextChanged();

private:
    QTextEdit* m_edit;
    WriterDocument* m_doc;
};