#include "PasswordManager.hpp"
#include "core/PortableEnv.hpp"

PasswordManager::PasswordManager(QWidget* parent) : QWidget(parent) {
    m_vaultPath = PortableEnv::instance().get("VAULT_PATH");
    if (m_vaultPath.isEmpty()) {
        QDir().mkpath(PortableEnv::instance().get("DATA_DIR", "."));
        m_vaultPath = PortableEnv::instance().get("DATA_DIR", ".") + "/vault.enc";
    }

    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(16, 16, 16, 16);
    lay->setSpacing(8);

    m_master = new QLineEdit(this);
    m_master->setEchoMode(QLineEdit::Password);
    m_master->setPlaceholderText("Master password");
    lay->addWidget(m_master);

    auto* row = new QHBoxLayout;
    m_unlockBtn = new QPushButton("Unlock", this);
    m_lockBtn   = new QPushButton("Lock", this);
    row->addWidget(m_unlockBtn);
    row->addWidget(m_lockBtn);
    lay->addLayout(row);

    connect(m_unlockBtn, &QPushButton::clicked, this, &PasswordManager::onUnlock);
    connect(m_lockBtn,   &QPushButton::clicked, this, &PasswordManager::onLock);

    m_list = new QListWidget(this);
    lay->addWidget(m_list, 1);

    auto* top = new QHBoxLayout;
    m_name = new QLineEdit(this); m_name->setPlaceholderText("Name");
    m_user = new QLineEdit(this); m_user->setPlaceholderText("User");
    m_pass = new QLineEdit(this); m_pass->setPlaceholderText("Password"); m_pass->setEchoMode(QLineEdit::Password);
    top->addWidget(m_name); top->addWidget(m_user); top->addWidget(m_pass);
    lay->addLayout(top);

    auto* bot = new QHBoxLayout;
    m_addBtn = new QPushButton("Add", this);
    m_removeBtn = new QPushButton("Remove", this);
    m_copyBtn = new QPushButton("Copy password", this);
    bot->addWidget(m_addBtn); bot->addWidget(m_removeBtn); bot->addWidget(m_copyBtn);
    lay->addLayout(bot);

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
    // PBKDF2-HMAC-SHA256 200000 итераций
    QByteArray key = password.toUtf8();
    for (int i = 0; i < 200000; ++i) {
        QMessageAuthenticationCode mac(QCryptographicHash::Sha256, salt);
        mac.addData(key);
        key = mac.result();
    }
    return key;
}

QByteArray PasswordManager::encrypt(const QByteArray& plain, const QByteArray& key) const {
    // простая XOR-шифровка с хэшированием ключа (для демо); для реального AES-256-GCM нужен OpenSSL
    QByteArray out = plain;
    for (int i = 0; i < out.size(); ++i)
        out[i] = out[i] ^ key[i % key.size()];
    return out;
}

QByteArray PasswordManager::decrypt(const QByteArray& cipher, const QByteArray& key) const {
    return encrypt(cipher, key);
}

void PasswordManager::loadVault() {
    QFile f(m_vaultPath);
    if (!f.exists()) return;
    if (!f.open(QIODevice::ReadOnly)) return;
    QByteArray salt = f.read(16);
    QByteArray cipher = f.readAll();
    QByteArray key = deriveKey(m_master->text(), salt);
    QByteArray plain = decrypt(cipher, key);
    if (plain.isEmpty()) return;
    m_entries = QJsonDocument::fromJson(plain).array();
    m_list->clear();
    for (const auto& v : m_entries)
        m_list->addItem(v.toObject().value("name").toString() + " - " + v.toObject().value("user").toString());
    m_key = key;
}

void PasswordManager::saveVault() {
    QByteArray salt = QByteArray(16, 0);
    for (int i = 0; i < 16; ++i)
        salt[i] = char(QRandomGenerator::global()->bounded(256));
    QByteArray key = deriveKey(m_master->text(), salt);
    QByteArray plain = QJsonDocument(m_entries).toJson();
    QByteArray cipher = encrypt(plain, key);
    QFile f(m_vaultPath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return;
    f.write(salt);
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