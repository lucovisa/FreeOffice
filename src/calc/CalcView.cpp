#include "MailView.hpp"
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QSslSocket>
#include <QRegularExpression>

MailView::MailView(QWidget* parent) : QWidget(parent) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(16, 16, 16, 16);
    lay->setSpacing(8);

    auto* form = new QFormLayout;
    m_host    = new QLineEdit("smtp.gmail.com", this);
    m_port    = new QLineEdit("465", this);
    m_user    = new QLineEdit(this);
    m_pass    = new QLineEdit(this);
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
    lay->addWidget(m_send);

    connect(m_send, &QPushButton::clicked, this, &MailView::onSend);
}

void MailView::onSend() {
    if (m_host->text().isEmpty() || m_to->text().isEmpty()) {
        QMessageBox::warning(this, "Mail", "Заполните host и получателя");
        return;
    }
    m_sock = new QSslSocket(this);
    m_sock->connectToHostEncrypted(m_host->text(), m_port->text().toUShort());
    connect(m_sock, &QSslSocket::encrypted, this, [this](){
        m_sock->write("EHLO localhost\r\n");
        connect(m_sock, &QSslSocket::readyRead, this, [this](){
            const QByteArray data = m_sock->readAll();
            if (data.contains("220") || data.contains("250")) {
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
            }
        });
    });
    connect(m_sock, &QSslSocket::errorOccurred, this, [this](QAbstractSocket::SocketError){
        QMessageBox::warning(this, "Mail", "Ошибка SMTP: " + m_sock->errorString());
    });
}