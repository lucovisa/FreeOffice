#pragma once
#include <QString>
class Document;

class FileFormat {
public:
    virtual ~FileFormat() = default;
    virtual QStringList extensions() const = 0;   // "odt", "docx" ...
    virtual bool canRead(const QString& path) const;
    virtual bool canWrite(const QString& path) const;
    virtual Document* create() const = 0;          // пустой документ
    virtual bool read(Document* doc, const QString& path) const = 0;
    virtual bool write(Document* doc, const QString& path) const = 0;
};