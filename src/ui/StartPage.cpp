#include "StartPage.hpp"
#include "core/i18n.hpp"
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

    auto* title = new QLabel(T("start.title"), this);
    QFont f = title->font();
    f.setPointSize(28);
    f.setBold(true);
    title->setFont(f);
    title->setAlignment(Qt::AlignCenter);
    lay->addWidget(title);

    auto* subtitle = new QLabel(T("start.subtitle"), this);
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet("color: #888; font-size: 12pt;");
    lay->addWidget(subtitle);

    auto* row = new QHBoxLayout;
    row->setSpacing(16);

    auto makeBtn = [this](const QString& title, const QString& desc) {
        auto* b = new QPushButton(title, this);
        b->setMinimumSize(200, 120);
        b->setToolTip(desc);
        return b;
    };

    auto* bW = makeBtn(T("start.writer"), T("start.writer.desc"));
    auto* bC = makeBtn(T("start.calc"),   T("start.calc.desc"));
    auto* bI = makeBtn(T("start.impress"),T("start.impress.desc"));
    row->addWidget(bW);
    row->addWidget(bC);
    row->addWidget(bI);
    lay->addLayout(row);

    auto* recentLabel = new QLabel(T("start.recent"), this);
    recentLabel->setStyleSheet("color: #888; margin-top: 10px;");
    lay->addWidget(recentLabel);

    m_recent = new QListWidget(this);
    lay->addWidget(m_recent, 1);

    connect(bW, &QPushButton::clicked, this, &StartPage::newWriterRequested);
    connect(bC, &QPushButton::clicked, this, &StartPage::newCalcRequested);
    connect(bI, &QPushButton::clicked, this, &StartPage::newImpressRequested);
    connect(m_recent, &QListWidget::itemDoubleClicked,
            this, [this](QListWidgetItem* it){ emit openRequested(it->text()); });
}