#include "AccountManager.h"
#include "User.h"
#include "TaskManager.h"
#include "data/DataManager.h"
#include <algorithm>
#include <iostream>

AccountManager::AccountManager(DataManager* dataManager)
    : dataManager(dataManager), currentUser(nullptr) {
}

AccountManager::~AccountManager() {
    // Don't delete currentUser here as it's managed elsewhere
}

User* AccountManager::createAccount(const std::string& username, const std::string& firstName, const std::string& lastName, const std::string& email, const std::string& password) {
    // Normalize email to lowercase for case-insensitive comparison
    std::string normalizedEmail = email;
    std::transform(normalizedEmail.begin(), normalizedEmail.end(), normalizedEmail.begin(), ::tolower);
    
    // Check if user already exists (by username or email)
    std::vector<User*> users = dataManager->loadUsers();
    for (auto* user : users) {
        if (user->getUsername() == username) {
            std::cout << "Username already exists!" << std::endl;
            return nullptr;
        }
        // Compare emails case-insensitively
        std::string existingEmail = user->getEmail();
        std::transform(existingEmail.begin(), existingEmail.end(), existingEmail.begin(), ::tolower);
        if (existingEmail == normalizedEmail) {
            std::cout << "Email already exists!" << std::endl;
            return nullptr;
        }
    }
    
    std::string passwordHash = hashPassword(password);
    // Store email in lowercase for consistency
    // Use the provided firstName and lastName
    User* user = new User(username, firstName, lastName, normalizedEmail, passwordHash);
    dataManager->saveUser(user);
    currentUser = user;
    initializeUser(username);
    return user;
}

bool AccountManager::login(const std::string& username, const std::string& password) {
    std::vector<User*> users = dataManager->loadUsers();
    for (auto* user : users) {
        if (user->getUsername() == username) {
            if (verifyPassword(password, user->getPasswordHash())) {
                currentUser = user;
                initializeUser(username);
                return true;
            }
        }
    }
    return false;
}

bool AccountManager::loginByEmail(const std::string& email, const std::string& password) {
    // Normalize email to lowercase for case-insensitive comparison
    std::string normalizedEmail = email;
    std::transform(normalizedEmail.begin(), normalizedEmail.end(), normalizedEmail.begin(), ::tolower);
    
    std::vector<User*> users = dataManager->loadUsers();
    for (auto* user : users) {
        std::string existingEmail = user->getEmail();
        std::transform(existingEmail.begin(), existingEmail.end(), existingEmail.begin(), ::tolower);
        if (existingEmail == normalizedEmail) {
            if (verifyPassword(password, user->getPasswordHash())) {
                currentUser = user;
                initializeUser(user->getUsername());
                return true;
            }
        }
    }
    return false;
}

bool AccountManager::verifyCurrentPassword(const std::string& password) {
    if (currentUser == nullptr) {
        return false;
    }
    return verifyPassword(password, currentUser->getPasswordHash());
}

bool AccountManager::changePassword(const std::string& currentPassword, const std::string& newPassword) {
    if (currentUser == nullptr) {
        return false;
    }
    
    // Verify current password first
    if (!verifyCurrentPassword(currentPassword)) {
        return false;
    }
    
    std::string passwordHash = hashPassword(newPassword);
    currentUser->setPasswordHash(passwordHash);
    dataManager->saveUser(currentUser);
    return true;
}

void AccountManager::forgotPassword() {
    // TODO: Implement password recovery
    std::cout << "Password recovery not implemented yet." << std::endl;
}

bool AccountManager::getAccountDetails() {
    if (currentUser == nullptr) {
        return false;
    }
    
    std::cout << "Username: " << currentUser->getUsername() << std::endl;
    std::cout << "Email: " << currentUser->getEmail() << std::endl;
    return true;
}

User* AccountManager::getCurrentUser() const {
    return currentUser;
}

void AccountManager::logout() {
    currentUser = nullptr;
}

bool AccountManager::initializeUser(const std::string& username) {
    // Initialize user's task manager and other components
    if (currentUser != nullptr) {
        // Create task manager for user if needed
        // This would typically be done through InterfaceManager
        return true;
    }
    return false;
}

std::string AccountManager::hashPassword(const std::string& password) {
    // Simple hash implementation (in production, use proper hashing like bcrypt)
    // This is a placeholder - should use proper cryptographic hashing
    return std::to_string(std::hash<std::string>{}(password));
}

bool AccountManager::verifyPassword(const std::string& password, const std::string& hash) {
    std::string computedHash = hashPassword(password);
    return computedHash == hash;
}

