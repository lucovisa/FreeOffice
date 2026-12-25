#pragma once
#include <QWidget>
#include <QSyntaxHighlighter>
#include <QRegularExpression>
class QTextEdit;
class WriterDocument;

class CodeHighlighter : public QSyntaxHighlighter {
    Q_OBJECT
public:
    explicit CodeHighlighter(QTextDocument* doc);
protected:
    void highlightBlock(const QString& text) override;
private:
    struct Rule { QRegularExpression re; QTextCharFormat fmt; };
    QList<Rule> m_rules;
    QTextCharFormat m_commentFmt;
};

class WriterView : public QWidget {
    Q_OBJECT
public:
    explicit WriterView(WriterDocument* doc, QWidget* parent = nullptr);
private slots:
    void onTextChanged();
private:
    QTextEdit* m_edit;
    WriterDocument* m_doc;
    CodeHighlighter* m_highlighter;
};