#include "TodoPage.h"
#include "InterfaceManager.h"
#include "ui/SideBar.h"
#include "ui_TodoPage.h"
#include "core/Task.h"
#include "core/Subtask.h"
#include "core/Course.h"
#include "core/Category.h"
#include "ui/createTask.h"

#include <QHBoxLayout>
#include <QWidget>
#include <QListWidgetItem>
#include <QCheckBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QDateTime>
#include <QMessageBox>
#include <QLineEdit>
#include <QKeyEvent>
#include <QFont>
#include <QDialog>

TodoPage::TodoPage(InterfaceManager *iface, QWidget *parent)
    : QWidget(parent),
    m_iface(iface),
    ui(new Ui::TodoPage)
{
    setWindowTitle("StudyBuddy - To-Do");

    // build all widgets from the .ui file
    ui->setupUi(this);

    // main horizontal layout: sidebar | daily todo UI
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // left: sidebar
    auto *sidebar = new SideBar(m_iface);
    layout->addWidget(sidebar);

    // right: the designer-made content (centralwidget from ToDoPage.ui)
    layout->addWidget(ui->centralwidget, 1);
    ui->centralwidget->setStyleSheet("background:#f3f3f3;");
    
    // Connect the quick todo input to handle Enter key
    connect(ui->quickTodoInput, &QLineEdit::returnPressed, this, &TodoPage::onQuickTodoEntered);
    
    // Load daily tasks
    refreshDailyTasks();

    resize(1000, 600);
}

TodoPage::~TodoPage()
{
    delete ui;
}

void TodoPage::addTask(const std::string& name, Course* course, int priorityLevel,
                       int estimatedTime, std::time_t dueDate, Category category, bool todo)
{
    // Use facade method: m_iface->addTask(...) instead of direct manager access
    (void)name; (void)course; (void)priorityLevel;
    (void)estimatedTime; (void)dueDate; (void)category; (void)todo;
}

void TodoPage::refreshDailyTasks()
{
    if (!m_iface) {
        return;
    }
    
    // Clear existing items
    ui->listWidget->clear();
    
    // Get only daily tasks
    std::vector<Task*> dailyTasks = m_iface->getDailyTasks();
    
    // Add each daily task to the list widget
    for (Task* task : dailyTasks) {
        // Check if this is a simple quick todo or a full task
        bool isSimpleTodo = isSimpleQuickTodo(task);
        
        if (isSimpleTodo) {
            addSimpleTodoToDisplay(task);
        } else {
            addTaskToDisplay(task);
        }
    }
}

bool TodoPage::isSimpleQuickTodo(Task* task)
{
    if (!task) return false;
    
    // A simple quick todo has:
    // - No course
    // - No notes
    // - No subtasks
    // - Default priority (5) or low priority
    // - Due date is today (or very close to today)
    
    bool hasCourse = task->getCourse() != nullptr;
    bool hasNotes = !task->getNotes().empty();
    bool hasSubtasks = !task->getSubtasks().empty();
    
    // Check if due date is today (within same day)
    QDateTime now = QDateTime::currentDateTime();
    QDateTime dueDate = QDateTime::fromSecsSinceEpoch(task->getDeadline());
    bool isDueToday = (dueDate.date() == now.date());
    
    // Simple if no course, no notes, no subtasks, and due today
    return !hasCourse && !hasNotes && !hasSubtasks && isDueToday;
}

