#ifndef ACCOUNTMANAGER_H
#define ACCOUNTMANAGER_H

#include <string>

// Forward declarations
class User;
class DataManager;

/**
 * @brief Manages user account operations
 */
class AccountManager {
private:
    User* currentUser;  // 0..1 association
    DataManager* dataManager;  // 1-to-1 association

public:
    AccountManager(DataManager* dataManager);
    ~AccountManager();
    
    // Account operations
    User* createAccount(const std::string& username, const std::string& firstName, const std::string& lastName, const std::string& email, const std::string& password);
    bool login(const std::string& username, const std::string& password);
    bool loginByEmail(const std::string& email, const std::string& password);
    bool changePassword(const std::string& currentPassword, const std::string& newPassword);
    bool verifyCurrentPassword(const std::string& password);
    void forgotPassword();
    bool getAccountDetails();
    
    // Getters
    User* getCurrentUser() const;
    void logout();
    
private:
    bool initializeUser(const std::string& username);
    std::string hashPassword(const std::string& password);
    bool verifyPassword(const std::string& password, const std::string& hash);
};

#endif // ACCOUNTMANAGER_H

