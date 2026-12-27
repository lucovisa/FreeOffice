#include "ServerView.hpp"
#include "ModuleDocument.hpp"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>

ServerView::ServerView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    auto* tabs = new QTabWidget(this);
    tabs->addTab([&]() {
        auto* w = new QWidget;
        auto* form = new QFormLayout(w);
        m_host = new QLineEdit(this);
        m_port = new QLineEdit("8080", this);
        form->addRow("Host:", m_host);
        form->addRow("Port:", m_port);
        auto* btn = new QPushButton("Сохранить", this);
        form->addRow("", btn);
        connect(btn, &QPushButton::clicked, this, [this](){
            m_doc->data()["host"] = m_host->text();
            m_doc->data()["port"] = m_port->text();
            m_doc->setModified(true);
        });
        return w;
    }(), "Configuration");

    tabs->addTab([&]() {
        auto* w = new QWidget;
        auto* lay2 = new QVBoxLayout(w);
        m_log = new QTextEdit(this);
        m_log->setReadOnly(true);
        lay2->addWidget(m_log);
        return w;
    }(), "Logs");

    tabs->addTab([&]() {
        auto* w = new QWidget;
        auto* t = new QTableWidget(0, 3, w);
        t->setHorizontalHeaderLabels({"Service", "Status", "Port"});
        t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        auto* l = new QVBoxLayout(w);
        l->addWidget(t);
        return w;
    }(), "Services");

    lay->addWidget(tabs, 1);
}