void TodoPage::addSimpleTodoToDisplay(Task* task)
{
    if (!task) return;
    
    QString taskName = QString::fromStdString(task->getTaskName());
    
    // Create a widget for the simple todo item
    QWidget* itemWidget = new QWidget();
    QHBoxLayout* layout = new QHBoxLayout(itemWidget);
    layout->setContentsMargins(8, 4, 8, 4);
    layout->setSpacing(8);
    
    // Checkbox for completion
    QCheckBox* checkbox = new QCheckBox();
    checkbox->setChecked(task->getStatus());
    checkbox->setStyleSheet("QCheckBox { font-size: 13px; }");
    
    // Connect checkbox to toggle task status
    connect(checkbox, &QCheckBox::toggled, this, [this, task](bool checked) {
        if (task && m_iface) {
            task->setStatus(checked);
            m_iface->editTask(task);
            refreshDailyTasks();  // Refresh to update display
        }
    });
    
    // Task name label
    QLabel* nameLabel = new QLabel(taskName);
    nameLabel->setStyleSheet("font-size: 13px; color: #111827;");
    if (task->getStatus()) {
        nameLabel->setStyleSheet("font-size: 13px; color: #9ca3af; text-decoration: line-through;");
    }
    
    // Update label style when checkbox changes
    connect(checkbox, &QCheckBox::toggled, nameLabel, [nameLabel](bool checked) {
        if (checked) {
            nameLabel->setStyleSheet("font-size: 13px; color: #9ca3af; text-decoration: line-through;");
        } else {
            nameLabel->setStyleSheet("font-size: 13px; color: #111827;");
        }
    });
    
    layout->addWidget(checkbox);
    layout->addWidget(nameLabel);
    layout->addStretch();
    // Note: Simple quick todos don't have "Remove from Daily" - they're only on TodoPage
    
    // Create list item
    QListWidgetItem* item = new QListWidgetItem();
    item->setData(Qt::UserRole, QVariant::fromValue<void*>(task)); // Store task pointer
    item->setSizeHint(QSize(0, 48));
    
    itemWidget->setLayout(layout);
    
    ui->listWidget->addItem(item);
    ui->listWidget->setItemWidget(item, itemWidget);
}

