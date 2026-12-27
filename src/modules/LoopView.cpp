#include "LoopView.hpp"
#include "ModuleDocument.hpp"
#include "ModuleHeader.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>

LoopView::LoopView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);
    lay->addWidget(makeModuleHeader("Loop", this, [this]{ close(); }));

    auto* content = new QWidget(this);
    auto* cl = new QVBoxLayout(content);
    cl->setContentsMargins(16, 8, 16, 16);
    cl->setSpacing(8);

    auto* top = new QHBoxLayout;
    m_page = new QLineEdit(this);
    m_page->setPlaceholderText("Название страницы");
    auto* addBtn = new QPushButton("Добавить страницу", this);
    top->addWidget(m_page);
    top->addWidget(addBtn);
    cl->addLayout(top);

    m_content = new QTextEdit(this);
    m_content->setPlaceholderText("Текст страницы...");
    cl->addWidget(m_content, 1);
    lay->addWidget(content, 1);

    connect(addBtn, &QPushButton::clicked, this, [this](){
        if (m_page->text().isEmpty()) return;
        m_doc->data()["title"] = m_page->text();
        m_doc->setModified(true);
    });
    connect(m_content, &QTextEdit::textChanged, this, [this](){
        m_doc->data()["content"] = m_content->toPlainText();
        m_doc->setModified(true);
    });
}