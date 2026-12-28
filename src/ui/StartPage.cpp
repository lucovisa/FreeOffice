#include "StartPage.hpp"
#include "core/i18n.hpp"
#include "ui/theme.hpp"
#include "core/PortableEnv.hpp"
#include "ui/NotificationPopup.hpp"
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFileDialog>
#include <QFrame>
#include <QSettings>
#include <QMouseEvent>
#include <QComboBox>
#include <QLineEdit>
#include <QFontComboBox>
#include <QCoreApplication>
#include <QCheckBox>
#include <QProcess>
#include <QDir>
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

QFrame* makeTile(const QString& name, const QString& desc,
                 std::function<void()> onClick, QWidget* parent) {
    auto* card = new ClickableFrame(parent);
    card->onClick = onClick;
    const bool dark = effectiveDark();
    card->setStyleSheet(dark
        ? "QFrame { background: #2d2d30; border: 1px solid #3c3c3c; border-radius: 8px; }"
          "QFrame:hover { border-color: #0078d4; background: #333337; }"
        : "QFrame { background: #ffffff; border: 1px solid #d0d0d0; border-radius: 8px; }"
          "QFrame:hover { border-color: #0078d4; background: #f0f8ff; }");
    card->setMinimumSize(180, 100);
    card->setCursor(Qt::PointingHandCursor);

    auto* lay = new QVBoxLayout(card);
    lay->setContentsMargins(12, 12, 12, 12);
    lay->setSpacing(4);

    auto* n = new QLabel(name, card);
    n->setStyleSheet(QString("font-size: 12pt; font-weight: bold; color: %1; border: none; background: transparent;")
                         .arg(dark ? "#d4d4d4" : "#1e1e1e"));
    n->setAttribute(Qt::WA_TransparentForMouseEvents);
    lay->addWidget(n);

    auto* d = new QLabel(desc, card);
    d->setStyleSheet(QString("font-size: 9pt; color: %1; border: none; background: transparent;")
                         .arg(dark ? "#888" : "#666"));
    d->setWordWrap(true);
    d->setAttribute(Qt::WA_TransparentForMouseEvents);
    lay->addWidget(d);

    return card;
}

}

