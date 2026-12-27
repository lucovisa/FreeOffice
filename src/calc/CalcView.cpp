#include "CalcView.hpp"
#include "CalcDocument.hpp"
#include <QTableView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QComboBox>

CalcModel::CalcModel(CalcDocument* doc, QObject* parent)
    : QAbstractTableModel(parent), m_doc(doc) {}

int CalcModel::rowCount(const QModelIndex&) const { return 1000; }
int CalcModel::columnCount(const QModelIndex&) const { return 100; }

QVariant CalcModel::data(const QModelIndex& idx, int role) const {
    if (role != Qt::DisplayRole && role != Qt::EditRole) return {};
    if (idx.row() < m_doc->cells.size() &&
        idx.column() < m_doc->cells[idx.row()].size())
        return m_doc->cells[idx.row()][idx.column()];
    return {};
}

bool CalcModel::setData(const QModelIndex& idx, const QVariant& v, int role) {
    if (role != Qt::EditRole) return false;
    while (m_doc->cells.size() <= idx.row())
        m_doc->cells.append(QVector<QString>{});
    auto& row = m_doc->cells[idx.row()];
    while (row.size() <= idx.column())
        row.append(QString{});
    row[idx.column()] = v.toString();
    emit dataChanged(idx, idx);
    m_doc->setModified(true);
    return true;
}

Qt::ItemFlags CalcModel::flags(const QModelIndex&) const {
    return Qt::ItemIsEditable | Qt::ItemIsSelectable | Qt::ItemIsEnabled;
}

CalcView::CalcView(CalcDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    // своя панель только для таблицы
    auto* bar = new QHBoxLayout;
    bar->setContentsMargins(8, 4, 8, 4);
    auto* pageCombo = new QComboBox(this);
    pageCombo->addItem("A4", "A4");
    pageCombo->addItem("A3", "A3");
    pageCombo->addItem("Letter", "Letter");
    bar->addWidget(pageCombo);
    auto* btnMerge = new QPushButton("Объединить ячейки", this);
    auto* btnUnmerge = new QPushButton("Разъединить", this);
    bar->addWidget(btnMerge);
    bar->addWidget(btnUnmerge);
    bar->addStretch();
    lay->addLayout(bar);

    m_model = new CalcModel(doc, this);
    m_view = new QTableView(this);
    m_view->setModel(m_model);
    lay->addWidget(m_view, 1);

    connect(btnMerge, &QPushButton::clicked, this, &CalcView::mergeSelected);
    connect(btnUnmerge, &QPushButton::clicked, this, &CalcView::unmergeSelected);
}

void CalcView::mergeSelected() {
    auto sel = m_view->selectionModel()->selectedIndexes();
    if (sel.isEmpty()) return;
    int minRow = sel.first().row(), maxRow = minRow;
    int minCol = sel.first().column(), maxCol = minCol;
    for (const auto& idx : sel) {
        minRow = qMin(minRow, idx.row());
        maxRow = qMax(maxRow, idx.row());
        minCol = qMin(minCol, idx.column());
        maxCol = qMax(maxCol, idx.column());
    }
    m_view->setSpan(minRow, minCol, maxRow - minRow + 1, maxCol - minCol + 1);
}

void CalcView::unmergeSelected() {
    m_view->clearSpans();
}