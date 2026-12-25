#include "MainWindow.hpp"
#include "StartPage.hpp"
#include "Ribbon.hpp"
#include "theme.hpp"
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
#include <QFileInfo>
#include <QMessageBox>
#include <QStatusBar>
#include <QApplication>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("FreeOffice");
    resize(1280, 800);
    qApp->setStyleSheet(freeOfficeStyle());

    // меню
    auto* fileMenu = menuBar()->addMenu("Файл");
    fileMenu->addAction("Новый Writer",   this, &MainWindow::newWriter,   QKeySequence("Ctrl+N"));
    fileMenu->addAction("Новый Calc",     this, &MainWindow::newCalc,     QKeySequence("Ctrl+Shift+N"));
    fileMenu->addAction("Новый Impress",  this, &MainWindow::newImpress);
    fileMenu->addSeparator();
    fileMenu->addAction("Открыть...",     this, &MainWindow::onOpen,     QKeySequence("Ctrl+O"));
    fileMenu->addAction("Сохранить",      this, &MainWindow::onSave,     QKeySequence("Ctrl+S"));
    fileMenu->addAction("Сохранить как...", this, &MainWindow::onSaveAs, QKeySequence("Ctrl+Shift+S"));
    fileMenu->addSeparator();
    fileMenu->addAction("Выход", this, &QWidget::close, QKeySequence("Ctrl+Q"));

    auto* helpMenu = menuBar()->addMenu("Справка");
    helpMenu->addAction("О программе", this, &MainWindow::onAbout);

    // центральный виджет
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
    m_tabs->addTab(m_start, "Начало");
    lay->addWidget(m_tabs, 1);

    setCentralWidget(central);
    statusBar()->showMessage("Готов");

    connect(rib, &Ribbon::newClicked,  this, &MainWindow::newWriter);
    connect(rib, &Ribbon::openClicked, this, &MainWindow::onOpen);
    connect(rib, &Ribbon::saveClicked, this, &MainWindow::onSave);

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
        QMessageBox::warning(this, "Ошибка", "Не могу открыть: " + path);
        return;
    }
    auto* view = viewFor(doc);
    if (!view) return;
    addTab(view, doc, QFileInfo(path).fileName());
    statusBar()->showMessage("Открыт: " + path, 3000);
}

void MainWindow::newWriter() {
    auto* d = new WriterDocument;
    addTab(new WriterView(d), d, "Без имени");
}

void MainWindow::newCalc() {
    auto* d = new CalcDocument;
    addTab(new CalcView(d), d, "Без имени");
}

void MainWindow::newImpress() {
    auto* d = new ImpressDocument;
    addTab(new ImpressView(d), d, "Без имени");
}

void MainWindow::onOpen() {
    auto path = QFileDialog::getOpenFileName(this, "Открыть",
        {}, "Документы (*.odt *.ods *.odp *.docx)");
    if (!path.isEmpty()) openFile(path);
}

void MainWindow::onSave() {
    auto* w = m_tabs->currentWidget();
    if (!w || w == m_start) return;
    auto* doc = docFor(w);
    if (!doc) return;
    if (doc->filePath().isEmpty()) { onSaveAs(); return; }
    if (!doc->save(doc->filePath()))
        QMessageBox::warning(this, "Ошибка", "Не удалось сохранить");
    else
        statusBar()->showMessage("Сохранено: " + doc->filePath(), 3000);
}

void MainWindow::onSaveAs() {
    auto* w = m_tabs->currentWidget();
    if (!w || w == m_start) return;
    auto* doc = docFor(w);
    if (!doc) return;

    QString filter;
    QString suffix;
    if (doc->type() == "writer")  { filter = "ODF Text (*.odt)";  suffix = "odt"; }
    if (doc->type() == "calc")    { filter = "ODF Sheet (*.ods)"; suffix = "ods"; }
    if (doc->type() == "impress") { filter = "ODF Pres (*.odp)";  suffix = "odp"; }

    auto path = QFileDialog::getSaveFileName(this, "Сохранить как", {}, filter);
    if (path.isEmpty()) return;
    if (QFileInfo(path).suffix().isEmpty()) path += "." + suffix;

    if (!doc->save(path)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось сохранить");
        return;
    }
    int idx = m_tabs->indexOf(w);
    if (idx >= 0) m_tabs->setTabText(idx, QFileInfo(path).fileName());
    statusBar()->showMessage("Сохранено: " + path, 3000);
}

void MainWindow::onAbout() {
    QMessageBox::about(this, "О FreeOffice",
        "<b>FreeOffice 0.1.0</b><br>"
        "Свободный офисный пакет для Linux и Android<br>"
        "Лицензия: GPLv3");
}