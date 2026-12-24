#pragma once
#include "core/Document.hpp"
#include <QStringList>

class WriterDocument : public Document {
    Q_OBJECT
public:
    explicit WriterDocument(QObject* parent = nullptr) : Document(parent) {}

    QString type() const override { return "writer"; }
    bool load(const QString& path) override;
    bool save(const QString& path) override;

    QStringList paragraphs() const { return m_paragraphs; }
    void setParagraphs(const QStringList& p) { m_paragraphs = p; setModified(true); }

    QString text() const { return m_paragraphs.join('\n'); }
    void setText(const QString& t) {
        m_paragraphs = t.split('\n');
        setModified(true);
    }

private:
    QStringList m_paragraphs;
};