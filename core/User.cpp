#include "User.h"
#include "TaskManager.h"

User::User(const std::string& username, const std::string& email, const std::string& passwordHash)
    : username(username), firstName(username), lastName(""), email(email), passwordHash(passwordHash), taskManager(nullptr), notificationMinutesBeforeCompletion(10) {
    // For backward compatibility, use username as firstName
}

User::User(const std::string& username, const std::string& firstName, const std::string& email, const std::string& passwordHash)
    : username(username), firstName(firstName), lastName(""), email(email), passwordHash(passwordHash), taskManager(nullptr), notificationMinutesBeforeCompletion(10) {
}

User::User(const std::string& username, const std::string& firstName, const std::string& lastName, const std::string& email, const std::string& passwordHash)
    : username(username), firstName(firstName), lastName(lastName), email(email), passwordHash(passwordHash), taskManager(nullptr), notificationMinutesBeforeCompletion(10) {
}

std::string User::getUsername() const {
    return username;
}

std::string User::getFirstName() const {
    return firstName;
}

std::string User::getLastName() const {
    return lastName;
}

std::string User::getEmail() const {
    return email;
}

std::string User::getPasswordHash() const {
    return passwordHash;
}

TaskManager* User::getTaskManager() const {
    return taskManager;
}

void User::setUsername(const std::string& username) {
    this->username = username;
}

void User::setFirstName(const std::string& firstName) {
    this->firstName = firstName;
}

void User::setLastName(const std::string& lastName) {
    this->lastName = lastName;
}

void User::setEmail(const std::string& email) {
    this->email = email;
}

void User::setPasswordHash(const std::string& passwordHash) {
    this->passwordHash = passwordHash;
}

void User::setTaskManager(TaskManager* taskManager) {
    this->taskManager = taskManager;
}

int User::getNotificationMinutesBeforeCompletion() const {
    return notificationMinutesBeforeCompletion;
}

void User::setNotificationMinutesBeforeCompletion(int minutes) {
    this->notificationMinutesBeforeCompletion = minutes;
}

