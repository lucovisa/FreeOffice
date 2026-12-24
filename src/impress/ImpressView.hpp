#pragma once
#include <QWidget>
class QListWidget;
class ImpressDocument;

class ImpressView : public QWidget {
    Q_OBJECT
public:
    explicit ImpressView(ImpressDocument* doc, QWidget* parent = nullptr);
private:
    ImpressDocument* m_doc;
    QListWidget* m_list;
};