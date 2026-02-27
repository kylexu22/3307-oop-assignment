#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include "data/ICourseDataManager.h"
#include <vector>
#include <string>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

// Forward declarations
class Task;
class Course;
class User;
class AnalyticsManager;

/**
 * @brief Manages all data persistence operations
 * Handles saving and loading of tasks, courses, users, analytics, and reminders
 * Implements the Singleton design pattern to ensure only one instance exists
 */
class DataManager : public ICourseDataManager {
public:
    /**
     * @brief Get the singleton instance of DataManager
     * @return Reference to the singleton DataManager instance
     */
    static DataManager& getInstance();

    // Prevent copying
    DataManager(const DataManager&) = delete;
    DataManager& operator=(const DataManager&) = delete;

    // Task operations
    void saveTask(Task* task, const std::string& username);
    std::vector<Task*> loadTasks(const std::string& username);
    void deleteTaskFromStorage(const std::string& taskName, const std::string& username);

    // Course operations
    void saveCourse(Course* course, const std::string& username);
    void saveCourse(Course* course, const std::string& username, const std::string& originalCourseCode);
    void deleteCourse(const std::string& courseCode, const std::string& username);
    std::vector<Course*> loadCourses(const std::string& username);

    // User operations
    void saveUser(User* user);
    std::vector<User*> loadUsers();

    // Analytics operations
    void saveAnalytics(AnalyticsManager* analytics);
    AnalyticsManager* loadAnalytics();

    // Reminder operations
    void saveReminder(Task* reminder);
    std::vector<Task*> loadReminders();

private:
    std::string getDataDirectory() const;
    std::string getTasksFilePath() const;
    std::string getCoursesFilePath() const;
    std::string getUsersFilePath() const;
    std::string getAnalyticsFilePath() const;
    std::string getRemindersFilePath() const;

    // Helper methods for JSON operations
    QJsonArray loadTasksJson();
    QJsonArray loadCoursesJson();
    QJsonArray loadUsersJson();
    QJsonArray loadRemindersJson();
    void saveJsonToFile(const QJsonArray& jsonArray, const std::string& filePath);

    // Private constructor for singleton pattern
    DataManager();
    ~DataManager();

    // Static instance pointer - declared and defined inside class (C++17 inline static)
    inline static DataManager* instance = nullptr;
};

#endif // DATAMANAGER_H
