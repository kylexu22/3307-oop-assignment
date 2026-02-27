#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>
#include "LectureTime.h"

// Forward declaration
class Task;

/**
 * @brief Represents a course in the system
 */
class Course {
private:
    std::string courseName;
    std::string courseCode;
    std::string lectureTimes;  // Legacy string format (kept for backwards compatibility)
    std::vector<LectureTime> lectureTimeSlots;  // New structured format
    std::string term;
    std::string instructor;
    std::string color;  // Hex color code for course (e.g., "#7c3aed")
    std::vector<Task*> tasks;
    bool archived;

public:
    Course(const std::string& courseName, const std::string& courseCode,
           const std::string& lectureTimes, const std::string& term,
           const std::string& instructor);
    
    // Getters
    std::string getCourseName() const;
    std::string getCourseCode() const;
    std::string getLectureTimes() const;  // Legacy format
    std::vector<LectureTime> getLectureTimeSlots() const;
    std::string getTerm() const;
    std::string getInstructor() const;
    std::string getColor() const;
    std::vector<Task*> getTasks() const;
    bool isArchived() const;
    
    // Setters
    void setLectureTimes(const std::string& lectureTime);  // Legacy format
    void setLectureTimeSlots(const std::vector<LectureTime>& slots);
    void addLectureTimeSlot(const LectureTime& slot);
    void clearLectureTimeSlots();
    void setCourseCode(const std::string& courseCode);
    void setCourseName(const std::string& courseName);
    void setTerm(const std::string& term);
    void setInstructor(const std::string& instructor);
    void setColor(const std::string& color);
    void setArchived(bool archived);
    
    // Task management
    void addTask(Task* task);
    void removeTask(Task* task);
};

#endif // COURSE_H

