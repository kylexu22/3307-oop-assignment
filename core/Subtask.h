#ifndef SUBTASK_H
#define SUBTASK_H

#include <string>

// Forward declaration
class Task;

/**
 * @brief Represents a subtask within a main task
 */
class Subtask {
private:
    Task* mainTask;
    std::string subTaskName;
    bool completed;

public:
    Subtask(Task* mainTask, const std::string& subTaskName);
    
    // Getters
    std::string getName() const;
    bool getCompleted() const;
    Task* getMainTask() const;
    
    // Setters
    void setName(const std::string& subtaskName);
    void setCompleted(bool completed);
};

#endif // SUBTASK_H

