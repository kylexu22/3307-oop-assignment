#ifndef REMINDERSMANAGER_H
#define REMINDERSMANAGER_H

#include "TaskObserver.h"
#include <vector>
#include <ctime>

// Forward declarations
class Task;
class DataManager;
class User;

/**
 * @brief Manages reminders and notifications for tasks
 * Implements TaskObserver to receive task events
 */
class RemindersManager : public TaskObserver {
private:
    DataManager* dataManager;
    std::vector<Task*> reminderQueue;  // Queue of tasks that need reminders
    User* currentUser;  // Current user for notification preferences

public:
    RemindersManager(DataManager* dataManager);
    ~RemindersManager();
    
    // User management
    void setCurrentUser(User* user);
    
    // TaskObserver interface implementation
    void onTaskCreated(Task* task) override;
    void onTaskCompleted(Task* task) override;
    
    // Reminder operations
    void checkReminders();
    void sendNotification(Task* task);
    void sendStartNotification(Task* task);  // New: notification to start working
    
private:
    void queueReminder(Task* task);
    std::time_t getEstimatedCompletionTime(Task* task) const;
    std::time_t getStartTime(Task* task) const;  // New: calculate when to start working
    void checkStartReminders();  // New: check for start reminders
    void checkCompletionReminders();  // Original completion reminder check
};

#endif // REMINDERSMANAGER_H

