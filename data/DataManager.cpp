#include "DataManager.h"
#include "core/Task.h"
#include "core/TaskBuilder.h"
#include "core/Subtask.h"
#include "core/Course.h"
#include "core/LectureTime.h"
#include "core/User.h"
#include "core/Category.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <iostream>

DataManager& DataManager::getInstance() {
    if (instance == nullptr) {
        instance = new DataManager();
    }
    return *instance;
}

DataManager::DataManager() {
    // Ensure data directory exists using Qt
    QDir dir;
    QString dataDir = QString::fromStdString(getDataDirectory());
    if (!dir.exists(dataDir)) {
        dir.mkpath(dataDir);
    }
}

DataManager::~DataManager() {
    // Cleanup if needed
}

void DataManager::saveTask(Task* task, const std::string& username) {
    if (!task) return;

    // Load existing tasks
    QJsonArray tasksArray = loadTasksJson();

    // Create JSON object for this task
    QJsonObject taskObj;
    taskObj["username"] = QString::fromStdString(username);  // Associate with user
    taskObj["name"] = QString::fromStdString(task->getTaskName());
    taskObj["notes"] = QString::fromStdString(task->getNotes());
    taskObj["dueDate"] = static_cast<qint64>(task->getDeadline());
    taskObj["priorityLevel"] = task->getPriorityLevel();
    taskObj["estimatedTime"] = task->getEstimatedTime();
    taskObj["category"] = static_cast<int>(task->getCategory());
    taskObj["status"] = task->getStatus();
    taskObj["isDaily"] = task->getIsDaily();

    // Save course code if course exists
    if (task->getCourse()) {
        taskObj["courseCode"] = QString::fromStdString(task->getCourse()->getCourseCode());
    } else {
        taskObj["courseCode"] = QJsonValue::Null;
    }

    // Save subtasks
    QJsonArray subtasksArray;
    for (auto* subtask : task->getSubtasks()) {
        QJsonObject subtaskObj;
        subtaskObj["name"] = QString::fromStdString(subtask->getName());
        subtaskObj["completed"] = subtask->getCompleted();
        subtasksArray.append(subtaskObj);
    }
    taskObj["subtasks"] = subtasksArray;

    // Check if task already exists (by name and username) and update it, otherwise append
    bool found = false;
    QString taskName = QString::fromStdString(task->getTaskName());
    QString userStr = QString::fromStdString(username);
    for (int i = 0; i < tasksArray.size(); ++i) {
        QJsonObject existingTask = tasksArray[i].toObject();
        if (existingTask["name"].toString() == taskName &&
            existingTask["username"].toString() == userStr) {
            tasksArray[i] = taskObj;
            found = true;
            break;
        }
    }
    if (!found) {
        tasksArray.append(taskObj);
    }

    // Save to file
    saveJsonToFile(tasksArray, getTasksFilePath());
}

void DataManager::deleteTaskFromStorage(const std::string& taskName, const std::string& username) {
    QJsonArray tasksArray = loadTasksJson();
    QString taskNameStr = QString::fromStdString(taskName);
    QString userStr = QString::fromStdString(username);

    // Remove task with matching name and username
    for (int i = tasksArray.size() - 1; i >= 0; --i) {
        QJsonObject taskObj = tasksArray[i].toObject();
        if (taskObj["name"].toString() == taskNameStr &&
            taskObj["username"].toString() == userStr) {
            tasksArray.removeAt(i);
            break;
        }
    }

    // Save updated array
    saveJsonToFile(tasksArray, getTasksFilePath());
}

