#include "MailView.hpp"
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QSslSocket>
#include <QMessageBox>

MailView::MailView(QWidget* parent) : QWidget(parent) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(16, 16, 16, 16);
    lay->setSpacing(8);

    auto* form = new QFormLayout;
    m_host    = new QLineEdit(this);
    m_user    = new QLineEdit(this);
    m_pass    = new QLineEdit(this);
    m_pass->setEchoMode(QLineEdit::Password);
    m_to      = new QLineEdit(this);
    m_subject = new QLineEdit(this);
    form->addRow("SMTP host:", m_host);
    form->addRow("User:",      m_user);
    form->addRow("Password:",  m_pass);
    form->addRow("To:",        m_to);
    form->addRow("Subject:",   m_subject);
    lay->addLayout(form);

    m_body = new QTextEdit(this);
    m_body->setPlaceholderText("Message body...");
    lay->addWidget(m_body, 1);

    m_send = new QPushButton("Send", this);
    lay->addWidget(m_send);

    connect(m_send, &QPushButton::clicked, this, &MailView::onSend);
}

void MailView::onSend() {
    QMessageBox::information(this, "Mail", "SMTP send is not implemented yet.");
}