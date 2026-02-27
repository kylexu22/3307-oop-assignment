#ifndef CREATEACCOUNTPAGE_H
#define CREATEACCOUNTPAGE_H

#include <QMainWindow>

namespace Ui {
class createAccountPage;
}

class InterfaceManager;

class createAccountPage : public QMainWindow
{
    Q_OBJECT

public:
    explicit createAccountPage(InterfaceManager *iface = nullptr, QWidget *parent = nullptr);
    ~createAccountPage();

private slots:
    void on_submitButton_clicked();

private:
    Ui::createAccountPage *ui;
    InterfaceManager *m_interfaceManager;
    bool m_isProcessing;  // Guard to prevent duplicate submissions
};

#endif // CREATEACCOUNTPAGE_H
