#include "CalendarPage.h"
#include "InterfaceManager.h"
#include "SideBar.h"
#include "core/Task.h"
#include "core/Course.h"
#include "core/LectureTime.h"
#include "core/Category.h"
#include "core/Subtask.h"
#include "ui/createTask.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QScrollArea>
#include <QFrame>
#include <QFont>
#include <QMessageBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDateTime>
#include <QCalendarWidget>
#include <QMouseEvent>
#include <QEvent>
#include <QVBoxLayout>
#include <QListWidget>
#include <QListWidgetItem>
#include <QVariant>
#include <QLocale>
#include <algorithm>
#include <ctime>

CalendarPage::CalendarPage(InterfaceManager* iface, QWidget* parent)
    : QWidget(parent),
    m_interfaceManager(iface),
    m_currentDate(QDate::currentDate()),
    m_isMonthlyView(true),
    m_hideLectures(false),
    m_filterCourseCode(""),
    m_sidebar(nullptr),
    m_contentWidget(nullptr),
    m_mainLayout(nullptr),
    m_topLayout(nullptr),
    m_calendarGrid(nullptr),
    m_weekLayout(nullptr),
    m_scrollArea(nullptr),
    m_prevButton(nullptr),
    m_nextButton(nullptr),
    m_todayButton(nullptr),
    m_viewComboBox(nullptr),
    m_monthComboBox(nullptr),
    m_yearComboBox(nullptr),
    m_hideLecturesCheckBox(nullptr),
    m_courseFilterComboBox(nullptr),
    m_dateLabel(nullptr)
{
    setupUi();
    setupWithSidebar();
    resize(1200, 700);
}

CalendarPage::~CalendarPage()
{
    // Qt will handle widget deletion automatically
}

