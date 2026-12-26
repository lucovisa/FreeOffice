#include "ModuleView.hpp"
#include "ModuleDocument.hpp"
#include <QListWidget>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QJsonArray>

ModuleView::ModuleView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(12, 12, 12, 12);
    lay->setSpacing(8);

    auto* top = new QHBoxLayout;
    m_input = new QLineEdit(this);
    m_add = new QPushButton("Add", this);
    top->addWidget(m_input);
    top->addWidget(m_add);
    lay->addLayout(top);

    auto* split = new QHBoxLayout;
    m_items = new QListWidget(this);
    m_content = new QTextEdit(this);
    split->addWidget(m_items, 1);
    split->addWidget(m_content, 2);
    lay->addLayout(split, 1);

    QJsonArray items = m_doc->data().value("items").toArray();
    for (const auto& v : items)
        m_items->addItem(v.toString());
    m_content->setPlainText(m_doc->data().value("content").toString());

    connect(m_add, &QPushButton::clicked, this, [this](){
        const QString t = m_input->text().trimmed();
        if (t.isEmpty()) return;
        m_items->addItem(t);
        m_input->clear();
        onDataChanged();
    });
    connect(m_content, &QTextEdit::textChanged, this, &ModuleView::onDataChanged);
}

void ModuleView::onDataChanged() {
    QJsonArray items;
    for (int i = 0; i < m_items->count(); ++i)
        items.append(m_items->item(i)->text());
    m_doc->data()["items"] = items;
    m_doc->data()["content"] = m_content->toPlainText();
    m_doc->setModified(true);
}