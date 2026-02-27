#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "core/CourseManager.h"
#include "data/ICourseDataManager.h"
#include "core/Course.h"

using ::testing::_;
using ::testing::Return;
using ::testing::StrictMock;

class MockCourseDataManager : public ICourseDataManager {
public:
    MOCK_METHOD(std::vector<Course*>, loadCourses, (const std::string& username), (override));
    MOCK_METHOD(void, saveCourse, (Course* course, const std::string& username), (override));
    MOCK_METHOD(void, saveCourse, (Course* course, const std::string& username, const std::string& originalCourseCode), (override));
};

TEST(CourseManagerTests, SetCurrentUser_LoadsCourses) {
    StrictMock<MockCourseDataManager> mock;

    // CourseManager deletes the Course* in its destructor, so allocate on heap
    std::vector<Course*> loaded;
    loaded.push_back(new Course("Software Tools", "CS3307", "MWF 2:30", "F25", "Prof X"));

    EXPECT_CALL(mock, loadCourses("alice"))
        .Times(1)
        .WillOnce(Return(loaded));

    CourseManager cm(&mock);
    cm.setCurrentUser("alice");

    auto courses = cm.getCourses();
    ASSERT_EQ(courses.size(), 1);
    EXPECT_EQ(courses[0]->getCourseCode(), "CS3307");
    EXPECT_NE(cm.getCourseByCode("CS3307"), nullptr);
}

TEST(CourseManagerTests, AddCourse_NoUserLoggedIn_ReturnsNullptr_AndDoesNotSave) {
    StrictMock<MockCourseDataManager> mock;

    EXPECT_CALL(mock, saveCourse(_, _)).Times(0);

    CourseManager cm(&mock);

    Course* c = cm.addCourse("Software Tools", "CS3307", "MWF 2:30", "F25", "Prof X");
    EXPECT_EQ(c, nullptr);
}

TEST(CourseManagerTests, AddCourse_LoggedIn_SavesCourse) {
    StrictMock<MockCourseDataManager> mock;

    EXPECT_CALL(mock, loadCourses("bob"))
        .Times(1)
        .WillOnce(Return(std::vector<Course*>{}));

    EXPECT_CALL(mock, saveCourse(_, "bob"))
        .Times(1);

    CourseManager cm(&mock);
    cm.setCurrentUser("bob");

    Course* c = cm.addCourse("Software Tools", "CS3307", "MWF 2:30", "F25", "Prof X");
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(cm.getCourseByCode("CS3307"), c);
}

TEST(CourseManagerTests, EditCourse_NoUserLoggedIn_DoesNotSave) {
    StrictMock<MockCourseDataManager> mock;

    EXPECT_CALL(mock, saveCourse(_, _)).Times(0);

    CourseManager cm(&mock);

    Course* c = new Course("Software Tools", "CS3307", "MWF 2:30", "F25", "Prof X");
    cm.editCourse(c);

    delete c; // CourseManager didn't take ownership here
}
