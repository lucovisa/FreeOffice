#include "MainWindow.hpp"
#include "StartPage.hpp"
#include "Ribbon.hpp"
#include "ui/theme.hpp"
#include "ui/NotificationPopup.hpp"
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
#include <QApplication>
#include <QSettings>
#include <QTextEdit>
#include <QIcon>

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

    auto* helpMenu = menuBar()->addMenu(T("menu.help"));
    helpMenu->addAction(T("dialog.about"), this, &MainWindow::onAbout);

    m_root = new QStackedWidget(this);
    setCentralWidget(m_root);

    m_start = new StartPage(this);
    m_tabs  = new QTabWidget(this);
    m_tabs->setTabsClosable(true);
    m_tabs->setDocumentMode(true);

    m_ribbon = new Ribbon(this);
    m_ribbon->hide();

    auto* docPage = new QWidget(this);
    auto* docLay = new QVBoxLayout(docPage);
    docLay->setContentsMargins(0, 0, 0, 0);
    docLay->setSpacing(0);
    docLay->addWidget(m_ribbon);
    docLay->addWidget(m_tabs, 1);

    m_root->addWidget(m_start);
    m_root->addWidget(docPage);
    m_root->setCurrentWidget(m_start);

    connect(m_ribbon, &Ribbon::newClicked,  this, &MainWindow::newDocument);
    connect(m_ribbon, &Ribbon::openClicked, this, &MainWindow::onOpen);
    connect(m_ribbon, &Ribbon::saveClicked, this, &MainWindow::onSave);
    connect(m_ribbon, &Ribbon::fontChanged, this, &MainWindow::onFontChanged);

    connect(m_start, &StartPage::newDocumentRequested,    this, &MainWindow::newDocument);
    connect(m_start, &StartPage::newSpreadsheetRequested, this, &MainWindow::newSpreadsheet);
    connect(m_start, &StartPage::newPresentationRequested,this, &MainWindow::newPresentation);
    connect(m_start, &StartPage::newCalendarRequested,    this, &MainWindow::newCalendar);
    connect(m_start, &StartPage::newNoteRequested,        this, &MainWindow::newNote);
    connect(m_start, &StartPage::newServerRequested,      this, &MainWindow::newServer);
    connect(m_start, &StartPage::newFormsRequested,       this, &MainWindow::newForms);
    connect(m_start, &StartPage::newPlannerRequested,     this, &MainWindow::newPlanner);
    connect(m_start, &StartPage::newLoopRequested,        this, &MainWindow::newLoop);
    connect(m_start, &StartPage::newListsRequested,       this, &MainWindow::newLists);
    connect(m_start, &StartPage::newMailRequested,        this, &MainWindow::newMail);
    connect(m_start, &StartPage::newPasswordManagerRequested, this, &MainWindow::newPasswordManager);
    connect(m_start, &StartPage::openRequested,           this, &MainWindow::openFile);
    connect(m_start, &StartPage::themeChanged,            this, &MainWindow::onThemeChanged);
    connect(m_start, &StartPage::languageChanged,         this, &MainWindow::onLanguageChanged);

    connect(m_tabs, &QTabWidget::currentChanged, this, [this](int){
        updateTabBarVisibility();
        auto* w = m_tabs->currentWidget();
        if (!w) { m_ribbon->setContext(""); return; }
        auto* doc = docFor(w);
        if (doc) m_ribbon->setContext(doc->type());
    });

    connect(m_tabs, &QTabWidget::tabCloseRequested, this, [this](int i){
        auto* w = m_tabs->widget(i);
        auto* doc = docFor(w);
        if (doc && !confirmClose(doc)) return;
        m_viewToDoc.remove(w);
        m_tabs->removeTab(i);
        w->deleteLater();
        if (m_tabs->count() == 0) {
            m_ribbon->setContext("");
            m_root->setCurrentWidget(m_start);
        }
        updateTabBarVisibility();
    });
}