StartPage::StartPage(QWidget* parent) : QWidget(parent) {
    auto* root = new QHBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto* nav = new QListWidget(this);
    nav->setFixedWidth(200);
    nav->setFrameShape(QFrame::NoFrame);
    nav->addItem(T("start.nav.home"));
    nav->addItem(T("start.nav.settings"));
    root->addWidget(nav);

    m_contentStack = new QStackedWidget(this);
    root->addWidget(m_contentStack, 1);

    auto* homePage = new QWidget;
    auto* hLay = new QVBoxLayout(homePage);
    hLay->setContentsMargins(24, 24, 24, 24);
    hLay->setSpacing(16);

    auto* title = new QLabel(T("start.title"), homePage);
    title->setStyleSheet("font-size: 24pt; font-weight: bold;");
    hLay->addWidget(title);

    auto* grid = new QGridLayout;
    grid->setSpacing(12);

    auto add = [&](int r, int c, const QString& name, const QString& desc, std::function<void()> fn) {
        grid->addWidget(makeTile(name, desc, fn, homePage), r, c);
    };

    add(0, 0, T("start.doc"),   T("start.doc.desc"),   [this]{ emit newDocumentRequested(); });
    add(0, 1, T("start.sheet"), T("start.sheet.desc"), [this]{ emit newSpreadsheetRequested(); });
    add(0, 2, T("start.pres"),  T("start.pres.desc"),  [this]{ emit newPresentationRequested(); });

    add(1, 0, T("start.calendar"), T("start.calendar.desc"), [this]{ emit newCalendarRequested(); });
    add(1, 1, T("start.note"),     T("start.note.desc"),     [this]{ emit newNoteRequested(); });
    add(1, 2, T("start.server"),   T("start.server.desc"),   [this]{ emit newServerRequested(); });

    add(2, 0, T("start.forms"),   T("start.forms.desc"),   [this]{ emit newFormsRequested(); });
    add(2, 1, T("start.planner"), T("start.planner.desc"), [this]{ emit newPlannerRequested(); });
    add(2, 2, T("start.loop"),    T("start.loop.desc"),    [this]{ emit newLoopRequested(); });

    add(3, 0, T("start.lists"),     T("start.lists.desc"),     [this]{ emit newListsRequested(); });
    add(3, 1, T("start.mail"),      T("start.mail.desc"),      [this]{ emit newMailRequested(); });
    add(3, 2, T("start.passwords"), T("start.passwords.desc"), [this]{ emit newPasswordManagerRequested(); });

    hLay->addLayout(grid);

    auto* recentTitle = new QLabel(T("start.recent"), homePage);
    recentTitle->setStyleSheet("font-weight: bold; font-size: 12pt;");
    hLay->addWidget(recentTitle);

    m_recent = new QListWidget(homePage);
    hLay->addWidget(m_recent, 1);

    m_contentStack->addWidget(homePage);

    // Настройки
    auto* settingsPage = new QWidget;
    auto* sLay = new QVBoxLayout(settingsPage);
    sLay->setContentsMargins(36, 36, 36, 36);
    sLay->setSpacing(12);

    auto* sTitle = new QLabel(T("start.nav.settings"), settingsPage);
    sTitle->setStyleSheet("font-size: 20pt; font-weight: bold;");
    sLay->addWidget(sTitle);

    // Тема
    auto* themeRow = new QHBoxLayout;
    themeRow->addWidget(new QLabel(T("view.theme") + ":"));
    m_themeCombo = new QComboBox(settingsPage);
    m_themeCombo->addItem(T("view.theme.auto"), "auto");
    m_themeCombo->addItem(T("view.theme.light"), "light");
    m_themeCombo->addItem(T("view.theme.dark"), "dark");
    for (const QString& name : availableCustomThemes(QCoreApplication::applicationDirPath()))
        m_themeCombo->addItem(name, name);
    QSettings st("FreeOffice", "FreeOffice");
    int themeIdx = m_themeCombo->findData(st.value("ui/theme", "auto").toString());
    if (themeIdx >= 0) m_themeCombo->setCurrentIndex(themeIdx);
    themeRow->addWidget(m_themeCombo);
    themeRow->addStretch();
    sLay->addLayout(themeRow);

    // Язык
    auto* langRow = new QHBoxLayout;
    langRow->addWidget(new QLabel(T("view.language") + ":"));
    m_langCombo = new QComboBox(settingsPage);
    m_langCombo->addItem(T("view.language.auto"), "auto");
    for (const QString& code : I18n::instance().languages())
        m_langCombo->addItem(I18n::instance().langName(code), code);
    int langIdx = m_langCombo->findData(st.value("ui/language", "auto").toString());
    if (langIdx >= 0) m_langCombo->setCurrentIndex(langIdx);
    langRow->addWidget(m_langCombo);
    langRow->addStretch();
    sLay->addLayout(langRow);

    // Шрифт
    auto* fontRow = new QHBoxLayout;
    fontRow->addWidget(new QLabel(T("settings.font")));
    auto* fontCombo = new QFontComboBox(settingsPage);
    fontCombo->setCurrentFont(QFont(st.value("ui/fontFamily", "Noto Sans").toString()));
    fontRow->addWidget(fontCombo);
    fontRow->addStretch();
    sLay->addLayout(fontRow);

    // Авто-блокировка
    auto* autolockRow = new QHBoxLayout;
    autolockRow->addWidget(new QLabel(T("settings.autolock")));
    auto* autolockEdit = new QLineEdit(st.value("security/autoLockMin", 5).toString(), settingsPage);
    autolockRow->addWidget(autolockEdit);
    autolockRow->addStretch();
    sLay->addLayout(autolockRow);

    // Версия и обновления
    auto* versionLabel = new QLabel("Version: 0.1.0", settingsPage);
    versionLabel->setStyleSheet("color: #888;");
    sLay->addWidget(versionLabel);

    auto* autoUpdateRow = new QHBoxLayout;
    auto* autoUpdateCheck = new QCheckBox("Auto-update", settingsPage);
    autoUpdateCheck->setChecked(st.value("updates/autoCheck", true).toBool());
    autoUpdateRow->addWidget(autoUpdateCheck);

    auto* updateDaysEdit = new QLineEdit(st.value("updates/days", 7).toString(), settingsPage);
    updateDaysEdit->setMaximumWidth(60);
    updateDaysEdit->setEnabled(autoUpdateCheck->isChecked());
    autoUpdateRow->addWidget(new QLabel("days:"));
    autoUpdateRow->addWidget(updateDaysEdit);
    autoUpdateRow->addStretch();
    sLay->addLayout(autoUpdateRow);

    auto* updateBtn = new QPushButton("Check for updates", settingsPage);
    sLay->addWidget(updateBtn);

    // Автозагрузка
    auto* autostartRow = new QHBoxLayout;
    auto* autostartCheck = new QCheckBox("Start with system", settingsPage);
    autostartCheck->setChecked(QFile::exists(QDir::homePath() + "/.config/autostart/freeoffice.desktop"));
    autostartRow->addWidget(autostartCheck);
    autostartRow->addStretch();
    sLay->addLayout(autostartRow);

    auto* envLabel = new QLabel(T("settings.env") + " " + PortableEnv::instance().path(), settingsPage);
    envLabel->setStyleSheet("color: #888;");
    sLay->addWidget(envLabel);

    sLay->addStretch();

    // «О программе» в самом низу
    auto* aboutLabel = new QLabel(T("dialog.about.text"), settingsPage);
    aboutLabel->setWordWrap(true);
    aboutLabel->setTextFormat(Qt::RichText);
    aboutLabel->setStyleSheet("color: #888; font-size: 9pt;");
    sLay->addWidget(aboutLabel);

    m_contentStack->addWidget(settingsPage);

    connect(nav, &QListWidget::currentRowChanged, this, [this](int row){
        m_contentStack->setCurrentIndex(row == 0 ? 0 : 1);
    });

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
    connect(autolockEdit, &QLineEdit::textChanged, this, [](const QString& t){
        QSettings s("FreeOffice", "FreeOffice");
        s.setValue("security/autoLockMin", t.toInt());
    });
    connect(autoUpdateCheck, &QCheckBox::toggled, this, [updateDaysEdit](bool on){
        QSettings s("FreeOffice", "FreeOffice");
        s.setValue("updates/autoCheck", on);
        updateDaysEdit->setEnabled(on);
    });
    connect(updateDaysEdit, &QLineEdit::textChanged, this, [](const QString& t){
        QSettings s("FreeOffice", "FreeOffice");
        s.setValue("updates/days", t.toInt());
    });
    connect(updateBtn, &QPushButton::clicked, this, [this](){
        new NotificationPopup("Checking for updates...", this);
    });
    connect(autostartCheck, &QCheckBox::toggled, this, [](bool on){
        const QString path = QDir::homePath() + "/.config/autostart/freeoffice.desktop";
        if (on) {
            QDir().mkpath(QDir::homePath() + "/.config/autostart");
            QFile f(path);
            if (f.open(QIODevice::WriteOnly)) {
                f.write("[Desktop Entry]\nType=Application\nName=FreeOffice\n"
                        "Exec=sh -c 'cd \"$(dirname \"%k\")\" && ./freeoffice.sh'\n"
                        "Terminal=false\nX-GNOME-Autostart-enabled=true\n");
            }
        } else {
            QFile::remove(path);
        }
    });

    connect(m_recent, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* it){
        emit openRequested(it->text());
    });
}

void StartPage::onOpenFileClicked() {
    auto path = QFileDialog::getOpenFileName(this, T("file.open"),
        {}, "Documents (*.odt *.ods *.odp *.docx)");
    if (!path.isEmpty()) emit openRequested(path);
}