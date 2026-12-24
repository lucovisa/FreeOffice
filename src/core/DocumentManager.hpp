#pragma once
#include <QObject>
#include <QList>
#include <memory>
class Document;

class DocumentManager : public QObject {
    Q_OBJECT
public:
    static DocumentManager& instance();

    Document* open(const QString& path);
    void close(Document* doc);
    QList<Document*> documents() const { return m_docs; }

signals:
    void documentOpened(Document*);
    void documentClosed(Document*);

private:
    DocumentManager() = default;
    QList<Document*> m_docs;
};