#ifndef TASKBUILDER_H
#define TASKBUILDER_H

#include <string>
#include <vector>
#include <ctime>
#include "Category.h"

// Forward declarations
class Task;
class Course;
class Subtask;

/**
 * @brief Builder class for creating Task objects
 * Implements the Builder design pattern to simplify task creation with optional parameters
 */
class TaskBuilder {
private:
    std::string name;
    Course* course;
    int priorityLevel;
    int estimatedTime;
    std::time_t dueDate;
    Category category;
    bool isDaily;
    std::string notes;
    std::vector<std::pair<std::string, bool>> subtasks; // (name, completed) pairs
    
    // Validation
    bool isValid() const;

public:
    /**
     * @brief Create a new TaskBuilder with required parameters
     * @param name Task name (required)
     * @param dueDate Due date (required)
     */
    TaskBuilder(const std::string& name, std::time_t dueDate);
    
    /**
     * @brief Set the course for this task
     * @param course Pointer to Course object (can be nullptr)
     * @return Reference to this builder for method chaining
     */
    TaskBuilder& withCourse(Course* course);
    
    /**
     * @brief Set the priority level
     * @param priority Priority level (1-10, default: 5)
     * @return Reference to this builder for method chaining
     */
    TaskBuilder& withPriority(int priority);
    
    /**
     * @brief Set the estimated completion time
     * @param minutes Estimated time in minutes
     * @return Reference to this builder for method chaining
     */
    TaskBuilder& withEstimatedTime(int minutes);
    
    /**
     * @brief Set the task category
     * @param cat Task category
     * @return Reference to this builder for method chaining
     */
    TaskBuilder& withCategory(Category cat);
    
    /**
     * @brief Set whether this is a daily task
     * @param daily True if daily task, false otherwise
     * @return Reference to this builder for method chaining
     */
    TaskBuilder& withIsDaily(bool daily);
    
    /**
     * @brief Set notes for this task
     * @param taskNotes Notes string
     * @return Reference to this builder for method chaining
     */
    TaskBuilder& withNotes(const std::string& taskNotes);
    
    /**
     * @brief Add a subtask
     * @param subtaskName Name of the subtask
     * @param completed Whether the subtask is completed (default: false)
     * @return Reference to this builder for method chaining
     */
    TaskBuilder& addSubtask(const std::string& subtaskName, bool completed = false);
    
    /**
     * @brief Build and return the Task object
     * @return Pointer to the created Task, or nullptr if validation fails
     */
    Task* build();
};

#endif // TASKBUILDER_H