std::vector<Task*> DataManager::loadTasks(const std::string& username) {
    std::vector<Task*> tasks;
    QJsonArray tasksArray = loadTasksJson();

    // Load courses for this user first to link tasks to courses
    std::vector<Course*> courses = loadCourses(username);

    QString userStr = QString::fromStdString(username);

    for (const QJsonValue& value : tasksArray) {
        QJsonObject taskObj = value.toObject();

        // Filter by username - only load tasks for the specified user
        // If username field doesn't exist, skip it (old data without username)
        QString taskUsername = taskObj["username"].toString();
        if (taskUsername.isEmpty() || taskUsername != userStr) {
            continue;  // Skip tasks that don't belong to this user
        }

        std::string name = taskObj["name"].toString().toStdString();
        std::time_t dueDate = static_cast<std::time_t>(taskObj["dueDate"].toInt());
        int priorityLevel = taskObj["priorityLevel"].toInt();
        int estimatedTime = taskObj["estimatedTime"].toInt();
        Category category = static_cast<Category>(taskObj["category"].toInt());
        bool todo = !taskObj["status"].toBool(); // If not complete, it's a todo

        // Find course by code
        Course* course = nullptr;
        if (taskObj["courseCode"].type() != QJsonValue::Null) {
            std::string courseCode = taskObj["courseCode"].toString().toStdString();
            for (auto* c : courses) {
                if (c->getCourseCode() == courseCode) {
                    course = c;
                    break;
                }
            }
        }

        // Use Builder pattern to create task with all properties
        bool isDaily = taskObj["isDaily"].toBool(false);
        std::string notes = taskObj["notes"].toString().toStdString();

        TaskBuilder builder(name, dueDate);
        builder.withCourse(course)
            .withPriority(priorityLevel)
            .withEstimatedTime(estimatedTime)
            .withCategory(category)
            .withIsDaily(isDaily);

        // Add notes if present
        if (!notes.empty()) {
            builder.withNotes(notes);
        }

        // Add subtasks
        QJsonArray subtasksArray = taskObj["subtasks"].toArray();
        for (const QJsonValue& subtaskValue : subtasksArray) {
            QJsonObject subtaskObj = subtaskValue.toObject();
            std::string subtaskName = subtaskObj["name"].toString().toStdString();
            bool completed = subtaskObj["completed"].toBool();
            builder.addSubtask(subtaskName, completed);
        }

        // Build the task
        Task* task = builder.build();
        if (task) {
            // Set status (not part of builder since it's a runtime state)
            task->setStatus(taskObj["status"].toBool());
            tasks.push_back(task);
        }
    }

    return tasks;
}

void DataManager::saveCourse(Course* course, const std::string& username) {
    saveCourse(course, username, course->getCourseCode());
}

void DataManager::saveCourse(Course* course, const std::string& username, const std::string& originalCourseCode) {
    if (!course) return;

    // Load existing courses
    QJsonArray coursesArray = loadCoursesJson();

    // Create JSON object for this course
    QJsonObject courseObj;
    courseObj["username"] = QString::fromStdString(username);  // Associate with user
    courseObj["courseName"] = QString::fromStdString(course->getCourseName());
    courseObj["courseCode"] = QString::fromStdString(course->getCourseCode());
    courseObj["lectureTimes"] = QString::fromStdString(course->getLectureTimes());
    courseObj["term"] = QString::fromStdString(course->getTerm());
    courseObj["instructor"] = QString::fromStdString(course->getInstructor());
    courseObj["color"] = QString::fromStdString(course->getColor());
    courseObj["archived"] = course->isArchived();
    
    // Save lecture time slots
    QJsonArray lectureTimeSlotsArray;
    for (const LectureTime& slot : course->getLectureTimeSlots()) {
        QJsonObject slotObj;
        slotObj["dayOfWeek"] = slot.dayOfWeek;
        slotObj["startHour"] = slot.startHour;
        slotObj["startMinute"] = slot.startMinute;
        slotObj["endHour"] = slot.endHour;
        slotObj["endMinute"] = slot.endMinute;
        lectureTimeSlotsArray.append(slotObj);
    }
    courseObj["lectureTimeSlots"] = lectureTimeSlotsArray;

    // Check if course already exists (by ORIGINAL code and username) and update it, otherwise append
    bool found = false;
    QString origCode = QString::fromStdString(originalCourseCode);
    QString userStr = QString::fromStdString(username);
    for (int i = 0; i < coursesArray.size(); ++i) {
        QJsonObject existingCourse = coursesArray[i].toObject();
        if (existingCourse["courseCode"].toString() == origCode &&
            existingCourse["username"].toString() == userStr) {
            coursesArray[i] = courseObj;
            found = true;
            break;
        }
    }
    if (!found) {
        coursesArray.append(courseObj);
    }

    // Save to file
    saveJsonToFile(coursesArray, getCoursesFilePath());
}

