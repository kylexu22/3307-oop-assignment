#ifndef USER_H
#define USER_H

#include <string>

// Forward declaration
class TaskManager;

/**
 * @brief Represents a user account in the system
 */
class User {
private:
    std::string username;
    std::string firstName;  // User's first name
    std::string lastName;   // User's last name
    std::string email;
    std::string passwordHash;
    TaskManager* taskManager;
    int notificationMinutesBeforeCompletion;  // Default: 10 minutes

public:
    User(const std::string& username, const std::string& email, const std::string& passwordHash);
    User(const std::string& username, const std::string& firstName, const std::string& email, const std::string& passwordHash);
    User(const std::string& username, const std::string& firstName, const std::string& lastName, const std::string& email, const std::string& passwordHash);
    
    // Getters
    std::string getUsername() const;
    std::string getFirstName() const;
    std::string getLastName() const;
    std::string getEmail() const;
    std::string getPasswordHash() const;
    TaskManager* getTaskManager() const;
    int getNotificationMinutesBeforeCompletion() const;
    
    // Setters
    void setUsername(const std::string& username);
    void setFirstName(const std::string& firstName);
    void setLastName(const std::string& lastName);
    void setEmail(const std::string& email);
    void setPasswordHash(const std::string& passwordHash);
    void setTaskManager(TaskManager* taskManager);
    void setNotificationMinutesBeforeCompletion(int minutes);
};

#endif // USER_H

