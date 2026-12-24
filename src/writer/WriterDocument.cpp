#include "WriterDocument.hpp"
#include "io/FormatRegistry.hpp"
#include "io/FileFormat.hpp"

bool WriterDocument::load(const QString& path) {
    auto* f = FormatRegistry::findFor(path);
    if (!f) return false;
    if (!f->read(this, path)) return false;
    m_path = path;
    setModified(false);
    return true;
}

bool WriterDocument::save(const QString& path) {
    auto* f = FormatRegistry::findFor(path);
    if (!f || !f->write(this, path)) return false;
    m_path = path;
    setModified(false);
    return true;
}