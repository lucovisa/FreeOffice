#include "MainWindow.hpp"
#include "StartPage.hpp"
#include "Ribbon.hpp"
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
#include <QFileInfo>
#include <QMessageBox>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("FreeOffice");
    resize(1200, 800);

    auto* central = new QWidget(this);
    auto* lay = new QVBoxLayout(central);
    lay->setContentsMargins(0,0,0,0);

    auto* rib = new Ribbon(central);
    lay->addWidget(rib);

    m_start = new StartPage(central);
    m_tabs  = new QTabWidget(central);
    m_tabs->setTabsClosable(true);
    m_tabs->addTab(m_start, "Start");
    lay->addWidget(m_tabs, 1);

    setCentralWidget(central);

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
        QMessageBox::warning(this, "Error", "Cannot open: " + path);
        return;
    }
    auto* view = viewFor(doc);
    if (!view) return;
    addTab(view, doc, QFileInfo(path).fileName());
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
    auto path = QFileDialog::getOpenFileName(this, "Open",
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
        QMessageBox::warning(this, "Error", "Save failed");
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

    auto path = QFileDialog::getSaveFileName(this, "Save As",
        {}, filter);
    if (path.isEmpty()) return;
    if (QFileInfo(path).suffix().isEmpty()) path += "." + suffix;

    if (!doc->save(path)) {
        QMessageBox::warning(this, "Error", "Save failed");
        return;
    }
    int idx = m_tabs->indexOf(w);
    if (idx >= 0) m_tabs->setTabText(idx, QFileInfo(path).fileName());
}