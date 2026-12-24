#include "FileFormat.hpp"
#include <QFileInfo>

bool FileFormat::canRead(const QString& path) const {
    return extensions().contains(QFileInfo(path).suffix().toLower());
}

bool FileFormat::canWrite(const QString& path) const {
    return canRead(path);
}