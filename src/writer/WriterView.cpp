#include "WriterView.hpp"
#include "WriterDocument.hpp"
#include <QTextEdit>
#include <QVBoxLayout>

WriterView::WriterView(WriterDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    m_edit = new QTextEdit(this);
    m_edit->setPlainText(doc->text());
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->addWidget(m_edit);
    connect(m_edit, &QTextEdit::textChanged,
            this, &WriterView::onTextChanged);
}

void WriterView::onTextChanged() {
    m_doc->setText(m_edit->toPlainText());
}