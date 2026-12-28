#include "MailView.hpp"
#include "core/PortableEnv.hpp"
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QSslSocket>
#include <QTabWidget>

MailView::MailView(QWidget* parent) : QWidget(parent) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(16, 16, 16, 16);
    lay->setSpacing(8);

    auto* top = new QHBoxLayout;
    auto* lbl = new QLabel("Mail", this);
    lbl->setStyleSheet("font-size: 16pt; font-weight: bold;");
    top->addWidget(lbl);
    top->addStretch();
    m_exitBtn = new QPushButton("Exit", this);
    m_exitBtn->setStyleSheet(
        "QPushButton { background: #c0392b; color: white; padding: 4px 12px; border-radius: 3px; border: none; }");
    connect(m_exitBtn, &QPushButton::clicked, this, &MailView::onExit);
    top->addWidget(m_exitBtn);
    lay->addLayout(top);

    auto& env = PortableEnv::instance();

    auto* form = new QFormLayout;
    m_host    = new QLineEdit(env.get("SMTP_HOST", "smtp.gmail.com"), this);
    m_port    = new QLineEdit(env.get("SMTP_PORT", "465"), this);
    m_user    = new QLineEdit(env.get("SMTP_USER"), this);
    m_pass    = new QLineEdit(env.get("SMTP_PASS"), this);
    m_pass->setEchoMode(QLineEdit::Password);
    m_to      = new QLineEdit(this);
    m_subject = new QLineEdit(this);
    form->addRow("SMTP host:", m_host);
    form->addRow("Port:", m_port);
    form->addRow("User:", m_user);
    form->addRow("Password:", m_pass);
    form->addRow("To:", m_to);
    form->addRow("Subject:", m_subject);
    lay->addLayout(form);

    m_body = new QTextEdit(this);
    m_body->setPlaceholderText("Message body...");
    lay->addWidget(m_body, 1);

    m_send = new QPushButton("Send", this);
    m_send->setStyleSheet(
        "QPushButton { background: #27ae60; color: white; padding: 8px 16px; border-radius: 4px; border: none; font-weight: 600; }"
        "QPushButton:hover { background: #2ecc71; }");
    lay->addWidget(m_send);

    connect(m_send, &QPushButton::clicked, this, &MailView::onSend);
}

void MailView::onSend() {
    auto& env = PortableEnv::instance();
    env.set("SMTP_HOST", m_host->text());
    env.set("SMTP_PORT", m_port->text());
    env.set("SMTP_USER", m_user->text());
    env.set("SMTP_PASS", m_pass->text());

    if (m_host->text().isEmpty() || m_to->text().isEmpty()) {
        QMessageBox::warning(this, "Mail", "Fill host and recipient");
        return;
    }
    m_sock = new QSslSocket(this);
    m_sock->connectToHostEncrypted(m_host->text(), m_port->text().toUShort());
    connect(m_sock, &QSslSocket::encrypted, this, [this](){
        m_sock->write("EHLO localhost\r\n");
        m_sock->write("AUTH LOGIN\r\n");
        m_sock->write(m_user->text().toUtf8().toBase64() + "\r\n");
        m_sock->write(m_pass->text().toUtf8().toBase64() + "\r\n");
        m_sock->write("MAIL FROM:<" + m_user->text().toUtf8() + ">\r\n");
        m_sock->write("RCPT TO:<" + m_to->text().toUtf8() + ">\r\n");
        m_sock->write("DATA\r\n");
        m_sock->write("Subject: " + m_subject->text().toUtf8() + "\r\n");
        m_sock->write("\r\n" + m_body->toPlainText().toUtf8() + "\r\n.\r\n");
        m_sock->write("QUIT\r\n");
        m_sock->flush();
    });
    connect(m_sock, &QSslSocket::errorOccurred, this, [this](QAbstractSocket::SocketError){
        QMessageBox::warning(this, "Mail", "SMTP error: " + m_sock->errorString());
    });
}

void MailView::onExit() {
    if (parentWidget()) {
        if (auto* tab = qobject_cast<QTabWidget*>(parentWidget()->parentWidget())) {
            int idx = tab->indexOf(this);
            if (idx >= 0) tab->removeTab(idx);
        }
    }
    deleteLater();
}
