#pragma once
#include <QString>
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QMap>
#include <QSettings>
#include <QLocale>

class I18n {
public:
    static I18n& instance() { static I18n i; return i; }

    void loadAll(const QString& langDir) {
        m_langDir = langDir;
        QDir d(langDir);
        if (!d.exists()) return;
        for (const QFileInfo& fi : d.entryInfoList({"*.json"}, QDir::Files)) {
            QFile f(fi.absoluteFilePath());
            if (!f.open(QIODevice::ReadOnly)) continue;
            auto obj = QJsonDocument::fromJson(f.readAll()).object();
            const QString code = obj.value("code").toString(fi.baseName());
            m_langs[code] = obj;
        }

        // сохранённый язык
        QSettings s("FreeOffice", "FreeOffice");
        QString saved = s.value("ui/language", "auto").toString();

        if (saved == "auto") {
            // системный язык
            const QString sys = QLocale::system().name().split('_').value(0).toLower();
            if (m_langs.contains(sys)) {
                m_current = sys;
            } else if (m_langs.contains("en")) {
                m_current = "en";
            } else if (!m_langs.isEmpty()) {
                m_current = m_langs.firstKey();
            }
        } else {
            if (m_langs.contains(saved)) m_current = saved;
            else if (m_langs.contains("en")) m_current = "en";
            else if (!m_langs.isEmpty()) m_current = m_langs.firstKey();
        }
    }

    void setLanguage(const QString& code) {
        if (m_langs.contains(code)) m_current = code;
        else if (m_langs.contains("en")) m_current = "en";
        else if (!m_langs.isEmpty()) m_current = m_langs.firstKey();
    }

    QString current() const { return m_current; }
    QList<QString> languages() const { return m_langs.keys(); }
    QString langName(const QString& code) const {
        return m_langs.value(code).value("name").toString(code);
    }

    QString tr(const QString& key) const {
        if (m_langs.contains(m_current)) {
            const auto& obj = m_langs[m_current];
            if (obj.contains(key)) return obj.value(key).toString();
        }
        if (m_langs.contains("en") && m_langs["en"].contains(key))
            return m_langs["en"].value(key).toString();
        return key;
    }

private:
    I18n() = default;

    QString m_langDir;
    QString m_current = "en";
    QMap<QString, QJsonObject> m_langs;
};

#define T(key) I18n::instance().tr(key)