void DataManager::deleteCourse(const std::string& courseCode, const std::string& username) {
    QJsonArray coursesArray = loadCoursesJson();
    QString codeStr = QString::fromStdString(courseCode);
    QString userStr = QString::fromStdString(username);

    // Remove course with matching code and username
    for (int i = coursesArray.size() - 1; i >= 0; --i) {
        QJsonObject courseObj = coursesArray[i].toObject();
        if (courseObj["courseCode"].toString() == codeStr &&
            courseObj["username"].toString() == userStr) {
            coursesArray.removeAt(i);
            break;
        }
    }

    // Save updated array
    saveJsonToFile(coursesArray, getCoursesFilePath());
}

std::vector<Course*> DataManager::loadCourses(const std::string& username) {
    std::vector<Course*> courses;
    QJsonArray coursesArray = loadCoursesJson();

    QString userStr = QString::fromStdString(username);

    for (const QJsonValue& value : coursesArray) {
        QJsonObject courseObj = value.toObject();

        // Filter by username - only load courses for the specified user
        // If username field doesn't exist, skip it (old data without username)
        QString courseUsername = courseObj["username"].toString();
        if (courseUsername.isEmpty() || courseUsername != userStr) {
            continue;  // Skip courses that don't belong to this user
        }

        std::string courseName = courseObj["courseName"].toString().toStdString();
        std::string courseCode = courseObj["courseCode"].toString().toStdString();
        std::string lectureTimes = courseObj["lectureTimes"].toString().toStdString();
        std::string term = courseObj["term"].toString().toStdString();
        std::string instructor = courseObj["instructor"].toString().toStdString();
        std::string color = courseObj["color"].toString().toStdString();
        bool archived = courseObj["archived"].toBool(false);

        Course* course = new Course(courseName, courseCode, lectureTimes, term, instructor);
        course->setColor(color);
        course->setArchived(archived);
        
        // Load lecture time slots
        QJsonArray lectureTimeSlotsArray = courseObj["lectureTimeSlots"].toArray();
        for (const QJsonValue& slotValue : lectureTimeSlotsArray) {
            QJsonObject slotObj = slotValue.toObject();
            LectureTime slot(
                slotObj["dayOfWeek"].toInt(),
                slotObj["startHour"].toInt(),
                slotObj["startMinute"].toInt(),
                slotObj["endHour"].toInt(),
                slotObj["endMinute"].toInt()
            );
            course->addLectureTimeSlot(slot);
        }
        
        courses.push_back(course);
    }

    return courses;
}

void DataManager::saveUser(User* user) {
    if (!user) return;

    // Load existing users
    QJsonArray usersArray = loadUsersJson();

    // Create JSON object for this user
    QJsonObject userObj;
    userObj["username"] = QString::fromStdString(user->getUsername());
    userObj["firstName"] = QString::fromStdString(user->getFirstName());
    userObj["lastName"] = QString::fromStdString(user->getLastName());
    userObj["email"] = QString::fromStdString(user->getEmail());
    userObj["passwordHash"] = QString::fromStdString(user->getPasswordHash());
    userObj["notificationMinutesBeforeCompletion"] = user->getNotificationMinutesBeforeCompletion();

    // Check if user already exists (by username) and update it, otherwise append
    bool found = false;
    for (int i = 0; i < usersArray.size(); ++i) {
        QJsonObject existingUser = usersArray[i].toObject();
        if (existingUser["username"].toString() == QString::fromStdString(user->getUsername())) {
            usersArray[i] = userObj;
            found = true;
            break;
        }
    }
    if (!found) {
        usersArray.append(userObj);
    }

    // Save to file
    saveJsonToFile(usersArray, getUsersFilePath());
}

std::vector<User*> DataManager::loadUsers() {
    std::vector<User*> users;
    QJsonArray usersArray = loadUsersJson();

    for (const QJsonValue& value : usersArray) {
        QJsonObject userObj = value.toObject();

        std::string username = userObj["username"].toString().toStdString();
        std::string email = userObj["email"].toString().toStdString();
        std::string passwordHash = userObj["passwordHash"].toString().toStdString();

        // Load firstName if it exists, otherwise use username
        QString firstNameStr = userObj["firstName"].toString();
        std::string firstName = firstNameStr.isEmpty() ? username : firstNameStr.toStdString();

        // Load lastName if it exists, otherwise use empty string
        QString lastNameStr = userObj["lastName"].toString();
        std::string lastName = lastNameStr.toStdString();

        User* user = new User(username, firstName, lastName, email, passwordHash);

        // Load notification preference if it exists, otherwise use default (10 minutes)
        if (userObj.contains("notificationMinutesBeforeCompletion")) {
            int notificationMinutes = userObj["notificationMinutesBeforeCompletion"].toInt(10);
            user->setNotificationMinutesBeforeCompletion(notificationMinutes);
        }

        users.push_back(user);
    }

    return users;
}

