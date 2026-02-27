#include "InterfaceManager.h"
#include "settingspage.h"
#include "TodoPage.h"
#include "taskpage.h"
#include "createaccountpage.h"
#include "loginpage.h"
#include "coursespage.h"
#include "CalendarPage.h"
#include "DashboardPage.h"
#include "ui/NotificationPopup.h"

#include "core/Task.h"
#include "core/Course.h"
#include "core/User.h"
#include "data/DataManager.h"
#include "core/AccountManager.h"
#include "core/TaskManager.h"
#include "core/RemindersManager.h"
#include "core/CourseManager.h"
#include "core/Notification.h"

#include <iostream>
#include <QApplication>
#include <QMessageBox>

InterfaceManager::InterfaceManager()
    : QObject(nullptr), currentPage(nullptr), notificationTimer(nullptr)
{
    // Initialize managers (order matters: CourseManager before TaskManager)
    // Get singleton instance of DataManager
    dataManager       = &DataManager::getInstance();
    accountManager    = new AccountManager(dataManager);
    courseManager     = new CourseManager(dataManager);  // Load courses first
    taskManager       = new TaskManager(dataManager, courseManager);  // Then load tasks (which reference courses)
    remindersManager  = new RemindersManager(dataManager);

    // Set up observers
    taskManager->addObserver(remindersManager);
    
    // Set up notification timer
    notificationTimer = new QTimer(this);
    connect(notificationTimer, &QTimer::timeout, this, &InterfaceManager::onNotificationTimer);
    notificationTimer->start(60000); // Check every minute
}

InterfaceManager::~InterfaceManager() {
    // Stop notification timer
    if (notificationTimer) {
        notificationTimer->stop();
    }
    
    // delete current UI page (Qt page / console page)
    delete currentPage;

    // delete managers
    delete courseManager;
    delete analyticsManager;
    delete remindersManager;
    delete taskManager;
    delete accountManager;
    // Note: dataManager is a singleton, don't delete it here
    // It will be cleaned up when the program exits
}

void InterfaceManager::changePage(const std::string& pageName) {
    QWidget* oldPage = currentPage;

    // capture the current window geometry (size + position)
    QRect oldGeom;
    if (oldPage) oldGeom = oldPage->geometry();

    currentPage = nullptr;

    if (pageName == "Dashboard")      currentPage = new DashboardPage(this);
    else if (pageName == "Settings")  currentPage = new SettingsPage(this);
    else if (pageName == "ToDos")     currentPage = new TodoPage(this);
    else if (pageName == "Tasks")     currentPage = new taskPage(this);
    else if (pageName == "Courses")   currentPage = new CoursesPage(this);
    else if (pageName == "Calendar")  currentPage = new CalendarPage(this);
    else if (pageName == "CreateAccount") currentPage = new createAccountPage(this);
    else if (pageName == "Login")     currentPage = new LoginPage(this);

    if (currentPage) {
        // apply same window size/position as the previous page
        if (oldPage) {
            currentPage->setGeometry(oldGeom);
        } else {
            currentPage->resize(1000, 600); // first page fallback
        }

        // optional: enforce a consistent title too
        currentPage->setWindowTitle("StudyBuddy");

        currentPage->show();
    }

    if (oldPage) {
        oldPage->hide();
        oldPage->deleteLater();
    }
}

void InterfaceManager::exitApp() {
    saveUserData();
    std::cout << "Exiting application..." << std::endl;
}

Task* InterfaceManager::addTask(const std::string& name, Course* course, int priorityLevel,
                                int estimatedTime, std::time_t dueDate,
                                Category category, bool todo)
{
    return taskManager->createTask(name, course, priorityLevel, estimatedTime, dueDate, category, todo);
}

void InterfaceManager::editTask(Task* task) {
    taskManager->editTask(task);
}

void InterfaceManager::deleteTask(Task* task) {
    taskManager->deleteTask(task);
}

void InterfaceManager::toggleTaskStatus(Task* task) {
    if (!task) return;
    // Toggle the status
    task->setStatus(!task->getStatus());
    // Save the updated task
    taskManager->editTask(task);
}

std::vector<Task*> InterfaceManager::getTasksForUser() {
    return taskManager->getTasks();
}

std::vector<Task*> InterfaceManager::getDailyTasks() {
    std::vector<Task*> allTasks = taskManager->getTasks();
    std::vector<Task*> dailyTasks;
    for (Task* task : allTasks) {
        if (task->getIsDaily()) {
            dailyTasks.push_back(task);
        }
    }
    return dailyTasks;
}

