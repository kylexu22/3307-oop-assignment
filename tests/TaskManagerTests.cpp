#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "core/TaskManager.h"
#include "core/TaskObserver.h"
#include "core/Task.h"
#include "core/Course.h"
#include "data/DataManager.h"
#include "core/CourseManager.h"

#include <ctime>
#include <string>

using ::testing::_;
using ::testing::StrictMock;

// -------------------- ONLY MOCK: TaskObserver --------------------

class MockTaskObserver : public TaskObserver {
public:
    MOCK_METHOD(void, onTaskCreated, (Task* task), (override));
    MOCK_METHOD(void, onTaskCompleted, (Task* task), (override));
};

// -------------------- Test Fixture --------------------

class TaskManagerFixture : public ::testing::Test {
protected:
    void SetUp() override {
        // REAL singleton + REAL course manager (as in your project)
        dm = &DataManager::getInstance();
        cm = new CourseManager(dm);
        tm = new TaskManager(dm, cm);

        username = "gtest_user_taskmanager";
    }

    void TearDown() override {
        delete tm;
        delete cm;
        // do NOT delete dm (singleton)
    }

    DataManager* dm = nullptr;
    CourseManager* cm = nullptr;
    TaskManager* tm = nullptr;
    std::string username;
};

// -------------------- Tests --------------------

TEST_F(TaskManagerFixture, CreateTask_NoUserLoggedIn_ReturnsNullptr_AndDoesNotNotify) {
    StrictMock<MockTaskObserver> obs;
    tm->addObserver(&obs);

    const auto before = tm->getTasks().size();

    EXPECT_CALL(obs, onTaskCreated(_)).Times(0);

    std::time_t due = std::time(nullptr);
    Task* t = tm->createTask("ShouldFail", nullptr, 5, 30, due, Category::Homework, false);

    EXPECT_EQ(t, nullptr);
    EXPECT_EQ(tm->getTasks().size(), before);
}

TEST_F(TaskManagerFixture, CreateTask_LoggedIn_AddsTask_AndNotifiesObserver) {
    tm->setCurrentUser(username);          // do login/setup first

    StrictMock<MockTaskObserver> obs;
    tm->addObserver(&obs);                 // attach mock AFTER setup

    const auto before = tm->getTasks().size();
    std::time_t due = std::time(nullptr) + 3600;

    EXPECT_CALL(obs, onTaskCreated(_)).Times(1);

    Task* t = tm->createTask("Write Deliverable 3", nullptr, 7, 120, due, Category::Homework, false);

    ASSERT_NE(t, nullptr);
    EXPECT_EQ(tm->getTasks().size(), before + 1);
}

TEST_F(TaskManagerFixture, RemoveObserver_StopsNotifications) {
    StrictMock<MockTaskObserver> obs;
    tm->addObserver(&obs);
    tm->removeObserver(&obs);

    tm->setCurrentUser(username);

    const auto before = tm->getTasks().size();
    std::time_t due = std::time(nullptr);

    EXPECT_CALL(obs, onTaskCreated(_)).Times(0);

    Task* t = tm->createTask("No notify after remove", nullptr, 4, 20, due, Category::Assignment, false);

    ASSERT_NE(t, nullptr);
    EXPECT_EQ(tm->getTasks().size(), before + 1);
}

TEST_F(TaskManagerFixture, CompleteTask_LoggedIn_SetsStatusTrue_AndNotifiesObserver) {
    StrictMock<MockTaskObserver> obs;
    tm->addObserver(&obs);

    tm->setCurrentUser(username);

    std::time_t due = std::time(nullptr);

    EXPECT_CALL(obs, onTaskCreated(_)).Times(1);
    Task* t = tm->createTask("Finish tests", nullptr, 6, 45, due, Category::Homework, false);
    ASSERT_NE(t, nullptr);

    EXPECT_FALSE(t->getStatus());

    EXPECT_CALL(obs, onTaskCompleted(t)).Times(1);
    tm->completeTask(t);

    EXPECT_TRUE(t->getStatus());
}

TEST_F(TaskManagerFixture, DeleteTask_LoggedIn_RemovesFromTaskList) {
    tm->setCurrentUser(username);

    const auto before = tm->getTasks().size();
    std::time_t due = std::time(nullptr);

    Task* t = tm->createTask("Task to delete", nullptr, 5, 10, due, Category::Reading, false);
    ASSERT_NE(t, nullptr);
    EXPECT_EQ(tm->getTasks().size(), before + 1);

    tm->deleteTask(t);

    // After deletion, it should not be findable
    EXPECT_EQ(tm->getTaskByName("Task to delete"), nullptr);
    EXPECT_EQ(tm->getTasks().size(), before);
}

TEST_F(TaskManagerFixture, GetTaskByName_Missing_ReturnsNullptr) {
    tm->setCurrentUser(username);
    EXPECT_EQ(tm->getTaskByName("definitely_not_a_real_task_name"), nullptr);
}

TEST_F(TaskManagerFixture, CompleteTask_NoUserLoggedIn_DoesNotNotify_AndDoesNotChangeRawTask) {
    StrictMock<MockTaskObserver> obs;
    tm->addObserver(&obs);

    // No setCurrentUser call here

    std::time_t due = std::time(nullptr);
    Task* raw = new Task("Raw", nullptr, 5, 10, due, Category::Assignment, false);
    ASSERT_NE(raw, nullptr);
    EXPECT_FALSE(raw->getStatus());

    EXPECT_CALL(obs, onTaskCompleted(_)).Times(0);

    tm->completeTask(raw);

    // Expected: early return (no user), so raw remains unchanged
    EXPECT_FALSE(raw->getStatus());

    delete raw;
}
