#include "CalendarView.hpp"
#include "ModuleDocument.hpp"
#include "ModuleHeader.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QCalendarWidget>
#include <QListWidget>
#include <QJsonArray>
#include <QJsonObject>

CalendarView::CalendarView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    lay->addWidget(makeModuleHeader("Calendar", this, [this]{ close(); }));

    auto* content = new QWidget(this);
    auto* cl = new QHBoxLayout(content);
    cl->setContentsMargins(16, 8, 16, 16);
    cl->setSpacing(8);

    m_cal = new QCalendarWidget(this);
    m_cal->setGridVisible(true);
    cl->addWidget(m_cal, 2);

    auto* right = new QVBoxLayout;
    right->addWidget(new QLabel("События выбранного дня", this));
    m_events = new QListWidget(this);
    right->addWidget(m_events, 1);

    auto* addRow = new QHBoxLayout;
    auto* evInput = new QLineEdit(this);
    evInput->setPlaceholderText("Новое событие...");
    auto* addBtn = new QPushButton("Добавить", this);
    addRow->addWidget(evInput);
    addRow->addWidget(addBtn);
    right->addLayout(addRow);

    cl->addLayout(right, 1);
    lay->addWidget(content, 1);

    auto reload = [this]() {
        m_events->clear();
        const QString key = m_cal->selectedDate().toString(Qt::ISODate);
        QJsonArray arr = m_doc->data().value("events").toObject().value(key).toArray();
        for (const auto& v : arr) m_events->addItem(v.toString());
    };
    connect(m_cal, &QCalendarWidget::selectionChanged, this, reload);

    connect(addBtn, &QPushButton::clicked, this, [this, evInput, reload](){
        const QString text = evInput->text().trimmed();
        if (text.isEmpty()) return;
        const QString key = m_cal->selectedDate().toString(Qt::ISODate);
        QJsonObject events = m_doc->data().value("events").toObject();
        QJsonArray arr = events.value(key).toArray();
        arr.append(text);
        events[key] = arr;
        m_doc->data()["events"] = events;
        m_doc->setModified(true);
        evInput->clear();
        reload();
    });

    reload();
}