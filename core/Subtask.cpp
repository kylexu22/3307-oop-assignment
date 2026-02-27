#include "Subtask.h"
#include "Task.h"

Subtask::Subtask(Task* mainTask, const std::string& subTaskName)
    : mainTask(mainTask), subTaskName(subTaskName), completed(false) {
}

std::string Subtask::getName() const {
    return subTaskName;
}

bool Subtask::getCompleted() const {
    return completed;
}

Task* Subtask::getMainTask() const {
    return mainTask;
}

void Subtask::setName(const std::string& subtaskName) {
    this->subTaskName = subtaskName;
}

void Subtask::setCompleted(bool completed) {
    this->completed = completed;
}

