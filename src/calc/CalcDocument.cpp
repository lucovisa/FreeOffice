#include "CalcDocument.hpp"
#include "io/FormatRegistry.hpp"
#include "io/FileFormat.hpp"

bool CalcDocument::load(const QString& path) {
    auto* f = FormatRegistry::findFor(path);
    if (!f) return false;
    m_path = path;
    return f->read(this, path);
}

bool CalcDocument::save(const QString& path) {
    auto* f = FormatRegistry::findFor(path);
    if (!f || !f->write(this, path)) return false;
    m_path = path;
    setModified(false);
    return true;
}