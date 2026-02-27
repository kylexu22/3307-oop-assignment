#ifndef INTERFACEMANAGER_H
#define INTERFACEMANAGER_H

#include <QWidget>
#include <QTimer>
#include <QObject>
#include <vector>
#include <string>
#include <ctime>
#include <set>
#include "core/Category.h"

// Forward declarations
class Task;
class Course;
class User;
class DataManager;
class AccountManager;
class TaskManager;
class RemindersManager;
class AnalyticsManager;
class CourseManager;
class Notification;

/**
 * @brief Facade for the StudyBuddy subsystem
 * 
 * Implements the Facade design pattern to provide a simplified, unified interface
 * to the complex subsystem of managers (TaskManager, CourseManager, AccountManager, etc.).
 * 
 * UI components should interact exclusively through this facade, not directly with
 * the underlying managers. This reduces coupling and provides a cleaner API.
 * 
 * The facade:
 * - Hides the complexity of the subsystem
 * - Provides a single entry point for UI operations
 * - Coordinates operations across multiple managers
 * - Manages the lifecycle of subsystem components
 */
class InterfaceManager : public QObject {
    Q_OBJECT

private:
    // --- Current displayed page (Qt widget) ---
    QWidget* currentPage;   // was Page*

    // --- Core managers ---
    DataManager* dataManager;  // Points to singleton instance
    AccountManager* accountManager;
    TaskManager* taskManager;
    RemindersManager* remindersManager;
    AnalyticsManager* analyticsManager;
    CourseManager* courseManager;
    
    // --- Notification system ---
    QTimer* notificationTimer;
    std::set<Task*> notifiedTasks;  // Track which tasks have been notified to avoid duplicates
    std::set<std::string> notifiedStartTasks;  // Track start notifications separately (by task name + "_start")

public:
    InterfaceManager();
    ~InterfaceManager();

    // --- Page management ---
    void changePage(const std::string& pageName);
    void exitApp();

    // --- Task operations ---
    Task* addTask(const std::string& name, Course* course, int priorityLevel,
                  int estimatedTime, std::time_t dueDate,
                  Category category, bool todo);
    void editTask(Task* task);
    void deleteTask(Task* task);
    void toggleTaskStatus(Task* task);  // Toggle task completion status
    std::vector<Task*> getTasksForUser();
    std::vector<Task*> getDailyTasks();  // Get only daily tasks for the daily planner

    // --- Course operations ---
    Course* addCourse(const std::string& courseName, const std::string& courseCode,
                      const std::string& lectureTimes, const std::string& term,
                      const std::string& instructor);
    void saveCourse(Course* course);
    void saveCourse(Course* course, const std::string& originalCourseCode);
    std::vector<Course*> getCoursesForUser();
    Course* getCourseByCode(const std::string& courseCode);

    // --- Account operations ---
    bool login(const std::string& email, const std::string& password);
    void logout();
    User* createAccount(const std::string& username,
                        const std::string& firstName,
                        const std::string& lastName,
                        const std::string& email,
                        const std::string& password);
    bool changePassword(const std::string& currentPassword, const std::string& newPassword);
    bool updateFirstName(const std::string& firstName);
    bool updateLastName(const std::string& lastName);
    User* getCurrentUser() const;

    // --- Data operations ---
    void saveUserData();
    User* loadUserData(const std::string& username);

    // --- Notifications ---
    void sendNotification(Task* task);
    void checkAndShowNotifications();
    bool updateNotificationMinutes(int minutes);
    void testNotification();  // Test notification popup

    // --- UI state ---
    QWidget* getCurrentPage() const;
    
private slots:
    void onNotificationTimer();
    
    // Note: Direct access to underlying managers is intentionally hidden
    // to enforce the Facade pattern. All operations should go through
    // the facade methods above.
};

#endif // INTERFACEMANAGER_H