void CalendarPage::setupUi()
{
    // Main horizontal layout: sidebar | calendar content
    m_mainLayout = new QHBoxLayout(this);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);

    // Content widget (right side)
    m_contentWidget = new QWidget(this);
    m_contentWidget->setStyleSheet("background: #f3f3f3;");
    QVBoxLayout* contentLayout = new QVBoxLayout(m_contentWidget);
    contentLayout->setContentsMargins(20, 20, 20, 20);
    contentLayout->setSpacing(15);

    // Top control bar
    m_topLayout = new QHBoxLayout();
    m_topLayout->setSpacing(10);

    // View selector
    m_viewComboBox = new QComboBox(m_contentWidget);
    m_viewComboBox->addItem("Monthly");
    m_viewComboBox->addItem("Weekly");
    m_viewComboBox->setStyleSheet(
        "QComboBox {"
        "  padding: 8px 12px;"
        "  border: 1px solid #d1d5db;"
        "  border-radius: 6px;"
        "  background: white;"
        "  font-size: 13px;"
        "}"
        "QComboBox:hover {"
        "  border-color: #3b82f6;"
        "}"
        );
    connect(m_viewComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CalendarPage::onViewChanged);

    // Date label
    m_dateLabel = new QLabel(m_contentWidget);
    QFont dateFont = m_dateLabel->font();
    dateFont.setPointSize(20);
    dateFont.setBold(true);
    m_dateLabel->setFont(dateFont);
    m_dateLabel->setStyleSheet("color: #111827; padding: 8px;");
    updateMonthLabel();

    // Month selector
    m_monthComboBox = new QComboBox(m_contentWidget);
    QLocale locale = QLocale::system();
    for (int i = 1; i <= 12; ++i) {
        m_monthComboBox->addItem(locale.monthName(i, QLocale::LongFormat));
    }
    m_monthComboBox->setCurrentIndex(m_currentDate.month() - 1);
    m_monthComboBox->setStyleSheet(
        "QComboBox {"
        "  padding: 6px 10px;"
        "  border: 1px solid #d1d5db;"
        "  border-radius: 6px;"
        "  background: white;"
        "  font-size: 12px;"
        "}"
        );
    connect(m_monthComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CalendarPage::onMonthChanged);

    // Year selector
    m_yearComboBox = new QComboBox(m_contentWidget);
    int currentYear = QDate::currentDate().year();
    for (int year = currentYear - 5; year <= currentYear + 5; ++year) {
        m_yearComboBox->addItem(QString::number(year), year);
    }
    m_yearComboBox->setCurrentIndex(5); // Current year
    m_yearComboBox->setStyleSheet(
        "QComboBox {"
        "  padding: 6px 10px;"
        "  border: 1px solid #d1d5db;"
        "  border-radius: 6px;"
        "  background: white;"
        "  font-size: 12px;"
        "}"
        );
    connect(m_yearComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CalendarPage::onYearChanged);

    // Navigation buttons
    m_prevButton = new QPushButton("◀", m_contentWidget);
    m_prevButton->setStyleSheet(
        "QPushButton {"
        "  background: #3b82f6;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 6px;"
        "  padding: 8px 16px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "  background: #2563eb;"
        "}"
        );
    connect(m_prevButton, &QPushButton::clicked, this, &CalendarPage::onPreviousMonth);

    m_nextButton = new QPushButton("▶", m_contentWidget);
    m_nextButton->setStyleSheet(
        "QPushButton {"
        "  background: #3b82f6;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 6px;"
        "  padding: 8px 16px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "  background: #2563eb;"
        "}"
        );
    connect(m_nextButton, &QPushButton::clicked, this, &CalendarPage::onNextMonth);

    m_todayButton = new QPushButton("Today", m_contentWidget);
    m_todayButton->setStyleSheet(
        "QPushButton {"
        "  background: #10b981;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 6px;"
        "  padding: 8px 16px;"
        "  font-size: 13px;"
        "  font-weight: 500;"
        "}"
        "QPushButton:hover {"
        "  background: #059669;"
        "}"
        );
    connect(m_todayButton, &QPushButton::clicked, this, [this]() {
        m_currentDate = QDate::currentDate();
        refresh();
    });

    // Hide lectures checkbox
    m_hideLecturesCheckBox = new QCheckBox("Hide Lectures", m_contentWidget);
    m_hideLecturesCheckBox->setStyleSheet(
        "QCheckBox {"
        "  font-size: 13px;"
        "  color: #374151;"
        "  padding: 6px;"
        "}"
        "QCheckBox::indicator {"
        "  width: 16px;"
        "  height: 16px;"
        "}"
        );
    connect(m_hideLecturesCheckBox, &QCheckBox::toggled, this, &CalendarPage::onHideLecturesToggled);

    // Course filter dropdown
    m_courseFilterComboBox = new QComboBox(m_contentWidget);
    m_courseFilterComboBox->addItem("All Courses", "");
    m_courseFilterComboBox->setStyleSheet(
        "QComboBox {"
        "  padding: 6px 10px;"
        "  border: 1px solid #d1d5db;"
        "  border-radius: 6px;"
        "  background: white;"
        "  font-size: 12px;"
        "  min-width: 120px;"
        "}"
        );
    // Populate with courses
    if (m_interfaceManager) {
        std::vector<Course*> courses = m_interfaceManager->getCoursesForUser();
        for (Course* course : courses) {
            if (course && !course->isArchived()) {
                QString code = QString::fromStdString(course->getCourseCode());
                QString name = QString::fromStdString(course->getCourseName());
                m_courseFilterComboBox->addItem(code + " - " + name, code);
            }
        }
    }
    connect(m_courseFilterComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CalendarPage::onCourseFilterChanged);

    // Add widgets to top layout
    m_topLayout->addWidget(m_viewComboBox);
    m_topLayout->addSpacing(20);
    m_topLayout->addWidget(m_prevButton);
    m_topLayout->addWidget(m_dateLabel);
    m_topLayout->addWidget(m_nextButton);
    m_topLayout->addSpacing(20);
    m_topLayout->addWidget(m_monthComboBox);
    m_topLayout->addWidget(m_yearComboBox);
    m_topLayout->addStretch();
    m_topLayout->addWidget(m_courseFilterComboBox);
    m_topLayout->addSpacing(10);
    m_topLayout->addWidget(m_hideLecturesCheckBox);
    m_topLayout->addSpacing(10);
    m_topLayout->addWidget(m_todayButton);

    contentLayout->addLayout(m_topLayout);

    // Calendar area (scrollable)
    m_scrollArea = new QScrollArea(m_contentWidget);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setStyleSheet(
        "QScrollArea {"
        "  border: none;"
        "  background: #f3f3f3;"
        "}"
        );

    // Calendar widget will be created in refresh() with appropriate layout
    // Start with a placeholder - refresh() will replace it
    QWidget* calendarWidget = new QWidget();
    calendarWidget->setStyleSheet("background: white;");
    m_scrollArea->setWidget(calendarWidget);
    
    // Initialize layout pointers to null - they'll be created in refresh()
    m_calendarGrid = nullptr;
    m_weekLayout = nullptr;

    contentLayout->addWidget(m_scrollArea);

    // Don't call refresh here - it will be called after setupWithSidebar completes
    // This ensures all widgets are properly initialized first
}

void CalendarPage::setupWithSidebar()
{
    if (!m_mainLayout || !m_contentWidget) {
        return; // Not initialized yet
    }

    if (m_interfaceManager) {
        m_sidebar = new SideBar(m_interfaceManager, this);
        m_mainLayout->addWidget(m_sidebar);
    }
    m_mainLayout->addWidget(m_contentWidget, 1);

    // Now that everything is set up, refresh the calendar display
    refresh();
}

