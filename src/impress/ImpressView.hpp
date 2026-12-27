#pragma once
#include <QWidget>
class QListWidget;
class QTextEdit;
class ImpressDocument;

class ImpressView : public QWidget {
    Q_OBJECT
public:
    explicit ImpressView(ImpressDocument* doc, QWidget* parent = nullptr);
private slots:
    void onSlideSelected(int row);
    void onTextChanged();
    void addSlide();
    void removeSlide();
private:
    ImpressDocument* m_doc;
    QListWidget* m_list;
    QTextEdit* m_edit;
    QTextEdit* m_notes;
    int m_current = -1;
    bool m_loading = false;
};