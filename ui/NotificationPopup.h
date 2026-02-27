#ifndef NOTIFICATIONPOPUP_H
#define NOTIFICATIONPOPUP_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>

class Task;

/**
 * @brief Popup notification dialog for task reminders
 */
class NotificationPopup : public QDialog {
    Q_OBJECT

public:
    explicit NotificationPopup(Task* task, QWidget* parent = nullptr);
    explicit NotificationPopup(Task* task, const QString& title, const QString& message, QWidget* parent = nullptr);
    ~NotificationPopup();

private slots:
    void onDismiss();
    void onViewTask();

private:
    Task* m_task;
    QTimer* m_autoCloseTimer;
    QString m_customTitle;
    QString m_customMessage;
    
    void setupUi();
    void setupUi(const QString& title, const QString& message);
};

#endif // NOTIFICATIONPOPUP_H

