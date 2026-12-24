#include "DocumentManager.hpp"
#include "Document.hpp"
#include "io/FormatRegistry.hpp"

DocumentManager& DocumentManager::instance() {
    static DocumentManager mgr;
    return mgr;
}

Document* DocumentManager::open(const QString& path) {
    auto* doc = FormatRegistry::createFor(path);
    if (!doc) return nullptr;
    if (!doc->load(path)) { delete doc; return nullptr; }
    m_docs.append(doc);
    emit documentOpened(doc);
    return doc;
}

void DocumentManager::close(Document* doc) {
    if (!m_docs.removeOne(doc)) return;
    emit documentClosed(doc);
    doc->deleteLater();
}