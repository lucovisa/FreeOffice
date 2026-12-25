#include "Ribbon.hpp"
#include <QToolBar>
#include <QAction>
#include <QVBoxLayout>

Ribbon::Ribbon(QWidget* parent) : QWidget(parent) {
    m_bar = new QToolBar(this);
    m_bar->setIconSize({22, 22});
    m_bar->setMovable(false);

    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->addWidget(m_bar);

    auto* aNew  = m_bar->addAction("Новый");
    auto* aOpen = m_bar->addAction("Открыть");
    auto* aSave = m_bar->addAction("Сохранить");
    m_bar->addSeparator();
    m_bar->addAction("Найти");
    m_bar->addAction("Печать");

    connect(aNew,  &QAction::triggered, this, &Ribbon::newClicked);
    connect(aOpen, &QAction::triggered, this, &Ribbon::openClicked);
    connect(aSave, &QAction::triggered, this, &Ribbon::saveClicked);
}