#include "PasswordManager.hpp"
#include "core/PortableEnv.hpp"
#include <QLabel>
#include <QRandomGenerator>
#include <QCryptographicHash>
#include <QMessageAuthenticationCode>
#include <QDir>
#include <QFileDialog>
#include <openssl/evp.h>
#include <openssl/rand.h>

PasswordManager::PasswordManager(QWidget* parent) : QWidget(parent) {
    m_vaultPath = PortableEnv::instance().get("VAULT_PATH");
    if (m_vaultPath.isEmpty()) {
        QDir().mkpath(PortableEnv::instance().get("DATA_DIR", "."));
        m_vaultPath = PortableEnv::instance().get("DATA_DIR", ".") + "/vault.enc";
    }

    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(16, 16, 16, 16);
    lay->setSpacing(8);

    auto* top = new QHBoxLayout;
    auto* lbl = new QLabel("Password Manager (AES-256-GCM)", this);
    lbl->setStyleSheet("font-size: 16pt; font-weight: bold;");
    top->addWidget(lbl);
    top->addStretch();
    m_exitBtn = new QPushButton("Exit", this);
    m_exitBtn->setStyleSheet(
        "QPushButton { background: #c0392b; color: white; padding: 4px 12px; border-radius: 3px; border: none; }");
    connect(m_exitBtn, &QPushButton::clicked, this, &PasswordManager::onExit);
    top->addWidget(m_exitBtn);
    lay->addLayout(top);

    m_master = new QLineEdit(this);
    m_master->setEchoMode(QLineEdit::Password);
    m_master->setPlaceholderText("Master password");
    lay->addWidget(m_master);

    auto* row = new QHBoxLayout;
    m_unlockBtn = new QPushButton("Unlock", this);
    m_lockBtn   = new QPushButton("Lock", this);
    m_unlockBtn->setStyleSheet("QPushButton { background: #27ae60; color: white; padding: 6px 14px; border-radius: 3px; border: none; }");
    m_lockBtn->setStyleSheet("QPushButton { background: #7f8c8d; color: white; padding: 6px 14px; border-radius: 3px; border: none; }");
    row->addWidget(m_unlockBtn);
    row->addWidget(m_lockBtn);
    lay->addLayout(row);

    connect(m_unlockBtn, &QPushButton::clicked, this, &PasswordManager::onUnlock);
    connect(m_lockBtn,   &QPushButton::clicked, this, &PasswordManager::onLock);

    m_list = new QListWidget(this);
    lay->addWidget(m_list, 1);

    auto* top2 = new QHBoxLayout;
    m_name = new QLineEdit(this); m_name->setPlaceholderText("Name");
    m_user = new QLineEdit(this); m_user->setPlaceholderText("User");
    m_pass = new QLineEdit(this); m_pass->setPlaceholderText("Password"); m_pass->setEchoMode(QLineEdit::Password);
    top2->addWidget(m_name); top2->addWidget(m_user); top2->addWidget(m_pass);
    lay->addLayout(top2);

    auto* bot = new QHBoxLayout;
    m_addBtn = new QPushButton("Add", this);
    m_removeBtn = new QPushButton("Remove", this);
    m_copyBtn = new QPushButton("Copy password", this);
    m_addBtn->setStyleSheet("QPushButton { background: #27ae60; color: white; padding: 6px 14px; border-radius: 3px; border: none; }");
    m_removeBtn->setStyleSheet("QPushButton { background: #c0392b; color: white; padding: 6px 14px; border-radius: 3px; border: none; }");
    m_copyBtn->setStyleSheet("QPushButton { background: #7f8c8d; color: white; padding: 6px 14px; border-radius: 3px; border: none; }");
    bot->addWidget(m_addBtn); bot->addWidget(m_removeBtn); bot->addWidget(m_copyBtn);
    lay->addLayout(bot);

    m_loadEnvBtn = new QPushButton("Load .env", this);
    m_loadEnvBtn->setStyleSheet("QPushButton { background: #7f8c8d; color: white; padding: 6px 14px; border-radius: 3px; border: none; }");
    connect(m_loadEnvBtn, &QPushButton::clicked, this, &PasswordManager::onLoadEnv);
    lay->addWidget(m_loadEnvBtn);

    connect(m_addBtn, &QPushButton::clicked, this, &PasswordManager::onAdd);
    connect(m_removeBtn, &QPushButton::clicked, this, &PasswordManager::onRemove);
    connect(m_copyBtn, &QPushButton::clicked, this, &PasswordManager::onCopyPassword);

    m_autoLockTimer = new QTimer(this);
    m_autoLockTimer->setInterval(5 * 60 * 1000);
    m_autoLockTimer->setSingleShot(true);
    connect(m_autoLockTimer, &QTimer::timeout, this, &PasswordManager::onAutoLock);

    setLocked(true);
}

PasswordManager::~PasswordManager() {
    if (m_unlocked) onLock();
}

void PasswordManager::setLocked(bool locked) {
    m_unlocked = !locked;
    m_list->setEnabled(m_unlocked);
    m_addBtn->setEnabled(m_unlocked);
    m_removeBtn->setEnabled(m_unlocked);
    m_copyBtn->setEnabled(m_unlocked);
    m_name->setEnabled(m_unlocked);
    m_user->setEnabled(m_unlocked);
    m_pass->setEnabled(m_unlocked);
    m_unlockBtn->setEnabled(locked);
    m_lockBtn->setEnabled(!locked);
    if (!locked) m_autoLockTimer->start();
    else m_autoLockTimer->stop();
}

