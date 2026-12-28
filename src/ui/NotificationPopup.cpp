#include "NotificationPopup.hpp"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QGraphicsDropShadowEffect>
#include <QApplication>

NotificationPopup::NotificationPopup(const QString& text, QWidget* parent)
    : QWidget(parent, Qt::SubWindow | Qt::FramelessWindowHint) {
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_TransparentForMouseEvents, false);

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
    if (parent) {
        const QRect pr = parent->rect();
        move(pr.center().x() - width() / 2, pr.bottom() - height() - 20);
    }

    QTimer::singleShot(4000, this, &QWidget::close);
    show();
}