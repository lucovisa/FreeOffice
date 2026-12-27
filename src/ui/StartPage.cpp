#include "StartPage.hpp"
#include "core/i18n.hpp"
#include "ui/theme.hpp"
#include "core/PortableEnv.hpp"
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFileDialog>
#include <QFrame>
#include <QSettings>
#include <QMouseEvent>
#include <QComboBox>
#include <QLineEdit>
#include <QFontComboBox>
#include <functional>

namespace {

class ClickableFrame : public QFrame {
public:
    std::function<void()> onClick;
    using QFrame::QFrame;
protected:
    void mouseReleaseEvent(QMouseEvent* e) override {
        if (e->button() == Qt::LeftButton && onClick) onClick();
        QFrame::mouseReleaseEvent(e);
    }
};

}

StartPage::StartPage(QWidget* parent) : QWidget(parent) {
    auto* root = new QHBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto* nav = new QListWidget(this);
    nav->setFixedWidth(220);
    nav->setFrameShape(QFrame::NoFrame);
    nav->addItem(T("start.nav.home"));
    nav->addItem(T("start.nav.new"));
    nav->addItem(T("start.nav.open"));
    nav->addItem(T("start.nav.recent"));
    nav->addItem(T("start.nav.settings"));
    root->addWidget(nav);

    m_contentStack = new QStackedWidget(this);
    root->addWidget(m_contentStack, 1);

    auto* homePage = new QWidget;
    auto* hLay = new QVBoxLayout(homePage);
    hLay->setContentsMargins(36, 36, 36, 36);
    hLay->setSpacing(20);

    auto* title = new QLabel(T("start.title"), homePage);
    title->setStyleSheet("font-size: 26pt; font-weight: bold;");
    hLay->addWidget(title);

    auto* sub = new QLabel(T("start.subtitle"), homePage);
    sub->setStyleSheet("color: #888; font-size: 11pt;");
    hLay->addWidget(sub);

    auto* cardsRow = new QHBoxLayout;
    cardsRow->setSpacing(16);

    const bool dark = effectiveDark();
    const QString cardStyle = dark
        ? "QFrame { background: #2d2d30; border: 1px solid #3c3c3c; border-radius: 8px; }"
          "QFrame:hover { border-color: #0078d4; background: #333337; }"
        : "QFrame { background: #ffffff; border: 1px solid #d0d0d0; border-radius: 8px; }"
          "QFrame:hover { border-color: #0078d4; background: #f0f8ff; }";
    const QString nameColor = dark ? "#d4d4d4" : "#1e1e1e";
    const QString descColor = dark ? "#888" : "#666";

    auto createCard = [homePage, cardStyle, nameColor, descColor](
        const QString& name, const QString& desc, std::function<void()> onClick) {
        auto* card = new ClickableFrame(homePage);
        card->onClick = onClick;
        card->setStyleSheet(cardStyle);
        card->setMinimumSize(220, 140);
        card->setCursor(Qt::PointingHandCursor);

        auto* lay = new QVBoxLayout(card);
        lay->setContentsMargins(18, 18, 18, 18);
        lay->setSpacing(8);

        auto* n = new QLabel(name, card);
        n->setStyleSheet(QString("font-size: 14pt; font-weight: bold; color: %1; border: none; background: transparent;").arg(nameColor));
        n->setAttribute(Qt::WA_TransparentForMouseEvents);
        lay->addWidget(n);

        auto* d = new QLabel(desc, card);
        d->setStyleSheet(QString("font-size: 10pt; color: %1; border: none; background: transparent;").arg(descColor));
        d->setWordWrap(true);
        d->setAttribute(Qt::WA_TransparentForMouseEvents);
        lay->addWidget(d);

        return card;
    };

    auto* cardDoc = createCard(T("start.doc"), T("start.doc.desc"),
        [this]{ emit newDocumentRequested(); });
    auto* cardSheet = createCard(T("start.sheet"), T("start.sheet.desc"),
        [this]{ emit newSpreadsheetRequested(); });
    auto* cardPres = createCard(T("start.pres"), T("start.pres.desc"),
        [this]{ emit newPresentationRequested(); });

    cardsRow->addWidget(cardDoc);
    cardsRow->addWidget(cardSheet);
    cardsRow->addWidget(cardPres);
    hLay->addLayout(cardsRow);

    auto* openBtn = new QPushButton(T("file.open"), homePage);
    openBtn->setMinimumHeight(40);
    openBtn->setMaximumWidth(200);
    hLay->addWidget(openBtn);

    auto* recentTitle = new QLabel(T("start.recent"), homePage);
    recentTitle->setStyleSheet("font-weight: bold; font-size: 12pt; margin-top: 8px;");
    hLay->addWidget(recentTitle);

    m_recent = new QListWidget(homePage);
    hLay->addWidget(m_recent, 1);

    m_contentStack->addWidget(homePage);

    // настройки
    auto* settingsPage = new QWidget;
    auto* sLay = new QVBoxLayout(settingsPage);
    sLay->setContentsMargins(36, 36, 36, 36);
    sLay->setSpacing(12);

    auto* sTitle = new QLabel(T("start.nav.settings"), settingsPage);
    sTitle->setStyleSheet("font-size: 20pt; font-weight: bold;");
    sLay->addWidget(sTitle);

    auto* themeRow = new QHBoxLayout;
    themeRow->addWidget(new QLabel(T("view.theme") + ":"));
    m_themeCombo = new QComboBox(settingsPage);
    m_themeCombo->addItem(T("view.theme.auto"), "auto");
    m_themeCombo->addItem(T("view.theme.light"), "light");
    m_themeCombo->addItem(T("view.theme.dark"), "dark");

    // пользовательские темы из themes/
    const QString appDir = QCoreApplication::applicationDirPath();
    for (const QString& name : availableCustomThemes(appDir))
        m_themeCombo->addItem(name, name);

    QSettings st("FreeOffice", "FreeOffice");
    int themeIdx = m_themeCombo->findData(st.value("ui/theme", "auto").toString());
    if (themeIdx >= 0) m_themeCombo->setCurrentIndex(themeIdx);
    themeRow->addWidget(m_themeCombo);
    themeRow->addStretch();
    sLay->addLayout(themeRow);

    auto* langRow = new QHBoxLayout;
    langRow->addWidget(new QLabel(T("view.language") + ":"));
    m_langCombo = new QComboBox(settingsPage);
    m_langCombo->addItem("Auto", "auto");
    for (const QString& code : I18n::instance().languages())
        m_langCombo->addItem(I18n::instance().langName(code), code);
    int langIdx = m_langCombo->findData(st.value("ui/language", "auto").toString());
    if (langIdx >= 0) m_langCombo->setCurrentIndex(langIdx);
    langRow->addWidget(m_langCombo);
    langRow->addStretch();
    sLay->addLayout(langRow);

    auto* fontRow = new QHBoxLayout;
    fontRow->addWidget(new QLabel("Шрифт по умолчанию:"));
    auto* fontCombo = new QFontComboBox(settingsPage);
    fontCombo->setCurrentFont(QFont(st.value("ui/fontFamily", "Noto Sans").toString()));
    fontRow->addWidget(fontCombo);
    fontRow->addStretch();
    sLay->addLayout(fontRow);

    auto* envLabel = new QLabel("Портативный .env: " + PortableEnv::instance().path(), settingsPage);
    envLabel->setStyleSheet("color: #888;");
    sLay->addWidget(envLabel);

    sLay->addStretch();
    m_contentStack->addWidget(settingsPage);

    auto* recentPage = new QWidget;
    auto* rLay = new QVBoxLayout(recentPage);
    rLay->setContentsMargins(36, 36, 36, 36);
    auto* rTitle = new QLabel(T("start.recent"), recentPage);
    rTitle->setStyleSheet("font-size: 20pt; font-weight: bold;");
    rLay->addWidget(rTitle);
    m_fullRecent = new QListWidget(recentPage);
    rLay->addWidget(m_fullRecent, 1);
    m_contentStack->addWidget(recentPage);

    connect(nav, &QListWidget::currentRowChanged, this, [this](int row){
        switch (row) {
        case 0: m_contentStack->setCurrentIndex(0); break;
        case 1: m_contentStack->setCurrentIndex(0); break;
        case 2: onOpenFileClicked(); break;
        case 3: m_contentStack->setCurrentIndex(2); break;
        case 4: m_contentStack->setCurrentIndex(1); break;
        }
    });

    connect(openBtn, &QPushButton::clicked, this, &StartPage::onOpenFileClicked);

    connect(m_themeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int){
        emit themeChanged(m_themeCombo->currentData().toString());
    });
    connect(m_langCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int){
        emit languageChanged(m_langCombo->currentData().toString());
    });
    connect(fontCombo, &QFontComboBox::currentFontChanged, this, [](const QFont& f){
        QSettings s("FreeOffice", "FreeOffice");
        s.setValue("ui/fontFamily", f.family());
    });
    connect(m_recent, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* it){
        emit openRequested(it->text());
    });
    connect(m_fullRecent, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* it){
        emit openRequested(it->text());
    });

    if (dark) {
        nav->setStyleSheet(
            "QListWidget { border: none; border-right: 1px solid #3c3c3c; background: #252526; color: #d4d4d4; }"
            "QListWidget::item { padding: 14px 16px; font-size: 11pt; }"
            "QListWidget::item:selected { background: #094771; border-left: 3px solid #0078d4; color: #fff; }");
    } else {
        nav->setStyleSheet(
            "QListWidget { border: none; border-right: 1px solid #e0e0e0; background: #f3f3f3; color: #1e1e1e; }"
            "QListWidget::item { padding: 14px 16px; font-size: 11pt; }"
            "QListWidget::item:selected { background: #cce4f7; border-left: 3px solid #0078d4; color: #1e1e1e; }");
    }
}

void StartPage::onOpenFileClicked() {
    auto path = QFileDialog::getOpenFileName(this, T("file.open"),
        {}, "Documents (*.odt *.ods *.odp *.docx)");
    if (!path.isEmpty()) emit openRequested(path);
}