void TodoPage::addTaskToDisplay(Task* task)
{
    if (!task) return;
    
    QString taskName = QString::fromStdString(task->getTaskName());
    QString courseCode = task->getCourse() ? QString::fromStdString(task->getCourse()->getCourseCode()) : "No Course";
    
    // Format due date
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
    
    // Get priority (0-10)
    int priority = task->getPriorityLevel();
    QString priorityText = QString::number(priority);
    
    // Get notes
    QString notes = QString::fromStdString(task->getNotes());
    bool hasNotes = !notes.isEmpty();
    
    // Determine priority color based on 0-10 scale
    QString priorityColor;
    if (priority >= 7) {
        priorityColor = "#ef4444"; // Red for high priority (7-10)
    } else if (priority >= 4) {
        priorityColor = "#f59e0b"; // Orange for medium priority (4-6)
    } else {
        priorityColor = "#10b981"; // Green for low priority (0-3)
    }
    
    QListWidgetItem* item = new QListWidgetItem();
    item->setData(Qt::UserRole, QVariant::fromValue<void*>(task)); // Store task pointer
    
    // Set item size (taller to accommodate buttons and subtasks)
    int baseHeight = 110;
    if (hasNotes) baseHeight += 30;
    if (!task->getSubtasks().empty()) {
        baseHeight += 20 + (task->getSubtasks().size() * 20);  // Header + each subtask
    }
    item->setSizeHint(QSize(0, baseHeight));
    
    // Create a widget to display the task
    QWidget* itemWidget = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(itemWidget);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(4);
    
    // Task name label
    QLabel* nameLabel = new QLabel();
    QFont nameFont = nameLabel->font();
    nameFont.setPointSize(14);
    nameFont.setBold(true);
    nameLabel->setFont(nameFont);
    nameLabel->setText(taskName);
    nameLabel->setStyleSheet("color: #111827;");
    if (task->getStatus()) {
        nameLabel->setText(taskName + " <span style='color: #10b981; font-size: 12px; font-weight: normal;'>(✓ Completed)</span>");
    }
    nameLabel->setTextFormat(Qt::RichText);
    layout->addWidget(nameLabel);
    
    // Details label
    QLabel* detailsLabel = new QLabel();
    detailsLabel->setTextFormat(Qt::RichText);
    detailsLabel->setText(QString(
        "<span style='color: #3b82f6;'>📚 %1</span> | "
        "<span style='color: #8b5cf6;'>📅 Due: %2</span> | "
        "<span style='color: #10b981;'>⏱️ Est. Duration: %3</span> | "
        "<span style='color: #6b7280; font-weight: 500;'>⚡ Priority: %5</span>")
        .arg(courseCode)
        .arg(dueDateStr)
        .arg(estimatedDurationStr)
        .arg(priorityText));
    detailsLabel->setStyleSheet("font-size: 12px;");
    layout->addWidget(detailsLabel);
    
    // Notes label (if available)
    if (hasNotes) {
        QLabel* notesLabel = new QLabel();
        notesLabel->setText("📝 " + notes);
        notesLabel->setStyleSheet("color: #4b5563; font-size: 11px; font-style: italic; padding-top: 4px; border-top: 1px solid #e5e7eb;");
        notesLabel->setWordWrap(true);
        layout->addWidget(notesLabel);
    }
    
    // Display subtasks (if available)
    auto subtasks = task->getSubtasks();
    if (!subtasks.empty()) {
        QWidget* subtasksWidget = new QWidget();
        QVBoxLayout* subtasksLayout = new QVBoxLayout(subtasksWidget);
        subtasksLayout->setContentsMargins(0, 4, 0, 0);
        subtasksLayout->setSpacing(2);
        
        QLabel* subtasksHeader = new QLabel("Subtasks:");
        subtasksHeader->setStyleSheet("color: #6b7280; font-size: 11px; font-weight: 500; padding-top: 4px; border-top: 1px solid #e5e7eb;");
        subtasksLayout->addWidget(subtasksHeader);
        
        for (auto* subtask : subtasks) {
            QHBoxLayout* subtaskLayout = new QHBoxLayout();
            subtaskLayout->setContentsMargins(0, 0, 0, 0);
            subtaskLayout->setSpacing(6);
            
            QCheckBox* checkbox = new QCheckBox();
            checkbox->setChecked(subtask->getCompleted());
            checkbox->setStyleSheet("QCheckBox { color: #4b5563; font-size: 11px; }");
            
            // Connect checkbox to update subtask completion
            connect(checkbox, &QCheckBox::toggled, this, [this, task, subtask](bool checked) {
                onSubtaskCheckboxToggled(task, subtask, checked);
            });
            
            QLabel* subtaskLabel = new QLabel(QString::fromStdString(subtask->getName()));
            subtaskLabel->setStyleSheet("color: #4b5563; font-size: 11px;");
            if (subtask->getCompleted()) {
                subtaskLabel->setStyleSheet("color: #9ca3af; font-size: 11px; text-decoration: line-through;");
            }
            
            // Update label style when checkbox changes
            connect(checkbox, &QCheckBox::toggled, subtaskLabel, [subtaskLabel](bool checked) {
                if (checked) {
                    subtaskLabel->setStyleSheet("color: #9ca3af; font-size: 11px; text-decoration: line-through;");
                } else {
                    subtaskLabel->setStyleSheet("color: #4b5563; font-size: 11px;");
                }
            });
            
            subtaskLayout->addWidget(checkbox);
            subtaskLayout->addWidget(subtaskLabel);
            subtaskLayout->addStretch();
            
            QWidget* subtaskRow = new QWidget();
            subtaskRow->setLayout(subtaskLayout);
            subtasksLayout->addWidget(subtaskRow);
        }
        
        layout->addWidget(subtasksWidget);
    }
    
    // Add Complete, Edit and Delete buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setContentsMargins(0, 4, 0, 0);
    buttonLayout->setSpacing(8);
    
    QPushButton* completeButton = new QPushButton(task->getStatus() ? "Mark Incomplete" : "Mark Complete");
    completeButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #10b981;"
        "  color: white;"
        "  padding: 6px 12px;"
        "  border-radius: 4px;"
        "  font-size: 11px;"
        "  font-weight: 500;"
        "}"
        "QPushButton:hover {"
        "  background-color: #059669;"
        "}"
    );
    
    QPushButton* editButton = new QPushButton("Edit");
    editButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #3b82f6;"
        "  color: white;"
        "  padding: 6px 12px;"
        "  border-radius: 4px;"
        "  font-size: 11px;"
        "  font-weight: 500;"
        "}"
        "QPushButton:hover {"
        "  background-color: #2563eb;"
        "}"
    );
    QPushButton* deleteButton = new QPushButton("Delete");
    deleteButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #ef4444;"
        "  color: white;"
        "  padding: 6px 12px;"
        "  border-radius: 4px;"
        "  font-size: 11px;"
        "  font-weight: 500;"
        "}"
        "QPushButton:hover {"
        "  background-color: #dc2626;"
        "}"
    );
    
    // Connect buttons to slots
    connect(completeButton, &QPushButton::clicked, this, [this, task]() {
        onToggleTaskStatus(task);
    });
    connect(editButton, &QPushButton::clicked, this, [this, task]() {
        onEditTask(task);
    });
    connect(deleteButton, &QPushButton::clicked, this, [this, task]() {
        onDeleteTask(task);
    });
    
    QPushButton* removeFromDailyButton = new QPushButton("Remove from Daily");
    removeFromDailyButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #6b7280;"
        "  color: white;"
        "  padding: 6px 12px;"
        "  border-radius: 4px;"
        "  font-size: 11px;"
        "  font-weight: 500;"
        "}"
        "QPushButton:hover {"
        "  background-color: #4b5563;"
        "}"
    );
    
    connect(removeFromDailyButton, &QPushButton::clicked, this, [this, task]() {
        onRemoveFromDaily(task);
    });
    
    buttonLayout->addWidget(completeButton);
    buttonLayout->addWidget(editButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addWidget(removeFromDailyButton);
    buttonLayout->addStretch();  // Push buttons to the left
    
    layout->addLayout(buttonLayout);
    
    // Set widget background and border based on status/priority
    QString borderColor = task->getStatus() ? "#10b981" : priorityColor;
    QString bgColor = task->getStatus() ? "#f0fdf4" : "#ffffff";
    // Apply style only to this specific widget using object name
    itemWidget->setObjectName("taskItemWidget");
    itemWidget->setStyleSheet(QString(
        "QWidget#taskItemWidget {"
        "  background: %1;"
        "  border-left: 4px solid %2;"
        "  border-radius: 4px;"
        "}"
    ).arg(bgColor, borderColor));
    
    itemWidget->setLayout(layout);
    
    ui->listWidget->addItem(item);
    ui->listWidget->setItemWidget(item, itemWidget);
}

