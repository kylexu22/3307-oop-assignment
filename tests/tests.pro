QT -= gui
CONFIG += console c++17 testcase
CONFIG -= app_bundle
CONFIG -= windows

TEMPLATE = app
TARGET = StudyBuddyTests

INCLUDEPATH += \
    $$PWD \
    $$PWD/mocks \
    $$PWD/.. \
    $$PWD/../core \
    $$PWD/../data \
    $$PWD/../googletest-main/googletest/include \
    $$PWD/../googletest-main/googlemock/include \
    $$PWD/../googletest-main/googletest \
    $$PWD/../googletest-main/googlemock

SOURCES += \
    $$PWD/TaskManagerTests.cpp \
    $$PWD/mocks/MockTaskObserver.cpp \
    $$PWD/CourseManagerTests.cpp \
    $$PWD/../core/TaskManager.cpp \
    $$PWD/../core/Task.cpp \
    $$PWD/../core/Subtask.cpp \
    $$PWD/../core/Course.cpp \
    $$PWD/../core/TaskBuilder.cpp \
    $$PWD/../core/Notification.cpp \
    $$PWD/../core/User.cpp \
    $$PWD/../core/CourseManager.cpp \
    $$PWD/../data/DataManager.cpp \
    $$PWD/../googletest-main/googletest/src/gtest-all.cc \
    $$PWD/../googletest-main/googlemock/src/gmock-all.cc \
    $$PWD/../googletest-main/googletest/src/gtest_main.cc \

HEADERS += \
    $$PWD/../data/ICourseDataManager.h

DEFINES += GTEST_HAS_PTHREAD=0
DEFINES += "GTEST_API_="
DEFINES += "GMOCK_API_="
