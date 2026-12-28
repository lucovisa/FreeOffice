#pragma once
#include <QWidget>
#include <QString>

class NotificationPopup : public QWidget {
    Q_OBJECT
public:
    explicit NotificationPopup(const QString& text, QWidget* parent = nullptr);
};