void CalendarPage::refresh()
{
    if (!m_scrollArea) {
        return; // Not fully initialized yet
    }
    
    // Update course filter dropdown
    if (m_courseFilterComboBox && m_interfaceManager) {
        QString currentFilter = m_filterCourseCode;
        m_courseFilterComboBox->blockSignals(true);
        m_courseFilterComboBox->clear();
        m_courseFilterComboBox->addItem("All Courses", "");
        
        std::vector<Course*> courses = m_interfaceManager->getCoursesForUser();
        int selectedIndex = 0;
        for (Course* course : courses) {
            if (course && !course->isArchived()) {
                QString code = QString::fromStdString(course->getCourseCode());
                QString name = QString::fromStdString(course->getCourseName());
                m_courseFilterComboBox->addItem(code + " - " + name, code);
                if (code == currentFilter) {
                    selectedIndex = m_courseFilterComboBox->count() - 1;
                }
            }
        }
        m_courseFilterComboBox->setCurrentIndex(selectedIndex);
        m_courseFilterComboBox->blockSignals(false);
    }
    
    // Clear widget mappings
    m_widgetToDate.clear();
    m_dayWidgets.clear();
    
    // Delete old calendar widget and create new one with appropriate layout
    QWidget* oldWidget = m_scrollArea->widget();
    if (oldWidget) {
        oldWidget->deleteLater();
    }
    
    QWidget* calendarWidget = new QWidget();
    calendarWidget->setStyleSheet("background: white;");
    
    if (m_isMonthlyView) {
        m_calendarGrid = new QGridLayout(calendarWidget);
        m_calendarGrid->setSpacing(1);
        m_calendarGrid->setContentsMargins(1, 1, 1, 1);
        m_weekLayout = nullptr;
        
        m_scrollArea->setWidget(calendarWidget);
        displayMonthly();
    } else {
        m_weekLayout = new QVBoxLayout(calendarWidget);
        m_weekLayout->setSpacing(0);
        m_weekLayout->setContentsMargins(0, 0, 0, 0);
        m_calendarGrid = nullptr;
        
        m_scrollArea->setWidget(calendarWidget);
        displayWeekly();
    }
}

void CalendarPage::clearCalendar()
{
    // Now handled in refresh() by recreating the calendar widget
    m_widgetToDate.clear();
    m_dayWidgets.clear();
}

void CalendarPage::displayMonthly()
{
    if (!m_scrollArea || !m_calendarGrid) return;

    // Day headers
    QStringList dayNames = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    for (int col = 0; col < 7; ++col) {
        QLabel* header = new QLabel(dayNames[col]);
        header->setAlignment(Qt::AlignCenter);
        header->setStyleSheet(
            "QLabel {"
            "  background: #f9fafb;"
            "  padding: 12px;"
            "  font-weight: bold;"
            "  font-size: 13px;"
            "  color: #374151;"
            "  border: 1px solid #e5e7eb;"
            "  border-bottom: 2px solid #d1d5db;"
            "}"
            );
        m_calendarGrid->addWidget(header, 0, col);
    }

    // Get first day of month
    QDate firstDay = getFirstDayOfMonth();
    QDate currentDay = firstDay.addDays(-(firstDay.dayOfWeek() % 7)); // Start from Sunday of the week containing the 1st
    QDate today = QDate::currentDate();

    int row = 1;
    int col = 0;

    // Fill calendar grid (6 weeks = 42 days)
    for (int i = 0; i < 42; ++i) {
        QWidget* dayWidget = createDayWidget(currentDay.day(), currentDay);
        m_calendarGrid->addWidget(dayWidget, row, col);
        m_dayWidgets.push_back(dayWidget);

        col++;
        if (col >= 7) {
            col = 0;
            row++;
        }

        currentDay = currentDay.addDays(1);
    }

    updateMonthLabel();
}

void CalendarPage::displayWeekly()
{
    if (!m_scrollArea || !m_weekLayout) return;

    QDate weekStart = getFirstDayOfWeek();
    QDate today = QDate::currentDate();

    // Create header row with day names
    QHBoxLayout* headerLayout = new QHBoxLayout();
    headerLayout->setSpacing(1);
    headerLayout->setContentsMargins(0, 0, 0, 0);

    QStringList dayNames = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    for (int i = 0; i < 7; ++i) {
        QDate day = weekStart.addDays(i);
        QLabel* dayHeader = new QLabel();
        dayHeader->setAlignment(Qt::AlignCenter);

        QString headerText = QString("%1\n%2")
                                 .arg(dayNames[i])
                                 .arg(day.day());

        QString style = "QLabel {"
                        "  background: #f9fafb;"
                        "  padding: 12px;"
                        "  font-weight: bold;"
                        "  font-size: 13px;"
                        "  color: #374151;"
                        "  border: 1px solid #e5e7eb;"
                        "  border-bottom: 2px solid #d1d5db;"
                        "}";

        if (day == today) {
            style = "QLabel {"
                    "  background: #dbeafe;"
                    "  border: 2px solid #3b82f6;"
                    "  border-bottom: 2px solid #3b82f6;"
                    "  padding: 12px;"
                    "  font-weight: bold;"
                    "  font-size: 13px;"
                    "  color: #1e40af;"
                    "}";
        }

        dayHeader->setText(headerText);
        dayHeader->setStyleSheet(style);
        headerLayout->addWidget(dayHeader);
    }

    QWidget* headerWidget = new QWidget();
    headerWidget->setLayout(headerLayout);
    m_weekLayout->addWidget(headerWidget);

    // Create day columns
    QHBoxLayout* weekDaysLayout = new QHBoxLayout();
    weekDaysLayout->setSpacing(1);
    weekDaysLayout->setContentsMargins(0, 0, 0, 0);

    for (int i = 0; i < 7; ++i) {
        QDate day = weekStart.addDays(i);
        QWidget* dayColumn = createWeekDayColumn(day);
        weekDaysLayout->addWidget(dayColumn);
        m_dayWidgets.push_back(dayColumn);
    }

    QWidget* weekDaysWidget = new QWidget();
    weekDaysWidget->setLayout(weekDaysLayout);
    m_weekLayout->addWidget(weekDaysWidget, 1);

    updateWeekLabel();
}

