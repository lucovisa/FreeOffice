#include "MainWindow.hpp"
#include "StartPage.hpp"
#include "Ribbon.hpp"
#include "ui/theme.hpp"
#include "core/i18n.hpp"
#include "core/Document.hpp"
#include "core/DocumentManager.hpp"
#include "writer/WriterDocument.hpp"
#include "writer/WriterView.hpp"
#include "calc/CalcDocument.hpp"
#include "calc/CalcView.hpp"
#include "impress/ImpressDocument.hpp"
#include "impress/ImpressView.hpp"
#include "modules/ModuleDocument.hpp"
#include "modules/CalendarView.hpp"
#include "modules/NoteView.hpp"
#include "modules/ServerView.hpp"
#include "modules/FormsView.hpp"
#include "modules/PlannerView.hpp"
#include "modules/LoopView.hpp"
#include "modules/ListsView.hpp"
#include "mail/MailView.hpp"
#include "security/PasswordManager.hpp"
#include <QFileDialog>
#include <QVBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QTabBar>
#include <QFileInfo>
#include <QMessageBox>
#include <QStatusBar>
#include <QApplication>
#include <QSettings>
#include <QTextEdit>
#include <QIcon>
#include <QPushButton>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(T("app.title"));
    setWindowIcon(QIcon(":/icon.svg"));
    resize(1280, 800);

    applyTheme();

    auto* fileMenu = menuBar()->addMenu(T("menu.file"));
    fileMenu->addAction(T("file.new"),    QKeySequence("Ctrl+N"),       this, &MainWindow::newDocument);
    fileMenu->addAction(T("file.open"),   QKeySequence("Ctrl+O"),       this, &MainWindow::onOpen);
    fileMenu->addAction(T("file.save"),   QKeySequence("Ctrl+S"),       this, &MainWindow::onSave);
    fileMenu->addAction(T("file.saveAs"), QKeySequence("Ctrl+Shift+S"), this, &MainWindow::onSaveAs);
    fileMenu->addSeparator();
    fileMenu->addAction(T("file.exit"),   QKeySequence("Ctrl+Q"),       this, &QWidget::close);

    auto* appsMenu = menuBar()->addMenu("Apps");
    appsMenu->addAction("Calendar",     this, &MainWindow::newCalendar);
    appsMenu->addAction("Note",         this, &MainWindow::newNote);
    appsMenu->addAction("Server",       this, &MainWindow::newServer);
    appsMenu->addAction("Forms",        this, &MainWindow::newForms);
    appsMenu->addAction("Planner",      this, &MainWindow::newPlanner);
    appsMenu->addAction("Loop",         this, &MainWindow::newLoop);
    appsMenu->addAction("Lists",        this, &MainWindow::newLists);
    appsMenu->addSeparator();
    appsMenu->addAction("Mail",         this, &MainWindow::newMail);
    appsMenu->addAction("Password Manager", this, &MainWindow::newPasswordManager);

    auto* helpMenu = menuBar()->addMenu(T("menu.help"));
    helpMenu->addAction(T("dialog.about"), this, &MainWindow::onAbout);

    auto* central = new QWidget(this);
    auto* lay = new QVBoxLayout(central);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    m_ribbon = new Ribbon(central);
    lay->addWidget(m_ribbon);
    m_ribbon->hide();

    m_start = new StartPage(central);
    m_tabs  = new QTabWidget(central);
    m_tabs->setTabsClosable(true);
    m_tabs->setDocumentMode(true);
    m_tabs->addTab(m_start, T("start.title"));
    m_tabs->tabBar()->setTabButton(0, QTabBar::RightSide, nullptr);
    m_tabs->tabBar()->setTabButton(0, QTabBar::LeftSide, nullptr);
    lay->addWidget(m_tabs, 1);

    setCentralWidget(central);
    statusBar()->showMessage(T("status.ready"));

    connect(m_ribbon, &Ribbon::newClicked,  this, &MainWindow::newDocument);
    connect(m_ribbon, &Ribbon::openClicked, this, &MainWindow::onOpen);
    connect(m_ribbon, &Ribbon::saveClicked, this, &MainWindow::onSave);
    connect(m_ribbon, &Ribbon::fontChanged, this, &MainWindow::onFontChanged);

    connect(m_start, &StartPage::newDocumentRequested,    this, &MainWindow::newDocument);
    connect(m_start, &StartPage::newSpreadsheetRequested, this, &MainWindow::newSpreadsheet);
    connect(m_start, &StartPage::newPresentationRequested,this, &MainWindow::newPresentation);
    connect(m_start, &StartPage::openRequested,           this, &MainWindow::openFile);
    connect(m_start, &StartPage::themeAutoRequested,      this, &MainWindow::onThemeAuto);
    connect(m_start, &StartPage::themeLightRequested,     this, &MainWindow::onThemeLight);
    connect(m_start, &StartPage::themeDarkRequested,      this, &MainWindow::onThemeDark);
    connect(m_start, &StartPage::languageChanged,         this, &MainWindow::onLanguageChanged);
    connect(m_start, &StartPage::aboutRequested,          this, &MainWindow::onAbout);

    connect(m_tabs, &QTabWidget::currentChanged, this, [this](int){
        auto* w = m_tabs->currentWidget();
        if (w == m_start) { m_ribbon->setContext(""); return; }
        auto* doc = docFor(w);
        if (doc) m_ribbon->setContext(doc->type());
    });

    connect(m_tabs, &QTabWidget::tabCloseRequested, this, [this](int i){
        auto* w = m_tabs->widget(i);
        if (w == m_start) return;
        auto* doc = docFor(w);
        if (doc && !confirmClose(doc)) return;
        m_viewToDoc.remove(w);
        m_tabs->removeTab(i);
        w->deleteLater();
        if (m_tabs->currentWidget() == m_start)
            m_ribbon->setContext("");
    });
}

