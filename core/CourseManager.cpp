#include "core/CourseManager.h"
#include "Course.h"
#include "data/DataManager.h"
#include "data/ICourseDataManager.h"
#include <algorithm>

CourseManager::CourseManager(ICourseDataManager* dataManager)
    : dataManager(dataManager), currentUsername("") {
    // Don't load courses here - wait for user to log in
}

// ✅ Keep old signature for real app, delegate to interface ctor
CourseManager::CourseManager(DataManager* dataManager)
    : CourseManager(static_cast<ICourseDataManager*>(dataManager)) {
}

CourseManager::~CourseManager() {
    // Clean up courses
    for (auto* course : courses) {
        delete course;
    }
}

void CourseManager::setCurrentUser(const std::string& username) {
    currentUsername = username;
    loadCoursesFromStorage();
}

void CourseManager::loadCoursesFromStorage() {
    if (currentUsername.empty()) {
        return;  // No user logged in
    }

    // Clear existing courses
    for (auto* course : courses) {
        delete course;
    }
    courses.clear();

    // Load courses for current user
    courses = dataManager->loadCourses(currentUsername);
}

Course* CourseManager::addCourse(const std::string& courseName, const std::string& courseCode,
                                 const std::string& lectureTimes, const std::string& term,
                                 const std::string& instructor) {
    if (currentUsername.empty()) {
        return nullptr;  // No user logged in
    }

    Course* course = new Course(courseName, courseCode, lectureTimes, term, instructor);
    courses.push_back(course);
    dataManager->saveCourse(course, currentUsername);
    return course;
}

void CourseManager::editCourse(Course* course) {
    if (currentUsername.empty()) {
        return;  // No user logged in
    }
    // Course is already modified, just save it
    dataManager->saveCourse(course, currentUsername);
}

void CourseManager::saveCourse(Course* course) {
    if (currentUsername.empty()) {
        return;  // No user logged in
    }
    // Save course to storage
    dataManager->saveCourse(course, currentUsername);
}

void CourseManager::saveCourse(Course* course, const std::string& originalCourseCode) {
    if (currentUsername.empty()) {
        return;  // No user logged in
    }
    // Save course to storage, using original code for lookup
    dataManager->saveCourse(course, currentUsername, originalCourseCode);
}

void CourseManager::archiveCourse(Course* course) {
    if (currentUsername.empty()) {
        return;  // No user logged in
    }

    courses.erase(std::remove(courses.begin(), courses.end(), course), courses.end());
    dataManager->saveCourse(course, currentUsername);
}

std::vector<Course*> CourseManager::getCourses() const {
    return courses;
}

Course* CourseManager::getCourseByCode(const std::string& courseCode) const {
    for (auto* course : courses) {
        if (course->getCourseCode() == courseCode) {
            return course;
        }
    }
    return nullptr;
}
