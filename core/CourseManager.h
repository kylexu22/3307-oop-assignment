#ifndef COURSEMANAGER_H
#define COURSEMANAGER_H

#include <vector>
#include <string>

// Forward declarations
class Course;
class DataManager;
class ICourseDataManager;

/**
 * @brief Manages all course-related operations
 */
class CourseManager {
private:
    ICourseDataManager* dataManager;   // ✅ interface instead of concrete
    std::vector<Course*> courses;
    std::string currentUsername;  // Current user's username

public:
    // ✅ NEW: constructor for tests/mocking
    CourseManager(ICourseDataManager* dataManager);

    // ✅ KEEP: old constructor for your real app (no call site changes)
    CourseManager(DataManager* dataManager);

    ~CourseManager();

    // User management
    void setCurrentUser(const std::string& username);
    void loadCoursesFromStorage();  // Reload courses for current user

    // Course operations
    Course* addCourse(const std::string& courseName, const std::string& courseCode,
                      const std::string& lectureTimes, const std::string& term,
                      const std::string& instructor);
    void editCourse(Course* course);
    void saveCourse(Course* course);
    void saveCourse(Course* course, const std::string& originalCourseCode);
    void archiveCourse(Course* course);

    // Getters
    std::vector<Course*> getCourses() const;
    Course* getCourseByCode(const std::string& courseCode) const;
};

#endif // COURSEMANAGER_H
