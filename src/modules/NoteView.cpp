#include "NoteView.hpp"
#include "ModuleDocument.hpp"
#include "ModuleHeader.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QListWidget>
#include <QTextEdit>
#include <QJsonArray>
#include <QJsonObject>

NoteView::NoteView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    lay->addWidget(makeModuleHeader("Note", this, [this]{ close(); }));

    auto* content = new QWidget(this);
    auto* cl = new QHBoxLayout(content);
    cl->setContentsMargins(16, 8, 16, 16);
    cl->setSpacing(8);

    auto* left = new QVBoxLayout;
    m_list = new QListWidget(this);
    left->addWidget(m_list, 1);
    auto* addBtn = new QPushButton("Новая заметка", this);
    left->addWidget(addBtn);

    auto* leftW = new QWidget(this);
    leftW->setLayout(left);
    leftW->setFixedWidth(240);
    cl->addWidget(leftW);

    m_editor = new QTextEdit(this);
    m_editor->setPlaceholderText("Текст заметки...");
    cl->addWidget(m_editor, 1);
    lay->addWidget(content, 1);

    QJsonArray notes = m_doc->data().value("notes").toArray();
    for (const auto& v : notes) {
        const auto obj = v.toObject();
        m_list->addItem(obj.value("title").toString());
    }
    if (m_list->count() > 0) m_list->setCurrentRow(0);

    auto saveNote = [this](int row) {
        if (row < 0) return;
        QJsonArray notes;
        for (int i = 0; i < m_list->count(); ++i) {
            QJsonObject o;
            o["title"] = m_list->item(i)->text();
            o["text"] = (i == row ? m_editor->toPlainText() : "");
            notes.append(o);
        }
        m_doc->data()["notes"] = notes;
        m_doc->setModified(true);
    };

    connect(addBtn, &QPushButton::clicked, this, [this](){
        const QString t = QString("Заметка %1").arg(m_list->count() + 1);
        m_list->addItem(t);
        m_doc->setModified(true);
        m_list->setCurrentRow(m_list->count() - 1);
    });
    connect(m_list, &QListWidget::currentRowChanged, this, [this](int row){
        if (row < 0) return;
        QJsonArray notes = m_doc->data().value("notes").toArray();
        QString text;
        if (row < notes.size())
            text = notes[row].toObject().value("text").toString();
        m_editor->blockSignals(true);
        m_editor->setPlainText(text);
        m_editor->blockSignals(false);
    });
    connect(m_editor, &QTextEdit::textChanged, this, [this](){
        int row = m_list->currentRow();
        if (row < 0) return;
        QJsonArray notes = m_doc->data().value("notes").toArray();
        while (notes.size() <= row) notes.append(QJsonObject{});
        QJsonObject o = notes[row].toObject();
        o["title"] = m_list->item(row)->text();
        o["text"] = m_editor->toPlainText();
        notes[row] = o;
        m_doc->data()["notes"] = notes;
        m_doc->setModified(true);
    });
}