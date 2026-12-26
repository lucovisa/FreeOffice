#include "Ribbon.hpp"
#include "core/i18n.hpp"
#include "ui/theme.hpp"
#include <QTabWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QToolButton>
#include <QFrame>
#include <QLabel>
#include <QComboBox>
#include <QFontComboBox>
#include <QStyle>

namespace {

QWidget* makeGroup(const QString& title, const QList<QWidget*>& items) {
    auto* g = new QWidget;
    auto* lay = new QVBoxLayout(g);
    lay->setContentsMargins(4, 2, 4, 2);
    lay->setSpacing(2);
    auto* row = new QHBoxLayout;
    row->setSpacing(4);
    for (QWidget* w : items) row->addWidget(w);
    lay->addLayout(row);
    auto* lbl = new QLabel(title);
    lbl->setAlignment(Qt::AlignCenter);
    lbl->setStyleSheet("color: #888; font-size: 8pt;");
    lay->addWidget(lbl);
    return g;
}

QFrame* makeSep() {
    auto* f = new QFrame;
    f->setFrameShape(QFrame::VLine);
    f->setStyleSheet("color: #d0d0d0;");
    return f;
}

QToolButton* bigBtn(const QString& text, const QString& glyph = {}) {
    auto* b = new QToolButton;
    b->setText((glyph.isEmpty() ? "" : glyph + " ") + text);
    b->setToolButtonStyle(Qt::ToolButtonTextOnly);
    b->setMinimumSize(68, 56);
    return b;
}

}

Ribbon::Ribbon(QWidget* parent) : QWidget(parent) {
    m_tabs = new QTabWidget(this);
    m_tabs->setObjectName("ribbonTabs");
    m_tabs->setTabPosition(QTabWidget::North);
    m_tabs->setDocumentMode(true);

    m_tabs->addTab(makeHomeTab(),   T("ribbon.home"));
    m_tabs->addTab(makeInsertTab(), T("ribbon.insert"));
    m_tabs->addTab(makeLayoutTab(), T("ribbon.layout"));
    m_tabs->addTab(makeReviewTab(), T("ribbon.review"));
    m_tabs->addTab(makeViewTab(),   T("ribbon.view"));

    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->addWidget(m_tabs);

    setMinimumHeight(116);
    setMaximumHeight(116);
}

QWidget* Ribbon::makeHomeTab() {
    auto* w = new QWidget;
    auto* lay = new QHBoxLayout(w);
    lay->setContentsMargins(6, 4, 6, 4);
    lay->setSpacing(6);

    auto* bNew  = bigBtn(T("home.new"));
    auto* bOpen = bigBtn(T("home.open"));
    auto* bSave = bigBtn(T("home.save"));
    lay->addWidget(makeGroup(T("menu.file"), {bNew, bOpen, bSave}));
    lay->addWidget(makeSep());

    // выбор шрифта и размера прямо на главной
    auto* fontCombo = new QFontComboBox(this);
    fontCombo->setMinimumWidth(150);
    auto* sizeCombo = new QComboBox(this);
    for (int s : {8, 9, 10, 11, 12, 14, 16, 18, 20, 24, 28, 32, 48, 72})
        sizeCombo->addItem(QString::number(s), s);
    sizeCombo->setCurrentText("12");
    sizeCombo->setMinimumWidth(55);

    auto* fontBox = new QWidget;
    auto* fl = new QHBoxLayout(fontBox);
    fl->setContentsMargins(0,0,0,0);
    fl->setSpacing(4);
    fl->addWidget(fontCombo);
    fl->addWidget(sizeCombo);
    lay->addWidget(makeGroup("Шрифт", {fontBox}));
    lay->addWidget(makeSep());

    auto* bBold = bigBtn(T("home.bold"));
    auto* bItalic = bigBtn(T("home.italic"));
    auto* bUnderline = bigBtn(T("home.underline"));
    lay->addWidget(makeGroup(T("menu.format"), {bBold, bItalic, bUnderline}));
    lay->addWidget(makeSep());

    auto* bLeft = bigBtn(T("home.alignLeft"));
    auto* bCenter = bigBtn(T("home.alignCenter"));
    auto* bRight = bigBtn(T("home.alignRight"));
    lay->addWidget(makeGroup(T("ribbon.layout"), {bLeft, bCenter, bRight}));
    lay->addStretch();

    connect(bNew,  &QToolButton::clicked, this, &Ribbon::newClicked);
    connect(bOpen, &QToolButton::clicked, this, &Ribbon::openClicked);
    connect(bSave, &QToolButton::clicked, this, &Ribbon::saveClicked);
    connect(bBold, &QToolButton::clicked, this, &Ribbon::boldClicked);
    connect(bItalic, &QToolButton::clicked, this, &Ribbon::italicClicked);
    connect(bUnderline, &QToolButton::clicked, this, &Ribbon::underlineClicked);
    connect(bLeft, &QToolButton::clicked, this, &Ribbon::alignLeftClicked);
    connect(bCenter, &QToolButton::clicked, this, &Ribbon::alignCenterClicked);
    connect(bRight, &QToolButton::clicked, this, &Ribbon::alignRightClicked);

    auto emitFont = [this, fontCombo, sizeCombo]() {
        emit fontChanged(fontCombo->currentFont().family(), sizeCombo->currentData().toInt());
    };
    connect(fontCombo, &QFontComboBox::currentFontChanged, this, [emitFont](const QFont&){ emitFont(); });
    connect(sizeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [emitFont](int){ emitFont(); });

    return w;
}