QWidget* CalendarPage::createDayWidget(int day, const QDate& date)
{
    QWidget* dayWidget = new QWidget();
    dayWidget->setObjectName("dayWidget");
    dayWidget->setMinimumHeight(120);
    dayWidget->setCursor(Qt::PointingHandCursor);

    // Store date mapping for click handling
    m_widgetToDate[dayWidget] = date;

    QVBoxLayout* layout = new QVBoxLayout(dayWidget);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(4);

    // Day number label
    QLabel* dayLabel = new QLabel(QString::number(day));
    dayLabel->setStyleSheet(
        "QLabel {"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  color: #111827;"
        "}"
        );
    layout->addWidget(dayLabel);

    // Get lectures for this date
    auto lectures = getLecturesForDate(date);
    
    // Get tasks for this date
    std::vector<Task*> tasks = getTasksForDate(date);
    
    // Calculate total items and max visible
    int maxVisible = 3;
    int totalItems = static_cast<int>(lectures.size() + tasks.size());
    int itemsShown = 0;

    // Display lectures first (purple)
    for (const auto& lecturePair : lectures) {
        if (itemsShown >= maxVisible) break;
        QWidget* lectureWidget = createLectureWidget(lecturePair.first, lecturePair.second);
        layout->addWidget(lectureWidget);
        itemsShown++;
    }

    // Display tasks (remaining slots)
    for (Task* task : tasks) {
        if (itemsShown >= maxVisible) break;
        QWidget* taskWidget = createTaskWidget(task);
        layout->addWidget(taskWidget);
        itemsShown++;
    }

    if (totalItems > maxVisible) {
        QLabel* moreLabel = new QLabel(QString("+%1 more").arg(totalItems - maxVisible));
        moreLabel->setStyleSheet(
            "QLabel {"
            "  font-size: 10px;"
            "  color: #6b7280;"
            "  font-style: italic;"
            "}"
            );
        layout->addWidget(moreLabel);
    }

    layout->addStretch();

    // Style the day widget
    QString style = "QWidget#dayWidget {"
                    "  background: white;"
                    "  border: 1px solid #e5e7eb;"
                    "}"
                    "QWidget#dayWidget:hover {"
                    "  background: #f9fafb;"
                    "  border: 2px solid #3b82f6;"
                    "}";

    // Gray out days from other months
    if (date.month() != m_currentDate.month()) {
        style = "QWidget#dayWidget {"
                "  background: #f9fafb;"
                "  border: 1px solid #e5e7eb;"
                "}"
                "QWidget#dayWidget:hover {"
                "  background: #f3f4f6;"
                "  border: 2px solid #9ca3af;"
                "}";
        dayLabel->setStyleSheet("QLabel { color: #9ca3af; }");
    }

    // Highlight today
    QDate today = QDate::currentDate();
    if (date == today) {
        style = "QWidget#dayWidget {"
                "  background: #eff6ff;"
                "  border: 2px solid #3b82f6;"
                "}"
                "QWidget#dayWidget:hover {"
                "  background: #dbeafe;"
                "  border: 2px solid #2563eb;"
                "}";
    }

    dayWidget->setStyleSheet(style);

    // Make it clickable
    dayWidget->installEventFilter(this);

    return dayWidget;
}

QWidget* CalendarPage::createWeekDayColumn(const QDate& date)
{
    QWidget* column = new QWidget();
    column->setObjectName("weekDayColumn");
    column->setCursor(Qt::PointingHandCursor);

    // Store date mapping for click handling
    m_widgetToDate[column] = date;

    QVBoxLayout* layout = new QVBoxLayout(column);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(4);

    // Get lectures for this date
    auto lectures = getLecturesForDate(date);
    
    // Get tasks for this date
    std::vector<Task*> tasks = getTasksForDate(date);

    // Display lectures first (purple)
    for (const auto& lecturePair : lectures) {
        QWidget* lectureWidget = createLectureWidget(lecturePair.first, lecturePair.second);
        layout->addWidget(lectureWidget);
    }

    // Display all tasks for the day
    for (Task* task : tasks) {
        QWidget* taskWidget = createTaskWidget(task);
        layout->addWidget(taskWidget);
    }

    // Add a subtle hint if no tasks or lectures
    if (tasks.empty() && lectures.empty()) {
        QLabel* emptyLabel = new QLabel("No events");
        emptyLabel->setStyleSheet(
            "QLabel {"
            "  font-size: 11px;"
            "  color: #9ca3af;"
            "  font-style: italic;"
            "}"
            );
        emptyLabel->setAlignment(Qt::AlignCenter);
        layout->addWidget(emptyLabel);
    }

    layout->addStretch();

    // Style
    QString style = "QWidget#weekDayColumn {"
                    "  background: white;"
                    "  border: 1px solid #e5e7eb;"
                    "}"
                    "QWidget#weekDayColumn:hover {"
                    "  background: #f9fafb;"
                    "  border: 2px solid #3b82f6;"
                    "}";

    QDate today = QDate::currentDate();
    if (date == today) {
        style = "QWidget#weekDayColumn {"
                "  background: #eff6ff;"
                "  border: 2px solid #3b82f6;"
                "}"
                "QWidget#weekDayColumn:hover {"
                "  background: #dbeafe;"
                "  border: 2px solid #2563eb;"
                "}";
    }

    column->setStyleSheet(style);

    // Make it clickable
    column->installEventFilter(this);

    return column;
}

