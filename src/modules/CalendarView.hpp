#pragma once
#include <QWidget>
class QCalendarWidget;
class QListWidget;
class QLineEdit;
class ModuleDocument;

class CalendarView : public QWidget {
    Q_OBJECT
public:
    explicit CalendarView(ModuleDocument* doc, QWidget* parent = nullptr);
private:
    ModuleDocument* m_doc;
    QCalendarWidget* m_cal;
    QListWidget* m_events;
};