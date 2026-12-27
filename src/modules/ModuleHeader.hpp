#pragma once
#include <QWidget>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

inline QWidget* makeModuleHeader(const QString& title, QWidget* parent, std::function<void()> onExit) {
    auto* w = new QWidget(parent);
    auto* lay = new QHBoxLayout(w);
    lay->setContentsMargins(16, 8, 16, 8);
    lay->setSpacing(8);
    auto* lbl = new QLabel(title, w);
    lbl->setStyleSheet("font-size: 16pt; font-weight: bold;");
    lay->addWidget(lbl);
    lay->addStretch();
    auto* btn = new QPushButton(QString::fromUtf8("Выход"), w);
    btn->setStyleSheet(
        "QPushButton { background: #c0392b; color: white; padding: 4px 12px; "
        "border-radius: 3px; border: none; font-weight: 600; }"
        "QPushButton:hover { background: #e74c3c; }");
    lay->addWidget(btn);
    QObject::connect(btn, &QPushButton::clicked, w, [onExit]{ onExit(); });
    return w;
}