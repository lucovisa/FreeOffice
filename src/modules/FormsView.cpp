#include "FormsView.hpp"
#include "ModuleDocument.hpp"
#include "ModuleHeader.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QJsonArray>

FormsView::FormsView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);
    lay->addWidget(makeModuleHeader("Forms", this, [this]{ close(); }));

    auto* content = new QWidget(this);
    auto* cl = new QVBoxLayout(content);
    cl->setContentsMargins(16, 8, 16, 16);
    cl->setSpacing(8);

    m_formLay = new QVBoxLayout;
    cl->addLayout(m_formLay);

    auto* addBtn = new QPushButton("Добавить поле", this);
    cl->addWidget(addBtn);
    cl->addStretch();
    lay->addWidget(content, 1);

    QJsonArray fields = m_doc->data().value("fields").toArray();
    for (const auto& v : fields) {
        auto* row = new QHBoxLayout;
        auto* lbl = new QLabel(QString("Поле %1:").arg(m_formLay->count() + 1), this);
        auto* edit = new QLineEdit(v.toString(), this);
        row->addWidget(lbl);
        row->addWidget(edit);
        m_formLay->addLayout(row);
    }

    connect(addBtn, &QPushButton::clicked, this, [this](){
        auto* row = new QHBoxLayout;
        auto* lbl = new QLabel(QString("Поле %1:").arg(m_formLay->count() + 1), this);
        auto* edit = new QLineEdit(this);
        row->addWidget(lbl);
        row->addWidget(edit);
        m_formLay->addLayout(row);
        m_doc->setModified(true);
    });
}