#pragma once
#include <QString>
#include <memory>
#include <vector>
class FileFormat;
class Document;

class FormatRegistry {
public:
    static void registerBuiltin();
    static void registerFormat(std::unique_ptr<FileFormat> fmt);

    static Document* createFor(const QString& path);   // по расширению
    static FileFormat* findFor(const QString& path);
    static QStringList allExtensions();
};