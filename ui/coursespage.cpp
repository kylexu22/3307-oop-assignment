#include "coursespage.h"
#include "SideBar.h"
#include "InterfaceManager.h"
#include "createCourse.h"
#include "createTask.h"
#include "core/Course.h"
#include "core/Task.h"
#include "core/Subtask.h"
#include "core/Category.h"
#include <QDateTime>
#include <ctime>
#include <QBrush>
#include <QColor>
#include <QMouseEvent>

// ClickableTaskWidget implementation
ClickableTaskWidget::ClickableTaskWidget(Task* task, CoursesPage* page, QWidget* parent)
    : QWidget(parent), m_task(task), m_page(page) {
    setCursor(Qt::PointingHandCursor);
}

void ClickableTaskWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton && m_task && m_page) {
        m_page->onTaskClicked(m_task);
    }
    QWidget::mousePressEvent(event);
}

CoursesPage::CoursesPage(InterfaceManager* iface, QWidget *parent)
    : QMainWindow(parent),
    m_interfaceManager(iface),
    m_currentCourse(nullptr)
{
    setupWithSidebar(iface);
    setupCoursesView();
    resize(1000, 600);
    
    if (m_interfaceManager) {
        refreshCourses();
    }
}

void CoursesPage::setupWithSidebar(InterfaceManager* iface)
{
    // Create main content widget
    m_contentWidget = new QWidget(this);
    m_mainLayout = new QVBoxLayout(m_contentWidget);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);

    // Wrapper layout like TaskPage
    QWidget* wrapper = new QWidget(this);
    QHBoxLayout* layout = new QHBoxLayout(wrapper);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    if (iface) {
        m_sidebar = new SideBar(iface, wrapper);
        layout->addWidget(m_sidebar);
    }

    layout->addWidget(m_contentWidget);
    setCentralWidget(wrapper);
}

void CoursesPage::setupCoursesView()
{
    // Header with title and create button
    QWidget* headerWidget = new QWidget(m_contentWidget);
    headerWidget->setStyleSheet("background-color: #ffffff; padding: 20px; border-bottom: 1px solid #e0e0e0;");
    m_headerLayout = new QHBoxLayout(headerWidget);
    m_headerLayout->setContentsMargins(20, 10, 20, 10);
    
    m_titleLabel = new QLabel("My Courses", headerWidget);
    m_titleLabel->setStyleSheet("font-size: 28px; font-weight: bold; color: #2c3e50;");
    m_headerLayout->addWidget(m_titleLabel);
    
    m_headerLayout->addStretch();
    
    m_archivedButton = new QPushButton("📁 Archived", headerWidget);
    m_archivedButton->setStyleSheet(
        "QPushButton {"
        "    background-color: #6c757d;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 6px;"
        "    padding: 10px 20px;"
        "    font-size: 14px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #5a6268;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #495057;"
        "}"
    );
    connect(m_archivedButton, &QPushButton::clicked, this, &CoursesPage::onViewArchivedClicked);
    m_headerLayout->addWidget(m_archivedButton);
    
    m_createCourseButton = new QPushButton("+ Create Course", headerWidget);
    m_createCourseButton->setStyleSheet(
        "QPushButton {"
        "    background-color: #4CAF50;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 6px;"
        "    padding: 10px 20px;"
        "    font-size: 14px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #45a049;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #3d8b40;"
        "}"
    );
    connect(m_createCourseButton, &QPushButton::clicked, this, &CoursesPage::onCreateCourseClicked);
    m_headerLayout->addWidget(m_createCourseButton);
    
    m_mainLayout->addWidget(headerWidget);
    
    // Scroll area for courses
    m_scrollArea = new QScrollArea(m_contentWidget);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setStyleSheet("QScrollArea { border: none; background-color: #f5f5f5; }");
    
    m_scrollContent = new QWidget();
    m_scrollLayout = new QVBoxLayout(m_scrollContent);
    m_scrollLayout->setContentsMargins(20, 20, 20, 20);
    m_scrollLayout->setSpacing(15);
    m_scrollLayout->addStretch();
    
    m_scrollArea->setWidget(m_scrollContent);
    m_mainLayout->addWidget(m_scrollArea);
}

