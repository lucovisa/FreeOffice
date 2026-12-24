#include "ImpressDocument.hpp"
#include "io/FormatRegistry.hpp"
#include "io/FileFormat.hpp"

bool ImpressDocument::load(const QString& path) {
    auto* f = FormatRegistry::findFor(path);
    if (!f) return false;
    m_path = path;
    return f->read(this, path);
}

bool ImpressDocument::save(const QString& path) {
    auto* f = FormatRegistry::findFor(path);
    if (!f || !f->write(this, path)) return false;
    m_path = path;
    setModified(false);
    return true;
}