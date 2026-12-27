#include "ServerView.hpp"
#include "ModuleDocument.hpp"
#include "ModuleHeader.hpp"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>

ServerView::ServerView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);
    lay->addWidget(makeModuleHeader("Server", this, [this]{ close(); }));

    auto* content = new QWidget(this);
    auto* cl = new QVBoxLayout(content);
    cl->setContentsMargins(16, 8, 16, 16);
    cl->setSpacing(8);

    auto* form = new QFormLayout;
    m_host = new QLineEdit(this);
    m_port = new QLineEdit("8080", this);
    form->addRow("Host:", m_host);
    form->addRow("Port:", m_port);
    cl->addLayout(form);

    auto* btn = new QPushButton("Сохранить настройки", this);
    cl->addWidget(btn);

    m_log = new QTextEdit(this);
    m_log->setReadOnly(true);
    cl->addWidget(m_log, 1);
    lay->addWidget(content, 1);

    connect(btn, &QPushButton::clicked, this, [this](){
        m_doc->data()["host"] = m_host->text();
        m_doc->data()["port"] = m_port->text();
        m_doc->setModified(true);
        m_log->append(QString("Сохранено: %1:%2").arg(m_host->text(), m_port->text()));
    });
}