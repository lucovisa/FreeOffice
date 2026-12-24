#include "OdfFormat.hpp"
#include "core/Document.hpp"
#include "writer/WriterDocument.hpp"
#include "calc/CalcDocument.hpp"
#include "impress/ImpressDocument.hpp"
#include <QFileInfo>
#include <zip.h>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>
#include <QBuffer>

namespace {

QByteArray readEntry(zip_t* z, const char* name) {
    zip_stat_t st;
    if (zip_stat(z, name, 0, &st) != 0) return {};
    zip_file_t* f = zip_fopen(z, name, 0);
    if (!f) return {};
    QByteArray data;
    data.resize(int(st.size));
    zip_fread(f, data.data(), st.size);
    zip_fclose(f);
    return data;
}

bool writeEntry(zip_t* z, const char* name, const QByteArray& data,
                zip_int64_t flags = 0) {
    zip_source_t* s = zip_source_buffer(z, data.constData(), data.size(), 0);
    if (!s) return false;
    if (zip_file_add(z, name, s, flags | ZIP_FL_OVERWRITE) < 0) {
        zip_source_free(s);
        return false;
    }
    return true;
}

QString mimetypeFor(Document* doc) {
    const QString t = doc->type();
    if (t == "writer")  return "application/vnd.oasis.opendocument.text";
    if (t == "calc")    return "application/vnd.oasis.opendocument.spreadsheet";
    if (t == "impress") return "application/vnd.oasis.opendocument.presentation";
    return "application/vnd.oasis.opendocument.text";
}

// writer content xml в абзацы
void readWriterContent(const QByteArray& xml, WriterDocument* doc) {
    QStringList paras;
    QXmlStreamReader r(xml);
    bool inText = false;
    QString cur;
    bool inPara = false;

    while (!r.atEnd()) {
        r.readNext();
        if (r.isStartElement()) {
            if (r.name() == QLatin1String("text") &&
                r.namespaceUri().endsWith(QLatin1String("office:1.0"))) {
                inText = true;
            } else if (inText && r.name() == QLatin1String("p")) {
                inPara = true;
                cur.clear();
            }
        } else if (r.isCharacters() && inPara) {
            cur += r.text();
        } else if (r.isEndElement()) {
            if (r.name() == QLatin1String("p") && inPara) {
                paras << cur;
                inPara = false;
            } else if (r.name() == QLatin1String("text") && inText) {
                inText = false;
            }
        }
    }
    doc->setParagraphs(paras);
    doc->setModified(false);
}

// абзацы в content xml
QByteArray writeWriterContent(const WriterDocument* doc) {
    QByteArray out;
    QXmlStreamWriter w(&out);
    w.setAutoFormatting(false);
    w.writeStartDocument("1.0");
    w.writeStartElement("office:document-content");
    w.writeAttribute("xmlns:office", "urn:oasis:names:tc:opendocument:xmlns:office:1.0");
    w.writeAttribute("xmlns:text", "urn:oasis:names:tc:opendocument:xmlns:text:1.0");
    w.writeAttribute("office:version", "1.3");

    w.writeStartElement("office:body");
    w.writeStartElement("office:text");
    for (const QString& p : doc->paragraphs()) {
        w.writeStartElement("text:p");
        w.writeCharacters(p);
        w.writeEndElement();
    }
    w.writeEndElement();
    w.writeEndElement();
    w.writeEndElement();
    w.writeEndDocument();
    return out;
}

// calc content xml базовая запись
QByteArray writeCalcContent(const CalcDocument* doc) {
    QByteArray out;
    QXmlStreamWriter w(&out);
    w.writeStartDocument("1.0");
    w.writeStartElement("office:document-content");
    w.writeAttribute("xmlns:office", "urn:oasis:names:tc:opendocument:xmlns:office:1.0");
    w.writeAttribute("xmlns:table", "urn:oasis:names:tc:opendocument:xmlns:table:1.0");
    w.writeAttribute("xmlns:text", "urn:oasis:names:tc:opendocument:xmlns:text:1.0");
    w.writeAttribute("office:version", "1.3");

    w.writeStartElement("office:body");
    w.writeStartElement("office:spreadsheet");
    w.writeStartElement("table:table");
    w.writeAttribute("table:name", "Sheet1");
    for (const auto& row : doc->cells) {
        w.writeStartElement("table:table-row");
        for (const auto& cell : row) {
            w.writeStartElement("table:table-cell");
            w.writeAttribute("office:value-type", "string");
            w.writeStartElement("text:p");
            w.writeCharacters(cell);
            w.writeEndElement();
            w.writeEndElement();
        }
        w.writeEndElement();
    }
    w.writeEndElement();
    w.writeEndElement();
    w.writeEndElement();
    w.writeEndElement();
    w.writeEndDocument();
    return out;
}

// impress content xml базовая запись
QByteArray writeImpressContent(const ImpressDocument* doc) {
    QByteArray out;
    QXmlStreamWriter w(&out);
    w.writeStartDocument("1.0");
    w.writeStartElement("office:document-content");
    w.writeAttribute("xmlns:office", "urn:oasis:names:tc:opendocument:xmlns:office:1.0");
    w.writeAttribute("xmlns:draw", "urn:oasis:names:tc:opendocument:xmlns:drawing:1.0");
    w.writeAttribute("xmlns:text", "urn:oasis:names:tc:opendocument:xmlns:text:1.0");
    w.writeAttribute("office:version", "1.3");

    w.writeStartElement("office:body");
    w.writeStartElement("office:presentation");
    for (const QString& slide : doc->slides) {
        w.writeStartElement("draw:page");
        w.writeAttribute("draw:name", slide.left(32));
        w.writeStartElement("draw:frame");
        w.writeStartElement("draw:text-box");
        w.writeStartElement("text:p");
        w.writeCharacters(slide);
        w.writeEndElement();
        w.writeEndElement();
        w.writeEndElement();
        w.writeEndElement();
    }
    w.writeEndElement();
    w.writeEndElement();
    w.writeEndElement();
    w.writeEndDocument();
    return out;
}

}

