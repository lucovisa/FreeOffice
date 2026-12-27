#pragma once
#include <QWidget>
#include <QAbstractTableModel>
class QTableView;
class CalcDocument;

class CalcModel : public QAbstractTableModel {
    Q_OBJECT
public:
    explicit CalcModel(CalcDocument* doc, QObject* parent = nullptr);
    int rowCount(const QModelIndex& = {}) const override;
    int columnCount(const QModelIndex& = {}) const override;
    QVariant data(const QModelIndex& idx, int role) const override;
    bool setData(const QModelIndex& idx, const QVariant& v, int role) override;
    Qt::ItemFlags flags(const QModelIndex&) const override;
private:
    CalcDocument* m_doc;
};

class CalcView : public QWidget {
    Q_OBJECT
public:
    explicit CalcView(CalcDocument* doc, QWidget* parent = nullptr);
private slots:
    void mergeSelected();
    void unmergeSelected();
private:
    CalcDocument* m_doc;
    CalcModel* m_model;
    QTableView* m_view;
};