QWidget* CalendarPage::createTaskWidget(Task* task)
{
    if (!task) return nullptr;

    QPushButton* taskButton = new QPushButton();
    taskButton->setObjectName("taskButton");

    QString taskName = QString::fromStdString(task->getTaskName());
    if (taskName.length() > 20) {
        taskName = taskName.left(17) + "...";
    }

    taskButton->setText(taskName);
    taskButton->setToolTip(QString::fromStdString(task->getTaskName()));

    // Determine color based on priority
    int priority = task->getPriorityLevel();
    QString bgColor, textColor, borderColor;

    if (task->getStatus()) {
        // Completed tasks
        bgColor = "#d1fae5";
        textColor = "#065f46";
        borderColor = "#10b981";
    } else if (priority >= 7) {
        // High priority
        bgColor = "#fee2e2";
        textColor = "#991b1b";
        borderColor = "#ef4444";
    } else if (priority >= 4) {
        // Medium priority
        bgColor = "#fef3c7";
        textColor = "#92400e";
        borderColor = "#f59e0b";
    } else {
        // Low priority
        bgColor = "#dbeafe";
        textColor = "#1e40af";
        borderColor = "#3b82f6";
    }

    taskButton->setStyleSheet(
        QString(
            "QPushButton#taskButton {"
            "  background: %1;"
            "  color: %2;"
            "  border: 1px solid %3;"
            "  border-radius: 4px;"
            "  padding: 4px 6px;"
            "  text-align: left;"
            "  font-size: 11px;"
            "  font-weight: 500;"
            "}"
            "QPushButton#taskButton:hover {"
            "  background: %3;"
            "  color: white;"
            "}"
            ).arg(bgColor, textColor, borderColor)
        );

    // Connect click to show task details
    connect(taskButton, &QPushButton::clicked, this, [this, task]() {
        onTaskClicked(task);
    });

    return taskButton;
}

std::vector<Task*> CalendarPage::getTasksForDate(const QDate& date)
{
    std::vector<Task*> result;

    if (!m_interfaceManager) {
        return result;
    }

    std::vector<Task*> allTasks = m_interfaceManager->getTasksForUser();

    QDateTime dateStart(date, QTime(0, 0, 0));
    QDateTime dateEnd(date, QTime(23, 59, 59));
    std::time_t startTime = dateStart.toSecsSinceEpoch();
    std::time_t endTime = dateEnd.toSecsSinceEpoch();

    for (Task* task : allTasks) {
        if (!task) continue; // Skip null tasks
        std::time_t dueDate = task->getDeadline();
        if (dueDate >= startTime && dueDate <= endTime) {
            // Apply course filter if set
            if (!m_filterCourseCode.isEmpty()) {
                Course* taskCourse = task->getCourse();
                if (!taskCourse || QString::fromStdString(taskCourse->getCourseCode()) != m_filterCourseCode) {
                    continue;  // Skip tasks not matching the filter
                }
            }
            result.push_back(task);
        }
    }

    // Sort by priority (high to low)
    std::sort(result.begin(), result.end(), [](Task* a, Task* b) {
        if (!a || !b) return false;
        return a->getPriorityLevel() > b->getPriorityLevel();
    });

    return result;
}

std::vector<std::pair<Course*, LectureTime>> CalendarPage::getLecturesForDate(const QDate& date)
{
    std::vector<std::pair<Course*, LectureTime>> result;
    
    // Return empty if lectures are hidden
    if (m_hideLectures) {
        return result;
    }
    
    if (!m_interfaceManager) {
        return result;
    }
    
    // Get day of week (Qt: 1=Monday...7=Sunday, we need 0=Sunday...6=Saturday)
    int dayOfWeek = date.dayOfWeek();
    if (dayOfWeek == 7) dayOfWeek = 0;  // Convert Sunday from 7 to 0
    
    std::vector<Course*> courses = m_interfaceManager->getCoursesForUser();
    
    for (Course* course : courses) {
        if (!course || course->isArchived()) continue;  // Skip archived courses
        
        // Apply course filter if set
        if (!m_filterCourseCode.isEmpty()) {
            if (QString::fromStdString(course->getCourseCode()) != m_filterCourseCode) {
                continue;  // Skip courses not matching the filter
            }
        }
        
        for (const LectureTime& slot : course->getLectureTimeSlots()) {
            if (slot.dayOfWeek == dayOfWeek) {
                result.push_back({course, slot});
            }
        }
    }
    
    // Sort by start time
    std::sort(result.begin(), result.end(), 
        [](const std::pair<Course*, LectureTime>& a, const std::pair<Course*, LectureTime>& b) {
            if (a.second.startHour != b.second.startHour) {
                return a.second.startHour < b.second.startHour;
            }
            return a.second.startMinute < b.second.startMinute;
        });
    
    return result;
}

