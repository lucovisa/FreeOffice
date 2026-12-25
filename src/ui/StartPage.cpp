#include "StartPage.hpp"
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFont>

StartPage::StartPage(QWidget* parent) : QWidget(parent) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(40, 40, 40, 40);
    lay->setSpacing(20);

    auto* title = new QLabel("FreeOffice", this);
    QFont f = title->font();
    f.setPointSize(32);
    f.setBold(true);
    title->setFont(f);
    title->setAlignment(Qt::AlignCenter);
    lay->addWidget(title);

    auto* subtitle = new QLabel("Свободный офисный пакет", this);
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet("color: #888; font-size: 14px;");
    lay->addWidget(subtitle);

    auto* row = new QHBoxLayout;
    row->setSpacing(16);

    auto makeBtn = [this](const QString& title, const QString& desc) {
        auto* b = new QPushButton(title, this);
        b->setMinimumSize(200, 120);
        b->setStyleSheet(
            "QPushButton { background: #2d2d2d; color: #d4d4d4; "
            "border: 1px solid #3c3c3c; border-radius: 8px; "
            "font-size: 16px; font-weight: bold; padding: 20px; }"
            "QPushButton:hover { background: #094771; border-color: #0e639c; }");
        b->setToolTip(desc);
        return b;
    };

    auto* bW = makeBtn("Writer", "Текстовый документ");
    auto* bC = makeBtn("Calc",   "Таблица");
    auto* bI = makeBtn("Impress","Презентация");
    row->addWidget(bW);
    row->addWidget(bC);
    row->addWidget(bI);
    lay->addLayout(row);

    auto* recentLabel = new QLabel("Последние файлы", this);
    recentLabel->setStyleSheet("color: #888; margin-top: 20px;");
    lay->addWidget(recentLabel);

    m_recent = new QListWidget(this);
    m_recent->setStyleSheet(
        "QListWidget { background: #252526; border: 1px solid #3c3c3c; "
        "border-radius: 6px; padding: 8px; }"
        "QListWidget::item { padding: 8px; }"
        "QListWidget::item:hover { background: #094771; }");
    lay->addWidget(m_recent, 1);

    connect(bW, &QPushButton::clicked, this, &StartPage::newWriterRequested);
    connect(bC, &QPushButton::clicked, this, &StartPage::newCalcRequested);
    connect(bI, &QPushButton::clicked, this, &StartPage::newImpressRequested);
    connect(m_recent, &QListWidget::itemDoubleClicked,
            this, [this](QListWidgetItem* it){ emit openRequested(it->text()); });
}