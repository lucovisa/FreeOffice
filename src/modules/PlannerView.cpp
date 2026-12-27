#include "PlannerView.hpp"
#include "ModuleDocument.hpp"
#include "ModuleHeader.hpp"
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonObject>

PlannerView::PlannerView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);
    lay->addWidget(makeModuleHeader("Planner", this, [this]{ close(); }));

    auto* content = new QWidget(this);
    auto* cl = new QVBoxLayout(content);
    cl->setContentsMargins(16, 8, 16, 16);
    cl->setSpacing(8);

    m_table = new QTableWidget(12, 7, this);
    m_table->setHorizontalHeaderLabels({"Пн","Вт","Ср","Чт","Пт","Сб","Вс"});
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    cl->addWidget(m_table, 1);
    lay->addWidget(content, 1);

    connect(m_table, &QTableWidget::cellChanged, this, [this](int row, int col){
        m_doc->data()[QString("%1_%2").arg(row).arg(col)] = m_table->item(row, col)->text();
        m_doc->setModified(true);
    });
}