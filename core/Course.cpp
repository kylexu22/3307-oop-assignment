#include "Course.h"
#include "Task.h"
#include <algorithm>

Course::Course(const std::string& courseName, const std::string& courseCode,
               const std::string& lectureTimes, const std::string& term,
               const std::string& instructor)
    : courseName(courseName), courseCode(courseCode), lectureTimes(lectureTimes),
      term(term), instructor(instructor), color("#7c3aed"), archived(false) {
}

std::string Course::getCourseName() const {
    return courseName;
}

std::string Course::getCourseCode() const {
    return courseCode;
}

std::string Course::getLectureTimes() const {
    // If we have structured lecture times, generate the string from them
    if (!lectureTimeSlots.empty()) {
        std::string result;
        for (size_t i = 0; i < lectureTimeSlots.size(); ++i) {
            if (i > 0) result += ", ";
            result += lectureTimeSlots[i].toString();
        }
        return result;
    }
    return lectureTimes;
}

std::vector<LectureTime> Course::getLectureTimeSlots() const {
    return lectureTimeSlots;
}

std::string Course::getTerm() const {
    return term;
}

std::string Course::getInstructor() const {
    return instructor;
}

std::vector<Task*> Course::getTasks() const {
    return tasks;
}

void Course::setLectureTimes(const std::string& lectureTime) {
    lectureTimes = lectureTime;
}

void Course::setLectureTimeSlots(const std::vector<LectureTime>& slots) {
    lectureTimeSlots = slots;
}

void Course::addLectureTimeSlot(const LectureTime& slot) {
    lectureTimeSlots.push_back(slot);
}

void Course::clearLectureTimeSlots() {
    lectureTimeSlots.clear();
}

void Course::setCourseCode(const std::string& courseCode) {
    this->courseCode = courseCode;
}

void Course::setCourseName(const std::string& courseName) {
    this->courseName = courseName;
}

void Course::setTerm(const std::string& term) {
    this->term = term;
}

void Course::setInstructor(const std::string& instructor) {
    this->instructor = instructor;
}

std::string Course::getColor() const {
    return color.empty() ? "#7c3aed" : color;  // Default purple if not set
}

void Course::setColor(const std::string& color) {
    this->color = color;
}

bool Course::isArchived() const {
    return archived;
}

void Course::setArchived(bool archived) {
    this->archived = archived;
}

void Course::addTask(Task* task) {
    tasks.push_back(task);
}

void Course::removeTask(Task* task) {
    tasks.erase(std::remove(tasks.begin(), tasks.end(), task), tasks.end());
}