QWidget* CalendarPage::createLectureWidget(Course* course, const LectureTime& lectureTime)
{
    QWidget* widget = new QWidget();
    widget->setObjectName("lectureWidget");
    widget->setCursor(Qt::PointingHandCursor);
    
    QVBoxLayout* layout = new QVBoxLayout(widget);
    layout->setContentsMargins(4, 2, 4, 2);
    layout->setSpacing(0);
    
    // Course code
    QLabel* codeLabel = new QLabel(QString::fromStdString(course->getCourseCode()));
    codeLabel->setObjectName("lectureCodeLabel");
    layout->addWidget(codeLabel);
    
    // Time
    QLabel* timeLabel = new QLabel(QString::fromStdString(lectureTime.getTimeString()));
    timeLabel->setObjectName("lectureTimeLabel");
    layout->addWidget(timeLabel);
    
    // Get course color (default to purple if not set)
    QString courseColor = QString::fromStdString(course->getColor());
    if (courseColor.isEmpty()) {
        courseColor = "#7c3aed";
    }
    
    // Calculate darker hover color
    QColor color(courseColor);
    QColor hoverColor = color.darker(115);
    
    // Style the widget with course color
    widget->setStyleSheet(
        QString("QWidget#lectureWidget {"
                "  background-color: %1;"
                "  border-radius: 4px;"
                "}"
                "QWidget#lectureWidget:hover {"
                "  background-color: %2;"
                "}"
                "QLabel#lectureCodeLabel {"
                "  font-size: 10px;"
                "  font-weight: bold;"
                "  color: white;"
                "  background-color: transparent;"
                "}"
                "QLabel#lectureTimeLabel {"
                "  font-size: 9px;"
                "  color: #e0e0e0;"
                "  background-color: transparent;"
                "}")
        .arg(courseColor)
        .arg(hoverColor.name())
    );
    
    return widget;
}

void CalendarPage::updateMonthLabel()
{
    if (!m_dateLabel || !m_monthComboBox || !m_yearComboBox) {
        return; // Not initialized yet
    }
    QString monthYear = m_currentDate.toString("MMMM yyyy");
    m_dateLabel->setText(monthYear);
    m_monthComboBox->setCurrentIndex(m_currentDate.month() - 1);

    int currentYear = m_currentDate.year();
    int currentIndex = m_yearComboBox->findData(currentYear);
    if (currentIndex >= 0) {
        m_yearComboBox->setCurrentIndex(currentIndex);
    }
}

void CalendarPage::updateWeekLabel()
{
    if (!m_dateLabel) {
        return; // Not initialized yet
    }
    QDate weekStart = getFirstDayOfWeek();
    QDate weekEnd = weekStart.addDays(6);

    QString weekText;
    if (weekStart.month() == weekEnd.month()) {
        weekText = QString("%1 - %2, %3")
        .arg(weekStart.day())
            .arg(weekEnd.day())
            .arg(weekStart.toString("MMMM yyyy"));
    } else {
        weekText = QString("%1 %2 - %3 %4")
        .arg(weekStart.day())
            .arg(weekStart.toString("MMM"))
            .arg(weekEnd.day())
            .arg(weekEnd.toString("MMM yyyy"));
    }

    m_dateLabel->setText(weekText);
}

QDate CalendarPage::getFirstDayOfMonth() const
{
    return QDate(m_currentDate.year(), m_currentDate.month(), 1);
}

QDate CalendarPage::getFirstDayOfWeek() const
{
    QDate date = m_currentDate;
    // Get Sunday of the week (Qt uses Monday=1, Sunday=7)
    int dayOfWeek = date.dayOfWeek();
    // If Sunday (7), we're at start, otherwise go back to previous Sunday
    if (dayOfWeek == 7) {
        return date;  // Already Sunday
    }
    return date.addDays(-dayOfWeek);  // Go back to Sunday
}

void CalendarPage::onPreviousMonth()
{
    if (m_isMonthlyView) {
        m_currentDate = m_currentDate.addMonths(-1);
    } else {
        m_currentDate = m_currentDate.addDays(-7);
    }
    refresh();
}

void CalendarPage::onNextMonth()
{
    if (m_isMonthlyView) {
        m_currentDate = m_currentDate.addMonths(1);
    } else {
        m_currentDate = m_currentDate.addDays(7);
    }
    refresh();
}

void CalendarPage::onPreviousWeek()
{
    m_currentDate = m_currentDate.addDays(-7);
    refresh();
}

void CalendarPage::onNextWeek()
{
    m_currentDate = m_currentDate.addDays(7);
    refresh();
}

void CalendarPage::onHideLecturesToggled(bool checked)
{
    m_hideLectures = checked;
    refresh();
}

void CalendarPage::onCourseFilterChanged(int index)
{
    m_filterCourseCode = m_courseFilterComboBox->itemData(index).toString();
    refresh();
}

void CalendarPage::onViewChanged(int index)
{
    disconnect(m_prevButton, nullptr, this, nullptr);
    disconnect(m_nextButton, nullptr, this, nullptr);

    m_isMonthlyView = (index == 0);

    if (m_isMonthlyView) {
        connect(m_prevButton, &QPushButton::clicked,
                this, &CalendarPage::onPreviousMonth,
                Qt::UniqueConnection);

        connect(m_nextButton, &QPushButton::clicked,
                this, &CalendarPage::onNextMonth,
                Qt::UniqueConnection);
    } else {
        connect(m_prevButton, &QPushButton::clicked,
                this, &CalendarPage::onPreviousWeek,
                Qt::UniqueConnection);

        connect(m_nextButton, &QPushButton::clicked,
                this, &CalendarPage::onNextWeek,
                Qt::UniqueConnection);
    }

    refresh();
}


