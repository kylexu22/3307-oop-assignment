#ifndef ICOURSEDATAMANAGER_H
#define ICOURSEDATAMANAGER_H


// data/ICourseDataManager.h
#pragma once
#include <string>
#include <vector>

class Course;

class ICourseDataManager {
public:
    virtual ~ICourseDataManager() = default;

    virtual std::vector<Course*> loadCourses(const std::string& username) = 0;
    virtual void saveCourse(Course* course, const std::string& username) = 0;
    virtual void saveCourse(Course* course, const std::string& username, const std::string& originalCourseCode) = 0;
};


#endif
