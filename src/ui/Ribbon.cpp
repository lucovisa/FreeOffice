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
    lay->setContentsMargins(6, 2, 6, 2);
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

QToolButton* bigBtn(const QString& text, QStyle::StandardPixmap icon) {
    auto* b = new QToolButton;
    b->setText(text);
    b->setIcon(b->style()->standardIcon(icon));
    b->setIconSize({24, 24});
    b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    b->setMinimumSize(72, 64);
    return b;
}

}

Ribbon::Ribbon(QWidget* parent) : QWidget(parent) {
    m_tabs = new QTabWidget(this);
    m_tabs->setObjectName("ribbonTabs");
    m_tabs->setTabPosition(QTabWidget::North);
    m_tabs->setDocumentMode(true);

    m_docTabIndex = m_tabs->addTab(makeDocumentTab(), T("ribbon.doc"));
    m_tabs->addTab(makeInsertTab(), T("ribbon.insert"));
    m_tabs->addTab(makeLayoutTab(), T("ribbon.layout"));
    m_tabs->addTab(makeReviewTab(), T("ribbon.review"));
    m_tabs->addTab(makeViewTab(),   T("ribbon.view"));

    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->addWidget(m_tabs);

    setMinimumHeight(120);
    setMaximumHeight(120);
}

void Ribbon::setContext(const QString& docType) {
    if (docType.isEmpty()) {
        hide();
        return;
    }
    show();
    const QString title = (docType == "spreadsheet") ? T("ribbon.sheet")
                        : (docType == "presentation") ? T("ribbon.pres")
                        : T("ribbon.doc");
    m_tabs->setTabText(m_docTabIndex, title);
}

QWidget* Ribbon::makeDocumentTab() {
    auto* w = new QWidget;
    auto* lay = new QHBoxLayout(w);
    lay->setContentsMargins(6, 4, 6, 4);
    lay->setSpacing(6);

    auto* bNew  = bigBtn(T("home.new"),  QStyle::SP_FileIcon);
    auto* bOpen = bigBtn(T("home.open"), QStyle::SP_DialogOpenButton);
    auto* bSave = bigBtn(T("home.save"), QStyle::SP_DialogSaveButton);
    lay->addWidget(makeGroup(T("menu.file"), {bNew, bOpen, bSave}));
    lay->addWidget(makeSep());

    m_fontCombo = new QFontComboBox(this);
    m_fontCombo->setMinimumWidth(150);
    m_sizeCombo = new QComboBox(this);
    for (int s : {8, 9, 10, 11, 12, 14, 16, 18, 20, 24, 28, 32, 48, 72})
        m_sizeCombo->addItem(QString::number(s), s);
    m_sizeCombo->setCurrentText("12");
    m_sizeCombo->setMinimumWidth(55);

    auto* fontBox = new QWidget;
    auto* fl = new QHBoxLayout(fontBox);
    fl->setContentsMargins(0,0,0,0);
    fl->setSpacing(4);
    fl->addWidget(m_fontCombo);
    fl->addWidget(m_sizeCombo);
    lay->addWidget(makeGroup(T("ribbon.font"), {fontBox}));
    lay->addWidget(makeSep());

    auto* bBold = bigBtn(T("home.bold"),      QStyle::SP_FileDialogDetailedView);
    auto* bItalic = bigBtn(T("home.italic"),  QStyle::SP_FileDialogListView);
    auto* bUnderline = bigBtn(T("home.underline"), QStyle::SP_FileDialogInfoView);
    lay->addWidget(makeGroup(T("menu.format"), {bBold, bItalic, bUnderline}));
    lay->addWidget(makeSep());

    auto* bLeft = bigBtn(T("home.alignLeft"),    QStyle::SP_ArrowLeft);
    auto* bCenter = bigBtn(T("home.alignCenter"),QStyle::SP_ArrowUp);
    auto* bRight = bigBtn(T("home.alignRight"),  QStyle::SP_ArrowRight);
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

    auto emitFont = [this]() {
        emit fontChanged(m_fontCombo->currentFont().family(),
                         m_sizeCombo->currentData().toInt());
    };
    connect(m_fontCombo, &QFontComboBox::currentFontChanged, this,
            [emitFont](const QFont&){ emitFont(); });
    connect(m_sizeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [emitFont](int){ emitFont(); });

    return w;
}

QWidget* Ribbon::makeInsertTab() {
    auto* w = new QWidget;
    auto* lay = new QHBoxLayout(w);
    lay->setContentsMargins(6, 4, 6, 4);
    lay->setSpacing(6);

    auto* bTable = bigBtn(T("insert.table"), QStyle::SP_FileDialogContentsView);
    auto* bImage = bigBtn(T("insert.image"), QStyle::SP_FileDialogStart);
    auto* bLink  = bigBtn(T("insert.link"),  QStyle::SP_ComputerIcon);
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

    m_pageCombo = new QComboBox(this);
    m_pageCombo->addItem("A4", "A4");
    m_pageCombo->addItem("A3", "A3");
    m_pageCombo->addItem("A5", "A5");
    m_pageCombo->addItem("Letter", "Letter");
    m_pageCombo->addItem("Legal", "Legal");
    m_pageCombo->setMinimumWidth(100);
    lay->addWidget(makeGroup(T("ribbon.page"), {m_pageCombo}));
    lay->addWidget(makeSep());

    auto* bSlide = bigBtn(T("insert.slide"), QStyle::SP_FileDialogNewFolder);
    lay->addWidget(makeGroup(T("ribbon.layout"), {bSlide}));
    lay->addStretch();

    connect(bSlide, &QToolButton::clicked, this, &Ribbon::newSlideClicked);
    connect(m_pageCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int){ emit pageFormatChanged(m_pageCombo->currentData().toString()); });
    return w;
}

QWidget* Ribbon::makeReviewTab() {
    auto* w = new QWidget;
    auto* lay = new QHBoxLayout(w);
    lay->setContentsMargins(6, 4, 6, 4);
    lay->setSpacing(6);

    auto* bSpell = bigBtn(T("review.spell"), QStyle::SP_DialogApplyButton);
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
    lay->addStretch();
    return w;
}