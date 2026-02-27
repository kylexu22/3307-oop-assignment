// ui/loginpage.h
#ifndef LOGINPAGE_H
#define LOGINPAGE_H

#include <QWidget>

class QLineEdit;
class QLabel;
class InterfaceManager;

class LoginPage : public QWidget
{
    Q_OBJECT
public:
    explicit LoginPage(InterfaceManager *iface, QWidget *parent = nullptr);

private slots:
    void onLoginClicked();
    void onCreateAccountClicked();

private:
    InterfaceManager *m_iface;
    QLineEdit *m_emailEdit;
    QLineEdit *m_passwordEdit;
    QLabel *m_statusLabel;
};

#endif // LOGINPAGE_H
