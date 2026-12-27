#include "FormsView.hpp"
#include "ModuleDocument.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QJsonArray>

FormsView::FormsView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QHBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    // палитра компонентов слева
    auto* palette = new QListWidget(this);
    palette->setFixedWidth(200);
    palette->addItem("Text field");
    palette->addItem("Multiple choice");
    palette->addItem("Checkbox");
    palette->addItem("Dropdown");
    palette->addItem("Rating");
    lay->addWidget(palette);

    // конструктор по центру
    auto* center = new QVBoxLayout;
    auto* title = new QLabel("Form", this);
    title->setStyleSheet("font-size: 16pt; font-weight: bold; padding: 8px;");
    center->addWidget(title);

    m_formLay = new QVBoxLayout;
    center->addLayout(m_formLay);

    auto* addBtn = new QPushButton("Добавить поле", this);
    center->addWidget(addBtn);
    center->addStretch();
    lay->addLayout(center, 1);

    // предпросмотр справа
    auto* preview = new QTextEdit(this);
    preview->setReadOnly(true);
    preview->setFixedWidth(260);
    preview->setPlainText("Form preview");
    lay->addWidget(preview);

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