void CalendarPage::onYearChanged(int index)
{
    int year = m_yearComboBox->itemData(index).toInt();
    m_currentDate = QDate(year, m_currentDate.month(), m_currentDate.day());
    refresh();
}

void CalendarPage::onMonthChanged(int month)
{
    m_currentDate = QDate(m_currentDate.year(), month + 1, m_currentDate.day());
    refresh();
}

void CalendarPage::onDayClicked(int day, int month, int year)
{
    // Could show a dialog with tasks for that day
    QDate clickedDate(year, month, day);
    std::vector<Task*> tasks = getTasksForDate(clickedDate);

    QString message = QString("Tasks on %1:\n\n")
                          .arg(clickedDate.toString("MMMM d, yyyy"));

    if (tasks.empty()) {
        message += "No tasks scheduled for this day.";
    } else {
        for (Task* task : tasks) {
            message += QString("• %1\n").arg(QString::fromStdString(task->getTaskName()));
        }
    }

    QMessageBox::information(this, "Tasks", message);
}

void CalendarPage::onTaskClicked(Task* task)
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
        refresh();
    } else if (msgBox.clickedButton() == deleteButton) {
        QMessageBox::StandardButton confirm = QMessageBox::question(
            this,
            "Delete Task",
            QString("Are you sure you want to delete '%1'?").arg(QString::fromStdString(task->getTaskName())),
            QMessageBox::Yes | QMessageBox::No
            );

        if (confirm == QMessageBox::Yes) {
            m_interfaceManager->deleteTask(task);
            refresh();
        }
    }
}

bool CalendarPage::eventFilter(QObject* obj, QEvent* event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            QWidget* widget = qobject_cast<QWidget*>(obj);
            if (widget) {
                // Check if this is a day widget or week day column
                if (widget->objectName() == "dayWidget" || widget->objectName() == "weekDayColumn") {
                    // Find the date for this widget
                    auto it = m_widgetToDate.find(widget);
                    if (it != m_widgetToDate.end()) {
                        showDayDetailsDialog(it->second);
                        return true;
                    }
                }
            }
        }
    }
    return QWidget::eventFilter(obj, event);
}

void CalendarPage::showDayDetailsDialog(const QDate& date)
{
    if (!m_interfaceManager) return;

    // Get all lectures and tasks for this date
    auto lectures = getLecturesForDate(date);
    std::vector<Task*> tasks = getTasksForDate(date);

    // Create dialog
    QDialog dialog(this);
    dialog.setWindowTitle(QString("Events for %1").arg(date.toString("MMMM d, yyyy")));
    dialog.setMinimumWidth(500);
    dialog.setMinimumHeight(400);

    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    // Date label
    QLabel* dateLabel = new QLabel(date.toString("dddd, MMMM d, yyyy"));
    QFont dateFont = dateLabel->font();
    dateFont.setPointSize(16);
    dateFont.setBold(true);
    dateLabel->setFont(dateFont);
    dateLabel->setStyleSheet("color: #111827; padding: 10px;");
    layout->addWidget(dateLabel);

    // Lectures section
    if (!lectures.empty()) {
        QLabel* lecturesLabel = new QLabel("Lectures");
        lecturesLabel->setStyleSheet("font-weight: bold; color: #7c3aed; padding: 5px 10px;");
        layout->addWidget(lecturesLabel);
        
        QListWidget* lectureList = new QListWidget();
        lectureList->setMaximumHeight(120);
        lectureList->setStyleSheet(
            "QListWidget {"
            "  border: 1px solid #e5e7eb;"
            "  border-radius: 6px;"
            "  background: white;"
            "}"
            "QListWidgetItem {"
            "  padding: 8px;"
            "  border-bottom: 1px solid #f3f4f6;"
            "}"
        );
        
        for (const auto& lecturePair : lectures) {
            Course* course = lecturePair.first;
            const LectureTime& slot = lecturePair.second;
            QString lectureText = QString("%1 - %2")
                .arg(QString::fromStdString(course->getCourseCode()))
                .arg(QString::fromStdString(slot.getTimeString()));
            
            // Use the course's color
            QString courseColor = QString::fromStdString(course->getColor());
            if (courseColor.isEmpty()) {
                courseColor = "#7c3aed";  // Default purple
            }
            
            QListWidgetItem* item = new QListWidgetItem(lectureText);
            item->setForeground(QBrush(QColor(courseColor)));
            lectureList->addItem(item);
        }
        
        layout->addWidget(lectureList);
    }

    // Tasks section
    QLabel* tasksLabel = new QLabel("Tasks");
    tasksLabel->setStyleSheet("font-weight: bold; color: #2563eb; padding: 5px 10px;");
    layout->addWidget(tasksLabel);
    
    QListWidget* taskList = new QListWidget();
    taskList->setStyleSheet(
        "QListWidget {"
        "  border: 1px solid #e5e7eb;"
        "  border-radius: 6px;"
        "  background: white;"
        "}"
        "QListWidgetItem {"
        "  padding: 8px;"
        "  border-bottom: 1px solid #f3f4f6;"
        "}"
        "QListWidgetItem:hover {"
        "  background: #f9fafb;"
        "}"
        );

    if (tasks.empty()) {
        QListWidgetItem* emptyItem = new QListWidgetItem("No tasks scheduled for this day");
        emptyItem->setFlags(Qt::NoItemFlags);
        emptyItem->setForeground(QBrush(QColor("#9ca3af")));
        taskList->addItem(emptyItem);
    } else {
        for (Task* task : tasks) {
            QString taskText = QString::fromStdString(task->getTaskName());
            if (task->getCourse()) {
                taskText += QString(" (%1)").arg(QString::fromStdString(task->getCourse()->getCourseCode()));
            }

            QListWidgetItem* item = new QListWidgetItem(taskText);
            item->setData(Qt::UserRole, QVariant::fromValue(task));

            // Color code by priority
            int priority = task->getPriorityLevel();
            if (task->getStatus()) {
                item->setForeground(QBrush(QColor("#059669")));
                item->setText(item->text() + " ✓");
            } else if (priority >= 7) {
                item->setForeground(QBrush(QColor("#dc2626")));
            } else if (priority >= 4) {
                item->setForeground(QBrush(QColor("#d97706")));
            } else {
                item->setForeground(QBrush(QColor("#2563eb")));
            }

            taskList->addItem(item);
        }
    }

    layout->addWidget(taskList);

    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();

    QPushButton* createButton = new QPushButton("Create Task");
    createButton->setStyleSheet(
        "QPushButton {"
        "  background: #3b82f6;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 6px;"
        "  padding: 8px 16px;"
        "  font-weight: 500;"
        "}"
        "QPushButton:hover {"
        "  background: #2563eb;"
        "}"
        );
    connect(createButton, &QPushButton::clicked, this, [this, &dialog, date]() {
        dialog.accept();
        createTaskForDate(date);
    });

    QPushButton* closeButton = new QPushButton("Close");
    closeButton->setStyleSheet(
        "QPushButton {"
        "  background: #6b7280;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 6px;"
        "  padding: 8px 16px;"
        "  font-weight: 500;"
        "}"
        "QPushButton:hover {"
        "  background: #4b5563;"
        "}"
        );
    connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);

    buttonLayout->addWidget(createButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(closeButton);
    layout->addLayout(buttonLayout);

    // Connect task list double-click to edit
    connect(taskList, &QListWidget::itemDoubleClicked, this, [this, &dialog](QListWidgetItem* item) {
        Task* task = item->data(Qt::UserRole).value<Task*>();
        if (task) {
            dialog.accept();
            editTaskFromDialog(task);
        }
    });

    // Connect task list click to show details
    connect(taskList, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        Task* task = item->data(Qt::UserRole).value<Task*>();
        if (task) {
            onTaskClicked(task);
        }
    });

    dialog.exec();
}

