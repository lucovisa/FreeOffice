#include "CalendarView.hpp"
#include "ModuleDocument.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QCalendarWidget>
#include <QListWidget>
#include <QJsonArray>
#include <QJsonObject>
#include <QDate>

CalendarView::CalendarView(ModuleDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    // своя верхняя панель: навигация по датам
    auto* top = new QHBoxLayout;
    top->setContentsMargins(12, 8, 12, 8);
    auto* btnToday = new QPushButton("Сегодня", this);
    auto* btnPrev  = new QPushButton("‹", this);
    auto* btnNext  = new QPushButton("›", this);
    top->addWidget(btnPrev);
    top->addWidget(btnToday);
    top->addWidget(btnNext);
    top->addStretch();
    lay->addLayout(top);

    auto* split = new QHBoxLayout;

    m_cal = new QCalendarWidget(this);
    m_cal->setGridVisible(true);
    split->addWidget(m_cal, 2);

    auto* right = new QVBoxLayout;
    m_events = new QListWidget(this);
    right->addWidget(m_events, 1);

    auto* addRow = new QHBoxLayout;
    auto* evInput = new QLineEdit(this);
    evInput->setPlaceholderText("Новое событие...");
    auto* addBtn = new QPushButton("Добавить", this);
    addRow->addWidget(evInput);
    addRow->addWidget(addBtn);
    right->addLayout(addRow);

    split->addLayout(right, 1);
    lay->addLayout(split, 1);

    auto reload = [this]() {
        m_events->clear();
        const QString key = m_cal->selectedDate().toString(Qt::ISODate);
        QJsonArray arr = m_doc->data().value("events").toObject().value(key).toArray();
        for (const auto& v : arr) m_events->addItem(v.toString());
    };
    connect(m_cal, &QCalendarWidget::selectionChanged, this, reload);
    connect(btnToday, &QPushButton::clicked, this, [this]{ m_cal->setSelectedDate(QDate::currentDate()); });
    connect(btnPrev, &QPushButton::clicked, this, [this]{ m_cal->showPreviousMonth(); });
    connect(btnNext, &QPushButton::clicked, this, [this]{ m_cal->showNextMonth(); });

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