Course* InterfaceManager::addCourse(const std::string& courseName, const std::string& courseCode,
                                    const std::string& lectureTimes, const std::string& term,
                                    const std::string& instructor)
{
    return courseManager->addCourse(courseName, courseCode, lectureTimes, term, instructor);
}

void InterfaceManager::saveCourse(Course* course) {
    courseManager->saveCourse(course);
}

void InterfaceManager::saveCourse(Course* course, const std::string& originalCourseCode) {
    courseManager->saveCourse(course, originalCourseCode);
}

std::vector<Course*> InterfaceManager::getCoursesForUser() {
    return courseManager->getCourses();
}

Course* InterfaceManager::getCourseByCode(const std::string& courseCode) {
    return courseManager->getCourseByCode(courseCode);
}

bool InterfaceManager::login(const std::string& email, const std::string& password) {
    // Use AccountManager to login by email
    if (accountManager) {
        bool success = accountManager->loginByEmail(email, password);
        if (success) {
            std::cout << "Login successful for " << email << std::endl;

            // Set current user in managers and load their data
            User* currentUser = accountManager->getCurrentUser();
            if (currentUser) {
                std::string username = currentUser->getUsername();
                courseManager->setCurrentUser(username);
                taskManager->setCurrentUser(username);
                remindersManager->setCurrentUser(currentUser);
            }
        } else {
            std::cout << "Login failed for " << email << std::endl;
        }
        return success;
    }
    return false;
}

void InterfaceManager::logout() {
    // Clear user data from managers
    courseManager->setCurrentUser("");
    taskManager->setCurrentUser("");
    accountManager->logout();
}

User* InterfaceManager::createAccount(const std::string& username,
                                      const std::string& firstName,
                                      const std::string& lastName,
                                      const std::string& email,
                                      const std::string& password)
{
    return accountManager->createAccount(username, firstName, lastName, email, password);
}

bool InterfaceManager::changePassword(const std::string& currentPassword, const std::string& newPassword) {
    bool success = accountManager->changePassword(currentPassword, newPassword);
    if (success) {
        saveUserData();  // Save updated user data
    }
    return success;
}

bool InterfaceManager::updateFirstName(const std::string& firstName) {
    User* currentUser = accountManager->getCurrentUser();
    if (currentUser) {
        currentUser->setFirstName(firstName);
        saveUserData();  // Save updated user data
        return true;
    }
    return false;
}

bool InterfaceManager::updateLastName(const std::string& lastName) {
    User* currentUser = accountManager->getCurrentUser();
    if (currentUser) {
        currentUser->setLastName(lastName);
        saveUserData();  // Save updated user data
        return true;
    }
    return false;
}

User* InterfaceManager::getCurrentUser() const {
    return accountManager->getCurrentUser();
}

void InterfaceManager::saveUserData() {
    if (accountManager->getCurrentUser() != nullptr) {
        dataManager->saveUser(accountManager->getCurrentUser());
    }
}

User* InterfaceManager::loadUserData(const std::string& username) {
    std::vector<User*> users = dataManager->loadUsers();
    for (auto* user : users) {
        if (user->getUsername() == username) {
            return user;
        }
    }
    return nullptr;
}

void InterfaceManager::sendNotification(Task* task) {
    remindersManager->sendNotification(task);
}

