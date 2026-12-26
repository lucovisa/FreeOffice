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

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(T("app.title"));
    setWindowIcon(QIcon(":/icon.svg"));
    resize(1280, 800);

    // применяем тему сразу при старте
    applyTheme();

    auto* fileMenu = menuBar()->addMenu(T("menu.file"));
    fileMenu->addAction(T("file.new"),    QKeySequence("Ctrl+N"),       this, &MainWindow::newWriter);
    fileMenu->addAction(T("file.open"),   QKeySequence("Ctrl+O"),       this, &MainWindow::onOpen);
    fileMenu->addAction(T("file.save"),   QKeySequence("Ctrl+S"),       this, &MainWindow::onSave);
    fileMenu->addAction(T("file.saveAs"), QKeySequence("Ctrl+Shift+S"), this, &MainWindow::onSaveAs);
    fileMenu->addSeparator();
    fileMenu->addAction(T("file.exit"),   QKeySequence("Ctrl+Q"),       this, &QWidget::close);

    auto* viewMenu = menuBar()->addMenu(T("menu.view"));
    viewMenu->addAction(T("view.theme.auto"),  this, &MainWindow::onThemeAuto);
    viewMenu->addAction(T("view.theme.light"), this, &MainWindow::onThemeLight);
    viewMenu->addAction(T("view.theme.dark"),  this, &MainWindow::onThemeDark);

    auto* helpMenu = menuBar()->addMenu(T("menu.help"));
    helpMenu->addAction(T("dialog.about"), this, &MainWindow::onAbout);

    auto* central = new QWidget(this);
    auto* lay = new QVBoxLayout(central);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    auto* rib = new Ribbon(central);
    lay->addWidget(rib);

    m_start = new StartPage(central);
    m_tabs  = new QTabWidget(central);
    m_tabs->setTabsClosable(true);
    m_tabs->setDocumentMode(true);
    m_tabs->addTab(m_start, T("ribbon.home"));
    m_tabs->tabBar()->setTabButton(0, QTabBar::RightSide, nullptr);
    m_tabs->tabBar()->setTabButton(0, QTabBar::LeftSide, nullptr);
    lay->addWidget(m_tabs, 1);

    setCentralWidget(central);
    statusBar()->showMessage(T("status.ready"));

    connect(rib, &Ribbon::newClicked,  this, &MainWindow::newWriter);
    connect(rib, &Ribbon::openClicked, this, &MainWindow::onOpen);
    connect(rib, &Ribbon::saveClicked, this, &MainWindow::onSave);
    connect(rib, &Ribbon::themeAutoClicked,  this, &MainWindow::onThemeAuto);
    connect(rib, &Ribbon::themeLightClicked, this, &MainWindow::onThemeLight);
    connect(rib, &Ribbon::themeDarkClicked,  this, &MainWindow::onThemeDark);
    connect(rib, &Ribbon::languageChanged,   this, &MainWindow::onLanguageChanged);
    connect(rib, &Ribbon::fontChanged,       this, &MainWindow::onFontChanged);

    connect(m_start, &StartPage::newWriterRequested,  this, &MainWindow::newWriter);
    connect(m_start, &StartPage::newCalcRequested,    this, &MainWindow::newCalc);
    connect(m_start, &StartPage::newImpressRequested, this, &MainWindow::newImpress);
    connect(m_start, &StartPage::openRequested,       this, &MainWindow::openFile);

    connect(m_tabs, &QTabWidget::tabCloseRequested, this, [this](int i){
        auto* w = m_tabs->widget(i);
        if (w == m_start) return;
        m_viewToDoc.remove(w);
        m_tabs->removeTab(i);
        w->deleteLater();
    });

    // применяем сохранённый шрифт из настроек
    QSettings s("FreeOffice", "FreeOffice");
    const QString fam = s.value("ui/fontFamily", "Noto Sans").toString();
    const int sz = s.value("ui/fontSize", 12).toInt();
    onFontChanged(fam, sz);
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

void MainWindow::newWriter() {
    auto* d = new WriterDocument;
    addTab(new WriterView(d), d, "Untitled");
}

void MainWindow::newCalc() {
    auto* d = new CalcDocument;
    addTab(new CalcView(d), d, "Untitled");
}

void MainWindow::newImpress() {
    auto* d = new ImpressDocument;
    addTab(new ImpressView(d), d, "Untitled");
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

void MainWindow::onThemeAuto() {
    QSettings s("FreeOffice", "FreeOffice");
    s.setValue("ui/theme", "auto");
    applyTheme();
}

void MainWindow::onThemeLight() {
    QSettings s("FreeOffice", "FreeOffice");
    s.setValue("ui/theme", "light");
    applyTheme();
}

void MainWindow::onThemeDark() {
    QSettings s("FreeOffice", "FreeOffice");
    s.setValue("ui/theme", "dark");
    applyTheme();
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
    QMessageBox::information(this, T("app.title"),
        "Language saved. Restart FreeOffice to apply.");
}