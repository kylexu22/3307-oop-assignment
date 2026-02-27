#include "settingspage.h"
#include "ui_settingspage.h"
#include "InterfaceManager.h"
#include "SideBar.h"
#include "core/User.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QTimer>
#include <QDebug>

SettingsPage::SettingsPage(InterfaceManager *iface, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::SettingsPage)
    , m_interfaceManager(iface)
    , m_notificationComboBox(nullptr)
    , m_saveNotificationButton(nullptr)
    , m_testNotificationButton(nullptr)
    , m_statusLabel(nullptr)
{
    ui->setupUi(this);
    setupWithSidebar(iface);
    resize(1000, 700);
}

SettingsPage::~SettingsPage()
{
    delete ui;
}

void SettingsPage::setupWithSidebar(InterfaceManager *iface)
{
    if (!iface) return;

    m_interfaceManager = iface;

    // Get the central widget content
    QWidget *content = this->takeCentralWidget();

    // Create wrapper widget for sidebar + content
    auto *wrapper = new QWidget(this);
    auto *layout = new QHBoxLayout(wrapper);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Left: sidebar
    auto *sidebar = new SideBar(iface, wrapper);
    layout->addWidget(sidebar);

    // Right: settings content
    layout->addWidget(content, 1);

    // Make wrapper the new central widget
    this->setCentralWidget(wrapper);

    // Load user data
    loadUserData();

    // Setup notification settings
    setupNotificationSettings();
}

void SettingsPage::loadUserData()
{
    if (!m_interfaceManager) {
        return;
    }

    User* currentUser = m_interfaceManager->getCurrentUser();
    if (currentUser) {
        // Load user data into UI fields
        ui->firstNameInput->setText(QString::fromStdString(currentUser->getFirstName()));
        ui->lastNameInput->setText(QString::fromStdString(currentUser->getLastName()));
        ui->usernameDisplay->setText(QString::fromStdString(currentUser->getUsername()));
        ui->emailDisplay->setText(QString::fromStdString(currentUser->getEmail()));
        if (m_statusLabel) {
            m_statusLabel->setText("");
        }
    }
}

void SettingsPage::setupNotificationSettings()
{
    if (!m_interfaceManager) return;

    // Get UI elements
    m_notificationComboBox = ui->notificationComboBox;
    m_saveNotificationButton = ui->saveNotificationButton;
    m_testNotificationButton = ui->testNotificationButton;
    m_statusLabel = ui->statusLabel;

    if (!m_notificationComboBox || !m_saveNotificationButton || !m_testNotificationButton) {
        qDebug() << "Notification UI elements not found";
        return;
    }

    // Clear and populate combo box
    m_notificationComboBox->clear();
    m_notificationComboBox->addItem("5 minutes before", 5);
    m_notificationComboBox->addItem("10 minutes before", 10);
    m_notificationComboBox->addItem("15 minutes before", 15);
    m_notificationComboBox->addItem("30 minutes before", 30);
    m_notificationComboBox->addItem("1 hour before", 60);
    m_notificationComboBox->addItem("2 hours before", 120);

    // Load current notification preference
    User* currentUser = m_interfaceManager->getCurrentUser();
    if (currentUser && m_notificationComboBox) {
        int minutes = currentUser->getNotificationMinutesBeforeCompletion();
        int index = m_notificationComboBox->findData(minutes);
        if (index >= 0) {
            m_notificationComboBox->setCurrentIndex(index);
        } else {
            m_notificationComboBox->setCurrentIndex(1); // Default to 10 minutes
        }
    }
}

