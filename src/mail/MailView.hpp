#pragma once
#include <QWidget>
class QLineEdit;
class QTextEdit;
class QPushButton;
class QSslSocket;

class MailView : public QWidget {
    Q_OBJECT
public:
    explicit MailView(QWidget* parent = nullptr);
private slots:
    void onSend();
    void onExit();
private:
    QLineEdit* m_host = nullptr;
    QLineEdit* m_port = nullptr;
    QLineEdit* m_user = nullptr;
    QLineEdit* m_pass = nullptr;
    QLineEdit* m_to = nullptr;
    QLineEdit* m_subject = nullptr;
    QTextEdit* m_body = nullptr;
    QPushButton* m_send = nullptr;
    QPushButton* m_exitBtn = nullptr;
    QSslSocket* m_sock = nullptr;
};