QWidget* Ribbon::makeInsertTab() {
    auto* w = new QWidget;
    auto* lay = new QHBoxLayout(w);
    lay->setContentsMargins(6, 4, 6, 4);
    lay->setSpacing(6);

    auto* bTable = bigBtn(T("insert.table"));
    auto* bImage = bigBtn(T("insert.image"));
    auto* bLink  = bigBtn(T("insert.link"));
    lay->addWidget(makeGroup(T("ribbon.insert"), {bTable, bImage, bLink}));
    lay->addStretch();

    connect(bTable, &QToolButton::clicked, this, &Ribbon::insertTableClicked);
    connect(bImage, &QToolButton::clicked, this, &Ribbon::insertImageClicked);
    connect(bLink,  &QToolButton::clicked, this, &Ribbon::insertLinkClicked);
    return w;
}

QWidget* Ribbon::makeLayoutTab() {
    auto* w = new QWidget;
    auto* lay = new QHBoxLayout(w);
    lay->setContentsMargins(6, 4, 6, 4);
    lay->setSpacing(6);

    auto* bSlide = bigBtn(T("insert.slide"));
    lay->addWidget(makeGroup(T("ribbon.layout"), {bSlide}));
    lay->addStretch();

    connect(bSlide, &QToolButton::clicked, this, &Ribbon::newSlideClicked);
    return w;
}

QWidget* Ribbon::makeReviewTab() {
    auto* w = new QWidget;
    auto* lay = new QHBoxLayout(w);
    lay->setContentsMargins(6, 4, 6, 4);
    lay->setSpacing(6);

    auto* bSpell = bigBtn(T("review.spell"));
    lay->addWidget(makeGroup(T("ribbon.review"), {bSpell}));
    lay->addStretch();

    connect(bSpell, &QToolButton::clicked, this, &Ribbon::spellCheckClicked);
    return w;
}

QWidget* Ribbon::makeViewTab() {
    auto* w = new QWidget;
    auto* lay = new QHBoxLayout(w);
    lay->setContentsMargins(6, 4, 6, 4);
    lay->setSpacing(6);

    auto* bAuto  = bigBtn(T("view.theme.auto"));
    auto* bLight = bigBtn(T("view.theme.light"));
    auto* bDark  = bigBtn(T("view.theme.dark"));
    lay->addWidget(makeGroup(T("view.theme"), {bAuto, bLight, bDark}));
    lay->addWidget(makeSep());

    auto* langCombo = new QComboBox(this);
    for (const QString& code : I18n::instance().languages())
        langCombo->addItem(I18n::instance().langName(code), code);
    int idx = langCombo->findData(I18n::instance().current());
    if (idx >= 0) langCombo->setCurrentIndex(idx);
    langCombo->setMinimumWidth(140);
    lay->addWidget(makeGroup(T("view.language"), {langCombo}));
    lay->addStretch();

    connect(bAuto,  &QToolButton::clicked, this, &Ribbon::themeAutoClicked);
    connect(bLight, &QToolButton::clicked, this, &Ribbon::themeLightClicked);
    connect(bDark,  &QToolButton::clicked, this, &Ribbon::themeDarkClicked);
    connect(langCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this, langCombo](int){ emit languageChanged(langCombo->currentData().toString()); });

    return w;
}