#include "Ribbon.hpp"
#include <QToolBar>
#include <QAction>
#include <QVBoxLayout>

Ribbon::Ribbon(QWidget* parent) : QWidget(parent) {
    m_bar = new QToolBar(this);
    m_bar->setIconSize({20,20});
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0,0,0,0);
    lay->addWidget(m_bar);

    auto* aNew  = m_bar->addAction("New");
    auto* aOpen = m_bar->addAction("Open");
    auto* aSave = m_bar->addAction("Save");

    connect(aNew,  &QAction::triggered, this, &Ribbon::newClicked);
    connect(aOpen, &QAction::triggered, this, &Ribbon::openClicked);
    connect(aSave, &QAction::triggered, this, &Ribbon::saveClicked);
}