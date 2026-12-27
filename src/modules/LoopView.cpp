#include "LoopView.hpp"
#include "ModuleDocument.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QListWidget>

LoopView::LoopView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QHBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    // список страниц слева
    auto* pages = new QListWidget(this);
    pages->setFixedWidth(220);
    pages->addItem("Page 1");
    lay->addWidget(pages);

    // редактор по центру
    auto* center = new QVBoxLayout;
    auto* top = new QHBoxLayout;
    m_page = new QLineEdit(this);
    m_page->setPlaceholderText("Название страницы");
    auto* addBtn = new QPushButton("Добавить страницу", this);
    top->addWidget(m_page);
    top->addWidget(addBtn);
    center->addLayout(top);

    m_content = new QTextEdit(this);
    m_content->setPlaceholderText("Текст страницы...");
    center->addWidget(m_content, 1);

    // панель компонентов справа
    auto* comps = new QListWidget(this);
    comps->setFixedWidth(180);
    comps->addItem("Текст");
    comps->addItem("Таблица");
    comps->addItem("Кнопка");
    comps->addItem("Ссылка");

    lay->addLayout(center, 1);
    lay->addWidget(comps);

    connect(addBtn, &QPushButton::clicked, this, [this, pages](){
        if (m_page->text().isEmpty()) return;
        pages->addItem(m_page->text());
        m_doc->setModified(true);
    });
    connect(m_content, &QTextEdit::textChanged, this, [this](){
        m_doc->data()["content"] = m_content->toPlainText();
        m_doc->setModified(true);
    });
}