void MainWindow::updateTabBarVisibility() {
    const bool onlyOne = (m_tabs->count() <= 1);
    m_tabs->tabBar()->setVisible(!onlyOne);
}

bool MainWindow::confirmClose(Document* doc) {
    if (!doc || !doc->isModified()) return true;
    const auto r = QMessageBox::warning(this, T("dialog.unsavedTitle"),
        T("dialog.unsavedText"),
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    if (r == QMessageBox::Cancel) return false;
    if (r == QMessageBox::Save) {
        if (doc->filePath().isEmpty()) onSaveAs();
        else doc->save(doc->filePath());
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
    m_root->setCurrentIndex(1);
    connect(doc, &Document::modifiedChanged, this, [this, view](bool mod){
        int idx = m_tabs->indexOf(view);
        if (idx < 0) return;
        QString t = m_tabs->tabText(idx);
        if (mod && !t.endsWith('*')) m_tabs->setTabText(idx, t + "*");
        if (!mod && t.endsWith('*')) m_tabs->setTabText(idx, t.chopped(1));
    });
    m_ribbon->setContext(doc->type());
    updateTabBarVisibility();
}

Document* MainWindow::docFor(QWidget* view) {
    return m_viewToDoc.value(view, nullptr);
}

void MainWindow::openFile(const QString& path) {
    auto* doc = DocumentManager::instance().open(path);
    if (!doc) {
        new NotificationPopup(T("dialog.cannotOpen") + " " + path, this);
        return;
    }
    auto* view = viewFor(doc);
    if (!view) return;
    addTab(view, doc, QFileInfo(path).fileName());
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
    addTab(view, d, title);
}

void MainWindow::newCalendar()    { openModule("calendar",    T("module.calendar")); }
void MainWindow::newNote()        { openModule("note",        T("module.note")); }
void MainWindow::newServer()      { openModule("server",      T("module.server")); }
void MainWindow::newForms()       { openModule("forms",       T("module.forms")); }
void MainWindow::newPlanner()     { openModule("planner",     T("module.planner")); }
void MainWindow::newLoop()        { openModule("loop",        T("module.loop")); }
void MainWindow::newLists()       { openModule("lists",       T("module.lists")); }

void MainWindow::newMail() {
    auto* view = new MailView(this);
    m_tabs->addTab(view, T("module.mail"));
    m_tabs->setCurrentWidget(view);
    m_root->setCurrentIndex(1);
    updateTabBarVisibility();
}

void MainWindow::newPasswordManager() {
    auto* view = new PasswordManager(this);
    m_tabs->addTab(view, T("module.passwords"));
    m_tabs->setCurrentWidget(view);
    m_root->setCurrentIndex(1);
    updateTabBarVisibility();
}

void MainWindow::onOpen() {
    auto path = QFileDialog::getOpenFileName(this, T("file.open"),
        {}, "Documents (*.odt *.ods *.odp *.docx)");
    if (!path.isEmpty()) openFile(path);
}

void MainWindow::onSave() {
    auto* w = m_tabs->currentWidget();
    if (!w) return;
    auto* doc = docFor(w);
    if (!doc) return;
    if (doc->filePath().isEmpty()) { onSaveAs(); return; }
    if (!doc->save(doc->filePath()))
        new NotificationPopup(T("dialog.cannotSave"), this);
}

void MainWindow::onSaveAs() {
    auto* w = m_tabs->currentWidget();
    if (!w) return;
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
        new NotificationPopup(T("dialog.cannotSave"), this);
        return;
    }
    int idx = m_tabs->indexOf(w);
    if (idx >= 0) m_tabs->setTabText(idx, QFileInfo(path).fileName());
}

void MainWindow::onAbout() {
    new NotificationPopup(T("dialog.about.text"), this);
}

void MainWindow::onThemeChanged(const QString& name) {
    QSettings s("FreeOffice", "FreeOffice");
    s.setValue("ui/theme", name);
    applyThemeWithName(QCoreApplication::applicationDirPath(), name);
}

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
    new NotificationPopup(T("dialog.langSaved"), this);
}