void CalendarPage::createTaskForDate(const QDate& date)
{
    if (!m_interfaceManager) return;

    // Create task dialog with date pre-filled
    CreateTask createDialog(this);
    createDialog.setInitialDate(date);

    if (createDialog.exec() == QDialog::Accepted) {
        QString taskName = createDialog.taskName();
        if (taskName.isEmpty()) {
            QMessageBox::warning(this, "Error", "Task name cannot be empty.");
            return;
        }

        int priorityLevel = createDialog.priorityLevel();
        QString courseCode = createDialog.course();
        QString categoryStr = createDialog.category();
        QDateTime dueDateTime = createDialog.dueDateTime();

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

        // Convert QDateTime to std::time_t
        std::time_t dueDate = dueDateTime.toSecsSinceEpoch();

        // Get estimated time directly from the dialog (already in minutes)
        int estimatedTime = createDialog.estimatedTimeMinutes();
        
        // Only default if estimated time is zero or negative
        if (estimatedTime <= 0) {
            estimatedTime = 120; // Default to 2 hours
        }

        // Create task
        Task* newTask = m_interfaceManager->addTask(
            taskName.toStdString(),
            course,
            priorityLevel,
            estimatedTime,
            dueDate,
            category,
            createDialog.isDaily()
            );

        if (newTask) {
            // Set notes
            QString notes = createDialog.notes();
            if (!notes.isEmpty()) {
                newTask->setNotes(notes.toStdString());
            }

            // Add subtasks
            auto subtasks = createDialog.getSubtasks();
            for (const auto& subtaskPair : subtasks) {
                QString name = subtaskPair.first.trimmed();
                if (!name.isEmpty()) {
                    Subtask* subtask = new Subtask(newTask, name.toStdString());
                    subtask->setCompleted(subtaskPair.second);
                    newTask->addSubtask(subtask);
                }
            }

            // Save the task
            m_interfaceManager->editTask(newTask);

            // Refresh calendar
            refresh();
        }
    }
}

void CalendarPage::editTaskFromDialog(Task* task)
{
    if (!task || !m_interfaceManager) {
        return;
    }

    // Open edit dialog with task data pre-filled
    CreateTask editDialog(task, this);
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
        for (const auto& subtaskPair : subtasks) {
            QString name = subtaskPair.first.trimmed();
            if (!name.isEmpty()) {
                Subtask* subtask = new Subtask(task, name.toStdString());
                subtask->setCompleted(subtaskPair.second);
                task->addSubtask(subtask);
            }
        }

        // Save the updated task
        m_interfaceManager->editTask(task);

        // Refresh the calendar
        refresh();
    }
}
