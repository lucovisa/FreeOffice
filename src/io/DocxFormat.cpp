#include "DocxFormat.hpp"
#include "core/Document.hpp"
#include "writer/WriterDocument.hpp"
#include <zip.h>
#include <QXmlStreamReader>

namespace {
QByteArray readZipEntry(zip_t* z, const char* name) {
    zip_stat_t st;
    if (zip_stat(z, name, 0, &st) != 0) return {};
    zip_file_t* f = zip_fopen(z, name, 0);
    if (!f) return {};
    QByteArray d; d.resize(int(st.size));
    zip_fread(f, d.data(), st.size);
    zip_fclose(f);
    return d;
}
}

Document* DocxFormat::create() const { return new WriterDocument(); }

bool DocxFormat::read(Document* /*doc*/, const QString& path) const {
    int err = 0;
    zip_t* z = zip_open(path.toUtf8().constData(), ZIP_RDONLY, &err);
    if (!z) return false;
    QByteArray doc = readZipEntry(z, "word/document.xml");
    zip_close(z);
    if (doc.isEmpty()) return false;
    QXmlStreamReader r(doc);
    while (!r.atEnd()) { r.readNext(); if (r.hasError()) return false; }
    return true;
}

bool DocxFormat::write(Document* /*doc*/, const QString& path) const {
    // заглушка — будет реализовано после Writer
    Q_UNUSED(path);
    return false;
}