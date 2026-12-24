#pragma once
#include "core/Document.hpp"
#include <QVector>
#include <QString>

class CalcDocument : public Document {
    Q_OBJECT
public:
    explicit CalcDocument(QObject* parent = nullptr) : Document(parent) {}

    QString type() const override { return "calc"; }
    bool load(const QString& path) override;
    bool save(const QString& path) override;

    QVector<QVector<QString>> cells;
};