#pragma once
#include "core/Document.hpp"
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>

// базовый документ для модулей Calendar Note Server Forms Planner Loop Lists
class ModuleDocument : public Document {
    Q_OBJECT
public:
    explicit ModuleDocument(const QString& kind, QObject* parent = nullptr)
        : Document(parent), m_kind(kind) {}

    QString type() const override { return m_kind; }

    bool load(const QString& path) override {
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) return false;
        m_data = QJsonDocument::fromJson(f.readAll()).object();
        m_path = path;
        setModified(false);
        return true;
    }

    bool save(const QString& path) override {
        QFile f(path);
        if (!f.open(QIODevice::WriteOnly)) return false;
        f.write(QJsonDocument(m_data).toJson());
        m_path = path;
        setModified(false);
        return true;
    }

    QJsonObject& data() { return m_data; }

private:
    QString m_kind;
    QJsonObject m_data;
};