void CoursesPage::setupCourseDetailView(Course* course)
{
    if (!course) return;
    
    m_currentCourse = course;
    
    // Clear main layout
    QLayoutItem* item;
    while ((item = m_mainLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    
    // Create detail view
    m_courseDetailWidget = new QWidget(m_contentWidget);
    m_detailLayout = new QVBoxLayout(m_courseDetailWidget);
    m_detailLayout->setContentsMargins(20, 20, 20, 20);
    m_detailLayout->setSpacing(15);
    
    // Back button and header
    QHBoxLayout* headerLayout = new QHBoxLayout();
    m_backButton = new QPushButton("← Back to Courses", m_courseDetailWidget);
    m_backButton->setStyleSheet(
        "QPushButton {"
        "    background-color: #6c757d;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 6px;"
        "    padding: 8px 16px;"
        "    font-size: 13px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #5a6268;"
        "}"
    );
    connect(m_backButton, &QPushButton::clicked, this, &CoursesPage::onBackToCoursesClicked);
    headerLayout->addWidget(m_backButton);
    headerLayout->addStretch();
    
    // Edit button
    QPushButton* editButton = new QPushButton("Edit Course", m_courseDetailWidget);
    editButton->setStyleSheet(
        "QPushButton {"
        "    background-color: #2196F3;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 6px;"
        "    padding: 8px 16px;"
        "    font-size: 13px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #1976D2;"
        "}"
    );
    connect(editButton, &QPushButton::clicked, [this]() {
        onEditCourseClicked(m_currentCourse);
    });
    headerLayout->addWidget(editButton);
    
    // Archive/Restore button based on course status
    if (m_currentCourse->isArchived()) {
        QPushButton* restoreButton = new QPushButton("Restore Course", m_courseDetailWidget);
        restoreButton->setStyleSheet(
            "QPushButton {"
            "    background-color: #4CAF50;"
            "    color: white;"
            "    border: none;"
            "    border-radius: 6px;"
            "    padding: 8px 16px;"
            "    font-size: 13px;"
            "}"
            "QPushButton:hover {"
            "    background-color: #45a049;"
            "}"
        );
        connect(restoreButton, &QPushButton::clicked, [this]() {
            onRestoreCourseClicked(m_currentCourse);
        });
        headerLayout->addWidget(restoreButton);
    } else {
        QPushButton* archiveButton = new QPushButton("Archive Course", m_courseDetailWidget);
        archiveButton->setStyleSheet(
            "QPushButton {"
            "    background-color: #ff9800;"
            "    color: white;"
            "    border: none;"
            "    border-radius: 6px;"
            "    padding: 8px 16px;"
            "    font-size: 13px;"
            "}"
            "QPushButton:hover {"
            "    background-color: #f57c00;"
            "}"
        );
        connect(archiveButton, &QPushButton::clicked, [this]() {
            onArchiveCourseClicked(m_currentCourse);
        });
        headerLayout->addWidget(archiveButton);
    }
    m_detailLayout->addLayout(headerLayout);
    
    displayCourseDetail(course);
    m_mainLayout->addWidget(m_courseDetailWidget);
}

void CoursesPage::refreshCourses()
{
    displayCourses();
}

void CoursesPage::displayCourses()
{
    // Clear existing course cards
    QLayoutItem* item;
    while ((item = m_scrollLayout->takeAt(0)) != nullptr) {
        if (item->widget()) {
            delete item->widget();
        }
        delete item;
    }
    m_scrollLayout->addStretch();
    
    if (!m_interfaceManager) {
        return;
    }
    
    std::vector<Course*> allCourses = m_interfaceManager->getCoursesForUser();
    
    // Filter to only show non-archived courses
    std::vector<Course*> courses;
    for (Course* course : allCourses) {
        if (!course->isArchived()) {
            courses.push_back(course);
        }
    }
    
    if (courses.empty()) {
        QLabel* emptyLabel = new QLabel("No courses yet. Create your first course!", m_scrollContent);
        emptyLabel->setStyleSheet("font-size: 16px; color: #999; padding: 40px;");
        emptyLabel->setAlignment(Qt::AlignCenter);
        m_scrollLayout->insertWidget(0, emptyLabel);
        return;
    }
    
    for (Course* course : courses) {
        addCourseCard(course);
    }
}

void CoursesPage::addCourseCard(Course* course, bool isArchived)
{
    if (!course) return;
    
    // Get course color
    QString courseColor = QString::fromStdString(course->getColor());
    if (courseColor.isEmpty()) {
        courseColor = "#7c3aed";  // Default purple
    }
    
    // Use QPushButton as the card container for easy click handling
    QPushButton* cardButton = new QPushButton(m_scrollContent);
    cardButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
    
    if (isArchived) {
        cardButton->setStyleSheet(
            QString("QPushButton {"
            "    background-color: #f5f5f5;"
            "    border-radius: 8px;"
            "    border: 1px solid #ccc;"
            "    border-left: 5px solid %1;"
            "    text-align: left;"
            "}"
            "QPushButton:hover {"
            "    border: 2px solid #6c757d;"
            "    border-left: 5px solid %1;"
            "    background-color: #e9ecef;"
            "}"
            "QPushButton:pressed {"
            "    background-color: #dee2e6;"
            "}").arg(courseColor)
        );
    } else {
        cardButton->setStyleSheet(
            QString("QPushButton {"
            "    background-color: white;"
            "    border-radius: 8px;"
            "    border: 1px solid #e0e0e0;"
            "    border-left: 5px solid %1;"
            "    text-align: left;"
            "}"
            "QPushButton:hover {"
            "    border: 2px solid %1;"
            "    border-left: 5px solid %1;"
            "    background-color: #f9fff9;"
            "}"
            "QPushButton:pressed {"
            "    background-color: #f0f8f0;"
            "}").arg(courseColor)
        );
    }
    cardButton->setCursor(Qt::PointingHandCursor);

    // Create layout for the button content
    QVBoxLayout* cardLayout = new QVBoxLayout(cardButton);
    cardLayout->setContentsMargins(20, 20, 20, 20);
    cardLayout->setSpacing(10);
    
    // Course name (large, bold)
    QLabel* nameLabel = new QLabel(QString::fromStdString(course->getCourseName()), cardButton);
    nameLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #2c3e50;");
    nameLabel->setWordWrap(true);
    nameLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    cardLayout->addWidget(nameLabel);
    
    // Course code
    QLabel* codeLabel = new QLabel(QString::fromStdString(course->getCourseCode()), cardButton);
    codeLabel->setStyleSheet("font-size: 14px; color: #666; font-style: italic;");
    codeLabel->setWordWrap(true);
    codeLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    cardLayout->addWidget(codeLabel);
    
    // Separator
    QFrame* separator = new QFrame(cardButton);
    separator->setFrameShape(QFrame::HLine);
    separator->setFrameShadow(QFrame::Sunken);
    separator->setStyleSheet("color: #e0e0e0; max-height: 1px;");
    cardLayout->addWidget(separator);
    
    // Lecture time
    QHBoxLayout* timeLayout = new QHBoxLayout();
    timeLayout->setSpacing(8);
    QLabel* timeIcon = new QLabel("🕐", cardButton);
    timeIcon->setStyleSheet("font-size: 16px;");
    timeIcon->setFixedWidth(20);
    QLabel* timeLabel = new QLabel(QString::fromStdString(course->getLectureTimes()), cardButton);
    timeLabel->setStyleSheet("font-size: 14px; color: #555;");
    timeLabel->setWordWrap(true);
    timeLayout->addWidget(timeIcon);
    timeLayout->addWidget(timeLabel);
    timeLayout->addStretch();
    cardLayout->addLayout(timeLayout);
    
    // Instructor
    QHBoxLayout* instructorLayout = new QHBoxLayout();
    instructorLayout->setSpacing(8);
    QLabel* instructorIcon = new QLabel("👤", cardButton);
    instructorIcon->setStyleSheet("font-size: 16px;");
    instructorIcon->setFixedWidth(20);
    QLabel* instructorLabel = new QLabel(QString::fromStdString(course->getInstructor()), cardButton);
    instructorLabel->setStyleSheet("font-size: 14px; color: #555;");
    instructorLabel->setWordWrap(true);
    instructorLayout->addWidget(instructorIcon);
    instructorLayout->addWidget(instructorLabel);
    instructorLayout->addStretch();
    cardLayout->addLayout(instructorLayout);
    
    // Task count
    std::vector<Task*> courseTasks = getTasksForCourse(course);
    QHBoxLayout* taskLayout = new QHBoxLayout();
    taskLayout->setSpacing(8);
    QLabel* taskIcon = new QLabel("📋", cardButton);
    taskIcon->setStyleSheet("font-size: 16px;");
    taskIcon->setFixedWidth(20);
    QLabel* taskLabel = new QLabel(QString::number(courseTasks.size()) + " task(s)", cardButton);
    taskLabel->setStyleSheet("font-size: 14px; color: #555;");
    taskLayout->addWidget(taskIcon);
    taskLayout->addWidget(taskLabel);
    taskLayout->addStretch();
    cardLayout->addLayout(taskLayout);
    
    // Connect click to show course detail
    connect(cardButton, &QPushButton::clicked, [this, course]() {
        onCourseClicked(course);
    });
    
    m_scrollLayout->insertWidget(m_scrollLayout->count() - 1, cardButton);
}

void CoursesPage::displayCourseDetail(Course* course)
{
    if (!course) return;
    
    // Get course color
    QString courseColor = QString::fromStdString(course->getColor());
    if (courseColor.isEmpty()) {
        courseColor = "#7c3aed";  // Default purple
    }
    
    // Course title with color indicator
    QHBoxLayout* titleLayout = new QHBoxLayout();
    titleLayout->setSpacing(12);
    
    // Color dot indicator
    QLabel* colorDot = new QLabel(m_courseDetailWidget);
    colorDot->setFixedSize(16, 16);
    colorDot->setStyleSheet(QString(
        "background-color: %1;"
        "border-radius: 8px;"
        "border: 2px solid %2;"
    ).arg(courseColor).arg(QColor(courseColor).darker(120).name()));
    titleLayout->addWidget(colorDot);
    
    // Course title
    m_courseDetailTitle = new QLabel(QString::fromStdString(course->getCourseName()), m_courseDetailWidget);
    m_courseDetailTitle->setStyleSheet("font-size: 28px; font-weight: bold; color: #2c3e50;");
    titleLayout->addWidget(m_courseDetailTitle);
    titleLayout->addStretch();
    m_detailLayout->addLayout(titleLayout);
    
    // Course code
    QLabel* codeLabel = new QLabel(QString::fromStdString(course->getCourseCode()), m_courseDetailWidget);
    codeLabel->setStyleSheet("font-size: 18px; color: #666; font-style: italic; margin-bottom: 10px;");
    m_detailLayout->addWidget(codeLabel);
    
    // Course info section
    QFrame* infoFrame = new QFrame(m_courseDetailWidget);
    infoFrame->setStyleSheet("background-color: white; border-radius: 8px; padding: 15px; border: 1px solid #e0e0e0;");
    QVBoxLayout* infoLayout = new QVBoxLayout(infoFrame);
    infoLayout->setSpacing(10);
    
    QHBoxLayout* timeLayout = new QHBoxLayout();
    QLabel* timeIcon = new QLabel("🕐", infoFrame);
    timeIcon->setStyleSheet("font-size: 18px;");
    QLabel* timeLabel = new QLabel("<b>Lecture Time:</b> " + QString::fromStdString(course->getLectureTimes()), infoFrame);
    timeLabel->setStyleSheet("font-size: 14px; color: #555;");
    timeLayout->addWidget(timeIcon);
    timeLayout->addWidget(timeLabel);
    timeLayout->addStretch();
    infoLayout->addLayout(timeLayout);
    
    QHBoxLayout* instructorLayout = new QHBoxLayout();
    QLabel* instructorIcon = new QLabel("👤", infoFrame);
    instructorIcon->setStyleSheet("font-size: 18px;");
    QLabel* instructorLabel = new QLabel("<b>Instructor:</b> " + QString::fromStdString(course->getInstructor()), infoFrame);
    instructorLabel->setStyleSheet("font-size: 14px; color: #555;");
    instructorLayout->addWidget(instructorIcon);
    instructorLayout->addWidget(instructorLabel);
    instructorLayout->addStretch();
    infoLayout->addLayout(instructorLayout);
    
    if (!course->getTerm().empty()) {
        QHBoxLayout* termLayout = new QHBoxLayout();
        QLabel* termIcon = new QLabel("📅", infoFrame);
        termIcon->setStyleSheet("font-size: 18px;");
        QLabel* termLabel = new QLabel("<b>Term:</b> " + QString::fromStdString(course->getTerm()), infoFrame);
        termLabel->setStyleSheet("font-size: 14px; color: #555;");
        termLayout->addWidget(termIcon);
        termLayout->addWidget(termLabel);
        termLayout->addStretch();
        infoLayout->addLayout(termLayout);
    }
    
    m_detailLayout->addWidget(infoFrame);
    
    // Tasks section
    QLabel* tasksTitle = new QLabel("Tasks", m_courseDetailWidget);
    tasksTitle->setStyleSheet("font-size: 22px; font-weight: bold; color: #2c3e50; margin-top: 20px;");
    m_detailLayout->addWidget(tasksTitle);
    
    m_tasksListWidget = new QListWidget(m_courseDetailWidget);
    m_tasksListWidget->setStyleSheet(
        "QListWidget {"
        "    background-color: white;"
        "    border: 1px solid #e0e0e0;"
        "    border-radius: 8px;"
        "    padding: 5px;"
        "}"
        "QListWidget::item {"
        "    border-bottom: 1px solid #f0f0f0;"
        "    padding: 10px;"
        "    min-height: 60px;"
        "}"
        "QListWidget::item:hover {"
        "    background-color: #f5f5f5;"
        "}"
    );
    // Enable word wrap for list items
    m_tasksListWidget->setWordWrap(true);
    
    std::vector<Task*> courseTasks = getTasksForCourse(course);
    if (courseTasks.empty()) {
        QListWidgetItem* emptyItem = new QListWidgetItem("No tasks linked to this course yet.");
        emptyItem->setFlags(Qt::NoItemFlags);
        emptyItem->setForeground(QBrush(QColor("#999")));
        m_tasksListWidget->addItem(emptyItem);
    } else {
        for (Task* task : courseTasks) {
            addTaskToDisplay(task, m_tasksListWidget);
        }
    }
    
    m_detailLayout->addWidget(m_tasksListWidget);
    m_detailLayout->addStretch();
}

void CoursesPage::addTaskToDisplay(Task* task, QListWidget* listWidget)
{
    if (!task || !listWidget) return;
    
    QString taskName = QString::fromStdString(task->getTaskName());
    std::time_t dueDate = task->getDeadline();
    QDateTime qDueDate = QDateTime::fromSecsSinceEpoch(dueDate);
    QString dueDateStr = qDueDate.toString("MMM dd, yyyy hh:mm AP");
    
    // Format estimated time duration
    int estimatedTimeMinutes = task->getEstimatedTime();
    QString estimatedDurationStr;
    if (estimatedTimeMinutes < 60) {
        estimatedDurationStr = QString("%1 min").arg(estimatedTimeMinutes);
    } else {
        int hours = estimatedTimeMinutes / 60;
        int minutes = estimatedTimeMinutes % 60;
        if (minutes == 0) {
            estimatedDurationStr = QString("%1 hr").arg(hours);
        } else {
            estimatedDurationStr = QString("%1 hr %2 min").arg(hours).arg(minutes);
        }
    }
    
    QString categoryStr = "Personal";
    switch (task->getCategory()) {
        case Category::Assignment:
            categoryStr = "Assignment";
            break;
        case Category::Exam:
            categoryStr = "Exam";
            break;
        case Category::Homework:
            categoryStr = "Homework";
            break;
        case Category::Reading:
            categoryStr = "Reading";
            break;
        default:
            categoryStr = "Personal";
    }
    
    QString statusStr = task->getStatus() ? "✓ Completed" : "○ Pending";
    QString statusColor = task->getStatus() ? "#4CAF50" : "#ff9800";
    
    // Escape HTML special characters in task name and other text
    taskName = taskName.toHtmlEscaped();
    categoryStr = categoryStr.toHtmlEscaped();
    dueDateStr = dueDateStr.toHtmlEscaped();
    statusStr = statusStr.toHtmlEscaped();
    
    // Escape estimated duration string
    estimatedDurationStr = estimatedDurationStr.toHtmlEscaped();
    
    QString itemText = QString("<b>%1</b><br>"
                              "Category: %2 | Due: %3<br>"
                              "Est. Duration: %4<br>"
                              "Status: <span style='color: %5;'>%6</span>")
                      .arg(taskName)
                      .arg(categoryStr)
                      .arg(dueDateStr)
                      .arg(estimatedDurationStr)
                      .arg(statusColor)
                      .arg(statusStr);
    
    // Create a clickable widget to display the task with HTML rendering
    ClickableTaskWidget* taskWidget = new ClickableTaskWidget(task, this, listWidget);
    taskWidget->setObjectName("courseTaskWidget");
    
    QVBoxLayout* taskLayout = new QVBoxLayout(taskWidget);
    taskLayout->setContentsMargins(10, 10, 10, 10);
    taskLayout->setSpacing(5);
    
    QLabel* taskLabel = new QLabel(itemText, taskWidget);
    taskLabel->setWordWrap(true);
    taskLabel->setTextFormat(Qt::RichText);
    taskLabel->setStyleSheet("font-size: 13px; color: #333;");
    taskLabel->setAttribute(Qt::WA_TransparentForMouseEvents, true); // Don't intercept mouse events
    taskLayout->addWidget(taskLabel);
    
    // Style the widget
    taskWidget->setStyleSheet(
        "QWidget#courseTaskWidget {"
        "    background-color: white;"
        "    border: 1px solid #e0e0e0;"
        "    border-radius: 4px;"
        "}"
        "QWidget#courseTaskWidget:hover {"
        "    background-color: #f5f5f5;"
        "    border: 2px solid #4CAF50;"
        "}"
    );
    
    // Create list item
    QListWidgetItem* item = new QListWidgetItem();
    item->setData(Qt::UserRole, QVariant::fromValue<Task*>(task));
    item->setSizeHint(QSize(listWidget->width() - 20, 80));
    
    listWidget->addItem(item);
    listWidget->setItemWidget(item, taskWidget);
}

std::vector<Task*> CoursesPage::getTasksForCourse(Course* course)
{
    std::vector<Task*> result;
    if (!course || !m_interfaceManager) {
        return result;
    }
    
    std::vector<Task*> allTasks = m_interfaceManager->getTasksForUser();
    for (Task* task : allTasks) {
        if (task->getCourse() && task->getCourse()->getCourseCode() == course->getCourseCode()) {
            result.push_back(task);
        }
    }
    
    return result;
}

void CoursesPage::onCreateCourseClicked()
{
    CreateCourse dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString courseName = dialog.courseName();
        QString courseCode = dialog.courseCode();
        QString lectureTime = dialog.lectureTime();
        QString instructor = dialog.instructor();
        QString term = dialog.term();
        std::vector<LectureTime> lectureTimeSlots = dialog.getLectureTimeSlots();
        
        if (courseName.isEmpty() || courseCode.isEmpty()) {
            QMessageBox::warning(this, "Invalid Input", "Course name and course code are required.");
            return;
        }
        
        if (m_interfaceManager) {
            Course* newCourse = m_interfaceManager->addCourse(
                courseName.toStdString(),
                courseCode.toStdString(),
                lectureTime.toStdString(),
                term.toStdString(),
                instructor.toStdString()
            );
            
            if (newCourse) {
                // Set lecture time slots and color
                newCourse->setLectureTimeSlots(lectureTimeSlots);
                newCourse->setColor(dialog.color().toStdString());
                m_interfaceManager->saveCourse(newCourse);
                refreshCourses();
            }
        }
    }
}

void CoursesPage::onEditCourseClicked(Course* course)
{
    if (!course) return;
    
    // Store original course code before editing
    std::string originalCourseCode = course->getCourseCode();
    
    CreateCourse dialog(course, this);
    if (dialog.exec() == QDialog::Accepted) {
        QString courseName = dialog.courseName();
        QString courseCode = dialog.courseCode();
        QString instructor = dialog.instructor();
        QString term = dialog.term();
        std::vector<LectureTime> lectureTimeSlots = dialog.getLectureTimeSlots();
        
        if (courseName.isEmpty() || courseCode.isEmpty()) {
            QMessageBox::warning(this, "Invalid Input", "Course name and course code are required.");
            return;
        }
        
        // Update course properties
        course->setCourseName(courseName.toStdString());
        course->setCourseCode(courseCode.toStdString());
        course->setLectureTimeSlots(lectureTimeSlots);
        course->setColor(dialog.color().toStdString());
        course->setInstructor(instructor.toStdString());
        course->setTerm(term.toStdString());
        
        // Save the updated course (pass original code to properly update JSON entry)
        if (m_interfaceManager) {
            m_interfaceManager->saveCourse(course, originalCourseCode);
        }
        
        // Refresh the course detail view
        setupCourseDetailView(course);
    }
}

void CoursesPage::onCourseClicked(Course* course)
{
    if (course) {
        setupCourseDetailView(course);
    }
}

void CoursesPage::onBackToCoursesClicked()
{
    m_currentCourse = nullptr;
    
    // Clear main layout
    QLayoutItem* item;
    while ((item = m_mainLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    
    setupCoursesView();
    refreshCourses();
}

void CoursesPage::onArchiveCourseClicked(Course* course)
{
    if (!course) return;
    
    int ret = QMessageBox::question(this, "Archive Course", 
                                    "Are you sure you want to archive this course?\nYou can restore it later from the Archived section.",
                                    QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        course->setArchived(true);
        if (m_interfaceManager) {
            m_interfaceManager->saveCourse(course);
        }
        onBackToCoursesClicked();
    }
}

void CoursesPage::onRestoreCourseClicked(Course* course)
{
    if (!course) return;
    
    int ret = QMessageBox::question(this, "Restore Course", 
                                    "Are you sure you want to restore this course?",
                                    QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        course->setArchived(false);
        if (m_interfaceManager) {
            m_interfaceManager->saveCourse(course);
        }
        onBackToActiveClicked();
    }
}

void CoursesPage::onViewArchivedClicked()
{
    m_viewingArchived = true;
    m_currentCourse = nullptr;
    
    // Clear main layout
    QLayoutItem* item;
    while ((item = m_mainLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    
    setupArchivedCoursesView();
    displayArchivedCourses();
}

void CoursesPage::onBackToActiveClicked()
{
    m_viewingArchived = false;
    m_currentCourse = nullptr;
    
    // Clear main layout
    QLayoutItem* item;
    while ((item = m_mainLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    
    setupCoursesView();
    refreshCourses();
}

void CoursesPage::setupArchivedCoursesView()
{
    // Header with title and back button
    QWidget* headerWidget = new QWidget(m_contentWidget);
    headerWidget->setStyleSheet("background-color: #ffffff; padding: 20px; border-bottom: 1px solid #e0e0e0;");
    m_headerLayout = new QHBoxLayout(headerWidget);
    m_headerLayout->setContentsMargins(20, 10, 20, 10);
    
    QPushButton* backButton = new QPushButton("← Back to Active Courses", headerWidget);
    backButton->setStyleSheet(
        "QPushButton {"
        "    background-color: #6c757d;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 6px;"
        "    padding: 10px 20px;"
        "    font-size: 14px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #5a6268;"
        "}"
    );
    connect(backButton, &QPushButton::clicked, this, &CoursesPage::onBackToActiveClicked);
    m_headerLayout->addWidget(backButton);
    
    m_headerLayout->addStretch();
    
    m_titleLabel = new QLabel("Archived Courses", headerWidget);
    m_titleLabel->setStyleSheet("font-size: 28px; font-weight: bold; color: #6c757d;");
    m_headerLayout->addWidget(m_titleLabel);
    
    m_headerLayout->addStretch();
    
    m_mainLayout->addWidget(headerWidget);
    
    // Scroll area for courses
    m_scrollArea = new QScrollArea(m_contentWidget);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setStyleSheet("QScrollArea { border: none; background-color: #f5f5f5; }");
    
    m_scrollContent = new QWidget();
    m_scrollLayout = new QVBoxLayout(m_scrollContent);
    m_scrollLayout->setContentsMargins(20, 20, 20, 20);
    m_scrollLayout->setSpacing(15);
    m_scrollLayout->addStretch();
    
    m_scrollArea->setWidget(m_scrollContent);
    m_mainLayout->addWidget(m_scrollArea);
}

void CoursesPage::displayArchivedCourses()
{
    // Clear existing course cards
    QLayoutItem* item;
    while ((item = m_scrollLayout->takeAt(0)) != nullptr) {
        if (item->widget()) {
            delete item->widget();
        }
        delete item;
    }
    m_scrollLayout->addStretch();
    
    if (!m_interfaceManager) {
        return;
    }
    
    std::vector<Course*> allCourses = m_interfaceManager->getCoursesForUser();
    
    // Filter to only show archived courses
    std::vector<Course*> archivedCourses;
    for (Course* course : allCourses) {
        if (course->isArchived()) {
            archivedCourses.push_back(course);
        }
    }
    
    if (archivedCourses.empty()) {
        QLabel* emptyLabel = new QLabel("No archived courses.", m_scrollContent);
        emptyLabel->setStyleSheet("font-size: 16px; color: #999; padding: 40px;");
        emptyLabel->setAlignment(Qt::AlignCenter);
        m_scrollLayout->insertWidget(0, emptyLabel);
        return;
    }
    
    for (Course* course : archivedCourses) {
        addCourseCard(course, true);
    }
}

void CoursesPage::onTaskClicked(Task* task)
{
    if (!task || !m_interfaceManager) return;

    // Show task details in a dialog
    QString details = QString("Task: %1\n\n")
                          .arg(QString::fromStdString(task->getTaskName()));

    if (task->getCourse()) {
        details += QString("Course: %1\n")
        .arg(QString::fromStdString(task->getCourse()->getCourseCode()));
    }

    QDateTime dueDate = QDateTime::fromSecsSinceEpoch(task->getDeadline());
    details += QString("Due: %1\n")
                   .arg(dueDate.toString("MMMM d, yyyy hh:mm AP"));

    // Add estimated duration
    int estimatedTimeMinutes = task->getEstimatedTime();
    QString estimatedDurationStr;
    if (estimatedTimeMinutes < 60) {
        estimatedDurationStr = QString("%1 min").arg(estimatedTimeMinutes);
    } else {
        int hours = estimatedTimeMinutes / 60;
        int minutes = estimatedTimeMinutes % 60;
        if (minutes == 0) {
            estimatedDurationStr = QString("%1 hr").arg(hours);
        } else {
            estimatedDurationStr = QString("%1 hr %2 min").arg(hours).arg(minutes);
        }
    }
    details += QString("Estimated Duration: %1\n").arg(estimatedDurationStr);

    details += QString("Priority: %1/10\n")
                   .arg(task->getPriorityLevel());

    QString categoryStr;
    switch (task->getCategory()) {
    case Category::Assignment:
        categoryStr = "Assignment";
        break;
    case Category::Exam:
        categoryStr = "Exam";
        break;
    case Category::Homework:
        categoryStr = "Homework";
        break;
    case Category::Reading:
        categoryStr = "Reading";
        break;
    }
    details += QString("Category: %1\n").arg(categoryStr);

    if (task->getStatus()) {
        details += "\nStatus: ✓ Completed";
    }

    if (!task->getNotes().empty()) {
        details += QString("\n\nNotes:\n%1")
        .arg(QString::fromStdString(task->getNotes()));
    }

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Task Details");
    msgBox.setText(details);
    msgBox.setStandardButtons(QMessageBox::Ok);

    // Add action buttons
    QPushButton* editButton = msgBox.addButton("Edit", QMessageBox::ActionRole);
    QPushButton* toggleButton = msgBox.addButton(task->getStatus() ? "Mark Incomplete" : "Mark Complete", QMessageBox::ActionRole);
    QPushButton* deleteButton = msgBox.addButton("Delete", QMessageBox::ActionRole);

    msgBox.exec();

    if (msgBox.clickedButton() == editButton) {
        editTaskFromDialog(task);
    } else if (msgBox.clickedButton() == toggleButton) {
        m_interfaceManager->toggleTaskStatus(task);
        refreshCourseDetail();
    } else if (msgBox.clickedButton() == deleteButton) {
        QMessageBox::StandardButton confirm = QMessageBox::question(
            this,
            "Delete Task",
            QString("Are you sure you want to delete '%1'?").arg(QString::fromStdString(task->getTaskName())),
            QMessageBox::Yes | QMessageBox::No
            );

        if (confirm == QMessageBox::Yes) {
            m_interfaceManager->deleteTask(task);
            refreshCourseDetail();
        }
    }
}

void CoursesPage::editTaskFromDialog(Task* task)
{
    if (!task || !m_interfaceManager) {
        return;
    }

    // Open edit dialog with task data pre-filled
    CreateTask editDialog(task, m_interfaceManager, this);
    if (editDialog.exec() == QDialog::Accepted) {
        // Get form data
        QString taskName = editDialog.taskName();
        if (taskName.isEmpty()) {
            QMessageBox::warning(this, "Error", "Task name cannot be empty.");
            return;
        }

        int priorityLevel = editDialog.priorityLevel();
        QString courseCode = editDialog.course();
        QString categoryStr = editDialog.category();
        QDateTime dueDateTime = editDialog.dueDateTime();
        int estimatedTimeMinutes = editDialog.estimatedTimeMinutes();

        // Convert category string to Category enum
        Category category;
        if (categoryStr == "Assignment") {
            category = Category::Assignment;
        } else if (categoryStr == "Quiz") {
            category = Category::Exam;
        } else if (categoryStr == "Exam") {
            category = Category::Exam;
        } else {
            category = Category::Homework;
        }

        // Find or create course
        // If courseCode is "None" or empty, set course to nullptr (task not linked to any course)
        Course* course = nullptr;
        if (!courseCode.isEmpty() && courseCode != "None") {
            course = m_interfaceManager->getCourseByCode(courseCode.toStdString());
            if (!course) {
                course = m_interfaceManager->addCourse(
                    courseCode.toStdString(),
                    courseCode.toStdString(),
                    "", "", ""
                    );
            }
        }
        // If courseCode is "None" or empty, course remains nullptr - task is not linked to any course

        // Convert QDateTime to std::time_t
        std::time_t dueDate = dueDateTime.toSecsSinceEpoch();

        // Get estimated time directly from the dialog (already in minutes)
        int estimatedTime = estimatedTimeMinutes;
        
        // Only default if estimated time is zero or negative
        if (estimatedTime <= 0) {
            estimatedTime = 120; // Default to 2 hours
        }

        // Update task properties
        task->setTaskName(taskName.toStdString());
        task->setPriorityLevel(priorityLevel);
        task->setCourse(course);
        task->setDueDate(dueDate);
        task->setEstimatedTime(estimatedTime);
        task->setCategory(category);

        // Update notes
        QString notes = editDialog.notes();
        task->setNotes(notes.toStdString());

        // Update isDaily flag
        bool isDaily = editDialog.isDaily();
        task->setIsDaily(isDaily);

        // Update subtasks - remove old ones first
        for (auto* subtask : task->getSubtasks()) {
            task->removeSubtask(subtask);
            delete subtask;
        }

        // Add new subtasks
        auto subtasks = editDialog.getSubtasks();
        for (const auto& [name, completed] : subtasks) {
            if (!name.isEmpty()) {
                Subtask* newSubtask = new Subtask(task, name.toStdString());
                newSubtask->setCompleted(completed);
                task->addSubtask(newSubtask);
            }
        }

        // Save the updated task
        m_interfaceManager->editTask(task);

        // Refresh the course detail view
        refreshCourseDetail();
    }
}

void CoursesPage::refreshCourseDetail()
{
    if (m_currentCourse && m_detailLayout && m_tasksListWidget) {
        // Clear the tasks list widget
        m_tasksListWidget->clear();
        
        // Reload tasks for the current course
        std::vector<Task*> courseTasks = getTasksForCourse(m_currentCourse);
        if (courseTasks.empty()) {
            QListWidgetItem* emptyItem = new QListWidgetItem("No tasks linked to this course yet.");
            emptyItem->setFlags(Qt::NoItemFlags);
            emptyItem->setForeground(QBrush(QColor("#999")));
            m_tasksListWidget->addItem(emptyItem);
        } else {
            for (Task* task : courseTasks) {
                addTaskToDisplay(task, m_tasksListWidget);
            }
        }
    }
}
