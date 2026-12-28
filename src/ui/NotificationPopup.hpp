#pragma once
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QGraphicsDropShadowEffect>
#include <QScreen>
#include <QGuiApplication>
#include <QApplication>

class NotificationPopup : public QWidget {
    Q_OBJECT
public:
    explicit NotificationPopup(const QString& text, QWidget* parent = nullptr)
        : QWidget(parent, Qt::Popup | Qt::FramelessWindowHint) {
        setAttribute(Qt::WA_TranslucentBackground);
        auto* card = new QWidget(this);
        card->setStyleSheet(
            "QWidget { background: #2d2d30; color: #d4d4d4; border: 1px solid #3c3c3c; border-radius: 8px; }");
        auto* lay = new QHBoxLayout(card);
        lay->setContentsMargins(16, 12, 16, 12);
        auto* lbl = new QLabel(text, card);
        lbl->setStyleSheet("background: transparent; border: none;");
        lay->addWidget(lbl);
        auto* btn = new QPushButton("OK", card);
        btn->setStyleSheet(
            "QPushButton { background: #0078d4; color: white; padding: 4px 12px; border-radius: 3px; border: none; }");
        connect(btn, &QPushButton::clicked, this, &QWidget::close);
        lay->addWidget(btn);

        auto* outer = new QVBoxLayout(this);
        outer->setContentsMargins(8, 8, 8, 8);
        outer->addWidget(card);

        auto* shadow = new QGraphicsDropShadowEffect(this);
        shadow->setBlurRadius(20);
        shadow->setColor(Qt::black);
        shadow->setOffset(0, 4);
        card->setGraphicsEffect(shadow);

        adjustSize();
        const QRect screen = QGuiApplication::primaryScreen()->availableGeometry();
        move(screen.center().x() - width() / 2, screen.bottom() - height() - 60);

        QTimer::singleShot(4000, this, &QWidget::close);
        show();
    }
};