void TodoPage::onQuickTodoEntered()
{
    QString taskName = ui->quickTodoInput->text().trimmed();
    
    // Don't create empty tasks
    if (taskName.isEmpty()) {
        return;
    }
    
    if (!m_iface) {
        return;
    }
    
    // Create a quick daily task with default values
    // Default: no course, priority 5, 60 minutes estimated, due today, Assignment category, isDaily = true
    QDateTime now = QDateTime::currentDateTime();
    std::time_t dueDate = now.toSecsSinceEpoch();
    
    Task* newTask = m_iface->addTask(
        taskName.toStdString(),
        nullptr,  // No course
        5,        // Default priority (medium)
        60,       // 60 minutes estimated
        dueDate,
        Category::Assignment,
        true      // isDaily = true (for daily planner)
    );
    
    if (newTask) {
        // Clear the input field
        ui->quickTodoInput->clear();
        
        // Refresh the list to show the new task
        refreshDailyTasks();
    }
}

void TodoPage::onEditTask(Task* task)
{
    if (!task || !m_iface) {
        return;
    }
    
    // Open edit dialog with task data pre-filled
    CreateTask editDialog(task, m_iface, this);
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
            course = m_iface->getCourseByCode(courseCode.toStdString());
            if (!course) {
                course = m_iface->addCourse(
                    courseCode.toStdString(),
                    courseCode.toStdString(),
                    "", "", ""
                );
            }
        }
        
        // Convert QDateTime to std::time_t
        std::time_t dueDate = dueDateTime.toSecsSinceEpoch();
        
        // Use the estimated time directly from the dialog (already in minutes)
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
        m_iface->editTask(task);
        
        // Refresh the task list
        refreshDailyTasks();
    }
}

void TodoPage::onDeleteTask(Task* task)
{
    if (!task || !m_iface) {
        return;
    }
    
    // Confirm deletion
    QString taskName = QString::fromStdString(task->getTaskName());
    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Delete Task",
        QString("Are you sure you want to delete the task '%1'?").arg(taskName),
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        // Delete the task
        m_iface->deleteTask(task);
        
        // Refresh the task list
        refreshDailyTasks();
    }
}

void TodoPage::onToggleTaskStatus(Task* task)
{
    if (!task || !m_iface) {
        return;
    }
    
    // Toggle task completion status
    m_iface->toggleTaskStatus(task);
    
    // Refresh the task list to update the display
    refreshDailyTasks();
}

void TodoPage::onSubtaskCheckboxToggled(Task* task, Subtask* subtask, bool checked)
{
    if (!task || !subtask || !m_iface) {
        return;
    }
    
    // Update subtask completion status
    subtask->setCompleted(checked);
    
    // Save the task to persist the change
    m_iface->editTask(task);
}

void TodoPage::onRemoveFromDaily(Task* task)
{
    if (!task || !m_iface) {
        return;
    }
    
    // Unmark task as daily
    task->setIsDaily(false);
    
    // Save the task to persist the change
    m_iface->editTask(task);
    
    // Refresh the list to remove it from the daily planner
    refreshDailyTasks();
}
