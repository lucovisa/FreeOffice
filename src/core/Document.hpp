#pragma once
#include <QObject>
#include <QString>
#include <memory>

class Document : public QObject {
    Q_OBJECT
public:
    explicit Document(QObject* parent = nullptr) : QObject(parent) {}
    virtual ~Document() = default;

    virtual QString type() const = 0;       // writer / calc / impress
    virtual bool load(const QString& path) = 0;
    virtual bool save(const QString& path) = 0;

    QString filePath() const { return m_path; }
    bool isModified() const { return m_modified; }
    void setModified(bool m) { m_modified = m; emit modifiedChanged(m); }

signals:
    void modifiedChanged(bool);
    void titleChanged(const QString&);

protected:
    QString m_path;
    bool m_modified = false;
};