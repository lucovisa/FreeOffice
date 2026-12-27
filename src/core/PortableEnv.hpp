#pragma once
#include <QString>
#include <QMap>
#include <QFile>
#include <QTextStream>
#include <QDir>

class PortableEnv {
public:
    static PortableEnv& instance() { static PortableEnv e; return e; }

    void load(const QString& appDir) {
        m_appDir = appDir;
        m_path = appDir + "/.env";
        QFile f(m_path);
        if (!f.exists()) return;
        if (!f.open(QIODevice::ReadOnly)) return;
        QTextStream ts(&f);
        while (!ts.atEnd()) {
            QString line = ts.readLine().trimmed();
            if (line.isEmpty() || line.startsWith('#')) continue;
            const int eq = line.indexOf('=');
            if (eq < 0) continue;
            QString key = line.left(eq).trimmed();
            QString val = line.mid(eq + 1).trimmed();
            if (val.startsWith('"') && val.endsWith('"')) val = val.mid(1, val.size() - 2);
            m_values[key] = val;
        }
    }

    QString get(const QString& key, const QString& def = {}) const {
        return m_values.value(key, def);
    }

    void set(const QString& key, const QString& value) {
        m_values[key] = value;
        save();
    }

    QString path() const { return m_path; }

private:
    PortableEnv() = default;

    void save() const {
        QFile f(m_path);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return;
        QTextStream ts(&f);
        ts << "# FreeOffice portable settings\n";
        for (auto it = m_values.begin(); it != m_values.end(); ++it)
            ts << it.key() << "=" << it.value() << "\n";
    }

    QString m_appDir;
    QString m_path;
    QMap<QString, QString> m_values;
};