Document* OdfFormat::create() const { return new WriterDocument(); }

bool OdfFormat::read(Document* doc, const QString& path) const {
    int err = 0;
    zip_t* z = zip_open(path.toUtf8().constData(), ZIP_RDONLY, &err);
    if (!z) return false;

    QByteArray content = readEntry(z, "content.xml");
    zip_close(z);
    if (content.isEmpty()) return false;

    // writer парсим в абзацы
    if (auto* w = qobject_cast<WriterDocument*>(doc)) {
        readWriterContent(content, w);
        return true;
    }

    // calc и impress пока только валидация xml
    QXmlStreamReader r(content);
    while (!r.atEnd()) { r.readNext(); if (r.hasError()) return false; }
    return true;
}

bool OdfFormat::write(Document* doc, const QString& path) const {
    int err = 0;
    zip_t* z = zip_open(path.toUtf8().constData(),
                        ZIP_CREATE | ZIP_TRUNCATE, &err);
    if (!z) return false;

    QByteArray content;
    if (auto* w = qobject_cast<WriterDocument*>(doc))
        content = writeWriterContent(w);
    else if (auto* c = qobject_cast<CalcDocument*>(doc))
        content = writeCalcContent(c);
    else if (auto* i = qobject_cast<ImpressDocument*>(doc))
        content = writeImpressContent(i);
    else { zip_close(z); return false; }

    // mimetype первым и без сжатия по спецификации odf
    const QByteArray mime = mimetypeFor(doc).toUtf8();
    zip_source_t* s = zip_source_buffer(z, mime.constData(), mime.size(), 0);
    zip_file_add(z, "mimetype", s, ZIP_FL_OVERWRITE);

    writeEntry(z, "content.xml", content);

    // манифест обязателен для валидного odf
    writeEntry(z, "META-INF/manifest.xml",
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<manifest:manifest "
        "xmlns:manifest=\"urn:oasis:names:tc:opendocument:xmlns:manifest:1.0\">"
        "<manifest:file-entry manifest:full-path=\"/\" "
        "manifest:media-type=\"" + mime + "\"/>"
        "<manifest:file-entry manifest:full-path=\"content.xml\" "
        "manifest:media-type=\"text/xml\"/>"
        "</manifest:manifest>");

    zip_close(z);
    return true;
}