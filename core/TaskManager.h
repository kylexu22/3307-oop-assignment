#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <vector>
#include <string>
#include <ctime>
#include "Category.h"
#include "TaskObserver.h"

// Forward declarations
class Task;
class Course;
class DataManager;
class CourseManager;

/**
 * @brief Manages all task-related operations
 * Implements the Observer pattern as the subject
 */
class TaskManager {
private:
    DataManager* dataManager;
    CourseManager* courseManager;  // Needed for linking tasks to courses
    std::vector<Task*> tasks;
    std::vector<TaskObserver*> observers;
    std::string currentUsername;  // Current user's username

public:
    TaskManager(DataManager* dataManager, CourseManager* courseManager);
    ~TaskManager();
    
    // User management
    void setCurrentUser(const std::string& username);
    void loadTasksFromStorage();  // Reload tasks for current user
    
    // Observer pattern methods
    void addObserver(TaskObserver* observer);
    void removeObserver(TaskObserver* observer);
    void notifyTaskCreated(Task* task);
    void notifyTaskCompleted(Task* task);
    
    // Task operations
    Task* createTask(const std::string& name, Course* course, int priorityLevel,
                    int estimatedTime, std::time_t dueDate, Category category, bool todo);
    void editTask(Task* task);
    void deleteTask(Task* task);
    void completeTask(Task* task);
    
    // Getters
    std::vector<Task*> getTasks() const;
    Task* getTaskByName(const std::string& name) const;
};

#endif // TASKMANAGER_H