void InterfaceManager::checkAndShowNotifications() {
    if (!remindersManager) return;
    
    User* currentUser = getCurrentUser();
    if (!currentUser) return;
    
    // Check for reminders - this will call sendNotification/sendStartNotification for tasks that need it
    remindersManager->checkReminders();
    
    // Get tasks that need notifications
    std::vector<Task*> allTasks = getTasksForUser();
    int notificationMinutes = currentUser->getNotificationMinutesBeforeCompletion();
    std::time_t now = std::time(nullptr);
    
    for (Task* task : allTasks) {
        if (!task || task->getStatus()) continue;
        
        // Check for start reminder (time to start working)
        // Start time = due date - estimated duration
        // Notification should show when we're at or past the start time
        std::time_t dueDate = task->getDeadline();
        int estimatedMinutes = task->getEstimatedTime();
        std::time_t startTime = dueDate - (estimatedMinutes * 60); // due date - estimated duration
        
        double diffSecondsStart = std::difftime(startTime, now);
        double minutesUntilStart = diffSecondsStart / 60.0;
        
        // Start reminders trigger when we're at or past the start time
        // Allow a small 2-minute window before (for clock sync) and up to 1 hour after
        const int startNotificationWindowBefore = 2; // 2 minutes before (for clock sync)
        const int startNotificationWindowAfter = 60; // 1 hour after (so we don't miss it)
        
        // Check if we should show start notification
        // Use a unique key to track start notifications separately
        std::string startKey = task->getTaskName() + "_start";
        // Trigger when: startTime - 2min <= now <= startTime + 60min
        if (minutesUntilStart <= startNotificationWindowBefore && minutesUntilStart >= -startNotificationWindowAfter) {
            if (notifiedStartTasks.find(startKey) == notifiedStartTasks.end()) {
                // Show start notification popup
                int hours = estimatedMinutes / 60;
                int mins = estimatedMinutes % 60;
                QString durationStr;
                if (hours > 0 && mins > 0) {
                    durationStr = QString("%1 hr %2 min").arg(hours).arg(mins);
                } else if (hours > 0) {
                    durationStr = QString("%1 hr").arg(hours);
                } else {
                    durationStr = QString("%1 min").arg(mins);
                }
                
                QString message = QString("You need %1 to complete this task. Time to start working!").arg(durationStr);
                NotificationPopup* popup = new NotificationPopup(task, "Time to Start Working", message);
                popup->show();
                notifiedStartTasks.insert(startKey);
            }
        }
        
        // Check for completion reminder (due date notification)
        if (notifiedTasks.find(task) != notifiedTasks.end()) continue; // Already notified for completion
        
        // Due date notification: check if we're within notificationMinutes before the due date
        // This has nothing to do with estimated duration - just due date - notification setting
        double diffSeconds = std::difftime(dueDate, now);
        double minutesUntilDue = diffSeconds / 60.0;
        
        // Show notification if we're within the notification window before due date
        if (minutesUntilDue <= notificationMinutes && minutesUntilDue >= 0) {
            // Create descriptive message: "Task is due within X minutes/hours!"
            QString timeRemainingStr;
            if (minutesUntilDue < 1) {
                timeRemainingStr = "less than 1 minute";
            } else if (minutesUntilDue < 60) {
                int mins = static_cast<int>(minutesUntilDue);
                timeRemainingStr = QString("%1 minute%2").arg(mins).arg(mins == 1 ? "" : "s");
            } else {
                int hours = static_cast<int>(minutesUntilDue / 60);
                int mins = static_cast<int>(minutesUntilDue) % 60;
                if (mins == 0) {
                    timeRemainingStr = QString("%1 hour%2").arg(hours).arg(hours == 1 ? "" : "s");
                } else {
                    timeRemainingStr = QString("%1 hour%2 %3 minute%4")
                        .arg(hours).arg(hours == 1 ? "" : "s")
                        .arg(mins).arg(mins == 1 ? "" : "s");
                }
            }
            
            QString taskName = QString::fromStdString(task->getTaskName());
            QString message = QString("\"%1\" is due in %2!").arg(taskName).arg(timeRemainingStr);
            
            // Show notification popup with descriptive message
            NotificationPopup* popup = new NotificationPopup(task, "Due Date Reminder", message);
            popup->show();
            notifiedTasks.insert(task);
        }
    }
}

void InterfaceManager::onNotificationTimer() {
    checkAndShowNotifications();
}

bool InterfaceManager::updateNotificationMinutes(int minutes) {
    User* currentUser = getCurrentUser();
    if (!currentUser) return false;
    
    currentUser->setNotificationMinutesBeforeCompletion(minutes);
    saveUserData();
    return true;
}

void InterfaceManager::testNotification() {
    // Create a test task for notification popup
    std::vector<Task*> allTasks = getTasksForUser();
    if (!allTasks.empty()) {
        // Use the first incomplete task as a test
        for (Task* task : allTasks) {
            if (task && !task->getStatus()) {
                NotificationPopup* popup = new NotificationPopup(task);
                popup->show();
                return;
            }
        }
    }
    
    // If no tasks available, show a message
    QMessageBox::information(nullptr, "Test Notification", 
        "No incomplete tasks available to test notification.\n\n"
        "To test notifications:\n"
        "1. Create a task with:\n"
        "   - Due date: soon (e.g., 1 hour from now)\n"
        "   - Estimated time: such that (due date - estimated time) is within your notification window\n"
        "   - Example: Due in 1 hour, takes 50 minutes = estimated completion in 10 minutes\n"
        "2. Wait for the notification (checks every minute)\n"
        "3. Or set notification time to a longer period (e.g., 2 hours) for easier testing\n\n"
        "Notifications are based on ESTIMATED COMPLETION TIME (due date - estimated time), not the due date itself.");
}

QWidget* InterfaceManager::getCurrentPage() const {
    return currentPage;
}