void DataManager::saveReminder(Task* reminder) {
    if (!reminder) return;

    // Load existing reminders
    QJsonArray remindersArray = loadRemindersJson();

    // Create JSON object for this reminder
    QJsonObject reminderObj;
    reminderObj["taskName"] = QString::fromStdString(reminder->getTaskName());
    reminderObj["dueDate"] = static_cast<qint64>(reminder->getDeadline());
    reminderObj["priorityLevel"] = reminder->getPriorityLevel();

    // Check if reminder already exists and update it, otherwise append
    bool found = false;
    for (int i = 0; i < remindersArray.size(); ++i) {
        QJsonObject existingReminder = remindersArray[i].toObject();
        if (existingReminder["taskName"].toString() == QString::fromStdString(reminder->getTaskName())) {
            remindersArray[i] = reminderObj;
            found = true;
            break;
        }
    }
    if (!found) {
        remindersArray.append(reminderObj);
    }

    // Save to file
    saveJsonToFile(remindersArray, getRemindersFilePath());
}

std::vector<Task*> DataManager::loadReminders() {
    // Note: loadReminders needs username - this method signature should be updated
    // to accept username parameter. For now, return empty vector as reminders
    // should be loaded per user through TaskManager which has user context.
    return std::vector<Task*>();
}

std::string DataManager::getDataDirectory() const {
    return "./data";
}

std::string DataManager::getTasksFilePath() const {
    return getDataDirectory() + "/tasks.json";
}

std::string DataManager::getCoursesFilePath() const {
    return getDataDirectory() + "/courses.json";
}

std::string DataManager::getUsersFilePath() const {
    return getDataDirectory() + "/users.json";
}

std::string DataManager::getRemindersFilePath() const {
    return getDataDirectory() + "/reminders.json";
}

// Helper method implementations
QJsonArray DataManager::loadTasksJson() {
    QFile file(QString::fromStdString(getTasksFilePath()));
    if (!file.exists()) {
        return QJsonArray();
    }

    if (file.open(QIODevice::ReadOnly)) {
        QByteArray data = file.readAll();
        file.close();

        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isArray()) {
            return doc.array();
        }
    }

    return QJsonArray();
}

QJsonArray DataManager::loadCoursesJson() {
    QFile file(QString::fromStdString(getCoursesFilePath()));
    if (!file.exists()) {
        return QJsonArray();
    }

    if (file.open(QIODevice::ReadOnly)) {
        QByteArray data = file.readAll();
        file.close();

        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isArray()) {
            return doc.array();
        }
    }

    return QJsonArray();
}

QJsonArray DataManager::loadUsersJson() {
    QFile file(QString::fromStdString(getUsersFilePath()));
    if (!file.exists()) {
        return QJsonArray();
    }

    if (file.open(QIODevice::ReadOnly)) {
        QByteArray data = file.readAll();
        file.close();

        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isArray()) {
            return doc.array();
        }
    }

    return QJsonArray();
}

QJsonArray DataManager::loadRemindersJson() {
    QFile file(QString::fromStdString(getRemindersFilePath()));
    if (!file.exists()) {
        return QJsonArray();
    }

    if (file.open(QIODevice::ReadOnly)) {
        QByteArray data = file.readAll();
        file.close();

        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isArray()) {
            return doc.array();
        }
    }

    return QJsonArray();
}

void DataManager::saveJsonToFile(const QJsonArray& jsonArray, const std::string& filePath) {
    // Ensure directory exists
    QDir dir;
    QString path = QString::fromStdString(filePath);
    QString dirPath = QFileInfo(path).absolutePath();
    if (!dir.exists(dirPath)) {
        dir.mkpath(dirPath);
    }

    QJsonDocument doc(jsonArray);
    QFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
    }
}
