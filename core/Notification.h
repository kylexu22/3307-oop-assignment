#ifndef NOTIFICATION_H
#define NOTIFICATION_H

#include <string>
#include <ctime>
#include "Category.h"

/**
 * @brief Represents a notification in the system
 */
class Notification {
public:
    std::string title;
    std::string course;
    Category category;
    std::time_t dueDate;
    std::string taskName;

public:
    Notification(const std::string& title, const std::string& course,
                 Category category, std::time_t dueDate, const std::string& taskName);
    
    /**
     * @brief Display the notification
     */
    void display();
    
    /**
     * @brief Close/dismiss the notification
     */
    void close();
};

#endif // NOTIFICATION_H

