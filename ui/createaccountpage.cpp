#include "createaccountpage.h"
#include "ui_createaccountpage.h"
#include "InterfaceManager.h"
#include "core/User.h"
#include <QMessageBox>
#include <QTimer>
#include <QApplication>

createAccountPage::createAccountPage(InterfaceManager *iface, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::createAccountPage)
    , m_interfaceManager(iface)
    , m_isProcessing(false)
{
    ui->setupUi(this);
    
    // Note: Qt automatically connects slots named on_<objectName>_<signalName>()
    // So on_submitButton_clicked() is automatically connected - no manual connect needed
}

createAccountPage::~createAccountPage()
{
    delete ui;
}

void createAccountPage::on_submitButton_clicked()
{
    // Prevent duplicate submissions
    if (m_isProcessing) {
        return;
    }

    if (!m_interfaceManager) {
        QMessageBox::warning(this, "Error", "InterfaceManager not available.");
        return;
    }

    // Get form data
    QString firstName       = ui->firstNameInput->toPlainText().trimmed();
    QString lastName        = ui->lastNameInput->toPlainText().trimmed();
    QString username        = ui->usernameInput->toPlainText().trimmed();
    QString email           = ui->emailInput->toPlainText().trimmed();
    QString password        = ui->passwordInput->toPlainText().trimmed();
    QString confirmPassword = ui->confirmPasswordInput->toPlainText().trimmed();

    auto stripNewlines = [](QString s) {
        return s.replace("\n", "").replace("\r", "");
    };

    firstName       = stripNewlines(firstName);
    lastName        = stripNewlines(lastName);
    username        = stripNewlines(username);
    email           = stripNewlines(email).toLower();
    password        = stripNewlines(password);
    confirmPassword = stripNewlines(confirmPassword);

    // ===== Validation (NO m_isProcessing yet) =====
    if (firstName.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "First name cannot be empty.");
        return;
    }
    if (lastName.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Last name cannot be empty.");
        return;
    }
    if (username.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Username cannot be empty.");
        return;
    }
    if (email.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Email cannot be empty.");
        return;
    }
    if (password.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Password cannot be empty.");
        return;
    }
    if (password != confirmPassword) {
        QMessageBox::warning(this, "Validation Error", "Passwords do not match.");
        return;
    }
    if (password.length() < 6) {
        QMessageBox::warning(this, "Validation Error", "Password must be at least 6 characters long.");
        return;
    }

    // Only now do we mark as processing
    m_isProcessing = true;

    std::string usernameStr = username.toStdString();
    std::string firstNameStr = firstName.toStdString();
    std::string lastNameStr = lastName.toStdString();
    std::string emailStr    = email.toStdString();
    std::string passwordStr = password.toStdString();

    User* newUser = m_interfaceManager->createAccount(usernameStr, firstNameStr, lastNameStr, emailStr, passwordStr);

    if (newUser) {
        QMessageBox::information(this, "Success", "Account created successfully!");

        InterfaceManager* iface = m_interfaceManager;
        QTimer::singleShot(500, QApplication::instance(), [iface]() {
            if (iface) {
                iface->changePage("Login");
            }
        });
        // no need to reset m_isProcessing here; page will be closed or replaced
    } else {
        QMessageBox::warning(this, "Error", "Account creation failed. Username or email may already exist.");
        m_isProcessing = false;  // allow user to try again
    }
}
