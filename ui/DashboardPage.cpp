#include "DashboardPage.h"
#include "InterfaceManager.h"
#include "SideBar.h"
#include "core/Task.h"
#include "core/Course.h"
#include "core/Category.h"
#include "core/Notification.h"
#include "core/User.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QScrollArea>
#include <QFrame>
#include <QFont>
#include <QDateTime>
#include <QMouseEvent>
#include <QEvent>
#include <QDate>
#include <QTime>
#include <algorithm>
#include <ctime>

DashboardPage::DashboardPage(InterfaceManager* iface, QWidget* parent)
    : QWidget(parent),
      m_interfaceManager(iface),
      m_sidebar(nullptr),
      m_contentWidget(nullptr),
      m_mainLayout(nullptr),
      m_contentLayout(nullptr),
      m_scrollArea(nullptr),
      m_taskOverviewWidget(nullptr),
      m_courseOverviewWidget(nullptr),
      m_quickStatsWidget(nullptr),
      m_notificationWidget(nullptr),
      m_quickAccessWidget(nullptr),
      m_notificationTitle(nullptr),
      m_notificationMessage(nullptr),
      m_notificationDismissBtn(nullptr),
      m_notificationViewBtn(nullptr)
{
    setupUi();
    setupWithSidebar();
    // resize(1200, 700);
}

DashboardPage::~DashboardPage()
{
    // Qt will handle widget deletion automatically
}

void DashboardPage::setupUi()
{
    // Main horizontal layout: sidebar | dashboard content
    m_mainLayout = new QHBoxLayout(this);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);
    
    // Content widget (right side)
    m_contentWidget = new QWidget(this);
    m_contentWidget->setStyleSheet("background: #f3f4f6;");
    
    m_contentLayout = new QVBoxLayout(m_contentWidget);
    m_contentLayout->setContentsMargins(20, 20, 20, 20);
    m_contentLayout->setSpacing(20);
    
    // Title - Show user's name
    QString titleText = "Dashboard";
    if (m_interfaceManager) {
        User* currentUser = m_interfaceManager->getCurrentUser();
        if (currentUser) {
            QString firstName = QString::fromStdString(currentUser->getFirstName());
            if (!firstName.isEmpty()) {
                titleText = QString("Hi, %1").arg(firstName);
            }
        }
    }
    QLabel* titleLabel = new QLabel(titleText, m_contentWidget);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(28);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setStyleSheet("color: #111827; padding: 10px 0; text-decoration: none; border: none;");
    m_contentLayout->addWidget(titleLabel);
    
    // Scrollable area for dashboard widgets
    m_scrollArea = new QScrollArea(m_contentWidget);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setStyleSheet(
        "QScrollArea {"
        "  border: none;"
        "  background: transparent;"
        "}"
    );
    
    QWidget* scrollContent = new QWidget();
    QVBoxLayout* scrollLayout = new QVBoxLayout(scrollContent);
    scrollLayout->setContentsMargins(0, 0, 0, 0);
    scrollLayout->setSpacing(20);
    
    // Create dashboard widgets
    createNotificationWidget();
    if (m_notificationWidget) {
        scrollLayout->addWidget(m_notificationWidget);
    }
    
    createQuickAccessWidgets();
    if (m_quickAccessWidget) {
        scrollLayout->addWidget(m_quickAccessWidget);
    }
    
    createTaskOverviewWidget();
    if (m_taskOverviewWidget) {
        scrollLayout->addWidget(m_taskOverviewWidget);
    }
    
    createCourseOverviewWidget();
    if (m_courseOverviewWidget) {
        scrollLayout->addWidget(m_courseOverviewWidget);
    }
    
    createQuickStatsWidget();
    if (m_quickStatsWidget) {
        scrollLayout->addWidget(m_quickStatsWidget);
    }
    
    scrollLayout->addStretch();
    
    m_scrollArea->setWidget(scrollContent);
    m_contentLayout->addWidget(m_scrollArea);
}

void DashboardPage::setupWithSidebar()
{
    if (!m_mainLayout || !m_contentWidget) {
        return;
    }
    
    if (m_interfaceManager) {
        m_sidebar = new SideBar(m_interfaceManager, this);
        m_mainLayout->addWidget(m_sidebar);
    }
    m_mainLayout->addWidget(m_contentWidget, 1);
    
    // Refresh dashboard data
    refresh();
}

