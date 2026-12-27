#include "ListsView.hpp"
#include "ModuleDocument.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QTableWidget>
#include <QHeaderView>
#include <QJsonArray>

ListsView::ListsView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    // панель фильтров сверху
    auto* filterBar = new QHBoxLayout;
    filterBar->setContentsMargins(12, 8, 12, 8);
    m_input = new QLineEdit(this);
    m_input->setPlaceholderText("Фильтр...");
    auto* addBtn = new QPushButton("Добавить элемент", this);
    filterBar->addWidget(m_input);
    filterBar->addWidget(addBtn);
    filterBar->addStretch();
    lay->addLayout(filterBar);

    // таблица
    auto* table = new QTableWidget(0, 2, this);
    table->setHorizontalHeaderLabels({"Элемент", "Статус"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    lay->addWidget(table, 1);

    QJsonArray arr = m_doc->data().value("items").toArray();
    for (const auto& v : arr) {
        int r = table->rowCount();
        table->insertRow(r);
        table->setItem(r, 0, new QTableWidgetItem(v.toString()));
        table->setItem(r, 1, new QTableWidgetItem("Open"));
    }

    connect(addBtn, &QPushButton::clicked, this, [this, table](){
        const QString t = m_input->text().trimmed();
        if (t.isEmpty()) return;
        int r = table->rowCount();
        table->insertRow(r);
        table->setItem(r, 0, new QTableWidgetItem(t));
        table->setItem(r, 1, new QTableWidgetItem("Open"));
        m_input->clear();
        QJsonArray a;
        for (int i = 0; i < table->rowCount(); ++i)
            a.append(table->item(i, 0)->text());
        m_doc->data()["items"] = a;
        m_doc->setModified(true);
    });
}