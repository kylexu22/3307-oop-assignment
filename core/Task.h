#ifndef TASK_H
#define TASK_H

#include <string>
#include <vector>
#include <ctime>
#include "Category.h"

// Forward declaration
class Course;
class Subtask;

/**
 * @brief Represents a task in the system
 */
class Task {
private:
    std::string name;
    std::string notes;  // Optional (0..1)
    Course* course;     // Optional (0..1)
    std::time_t dueDate;
    int priorityLevel;
    int estimatedTime;  // in minutes
    Category category;
    bool status;        // false = incomplete, true = complete
    bool isDaily;       // true if this is a daily task (shows on daily planner)
    std::vector<Subtask*> subtasks;

public:
    Task(const std::string& name, Course* course, int priorityLevel,
         int estimatedTime, std::time_t dueDate, Category category, bool todo);
    
    // Getters
    std::string getTaskName() const;
    std::string getNotes() const;
    Course* getCourse() const;
    std::time_t getDeadline() const;
    int getPriorityLevel() const;
    int getEstimatedTime() const;
    Category getCategory() const;
    bool getStatus() const;
    bool getIsDaily() const;
    std::vector<Subtask*> getSubtasks() const;
    
    // Setters
    void setTaskName(const std::string& taskName);
    void setNotes(const std::string& notes);
    void setCourse(Course* course);
    void setDueDate(std::time_t dueDate);
    void setPriorityLevel(int priorityLevel);
    void setEstimatedTime(int estimatedTime);
    void setCategory(Category category);
    void setStatus(bool status);
    void setIsDaily(bool isDaily);
    
    // Subtask management
    void addSubtask(Subtask* subtask);
    void removeSubtask(Subtask* subtask);
};

#endif // TASK_H