void DashboardPage::refresh()
{
    if (!m_interfaceManager) {
        return;
    }
    
    // Refresh task overview
    if (m_taskOverviewWidget) {
        // Remove old content and recreate
        QLayoutItem* item;
        while ((item = m_taskOverviewWidget->layout()->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        
        // Get today's tasks
        std::vector<Task*> allTasks = m_interfaceManager->getTasksForUser();
        QDate today = QDate::currentDate();
        QDateTime dateStart(today, QTime(0, 0, 0));
        QDateTime dateEnd(today, QTime(23, 59, 59));
        std::time_t startTime = dateStart.toSecsSinceEpoch();
        std::time_t endTime = dateEnd.toSecsSinceEpoch();
        
        std::vector<Task*> todayTasks;
        int incompleteCount = 0;
        int highPriorityCount = 0;
        
        for (Task* task : allTasks) {
            if (!task) continue;
            std::time_t dueDate = task->getDeadline();
            if (dueDate >= startTime && dueDate <= endTime) {
                todayTasks.push_back(task);
                if (!task->getStatus()) {
                    incompleteCount++;
                }
                if (task->getPriorityLevel() >= 7) {
                    highPriorityCount++;
                }
            }
        }
        
        QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(m_taskOverviewWidget->layout());
        if (layout) {
            QLabel* countLabel = new QLabel(QString("<b>%1</b> tasks today").arg(todayTasks.size()));
            countLabel->setStyleSheet("font-size: 18px; color: #111827; padding: 10px; text-decoration: none; border: none;");
            layout->addWidget(countLabel);
            
            if (incompleteCount > 0) {
                QLabel* incompleteLabel = new QLabel(QString("• %1 incomplete").arg(incompleteCount));
                incompleteLabel->setStyleSheet("font-size: 14px; color: #dc2626; padding: 5px 10px; text-decoration: none; border: none;");
                layout->addWidget(incompleteLabel);
            }
            
            if (highPriorityCount > 0) {
                QLabel* priorityLabel = new QLabel(QString("• %1 high priority").arg(highPriorityCount));
                priorityLabel->setStyleSheet("font-size: 14px; color: #d97706; padding: 5px 10px; text-decoration: none; border: none;");
                layout->addWidget(priorityLabel);
            }
            
            if (todayTasks.empty()) {
                QLabel* emptyLabel = new QLabel("No tasks scheduled for today");
                emptyLabel->setStyleSheet("font-size: 14px; color: #6b7280; padding: 10px; font-style: italic; text-decoration: none; border: none;");
                layout->addWidget(emptyLabel);
            }
        }
    }
    
    // Refresh course overview (active courses only)
    if (m_courseOverviewWidget) {
        QLayoutItem* item;
        while ((item = m_courseOverviewWidget->layout()->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        
        std::vector<Course*> allCourses = m_interfaceManager->getCoursesForUser();
        // Filter to only active (non-archived) courses
        std::vector<Course*> activeCourses;
        for (Course* course : allCourses) {
            if (course && !course->isArchived()) {
                activeCourses.push_back(course);
            }
        }
        
        QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(m_courseOverviewWidget->layout());
        if (layout) {
            QLabel* countLabel = new QLabel(QString("<b>%1</b> active courses").arg(activeCourses.size()));
            countLabel->setStyleSheet("font-size: 18px; color: #111827; padding: 10px; text-decoration: none; border: none;");
            layout->addWidget(countLabel);
            
            if (activeCourses.empty()) {
                QLabel* emptyLabel = new QLabel("No active courses");
                emptyLabel->setStyleSheet("font-size: 14px; color: #6b7280; padding: 10px; font-style: italic; text-decoration: none; border: none;");
                layout->addWidget(emptyLabel);
            } else {
                for (size_t i = 0; i < activeCourses.size() && i < 3; ++i) {
                    Course* course = activeCourses[i];
                    if (course) {
                        QLabel* courseLabel = new QLabel(QString("• %1").arg(QString::fromStdString(course->getCourseCode())));
                        courseLabel->setStyleSheet("font-size: 14px; color: #374151; padding: 5px 10px; text-decoration: none; border: none;");
                        layout->addWidget(courseLabel);
                    }
                }
                if (activeCourses.size() > 3) {
                    QLabel* moreLabel = new QLabel(QString("+ %1 more").arg(activeCourses.size() - 3));
                    moreLabel->setStyleSheet("font-size: 14px; color: #6b7280; padding: 5px 10px; font-style: italic; text-decoration: none; border: none;");
                    layout->addWidget(moreLabel);
                }
            }
        }
    }
    
    // Refresh quick stats
    if (m_quickStatsWidget) {
        QLayoutItem* item;
        while ((item = m_quickStatsWidget->layout()->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        
        std::vector<Task*> allTasks = m_interfaceManager->getTasksForUser();
        int totalTasks = allTasks.size();
        int completedTasks = 0;
        int upcomingTasks = 0;
        
        QDate today = QDate::currentDate();
        QDateTime now = QDateTime::currentDateTime();
        std::time_t nowTime = now.toSecsSinceEpoch();
        
        for (Task* task : allTasks) {
            if (!task) continue;
            if (task->getStatus()) {
                completedTasks++;
            }
            if (task->getDeadline() > nowTime) {
                upcomingTasks++;
            }
        }
        
        QGridLayout* layout = qobject_cast<QGridLayout*>(m_quickStatsWidget->layout());
        if (layout) {
            // Total tasks
            QLabel* totalLabel = new QLabel(QString("<b>%1</b><br>Total Tasks").arg(totalTasks));
            totalLabel->setAlignment(Qt::AlignCenter);
            totalLabel->setStyleSheet("font-size: 16px; color: #111827; padding: 15px; background: white; border-radius: 8px; text-decoration: none; border: none;");
            layout->addWidget(totalLabel, 0, 0);
            
            // Completed
            QLabel* completedLabel = new QLabel(QString("<b>%1</b><br>Completed").arg(completedTasks));
            completedLabel->setAlignment(Qt::AlignCenter);
            completedLabel->setStyleSheet("font-size: 16px; color: #059669; padding: 15px; background: white; border-radius: 8px; text-decoration: none; border: none;");
            layout->addWidget(completedLabel, 0, 1);
            
            // Upcoming
            QLabel* upcomingLabel = new QLabel(QString("<b>%1</b><br>Upcoming").arg(upcomingTasks));
            upcomingLabel->setAlignment(Qt::AlignCenter);
            upcomingLabel->setStyleSheet("font-size: 16px; color: #2563eb; padding: 15px; background: white; border-radius: 8px; text-decoration: none; border: none;");
            layout->addWidget(upcomingLabel, 0, 2);
        }
    }
}

void DashboardPage::createTaskOverviewWidget()
{
    m_taskOverviewWidget = new QFrame(m_contentWidget);
    m_taskOverviewWidget->setStyleSheet(
        "QFrame {"
        "  background: white;"
        "  border-radius: 12px;"
        "  border: 1px solid #e5e7eb;"
        "}"
    );
    m_taskOverviewWidget->setMinimumHeight(150);
    
    QVBoxLayout* layout = new QVBoxLayout(m_taskOverviewWidget);
    layout->setContentsMargins(20, 15, 20, 15);
    layout->setSpacing(10);
    
    QLabel* header = new QLabel("Today's Tasks");
    QFont headerFont = header->font();
    headerFont.setPointSize(18);
    headerFont.setBold(true);
    header->setFont(headerFont);
    header->setStyleSheet("color: #111827; text-decoration: none; border: none;");
    layout->addWidget(header);
    
    // Content will be populated in refresh()
}

void DashboardPage::createCourseOverviewWidget()
{
    m_courseOverviewWidget = new QFrame(m_contentWidget);
    m_courseOverviewWidget->setStyleSheet(
        "QFrame {"
        "  background: white;"
        "  border-radius: 12px;"
        "  border: 1px solid #e5e7eb;"
        "}"
    );
    m_courseOverviewWidget->setMinimumHeight(150);
    
    QVBoxLayout* layout = new QVBoxLayout(m_courseOverviewWidget);
    layout->setContentsMargins(20, 15, 20, 15);
    layout->setSpacing(10);
    
    QLabel* header = new QLabel("Active Courses");
    QFont headerFont = header->font();
    headerFont.setPointSize(18);
    headerFont.setBold(true);
    header->setFont(headerFont);
    header->setStyleSheet("color: #111827; border: none;");
    layout->addWidget(header);
    
    // Content will be populated in refresh()
}

void DashboardPage::createQuickStatsWidget()
{
    m_quickStatsWidget = new QFrame(m_contentWidget);
    m_quickStatsWidget->setStyleSheet(
        "QFrame {"
        "  background: transparent;"
        "  border: none;"
        "}"
    );
    
    QGridLayout* layout = new QGridLayout(m_quickStatsWidget);
    layout->setSpacing(15);
    layout->setContentsMargins(0, 0, 0, 0);
    
    // Stats will be populated in refresh()
}

void DashboardPage::createNotificationWidget()
{
    m_notificationWidget = new QFrame(m_contentWidget);
    m_notificationWidget->setStyleSheet(
        "QFrame {"
        "  background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);"
        "  border-radius: 12px;"
        "  border: none;"
        "}"
    );
    m_notificationWidget->setMinimumHeight(100);
    
    QHBoxLayout* mainLayout = new QHBoxLayout(m_notificationWidget);
    mainLayout->setContentsMargins(20, 15, 20, 15);
    mainLayout->setSpacing(15);
    
    // Notification icon/indicator
    QLabel* iconLabel = new QLabel("🔔");
    iconLabel->setStyleSheet("font-size: 32px;");
    mainLayout->addWidget(iconLabel);
    
    // Notification content
    QVBoxLayout* contentLayout = new QVBoxLayout();
    contentLayout->setSpacing(5);
    
    m_notificationTitle = new QLabel("Notifications");
    QFont titleFont = m_notificationTitle->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    m_notificationTitle->setFont(titleFont);
    m_notificationTitle->setStyleSheet("color: black;");
    contentLayout->addWidget(m_notificationTitle);
    
    m_notificationMessage = new QLabel("You have upcoming tasks and reminders");
    m_notificationMessage->setStyleSheet("color: rgba(255, 255, 255, 0.9); font-size: 14px;");
    contentLayout->addWidget(m_notificationMessage);
    
    mainLayout->addLayout(contentLayout, 1);
    
    // Action buttons
    QVBoxLayout* buttonLayout = new QVBoxLayout();
    buttonLayout->setSpacing(8);
    
    m_notificationViewBtn = new QPushButton("View");
    m_notificationViewBtn->setStyleSheet(
        "QPushButton {"
        "  background: white;"
        "  color: #667eea;"
        "  border: none;"
        "  border-radius: 6px;"
        "  padding: 8px 16px;"
        "  font-weight: 500;"
        "}"
        "QPushButton:hover {"
        "  background: #f3f4f6;"
        "}"
    );
    connect(m_notificationViewBtn, &QPushButton::clicked, this, &DashboardPage::onNotificationClicked);
    buttonLayout->addWidget(m_notificationViewBtn);
    
    m_notificationDismissBtn = new QPushButton("Dismiss");
    m_notificationDismissBtn->setStyleSheet(
        "QPushButton {"
        "  background: transparent;"
        "  color: white;"
        "  border: 1px solid rgba(255, 255, 255, 0.5);"
        "  border-radius: 6px;"
        "  padding: 8px 16px;"
        "  font-weight: 500;"
        "}"
        "QPushButton:hover {"
        "  background: rgba(255, 255, 255, 0.1);"
        "}"
    );
    connect(m_notificationDismissBtn, &QPushButton::clicked, this, [this]() {
        if (m_notificationWidget) {
            m_notificationWidget->hide();
        }
    });
    buttonLayout->addWidget(m_notificationDismissBtn);
    
    mainLayout->addLayout(buttonLayout);
    
    // Check for actual notifications
    if (m_interfaceManager) {
        std::vector<Task*> allTasks = m_interfaceManager->getTasksForUser();
        QDateTime now = QDateTime::currentDateTime();
        std::time_t nowTime = now.toSecsSinceEpoch();
        
        // Find tasks due soon (within 24 hours)
        std::vector<Task*> urgentTasks;
        for (Task* task : allTasks) {
            if (!task || task->getStatus()) continue;
            std::time_t dueDate = task->getDeadline();
            double hoursUntilDue = (dueDate - nowTime) / 3600.0;
            if (hoursUntilDue > 0 && hoursUntilDue <= 24) {
                urgentTasks.push_back(task);
            }
        }
        
        if (!urgentTasks.empty()) {
            Task* urgentTask = urgentTasks[0];
            QString taskName = QString::fromStdString(urgentTask->getTaskName());
            if (taskName.length() > 40) {
                taskName = taskName.left(37) + "...";
            }
            m_notificationMessage->setText(QString("'%1' is due soon!").arg(taskName));
            m_notificationMessage->setStyleSheet("color: black;");
        } else {
            m_notificationMessage->setText("All caught up! No urgent tasks.");
            m_notificationMessage->setStyleSheet("color: black;");
        }
    }
}

void DashboardPage::createQuickAccessWidgets()
{
    m_quickAccessWidget = new QFrame(m_contentWidget);
    m_quickAccessWidget->setStyleSheet(
        "QFrame {"
        "  background: transparent;"
        "  border: none;"
        "}"
    );
    
    QVBoxLayout* mainLayout = new QVBoxLayout(m_quickAccessWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(15);
    
    QLabel* header = new QLabel("Quick Access");
    QFont headerFont = header->font();
    headerFont.setPointSize(18);
    headerFont.setBold(true);
    header->setFont(headerFont);
    header->setStyleSheet("color: #111827; text-decoration: none; border: none;");
    mainLayout->addWidget(header);
    
    QGridLayout* gridLayout = new QGridLayout();
    gridLayout->setSpacing(15);
    
    // Create clickable widgets
    QWidget* tasksWidget = createClickableWidget("Tasks", "View and manage all tasks", "✓", "#3b82f6");
    gridLayout->addWidget(tasksWidget, 0, 0);
    
    QWidget* calendarWidget = createClickableWidget("Calendar", "View calendar and schedule", "📅", "#10b981");
    gridLayout->addWidget(calendarWidget, 0, 1);
    
    QWidget* coursesWidget = createClickableWidget("Courses", "Manage your courses", "📚", "#f59e0b");
    gridLayout->addWidget(coursesWidget, 0, 2);
    
    QWidget* todosWidget = createClickableWidget("To-Dos", "Quick daily tasks", "📝", "#8b5cf6");
    gridLayout->addWidget(todosWidget, 1, 0);
    
    mainLayout->addLayout(gridLayout);
}

QWidget* DashboardPage::createClickableWidget(const QString& title, const QString& description, 
                                             const QString& icon, const QString& color)
{
    QFrame* widget = new QFrame(m_quickAccessWidget);
    widget->setStyleSheet(
        QString(
            "QFrame {"
            "  background: white;"
            "  border-radius: 12px;"
            "  border: 1px solid #e5e7eb;"
            "}"
            "QFrame:hover {"
            "  background: #f9fafb;"
            "  border: 1px solid #d1d5db;"
        )
    );
    widget->setMinimumHeight(120);
    widget->setCursor(Qt::PointingHandCursor);
    
    QVBoxLayout* layout = new QVBoxLayout(widget);
    layout->setContentsMargins(20, 15, 20, 15);
    layout->setSpacing(8);
    
    QLabel* iconLabel = new QLabel(icon);
    iconLabel->setStyleSheet("font-size: 32px; color: #6b7280; border: none;");
    layout->addWidget(iconLabel);
    
    QLabel* titleLabel = new QLabel(title);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    titleFont.setStyleStrategy(QFont::PreferAntialias);
    titleLabel->setFont(titleFont);
    titleLabel->setStyleSheet("color: #111827; text-decoration: none; border: none;");
    layout->addWidget(titleLabel);
    
    QLabel* descLabel = new QLabel(description);
    descLabel->setStyleSheet("color: #6b7280; font-size: 12px; text-decoration: none; border: none;");
    descLabel->setWordWrap(true);
    layout->addWidget(descLabel);
    
    layout->addStretch();
    
    // Store widget type for click handling
    widget->setProperty("widgetType", title);
    
    // Make it clickable
    widget->installEventFilter(this);
    
    return widget;
}

void DashboardPage::onTaskWidgetClicked()
{
    if (m_interfaceManager) {
        m_interfaceManager->changePage("Tasks");
    }
}

void DashboardPage::onCourseWidgetClicked()
{
    if (m_interfaceManager) {
        m_interfaceManager->changePage("Courses");
    }
}

void DashboardPage::onCalendarWidgetClicked()
{
    if (m_interfaceManager) {
        m_interfaceManager->changePage("Calendar");
    }
}

void DashboardPage::onTodoWidgetClicked()
{
    if (m_interfaceManager) {
        m_interfaceManager->changePage("ToDos");
    }
}

void DashboardPage::onNotificationClicked()
{
    if (m_interfaceManager) {
        m_interfaceManager->changePage("Tasks");
    }
}

bool DashboardPage::eventFilter(QObject* obj, QEvent* event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            QWidget* widget = qobject_cast<QWidget*>(obj);
            if (widget) {
                QString widgetType = widget->property("widgetType").toString();
                if (widgetType == "Tasks") {
                    onTaskWidgetClicked();
                    return true;
                } else if (widgetType == "Calendar") {
                    onCalendarWidgetClicked();
                    return true;
                } else if (widgetType == "Courses") {
                    onCourseWidgetClicked();
                    return true;
                } else if (widgetType == "To-Dos") {
                    onTodoWidgetClicked();
                    return true;
                }
            }
        }
    }
    return QWidget::eventFilter(obj, event);
}

