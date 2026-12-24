#include "FormatRegistry.hpp"
#include "FileFormat.hpp"
#include "OdfFormat.hpp"
#include "DocxFormat.hpp"
#include "writer/WriterDocument.hpp"
#include "calc/CalcDocument.hpp"
#include "impress/ImpressDocument.hpp"
#include <QFileInfo>

namespace {
std::vector<std::unique_ptr<FileFormat>>& store() {
    static std::vector<std::unique_ptr<FileFormat>> v;
    return v;
}

Document* createByExt(const QString& ext) {
    if (ext == "ods") return new CalcDocument;
    if (ext == "odp") return new ImpressDocument;
    return new WriterDocument;   // odt, docx, и дефолт
}
}

void FormatRegistry::registerBuiltin() {
    registerFormat(std::make_unique<OdfFormat>());
    registerFormat(std::make_unique<DocxFormat>());
}

void FormatRegistry::registerFormat(std::unique_ptr<FileFormat> f) {
    store().push_back(std::move(f));
}

FileFormat* FormatRegistry::findFor(const QString& path) {
    const QString ext = QFileInfo(path).suffix().toLower();
    for (auto& f : store())
        if (f->extensions().contains(ext)) return f.get();
    return nullptr;
}

Document* FormatRegistry::createFor(const QString& path) {
    if (!findFor(path)) return nullptr;
    return createByExt(QFileInfo(path).suffix().toLower());
}

QStringList FormatRegistry::allExtensions() {
    QStringList out;
    for (auto& f : store()) out << f->extensions();
    return out;
}