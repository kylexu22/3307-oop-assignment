#include "TaskBuilder.h"
#include "Task.h"
#include "Course.h"
#include "Subtask.h"

TaskBuilder::TaskBuilder(const std::string& name, std::time_t dueDate)
    : name(name), course(nullptr), priorityLevel(5), estimatedTime(120),
      dueDate(dueDate), category(Category::Homework), isDaily(false), notes("") {
}

TaskBuilder& TaskBuilder::withCourse(Course* course) {
    this->course = course;
    return *this;
}

TaskBuilder& TaskBuilder::withPriority(int priority) {
    this->priorityLevel = priority;
    return *this;
}

TaskBuilder& TaskBuilder::withEstimatedTime(int minutes) {
    this->estimatedTime = minutes;
    return *this;
}

TaskBuilder& TaskBuilder::withCategory(Category cat) {
    this->category = cat;
    return *this;
}

TaskBuilder& TaskBuilder::withIsDaily(bool daily) {
    this->isDaily = daily;
    return *this;
}

TaskBuilder& TaskBuilder::withNotes(const std::string& taskNotes) {
    this->notes = taskNotes;
    return *this;
}

TaskBuilder& TaskBuilder::addSubtask(const std::string& subtaskName, bool completed) {
    if (!subtaskName.empty()) {
        subtasks.push_back({subtaskName, completed});
    }
    return *this;
}

bool TaskBuilder::isValid() const {
    // Name must not be empty
    if (name.empty()) {
        return false;
    }
    
    // Priority should be between 1 and 10
    if (priorityLevel < 1 || priorityLevel > 10) {
        return false;
    }
    
    // Estimated time should be positive
    if (estimatedTime <= 0) {
        return false;
    }
    
    return true;
}

Task* TaskBuilder::build() {
    if (!isValid()) {
        return nullptr;
    }
    
    // Create the task with required parameters
    Task* task = new Task(name, course, priorityLevel, estimatedTime, dueDate, category, isDaily);
    
    // Set optional notes
    if (!notes.empty()) {
        task->setNotes(notes);
    }
    
    // Add subtasks
    for (const auto& [subtaskName, completed] : subtasks) {
        Subtask* subtask = new Subtask(task, subtaskName);
        subtask->setCompleted(completed);
        task->addSubtask(subtask);
    }
    
    return task;
}

