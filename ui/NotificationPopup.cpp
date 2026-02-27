#include "NotificationPopup.h"
#include "core/Task.h"
#include "core/Course.h"
#include "core/Category.h"
#include <QDateTime>
#include <QFont>
#include <QApplication>
#include <QScreen>

NotificationPopup::NotificationPopup(Task* task, QWidget* parent)
    : QDialog(parent),
      m_task(task),
      m_autoCloseTimer(nullptr),
      m_customTitle(""),
      m_customMessage("")
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_DeleteOnClose);
    setupUi();
    
    // Auto-close after 10 seconds
    m_autoCloseTimer = new QTimer(this);
    connect(m_autoCloseTimer, &QTimer::timeout, this, &NotificationPopup::onDismiss);
    m_autoCloseTimer->start(10000); // 10 seconds
}

NotificationPopup::NotificationPopup(Task* task, const QString& title, const QString& message, QWidget* parent)
    : QDialog(parent),
      m_task(task),
      m_autoCloseTimer(nullptr),
      m_customTitle(title),
      m_customMessage(message)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_DeleteOnClose);
    setupUi(title, message);
    
    // Auto-close after 10 seconds
    m_autoCloseTimer = new QTimer(this);
    connect(m_autoCloseTimer, &QTimer::timeout, this, &NotificationPopup::onDismiss);
    m_autoCloseTimer->start(10000); // 10 seconds
}

NotificationPopup::~NotificationPopup()
{
}

void NotificationPopup::setupUi()
{
    setupUi("Task Reminder", "");
}

void NotificationPopup::setupUi(const QString& title, const QString& message)
{
    setMinimumSize(420, 260);
    resize(420, 280);
    setStyleSheet(
        "QDialog {"
        "  background: white;"
        "  border-radius: 12px;"
        "  border: 2px solid #3b82f6;"
        "}"
    );
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(10);
    
    // Header with icon
    QHBoxLayout* headerLayout = new QHBoxLayout();
    QLabel* iconLabel = new QLabel("🔔");
    iconLabel->setStyleSheet("font-size: 32px; padding: 4px;");
    iconLabel->setMinimumSize(40, 40);
    iconLabel->setAlignment(Qt::AlignCenter);
    headerLayout->addWidget(iconLabel);
    
    QLabel* titleLabel = new QLabel(title.isEmpty() ? "Task Reminder" : title);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setStyleSheet("color: #111827;");
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    
    mainLayout->addLayout(headerLayout);
    
    // Custom message if provided
    if (!message.isEmpty()) {
        QLabel* messageLabel = new QLabel(message);
        messageLabel->setStyleSheet("color: #6b7280; font-size: 14px; padding: 8px 0; font-weight: 500;");
        messageLabel->setWordWrap(true);
        mainLayout->addWidget(messageLabel);
    }
    
    // Task information
    if (m_task) {
        QLabel* taskNameLabel = new QLabel(QString::fromStdString(m_task->getTaskName()));
        QFont taskFont = taskNameLabel->font();
        taskFont.setPointSize(16);
        taskFont.setBold(true);
        taskNameLabel->setFont(taskFont);
        taskNameLabel->setStyleSheet("color: #1e40af;");
        taskNameLabel->setWordWrap(true);
        mainLayout->addWidget(taskNameLabel);
        
        // Course info
        if (m_task->getCourse()) {
            QLabel* courseLabel = new QLabel(QString("Course: %1").arg(QString::fromStdString(m_task->getCourse()->getCourseCode())));
            courseLabel->setStyleSheet("color: #6b7280; font-size: 14px;");
            mainLayout->addWidget(courseLabel);
        }
        
        // Time info
        QDateTime dueDate = QDateTime::fromSecsSinceEpoch(m_task->getDeadline());
        QLabel* timeLabel = new QLabel(QString("Due: %1").arg(dueDate.toString("MMM d, yyyy hh:mm AP")));
        timeLabel->setStyleSheet("color: #6b7280; font-size: 14px;");
        mainLayout->addWidget(timeLabel);
        
        // Priority indicator
        int priority = m_task->getPriorityLevel();
        QString priorityText;
        QString priorityColor;
        if (priority >= 7) {
            priorityText = "High Priority";
            priorityColor = "#dc2626";
        } else if (priority >= 4) {
            priorityText = "Medium Priority";
            priorityColor = "#d97706";
        } else {
            priorityText = "Low Priority";
            priorityColor = "#2563eb";
        }
        
        QLabel* priorityLabel = new QLabel(priorityText);
        priorityLabel->setStyleSheet(QString("color: %1; font-size: 13px; font-weight: 500;").arg(priorityColor));
        mainLayout->addWidget(priorityLabel);
    }
    
    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(12);
    buttonLayout->setContentsMargins(0, 8, 0, 0);
    
    QPushButton* dismissBtn = new QPushButton("Dismiss", this);
    dismissBtn->setStyleSheet(
        "QPushButton {"
        "  background: #f3f4f6;"
        "  color: #374151;"
        "  border: none;"
        "  border-radius: 6px;"
        "  padding: 8px 16px;"
        "  font-weight: 500;"
        "  font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "  background: #e5e7eb;"
        "}"
    );
    connect(dismissBtn, &QPushButton::clicked, this, &NotificationPopup::onDismiss);
    buttonLayout->addWidget(dismissBtn);
    
    QPushButton* viewBtn = new QPushButton("View Task", this);
    viewBtn->setStyleSheet(
        "QPushButton {"
        "  background: #3b82f6;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 6px;"
        "  padding: 8px 16px;"
        "  font-weight: 500;"
        "  font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "  background: #2563eb;"
        "}"
    );
    connect(viewBtn, &QPushButton::clicked, this, &NotificationPopup::onViewTask);
    buttonLayout->addWidget(viewBtn);
    
    mainLayout->addLayout(buttonLayout);
    
    // Position in bottom-right corner
    QScreen* screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    int x = screenGeometry.width() - width() - 20;
    int y = screenGeometry.height() - height() - 80;
    move(x, y);
}

void NotificationPopup::onDismiss()
{
    if (m_autoCloseTimer) {
        m_autoCloseTimer->stop();
    }
    close();
}

void NotificationPopup::onViewTask()
{
    if (m_autoCloseTimer) {
        m_autoCloseTimer->stop();
    }
    // Close and let the caller handle navigation
    accept();
}

