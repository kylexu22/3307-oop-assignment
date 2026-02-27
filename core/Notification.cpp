#include "Notification.h"
#include <iostream>

Notification::Notification(const std::string& title, const std::string& course,
                           Category category, std::time_t dueDate, const std::string& taskName)
    : title(title), course(course), category(category), dueDate(dueDate), taskName(taskName) {
}

void Notification::display() {
    // Notification display is now handled by NotificationPopup widget
    // This method is kept for compatibility but the actual UI is shown elsewhere
    std::cout << "Notification: " << title << std::endl;
    std::cout << "Task: " << taskName << std::endl;
    std::cout << "Course: " << course << std::endl;
}

void Notification::close() {
    // Implementation would close/hide the notification
    // Handled by NotificationPopup widget
}

