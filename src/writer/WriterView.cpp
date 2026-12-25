#include "WriterView.hpp"
#include "WriterDocument.hpp"
#include <QTextEdit>
#include <QVBoxLayout>
#include <QFont>

// подсветка cpp-подобного кода
CodeHighlighter::CodeHighlighter(QTextDocument* doc)
    : QSyntaxHighlighter(doc) {
    QTextCharFormat kw;
    kw.setForeground(QColor("#569cd6"));
    kw.setFontWeight(QFont::Bold);
    const char* keywords[] = {"if","else","for","while","return","class","struct",
        "public","private","protected","void","int","float","double","bool","char",
        "true","false","nullptr","const","static","virtual","override","new","delete",
        "namespace","using","include","define","function","let","const","var"};
    for (const char* k : keywords)
        m_rules.append({QRegularExpression(QString("\\b%1\\b").arg(k)), kw});

    QTextCharFormat str;
    str.setForeground(QColor("#ce9178"));
    m_rules.append({QRegularExpression("\"[^\"\\\\]*(\\\\.[^\"\\\\]*)*\""), str});
    m_rules.append({QRegularExpression("'[^'\\\\]*(\\\\.[^'\\\\]*)*'"), str});

    QTextCharFormat num;
    num.setForeground(QColor("#b5cea8"));
    m_rules.append({QRegularExpression("\\b\\d+(\\.\\d+)?\\b"), num});

    QTextCharFormat type;
    type.setForeground(QColor("#4ec9b0"));
    m_rules.append({QRegularExpression("\\b[A-Z][A-Za-z0-9_]*\\b"), type});

    m_commentFmt.setForeground(QColor("#6a9955"));
    m_commentFmt.setFontItalic(true);
}

void CodeHighlighter::highlightBlock(const QString& text) {
    for (const Rule& r : m_rules) {
        auto it = r.re.globalMatch(text);
        while (it.hasNext()) {
            auto m = it.next();
            setFormat(m.capturedStart(), m.capturedLength(), r.fmt);
        }
    }
    // однострочный комментарий //
    auto it = QRegularExpression("//[^\n]*").globalMatch(text);
    while (it.hasNext()) {
        auto m = it.next();
        setFormat(m.capturedStart(), m.capturedLength(), m_commentFmt);
    }
    // многострочный комментарий /* */
    setCurrentBlockState(0);
    int start = 0;
    if (previousBlockState() != 1)
        start = text.indexOf("/*");
    while (start >= 0) {
        int end = text.indexOf("*/", start + 2);
        int len;
        if (end < 0) {
            setCurrentBlockState(1);
            len = text.length() - start;
        } else {
            len = end - start + 2;
        }
        setFormat(start, len, m_commentFmt);
        if (end < 0) break;
        start = text.indexOf("/*", end + 2);
    }
}

WriterView::WriterView(WriterDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    m_edit = new QTextEdit(this);
    m_edit->setPlainText(doc->text());
    m_edit->setTabStopDistance(40);
    m_highlighter = new CodeHighlighter(m_edit->document());

    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->addWidget(m_edit);
    connect(m_edit, &QTextEdit::textChanged,
            this, &WriterView::onTextChanged);
}

void WriterView::onTextChanged() {
    m_doc->setText(m_edit->toPlainText());
}
