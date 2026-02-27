#include "Task.h"
#include "Course.h"
#include "Subtask.h"
#include <algorithm>

Task::Task(const std::string& name, Course* course, int priorityLevel,
           int estimatedTime, std::time_t dueDate, Category category, bool todo)
    : name(name), course(course), priorityLevel(priorityLevel),
      estimatedTime(estimatedTime), dueDate(dueDate), category(category),
      status(false), isDaily(todo), notes("") {
}

std::string Task::getTaskName() const {
    return name;
}

std::string Task::getNotes() const {
    return notes;
}

Course* Task::getCourse() const {
    return course;
}

std::time_t Task::getDeadline() const {
    return dueDate;
}

int Task::getPriorityLevel() const {
    return priorityLevel;
}

int Task::getEstimatedTime() const {
    return estimatedTime;
}

Category Task::getCategory() const {
    return category;
}

bool Task::getStatus() const {
    return status;
}

std::vector<Subtask*> Task::getSubtasks() const {
    return subtasks;
}

void Task::setTaskName(const std::string& taskName) {
    this->name = taskName;
}

void Task::setNotes(const std::string& notes) {
    this->notes = notes;
}

void Task::setCourse(Course* course) {
    this->course = course;
}

void Task::setDueDate(std::time_t dueDate) {
    this->dueDate = dueDate;
}

void Task::setPriorityLevel(int priorityLevel) {
    this->priorityLevel = priorityLevel;
}

void Task::setEstimatedTime(int estimatedTime) {
    this->estimatedTime = estimatedTime;
}

void Task::setCategory(Category category) {
    this->category = category;
}

void Task::setStatus(bool status) {
    this->status = status;
}

bool Task::getIsDaily() const {
    return isDaily;
}

void Task::setIsDaily(bool isDaily) {
    this->isDaily = isDaily;
}

void Task::addSubtask(Subtask* subtask) {
    subtasks.push_back(subtask);
}

void Task::removeSubtask(Subtask* subtask) {
    subtasks.erase(std::remove(subtasks.begin(), subtasks.end(), subtask), subtasks.end());
}