bool MainWindow::confirmClose(Document* doc) {
    if (!doc || !doc->isModified()) return true;
    const auto r = QMessageBox::warning(this, T("dialog.unsavedTitle"),
        T("dialog.unsavedText"),
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    if (r == QMessageBox::Cancel) return false;
    if (r == QMessageBox::Save) {
        if (doc->filePath().isEmpty()) {
            onSaveAs();
        } else {
            doc->save(doc->filePath());
        }
        return !doc->isModified();
    }
    return true;
}

QWidget* MainWindow::viewFor(Document* doc) {
    if (auto* w = qobject_cast<WriterDocument*>(doc))  return new WriterView(w);
    if (auto* c = qobject_cast<CalcDocument*>(doc))    return new CalcView(c);
    if (auto* i = qobject_cast<ImpressDocument*>(doc)) return new ImpressView(i);
    return nullptr;
}

void MainWindow::addTab(QWidget* view, Document* doc, const QString& title) {
    m_viewToDoc.insert(view, doc);
    m_tabs->addTab(view, title);
    m_tabs->setCurrentWidget(view);
    connect(doc, &Document::modifiedChanged, this, [this, view](bool mod){
        int idx = m_tabs->indexOf(view);
        if (idx < 0) return;
        QString t = m_tabs->tabText(idx);
        if (mod && !t.endsWith('*')) m_tabs->setTabText(idx, t + "*");
        if (!mod && t.endsWith('*')) m_tabs->setTabText(idx, t.chopped(1));
    });
    m_ribbon->setContext(doc->type());
}

Document* MainWindow::docFor(QWidget* view) {
    return m_viewToDoc.value(view, nullptr);
}

void MainWindow::openFile(const QString& path) {
    auto* doc = DocumentManager::instance().open(path);
    if (!doc) {
        QMessageBox::warning(this, T("dialog.error"), T("dialog.cannotOpen") + " " + path);
        return;
    }
    auto* view = viewFor(doc);
    if (!view) return;
    addTab(view, doc, QFileInfo(path).fileName());
    statusBar()->showMessage(T("status.saved") + ": " + path, 3000);
}

void MainWindow::newDocument() {
    auto* d = new WriterDocument;
    addTab(new WriterView(d), d, T("start.doc"));
}
void MainWindow::newSpreadsheet() {
    auto* d = new CalcDocument;
    addTab(new CalcView(d), d, T("start.sheet"));
}
void MainWindow::newPresentation() {
    auto* d = new ImpressDocument;
    addTab(new ImpressView(d), d, T("start.pres"));
}

void MainWindow::openModule(const QString& kind, const QString& title) {
    auto* d = new ModuleDocument(kind);
    QWidget* view = nullptr;
    if (kind == "calendar")   view = new CalendarView(d);
    else if (kind == "note")  view = new NoteView(d);
    else if (kind == "server")view = new ServerView(d);
    else if (kind == "forms") view = new FormsView(d);
    else if (kind == "planner")view = new PlannerView(d);
    else if (kind == "loop")  view = new LoopView(d);
    else if (kind == "lists") view = new ListsView(d);
    else view = new NoteView(d);

    auto* exitBtn = new QPushButton(QString::fromUtf8("Выход"), view);
    exitBtn->setStyleSheet(
        "QPushButton { background: #c0392b; color: white; padding: 4px 12px; "
        "border-radius: 3px; border: none; font-weight: 600; }"
        "QPushButton:hover { background: #e74c3c; }");
    connect(exitBtn, &QPushButton::clicked, this, [this, view](){
        int idx = m_tabs->indexOf(view);
        if (idx >= 0) emit m_tabs->tabCloseRequested(idx);
    });
    exitBtn->setParent(view);
    exitBtn->move(10, 10);
    exitBtn->show();
    exitBtn->raise();

    addTab(view, d, title);
}

void MainWindow::newCalendar()    { openModule("calendar",    "Calendar"); }
void MainWindow::newNote()        { openModule("note",        "Note"); }
void MainWindow::newServer()      { openModule("server",      "Server"); }
void MainWindow::newForms()       { openModule("forms",       "Forms"); }
void MainWindow::newPlanner()     { openModule("planner",     "Planner"); }
void MainWindow::newLoop()        { openModule("loop",        "Loop"); }
void MainWindow::newLists()       { openModule("lists",       "Lists"); }

void MainWindow::newMail() {
    auto* view = new MailView(this);
    auto* exitBtn = new QPushButton(QString::fromUtf8("Выход"), view);
    exitBtn->setStyleSheet(
        "QPushButton { background: #c0392b; color: white; padding: 4px 12px; "
        "border-radius: 3px; border: none; font-weight: 600; }"
        "QPushButton:hover { background: #e74c3c; }");
    connect(exitBtn, &QPushButton::clicked, this, [this, view](){
        int idx = m_tabs->indexOf(view);
        if (idx >= 0) m_tabs->removeTab(idx);
        view->deleteLater();
    });
    exitBtn->setParent(view);
    exitBtn->move(10, 10);
    exitBtn->show();
    exitBtn->raise();
    m_tabs->addTab(view, "Mail");
    m_tabs->setCurrentWidget(view);
}

void MainWindow::newPasswordManager() {
    auto* view = new PasswordManager(this);
    auto* exitBtn = new QPushButton(QString::fromUtf8("Выход"), view);
    exitBtn->setStyleSheet(
        "QPushButton { background: #c0392b; color: white; padding: 4px 12px; "
        "border-radius: 3px; border: none; font-weight: 600; }"
        "QPushButton:hover { background: #e74c3c; }");
    connect(exitBtn, &QPushButton::clicked, this, [this, view](){
        int idx = m_tabs->indexOf(view);
        if (idx >= 0) m_tabs->removeTab(idx);
        view->deleteLater();
    });
    exitBtn->setParent(view);
    exitBtn->move(10, 10);
    exitBtn->show();
    exitBtn->raise();
    m_tabs->addTab(view, "Password Manager");
    m_tabs->setCurrentWidget(view);
}

void MainWindow::onOpen() {
    auto path = QFileDialog::getOpenFileName(this, T("file.open"),
        {}, "Documents (*.odt *.ods *.odp *.docx)");
    if (!path.isEmpty()) openFile(path);
}

void MainWindow::onSave() {
    auto* w = m_tabs->currentWidget();
    if (!w || w == m_start) return;
    auto* doc = docFor(w);
    if (!doc) return;
    if (doc->filePath().isEmpty()) { onSaveAs(); return; }
    if (!doc->save(doc->filePath()))
        QMessageBox::warning(this, T("dialog.error"), T("dialog.cannotSave"));
    else
        statusBar()->showMessage(T("status.saved") + ": " + doc->filePath(), 3000);
}

void MainWindow::onSaveAs() {
    auto* w = m_tabs->currentWidget();
    if (!w || w == m_start) return;
    auto* doc = docFor(w);
    if (!doc) return;

    QString filter, suffix;
    if (doc->type() == "writer")  { filter = "ODF Text (*.odt)";  suffix = "odt"; }
    if (doc->type() == "calc")    { filter = "ODF Sheet (*.ods)"; suffix = "ods"; }
    if (doc->type() == "impress") { filter = "ODF Pres (*.odp)";  suffix = "odp"; }
    else                          { filter = "JSON (*.json)";     suffix = "json"; }

    auto path = QFileDialog::getSaveFileName(this, T("file.saveAs"), {}, filter);
    if (path.isEmpty()) return;
    if (QFileInfo(path).suffix().isEmpty()) path += "." + suffix;

    if (!doc->save(path)) {
        QMessageBox::warning(this, T("dialog.error"), T("dialog.cannotSave"));
        return;
    }
    int idx = m_tabs->indexOf(w);
    if (idx >= 0) m_tabs->setTabText(idx, QFileInfo(path).fileName());
}

void MainWindow::onAbout() {
    QMessageBox box(this);
    box.setWindowTitle(T("dialog.about"));
    box.setWindowIcon(QIcon(":/icon.svg"));
    box.setIconPixmap(QIcon(":/icon.svg").pixmap(64, 64));
    box.setTextFormat(Qt::RichText);
    box.setText(T("dialog.about.text"));
    box.exec();
}

void MainWindow::onThemeAuto()  { QSettings s("FreeOffice","FreeOffice"); s.setValue("ui/theme","auto");  applyTheme(); }
void MainWindow::onThemeLight() { QSettings s("FreeOffice","FreeOffice"); s.setValue("ui/theme","light"); applyTheme(); }
void MainWindow::onThemeDark()  { QSettings s("FreeOffice","FreeOffice"); s.setValue("ui/theme","dark");  applyTheme(); }

void MainWindow::onFontChanged(const QString& family, int size) {
    QSettings s("FreeOffice", "FreeOffice");
    s.setValue("ui/fontFamily", family);
    s.setValue("ui/fontSize", size);

    QFont f(family, size);
    for (int i = 0; i < m_tabs->count(); ++i) {
        auto* w = m_tabs->widget(i);
        if (auto* te = w->findChild<QTextEdit*>())
            te->setFont(f);
    }
}

void MainWindow::onLanguageChanged(const QString& code) {
    QSettings s("FreeOffice", "FreeOffice");
    s.setValue("ui/language", code);
    I18n::instance().setLanguage(code);
    QMessageBox::information(this, T("app.title"),
        "Language saved. Restart FreeOffice to apply.");
}