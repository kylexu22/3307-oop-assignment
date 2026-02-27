#ifndef TASKOBSERVER_H
#define TASKOBSERVER_H

// Forward declaration
class Task;

/**
 * @brief Interface for observing task-related events
 * Implements the Observer pattern
 */
class TaskObserver {
public:
    virtual ~TaskObserver() = default;
    
    /**
     * @brief Called when a new task is created
     * @param task The newly created task
     */
    virtual void onTaskCreated(Task* task) = 0;
    
    /**
     * @brief Called when a task is completed
     * @param task The completed task
     */
    virtual void onTaskCompleted(Task* task) = 0;
};

#endif // TASKOBSERVER_H

