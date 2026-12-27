#include "ListsView.hpp"
#include "ModuleDocument.hpp"
#include "ModuleHeader.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QListWidget>
#include <QJsonArray>

ListsView::ListsView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);
    lay->addWidget(makeModuleHeader("Lists", this, [this]{ close(); }));

    auto* content = new QWidget(this);
    auto* cl = new QVBoxLayout(content);
    cl->setContentsMargins(16, 8, 16, 16);
    cl->setSpacing(8);

    auto* top = new QHBoxLayout;
    m_input = new QLineEdit(this);
    m_input->setPlaceholderText("Новый элемент...");
    auto* addBtn = new QPushButton("Добавить", this);
    top->addWidget(m_input);
    top->addWidget(addBtn);
    cl->addLayout(top);

    m_list = new QListWidget(this);
    cl->addWidget(m_list, 1);
    lay->addWidget(content, 1);

    QJsonArray arr = m_doc->data().value("items").toArray();
    for (const auto& v : arr) m_list->addItem(v.toString());

    connect(addBtn, &QPushButton::clicked, this, [this](){
        const QString t = m_input->text().trimmed();
        if (t.isEmpty()) return;
        m_list->addItem(t);
        m_input->clear();
        QJsonArray a;
        for (int i = 0; i < m_list->count(); ++i) a.append(m_list->item(i)->text());
        m_doc->data()["items"] = a;
        m_doc->setModified(true);
    });
}