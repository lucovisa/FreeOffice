#pragma once
#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QFile>
#include <QTimer>
#include <QClipboard>
#include <QGuiApplication>

class PasswordManager : public QWidget {
    Q_OBJECT
public:
    explicit PasswordManager(QWidget* parent = nullptr);
    ~PasswordManager() override;

private slots:
    void onUnlock();
    void onLock();
    void onAutoLock();
    void onAdd();
    void onRemove();
    void onCopyPassword();
    void onExit();
    void onLoadEnv();

private:
    void loadVault();
    void saveVault();
    void setLocked(bool locked);
    QByteArray deriveKey(const QString& password, const QByteArray& salt) const;
    QByteArray encryptAesGcm(const QByteArray& plain, const QByteArray& key, QByteArray& iv) const;
    QByteArray decryptAesGcm(const QByteArray& cipher, const QByteArray& key, const QByteArray& iv) const;

    QByteArray m_key;
    bool m_unlocked = false;
    QString m_vaultPath;
    QJsonArray m_entries;
    QTimer* m_autoLockTimer = nullptr;
    QListWidget* m_list = nullptr;
    QLineEdit* m_master = nullptr;
    QPushButton* m_unlockBtn = nullptr;
    QPushButton* m_lockBtn = nullptr;
    QPushButton* m_addBtn = nullptr;
    QPushButton* m_removeBtn = nullptr;
    QPushButton* m_copyBtn = nullptr;
    QLineEdit* m_name = nullptr;
    QLineEdit* m_user = nullptr;
    QLineEdit* m_pass = nullptr;
    QPushButton* m_exitBtn = nullptr;
    QPushButton* m_loadEnvBtn = nullptr;
};