QByteArray PasswordManager::deriveKey(const QString& password, const QByteArray& salt) const {
    QByteArray key = password.toUtf8();
    for (int i = 0; i < 200000; ++i) {
        QMessageAuthenticationCode mac(QCryptographicHash::Sha256, salt);
        mac.addData(key);
        key = mac.result();
    }
    return key;
}

QByteArray PasswordManager::encryptAesGcm(const QByteArray& plain, const QByteArray& key, QByteArray& iv) const {
    iv.resize(12);
    RAND_bytes(reinterpret_cast<unsigned char*>(iv.data()), 12);

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) return {};
    EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, 12, nullptr);
    EVP_EncryptInit_ex(ctx, nullptr, nullptr,
                       reinterpret_cast<const unsigned char*>(key.constData()),
                       reinterpret_cast<const unsigned char*>(iv.constData()));

    QByteArray out;
    out.resize(plain.size() + 16);
    int len = 0, total = 0;
    EVP_EncryptUpdate(ctx, reinterpret_cast<unsigned char*>(out.data()), &len,
                      reinterpret_cast<const unsigned char*>(plain.constData()), plain.size());
    total += len;
    EVP_EncryptFinal_ex(ctx, reinterpret_cast<unsigned char*>(out.data()) + total, &len);
    total += len;

    unsigned char tag[16];
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 16, tag);
    EVP_CIPHER_CTX_free(ctx);

    out.resize(total);
    out.append(reinterpret_cast<const char*>(tag), 16);
    return out;
}

QByteArray PasswordManager::decryptAesGcm(const QByteArray& cipher, const QByteArray& key, const QByteArray& iv) const {
    if (cipher.size() < 16) return {};
    QByteArray data = cipher.left(cipher.size() - 16);
    QByteArray tag  = cipher.right(16);

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) return {};
    EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, 12, nullptr);
    EVP_DecryptInit_ex(ctx, nullptr, nullptr,
                       reinterpret_cast<const unsigned char*>(key.constData()),
                       reinterpret_cast<const unsigned char*>(iv.constData()));

    QByteArray out;
    out.resize(data.size());
    int len = 0, total = 0;
    EVP_DecryptUpdate(ctx, reinterpret_cast<unsigned char*>(out.data()), &len,
                      reinterpret_cast<const unsigned char*>(data.constData()), data.size());
    total += len;
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, 16, tag.data());
    const int ok = EVP_DecryptFinal_ex(ctx, reinterpret_cast<unsigned char*>(out.data()) + total, &len);
    EVP_CIPHER_CTX_free(ctx);
    if (ok <= 0) return {};
    out.resize(total + len);
    return out;
}

void PasswordManager::loadVault() {
    QFile f(m_vaultPath);
    if (!f.exists()) return;
    if (!f.open(QIODevice::ReadOnly)) return;
    QByteArray salt = f.read(16);
    QByteArray iv = f.read(12);
    QByteArray cipher = f.readAll();
    QByteArray key = deriveKey(m_master->text(), salt);
    QByteArray plain = decryptAesGcm(cipher, key, iv);
    if (plain.isEmpty()) {
        QMessageBox::warning(this, "Vault", "Wrong master password or corrupted file");
        return;
    }
    m_entries = QJsonDocument::fromJson(plain).array();
    m_list->clear();
    for (const auto& v : m_entries)
        m_list->addItem(v.toObject().value("name").toString() + " - " + v.toObject().value("user").toString());
    m_key = key;
}

void PasswordManager::saveVault() {
    QByteArray salt(16, 0);
    RAND_bytes(reinterpret_cast<unsigned char*>(salt.data()), 16);
    QByteArray key = deriveKey(m_master->text(), salt);
    QByteArray plain = QJsonDocument(m_entries).toJson();
    QByteArray iv;
    QByteArray cipher = encryptAesGcm(plain, key, iv);
    QFile f(m_vaultPath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return;
    f.write(salt);
    f.write(iv);
    f.write(cipher);
}

void PasswordManager::onUnlock() {
    if (m_master->text().isEmpty()) return;
    loadVault();
    setLocked(false);
}

void PasswordManager::onLock() {
    m_entries = QJsonArray();
    m_list->clear();
    m_master->clear();
    m_key.clear();
    setLocked(true);
}

void PasswordManager::onAutoLock() { onLock(); }

void PasswordManager::onAdd() {
    if (!m_unlocked) return;
    QJsonObject o;
    o["name"] = m_name->text();
    o["user"] = m_user->text();
    o["pass"] = m_pass->text();
    m_entries.append(o);
    m_list->addItem(m_name->text() + " - " + m_user->text());
    m_name->clear(); m_user->clear(); m_pass->clear();
    saveVault();
}

void PasswordManager::onRemove() {
    if (!m_unlocked) return;
    const int row = m_list->currentRow();
    if (row < 0 || row >= m_entries.size()) return;
    m_entries.removeAt(row);
    delete m_list->takeItem(row);
    saveVault();
}

void PasswordManager::onCopyPassword() {
    if (!m_unlocked) return;
    const int row = m_list->currentRow();
    if (row < 0 || row >= m_entries.size()) return;
    QGuiApplication::clipboard()->setText(m_entries[row].toObject().value("pass").toString());
}

void PasswordManager::onExit() {
    if (parentWidget()) {
        if (auto* tab = qobject_cast<QTabWidget*>(parentWidget()->parentWidget())) {
            int idx = tab->indexOf(this);
            if (idx >= 0) tab->removeTab(idx);
        }
    }
    deleteLater();
}

void PasswordManager::onLoadEnv() {
    const QString path = QFileDialog::getOpenFileName(this, "Load .env", {}, "Env files (*.env)");
    if (path.isEmpty()) return;
    PortableEnv::instance().load(path);
    QMessageBox::information(this, "Vault", "Loaded .env: " + path);
}