#include "StartPage.hpp"
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

StartPage::StartPage(QWidget* parent) : QWidget(parent) {
    auto* lay = new QVBoxLayout(this);

    auto* row = new QHBoxLayout;
    auto* bW = new QPushButton("Writer", this);
    auto* bC = new QPushButton("Calc",   this);
    auto* bI = new QPushButton("Impress",this);
    row->addWidget(bW); row->addWidget(bC); row->addWidget(bI);
    lay->addLayout(row);

    m_recent = new QListWidget(this);
    lay->addWidget(m_recent, 1);

    connect(bW, &QPushButton::clicked, this, &StartPage::newWriterRequested);
    connect(bC, &QPushButton::clicked, this, &StartPage::newCalcRequested);
    connect(bI, &QPushButton::clicked, this, &StartPage::newImpressRequested);
    connect(m_recent, &QListWidget::itemDoubleClicked,
            this, [this](QListWidgetItem* it){ emit openRequested(it->text()); });
}