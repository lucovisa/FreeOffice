#pragma once
#include "core/Document.hpp"
#include <QStringList>

class ImpressDocument : public Document {
    Q_OBJECT
public:
    explicit ImpressDocument(QObject* parent = nullptr) : Document(parent) {}
    QString type() const override { return "impress"; }
    bool load(const QString& path) override;
    bool save(const QString& path) override;
    QStringList slides;
};