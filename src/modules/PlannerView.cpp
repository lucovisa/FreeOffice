#include "PlannerView.hpp"
#include "ModuleDocument.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QListWidget>
#include <QFrame>
#include <QJsonArray>
#include <QJsonObject>

PlannerView::PlannerView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    // канбан доска: 3 колонки
    auto* board = new QHBoxLayout;
    board->setContentsMargins(12, 12, 12, 12);
    board->setSpacing(12);

    auto makeCol = [this](const QString& title) {
        auto* col = new QFrame(this);
        col->setFrameShape(QFrame::StyledPanel);
        auto* cl = new QVBoxLayout(col);
        auto* lbl = new QLabel(title, col);
        lbl->setStyleSheet("font-weight: bold; font-size: 12pt;");
        cl->addWidget(lbl);
        auto* list = new QListWidget(col);
        cl->addWidget(list, 1);
        auto* add = new QPushButton("+ Карточка", col);
        cl->addWidget(add);
        return QPair<QFrame*, QListWidget*>(col, list);
    };

    auto [colTodo, listTodo] = makeCol("To Do");
    auto [colProg, listProg] = makeCol("In Progress");
    auto [colDone, listDone] = makeCol("Done");
    board->addWidget(colTodo);
    board->addWidget(colProg);
    board->addWidget(colDone);

    lay->addLayout(board, 1);
}