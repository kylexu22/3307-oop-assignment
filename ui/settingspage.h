#ifndef SETTINGSPAGE_H
#define SETTINGSPAGE_H

#include <QMainWindow>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <QLineEdit>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>

namespace Ui {
class SettingsPage;
}

class InterfaceManager;

class SettingsPage : public QMainWindow
{
    Q_OBJECT

public:
    explicit SettingsPage(InterfaceManager *iface, QWidget *parent = nullptr);
    ~SettingsPage();

private slots:
    void on_saveNameButton_clicked();
    void on_changePasswordButton_clicked();
    void on_saveNotificationSettings_clicked();
    void on_testNotificationButton_clicked();

private:
    void loadUserData();
    void setupWithSidebar(InterfaceManager *iface);
    void setupNotificationSettings();
    void createAccountSection(QWidget* parent, QVBoxLayout* layout);
    void createNotificationSection(QWidget* parent, QVBoxLayout* layout);
    void createPasswordSection(QWidget* parent, QVBoxLayout* layout);

    Ui::SettingsPage *ui;
    InterfaceManager *m_interfaceManager;
    
    // Notification settings widgets
    QComboBox* m_notificationComboBox;
    QPushButton* m_saveNotificationButton;
    QPushButton* m_testNotificationButton;
    QLabel* m_statusLabel;
};

#endif // SETTINGSPAGE_H

