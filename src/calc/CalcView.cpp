#include "CalcView.hpp"
#include "CalcDocument.hpp"
#include <QTableView>
#include <QVBoxLayout>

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
    // явный тип — иначе append({}) неоднозначен в qt6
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
    m_model = new CalcModel(doc, this);
    auto* view = new QTableView(this);
    view->setModel(m_model);
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->addWidget(view);
}
