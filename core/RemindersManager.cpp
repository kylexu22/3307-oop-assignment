#include "RemindersManager.h"
#include "Task.h"
#include "Course.h"
#include "User.h"
#include "data/DataManager.h"
#include "Notification.h"
#include <ctime>
#include <iostream>
#include <algorithm>

RemindersManager::RemindersManager(DataManager* dataManager)
    : dataManager(dataManager), currentUser(nullptr) {
}

RemindersManager::~RemindersManager() {
    // Cleanup if needed
}

void RemindersManager::setCurrentUser(User* user) {
    currentUser = user;
}

void RemindersManager::onTaskCreated(Task* task) {
    // When a task is created, queue a reminder if needed
    if (task && !task->getStatus()) {
        queueReminder(task);
    }
}

void RemindersManager::onTaskCompleted(Task* task) {
    // When a task is completed, remove it from reminder queue
    reminderQueue.erase(
        std::remove(reminderQueue.begin(), reminderQueue.end(), task),
        reminderQueue.end()
    );
}

void RemindersManager::queueReminder(Task* task) {
    // Add task to reminder queue if not already there
    if (std::find(reminderQueue.begin(), reminderQueue.end(), task) == reminderQueue.end()) {
        reminderQueue.push_back(task);
    }
}

std::time_t RemindersManager::getEstimatedCompletionTime(Task* task) const {
    if (!task) return 0;
    
    // Estimated completion time = due date - estimated time
    std::time_t dueDate = task->getDeadline();
    int estimatedMinutes = task->getEstimatedTime();
    return dueDate - (estimatedMinutes * 60);
}

std::time_t RemindersManager::getStartTime(Task* task) const {
    if (!task) return 0;
    
    // Start time = due date - estimated duration
    // This is when the user should start working to finish on time
    std::time_t dueDate = task->getDeadline();
    int estimatedMinutes = task->getEstimatedTime();
    return dueDate - (estimatedMinutes * 60);
}

void RemindersManager::checkReminders() {
    if (reminderQueue.empty() || !currentUser) {
        return;
    }

    // Check for both types of reminders
    checkStartReminders();  // Check for "time to start" reminders
    checkCompletionReminders();  // Check for "time to complete" reminders (original)
}

void RemindersManager::checkStartReminders() {
    if (reminderQueue.empty()) {
        return;
    }

    std::time_t now = std::time(nullptr);
    // Start reminders trigger when we're at or past the start time
    // Start time = due date - estimated duration
    // This is independent of user notification settings which only apply to due date reminders
    const int startNotificationWindowBefore = 2; // 2 minutes before (for clock sync)
    const int startNotificationWindowAfter = 60; // 1 hour after (so we don't miss it)
    
    // Check each task in the queue for start reminders
    std::vector<Task*> tasksToNotify;
    
    for (Task* task : reminderQueue) {
        if (!task || task->getStatus()) {
            continue; // Skip completed tasks
        }
        
        // Get start time (when user should start working)
        std::time_t startTime = getStartTime(task);
        
        // Calculate time until start time
        double diffSeconds = std::difftime(startTime, now);
        double minutesUntilStart = diffSeconds / 60.0;
        
        // Check if we should notify (at or past start time, within reasonable window)
        // Notify if we're within 5 minutes before or up to 1 hour after the start time
        if (minutesUntilStart <= startNotificationWindowBefore && minutesUntilStart >= -startNotificationWindowAfter) {
            tasksToNotify.push_back(task);
        }
    }
    
    // Send start notifications for tasks that need them
    for (Task* task : tasksToNotify) {
        sendStartNotification(task);
    }
}

void RemindersManager::checkCompletionReminders() {
    if (reminderQueue.empty() || !currentUser) {
        return;
    }

    std::time_t now = std::time(nullptr);
    int notificationMinutes = currentUser->getNotificationMinutesBeforeCompletion();
    
    // Check each task in the queue
    std::vector<Task*> tasksToNotify;
    
    for (Task* task : reminderQueue) {
        if (!task || task->getStatus()) {
            continue; // Skip completed tasks
        }
        
        // Due date notification: check if we're within notificationMinutes before the due date
        std::time_t dueDate = task->getDeadline();
        
        // Calculate time until due date
        double diffSeconds = std::difftime(dueDate, now);
        double minutesUntilDue = diffSeconds / 60.0;
        
        // Check if we should notify (within the notification time window before due date)
        // Notify if we're within notificationMinutes before the due date
        if (minutesUntilDue <= notificationMinutes && minutesUntilDue >= 0) {
            tasksToNotify.push_back(task);
        }
    }
    
    // Send notifications for tasks that need them
    for (Task* task : tasksToNotify) {
        sendNotification(task);
        // Remove from queue after notifying (to avoid duplicate notifications)
        reminderQueue.erase(
            std::remove(reminderQueue.begin(), reminderQueue.end(), task),
            reminderQueue.end()
        );
    }
}

void RemindersManager::sendNotification(Task* task) {
    if (!task) return;
    
    std::string courseName = task->getCourse() ? task->getCourse()->getCourseName() : "No Course";
    Notification* notification = new Notification(
        "Task Reminder",
        courseName,
        task->getCategory(),
        task->getDeadline(),
        task->getTaskName()
    );
    notification->display();
    // The NotificationPopup widget will be shown by the UI layer
    delete notification;
}

void RemindersManager::sendStartNotification(Task* task) {
    if (!task) return;
    
    std::string courseName = task->getCourse() ? task->getCourse()->getCourseName() : "No Course";
    Notification* notification = new Notification(
        "Time to Start Working",
        courseName,
        task->getCategory(),
        task->getDeadline(),
        task->getTaskName()
    );
    notification->display();
    // The NotificationPopup widget will be shown by the UI layer
    delete notification;
}

