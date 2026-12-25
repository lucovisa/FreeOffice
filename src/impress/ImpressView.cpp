#include "ImpressView.hpp"
#include "ImpressDocument.hpp"
#include <QListWidget>
#include <QTextEdit>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>

ImpressView::ImpressView(ImpressDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    // левая панель со списком слайдов
    auto* left = new QVBoxLayout;
    auto* header = new QLabel("Слайды", this);
    left->addWidget(header);

    m_list = new QListWidget(this);
    left->addWidget(m_list, 1);

    auto* btnRow = new QHBoxLayout;
    auto* btnAdd = new QPushButton("+", this);
    auto* btnDel = new QPushButton("-", this);
    btnRow->addWidget(btnAdd);
    btnRow->addWidget(btnDel);
    left->addLayout(btnRow);

    // правая панель с редактором текста слайда
    m_edit = new QTextEdit(this);
    m_edit->setPlaceholderText("Текст слайда...");

    auto* lay = new QHBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->addLayout(left, 1);
    lay->addWidget(m_edit, 3);

    // заполняем список
    m_loading = true;
    for (int i = 0; i < doc->slides.size(); ++i)
        m_list->addItem(QString("Слайд %1").arg(i + 1));
    m_loading = false;

    if (doc->slides.isEmpty()) {
        doc->slides << "";
        m_list->addItem("Слайд 1");
    }
    m_list->setCurrentRow(0);

    connect(m_list, &QListWidget::currentRowChanged,
            this, &ImpressView::onSlideSelected);
    connect(m_edit, &QTextEdit::textChanged,
            this, &ImpressView::onTextChanged);
    connect(btnAdd, &QPushButton::clicked, this, &ImpressView::addSlide);
    connect(btnDel, &QPushButton::clicked, this, &ImpressView::removeSlide);
}

void ImpressView::onSlideSelected(int row) {
    if (m_loading || row < 0 || row >= m_doc->slides.size()) return;
    m_current = row;
    m_loading = true;
    m_edit->setPlainText(m_doc->slides[row]);
    m_loading = false;
}

void ImpressView::onTextChanged() {
    if (m_loading || m_current < 0) return;
    if (m_current < m_doc->slides.size()) {
        m_doc->slides[m_current] = m_edit->toPlainText();
        m_doc->setModified(true);
    }
}

void ImpressView::addSlide() {
    m_doc->slides << "";
    m_doc->setModified(true);
    m_loading = true;
    m_list->addItem(QString("Слайд %1").arg(m_doc->slides.size()));
    m_loading = false;
    m_list->setCurrentRow(m_doc->slides.size() - 1);
}

void ImpressView::removeSlide() {
    int row = m_list->currentRow();
    if (row < 0 || m_doc->slides.size() <= 1) return;
    m_doc->slides.removeAt(row);
    m_doc->setModified(true);
    m_loading = true;
    delete m_list->takeItem(row);
    // перенумеровать
    for (int i = 0; i < m_list->count(); ++i)
        m_list->item(i)->setText(QString("Слайд %1").arg(i + 1));
    m_loading = false;
    m_list->setCurrentRow(std::min(row, m_list->count() - 1));
}