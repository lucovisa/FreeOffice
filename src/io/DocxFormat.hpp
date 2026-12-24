#pragma once
#include "FileFormat.hpp"
#include <QStringList>

class DocxFormat : public FileFormat {
public:
    QStringList extensions() const override { return {"docx"}; }
    Document* create() const override;
    bool read(Document* doc, const QString& path) const override;
    bool write(Document* doc, const QString& path) const override;
};