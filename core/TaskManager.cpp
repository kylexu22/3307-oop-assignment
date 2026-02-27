#include "TaskManager.h"
#include "Task.h"
#include "TaskBuilder.h"
#include "data/DataManager.h"
#include "core/CourseManager.h"
#include "TaskObserver.h"
#include "Course.h"
#include <algorithm>

TaskManager::TaskManager(DataManager* dataManager, CourseManager* courseManager)
    : dataManager(dataManager), courseManager(courseManager), currentUsername("") {
    // Don't load tasks here - wait for user to log in
}

TaskManager::~TaskManager() {
    // Clean up tasks
    for (auto* task : tasks) {
        delete task;
    }
}

void TaskManager::addObserver(TaskObserver* observer) {
    observers.push_back(observer);
}

void TaskManager::removeObserver(TaskObserver* observer) {
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void TaskManager::notifyTaskCreated(Task* task) {
    for (auto* observer : observers) {
        observer->onTaskCreated(task);
    }
}

void TaskManager::notifyTaskCompleted(Task* task) {
    for (auto* observer : observers) {
        observer->onTaskCompleted(task);
    }
}

void TaskManager::setCurrentUser(const std::string& username) {
    currentUsername = username;
    loadTasksFromStorage();
}

void TaskManager::loadTasksFromStorage() {
    if (currentUsername.empty()) {
        return;  // No user logged in
    }
    
    // Clear existing tasks
    for (auto* task : tasks) {
        delete task;
    }
    tasks.clear();
    
    // Load tasks for current user
    std::vector<Task*> loadedTasks = dataManager->loadTasks(currentUsername);
    
    // Load courses for linking
    std::vector<Course*> courses = courseManager->getCourses();
    
    // Link tasks to courses
    for (auto* task : loadedTasks) {
        if (task->getCourse()) {
            // Find matching course in loaded courses
            std::string courseCode = task->getCourse()->getCourseCode();
            for (auto* course : courses) {
                if (course->getCourseCode() == courseCode) {
                    task->setCourse(course);
                    break;
                }
            }
        }
        tasks.push_back(task);
    }
}

Task* TaskManager::createTask(const std::string& name, Course* course, int priorityLevel,
                             int estimatedTime, std::time_t dueDate, Category category, bool todo) {
    if (currentUsername.empty()) {
        return nullptr;  // No user logged in
    }
    
    // Use Builder pattern to create task
    Task* task = TaskBuilder(name, dueDate)
        .withCourse(course)
        .withPriority(priorityLevel)
        .withEstimatedTime(estimatedTime)
        .withCategory(category)
        .withIsDaily(todo)
        .build();
    
    if (!task) {
        return nullptr;  // Builder validation failed
    }
    
    tasks.push_back(task);
    dataManager->saveTask(task, currentUsername);
    notifyTaskCreated(task);
    return task;
}

void TaskManager::editTask(Task* task) {
    if (currentUsername.empty()) {
        return;  // No user logged in
    }
    // Task is already modified, just save it
    dataManager->saveTask(task, currentUsername);
}

void TaskManager::deleteTask(Task* task) {
    if (currentUsername.empty()) {
        return;  // No user logged in
    }
    
    // Delete from storage
    dataManager->deleteTaskFromStorage(task->getTaskName(), currentUsername);
    
    // Remove from memory
    tasks.erase(std::remove(tasks.begin(), tasks.end(), task), tasks.end());
    delete task;
}

void TaskManager::completeTask(Task* task) {
    if (currentUsername.empty()) {
        return;  // No user logged in
    }
    task->setStatus(true);
    dataManager->saveTask(task, currentUsername);
    notifyTaskCompleted(task);
}

std::vector<Task*> TaskManager::getTasks() const {
    return tasks;
}

Task* TaskManager::getTaskByName(const std::string& name) const {
    for (auto* task : tasks) {
        if (task->getTaskName() == name) {
            return task;
        }
    }
    return nullptr;
}