void SettingsPage::on_saveNotificationSettings_clicked()
{
    if (!m_interfaceManager || !m_notificationComboBox) {
        QMessageBox::warning(this, "Error", "InterfaceManager not available.");
        return;
    }

    int minutes = m_notificationComboBox->currentData().toInt();
    bool success = m_interfaceManager->updateNotificationMinutes(minutes);

    if (success && m_statusLabel) {
        m_statusLabel->setStyleSheet("color: #10b981; font-size: 14px; padding: 4px 0px;");
        m_statusLabel->setText("Notification settings saved successfully!");

        QTimer::singleShot(3000, this, [this]() {
            if (m_statusLabel) {
                m_statusLabel->setText("");
            }
        });
    } else {
        QMessageBox::warning(this, "Error", "Failed to save notification settings.");
    }
}

void SettingsPage::on_testNotificationButton_clicked()
{
    if (m_interfaceManager) {
        m_interfaceManager->testNotification();
        QMessageBox::information(this, "Test Notification",
            "A test notification task has been created. If your notification settings allow, a popup should appear shortly.");
    }
}

void SettingsPage::on_saveNameButton_clicked()
{
    if (!m_interfaceManager) {
        QMessageBox::warning(this, "Error", "InterfaceManager not available.");
        return;
    }

    QString firstName = ui->firstNameInput->text().trimmed();
    QString lastName = ui->lastNameInput->text().trimmed();

    if (firstName.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "First name cannot be empty.");
        return;
    }

    bool firstNameSuccess = m_interfaceManager->updateFirstName(firstName.toStdString());
    bool lastNameSuccess = m_interfaceManager->updateLastName(lastName.toStdString());

    if (firstNameSuccess && lastNameSuccess) {
        if (m_statusLabel) {
            m_statusLabel->setStyleSheet("color: #10b981; font-size: 14px; padding: 4px 0px;");
            m_statusLabel->setText("Name updated successfully!");

            QTimer::singleShot(3000, this, [this]() {
                if (m_statusLabel) {
                    m_statusLabel->setText("");
                }
            });
        }
    } else {
        QMessageBox::warning(this, "Error", "Failed to update name.");
    }
}

void SettingsPage::on_changePasswordButton_clicked()
{
    if (!m_interfaceManager) {
        QMessageBox::warning(this, "Error", "InterfaceManager not available.");
        return;
    }

    bool ok;
    QString currentPassword = QInputDialog::getText(this, "Change Password",
                                                    "Enter current password:",
                                                    QLineEdit::Password, "", &ok);
    if (!ok || currentPassword.isEmpty()) {
        return;
    }

    QString newPassword = QInputDialog::getText(this, "Change Password",
                                                "Enter new password:",
                                                QLineEdit::Password, "", &ok);
    if (!ok || newPassword.isEmpty()) {
        return;
    }

    if (newPassword.length() < 6) {
        QMessageBox::warning(this, "Validation Error", "Password must be at least 6 characters long.");
        return;
    }

    QString confirmPassword = QInputDialog::getText(this, "Change Password",
                                                    "Confirm new password:",
                                                    QLineEdit::Password, "", &ok);
    if (!ok || confirmPassword.isEmpty()) {
        return;
    }

    if (newPassword != confirmPassword) {
        QMessageBox::warning(this, "Validation Error", "Passwords do not match.");
        return;
    }

    bool success = m_interfaceManager->changePassword(currentPassword.toStdString(), newPassword.toStdString());

    if (success && m_statusLabel) {
        m_statusLabel->setStyleSheet("color: #10b981; font-size: 14px; padding: 4px 0px;");
        m_statusLabel->setText("Password changed successfully!");

        QTimer::singleShot(3000, this, [this]() {
            if (m_statusLabel) {
                m_statusLabel->setText("");
            }
        });
    } else {
        if (m_statusLabel) {
            m_statusLabel->setStyleSheet("color: #ef4444; font-size: 14px; padding: 4px 0px;");
            m_statusLabel->setText("Failed to change password. Current password may be incorrect.");

            QTimer::singleShot(5000, this, [this]() {
                if (m_statusLabel) {
                    m_statusLabel->setText("");
                }
            });
        }
        QMessageBox::warning(this, "Error", "Failed to change password. Please verify your current password is correct.");
    }
}

