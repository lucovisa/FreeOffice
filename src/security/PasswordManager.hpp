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
#include <QCryptographicHash>
#include <QMessageAuthenticationCode>
#include <QTimer>
#include <QDateTime>
#include <QRandomGenerator>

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

private:
    void loadVault();
    void saveVault();
    QByteArray deriveKey(const QString& password, const QByteArray& salt) const;
    QByteArray encrypt(const QByteArray& plain, const QByteArray& key) const;
    QByteArray decrypt(const QByteArray& cipher, const QByteArray& key) const;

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
};