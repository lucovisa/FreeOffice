#include "ImpressView.hpp"
#include "ImpressDocument.hpp"
#include <QListWidget>
#include <QHBoxLayout>

ImpressView::ImpressView(ImpressDocument* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    m_list = new QListWidget(this);
    m_list->addItems(doc->slides);
    auto* lay = new QHBoxLayout(this);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->addWidget(m_list);
}