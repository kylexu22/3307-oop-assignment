#include "taskpage.h"
#include "ui_taskpage.h"
#include "createTask.h"
#include "SideBar.h"

#include <QHBoxLayout>
#include "InterfaceManager.h"
#include "core/Task.h"
#include "core/Course.h"
#include "core/Category.h"
#include "core/CourseManager.h"
#include <QListWidgetItem>
#include <QDateTime>
#include <ctime>
#include <QFont>
#include <QBrush>
#include <QColor>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QCheckBox>
#include "core/Task.h"
#include "core/Subtask.h"
#include <algorithm>
#include <map>
#include <QDateTime>

taskPage::taskPage(InterfaceManager *iface, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::taskPage)
{
    ui->setupUi(this);
    setupWithSidebar(iface);

    resize(1000, 600);

}

// fallback constructor if something still does new taskPage()
taskPage::taskPage(QWidget *parent)
    : taskPage(nullptr, parent)
{
}

taskPage::~taskPage()
{
    delete ui;
}

void taskPage::setupWithSidebar(InterfaceManager *iface)
{
    // Store the InterfaceManager pointer
    m_interfaceManager = iface;
    
    // This is the widget that Qt Designer made as the central area
    QWidget *content = this->takeCentralWidget();   // 👈 important: removes it WITHOUT deleting it

    // New wrapper widget that will hold sidebar + content
    auto *wrapper = new QWidget(this);
    auto *layout = new QHBoxLayout(wrapper);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Create the sidebar on the left (only if InterfaceManager is provided)
    if (iface) {
        m_sidebar = new SideBar(iface, wrapper);
        layout->addWidget(m_sidebar);
    }

    // Put your original content on the right
    layout->addWidget(content);

    // Make the wrapper the new central widget
    this->setCentralWidget(wrapper);
    
    // Load existing tasks after setup
    if (m_interfaceManager) {
        refreshTasks();
    }
    
    // Connect combo boxes to refresh tasks when changed
    // Qt auto-connects slots named on_<objectName>_<signalName>()
    // So on_sortComboBox_currentIndexChanged() and on_groupComboBox_currentIndexChanged() are automatically connected
}

void taskPage::refreshTasks()
{
    if (!m_interfaceManager) {
        return;
    }

    // Clear existing items
    ui->listWidget->clear();

    // Get all tasks from InterfaceManager
    std::vector<Task*> tasks = m_interfaceManager->getTasksForUser();
    
    // Filter out simple quick todos (they should only appear on TodoPage)
    tasks.erase(
        std::remove_if(tasks.begin(), tasks.end(), 
            [](Task* task) {
                if (!task) return true;
                // Simple quick todos have: isDaily=true, no course, no notes, no subtasks, due today
                bool hasCourse = task->getCourse() != nullptr;
                bool hasNotes = !task->getNotes().empty();
                bool hasSubtasks = !task->getSubtasks().empty();
                QDateTime now = QDateTime::currentDateTime();
                QDateTime dueDate = QDateTime::fromSecsSinceEpoch(task->getDeadline());
                bool isDueToday = (dueDate.date() == now.date());
                return task->getIsDaily() && !hasCourse && !hasNotes && !hasSubtasks && isDueToday;
            }),
        tasks.end()
    );
    
    // Filter out completed tasks if checkbox is checked
    if (ui->hideCompletedCheckBox->isChecked()) {
        tasks.erase(
            std::remove_if(tasks.begin(), tasks.end(), 
                [](Task* task) { return task->getStatus(); }),
            tasks.end()
        );
    }
    
    // Apply sorting if selected
    sortTasks(tasks);
    
    // Apply grouping if selected, otherwise display tasks directly
    int groupIndex = ui->groupComboBox->currentIndex();
    if (groupIndex == 0) { // None
        // Display tasks without grouping
        for (Task* task : tasks) {
            addTaskToDisplay(task);
        }
    } else {
        // Group tasks
        groupTasks(tasks);
    }
}

void taskPage::addTaskToDisplay(Task* task)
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
    
    // Add Edit and Delete buttons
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
    
    buttonLayout->addWidget(completeButton);
    buttonLayout->addWidget(editButton);
    buttonLayout->addWidget(deleteButton);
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

void taskPage::sortTasks(std::vector<Task*>& tasks)
{
    int sortIndex = ui->sortComboBox->currentIndex();
    
    if (sortIndex == 0) {
        // None - no sorting
        return;
    }
    
    switch (sortIndex) {
        case 1: // Priority (High to Low)
            std::sort(tasks.begin(), tasks.end(), [](Task* a, Task* b) {
                return a->getPriorityLevel() > b->getPriorityLevel();
            });
            break;
        case 2: // Priority (Low to High)
            std::sort(tasks.begin(), tasks.end(), [](Task* a, Task* b) {
                return a->getPriorityLevel() < b->getPriorityLevel();
            });
            break;
        case 3: // Due Date (Earliest First)
            std::sort(tasks.begin(), tasks.end(), [](Task* a, Task* b) {
                return a->getDeadline() < b->getDeadline();
            });
            break;
        case 4: // Due Date (Latest First)
            std::sort(tasks.begin(), tasks.end(), [](Task* a, Task* b) {
                return a->getDeadline() > b->getDeadline();
            });
            break;
    }
}

void taskPage::groupTasks(const std::vector<Task*>& tasks)
{
    int groupIndex = ui->groupComboBox->currentIndex();
    
    if (groupIndex == 0) {
        // None - should not be called, but handle gracefully
        for (Task* task : tasks) {
            addTaskToDisplay(task);
        }
        return;
    }
    
    if (groupIndex == 1) {
        // Group by Category
        std::map<Category, std::vector<Task*>> categoryGroups;
        
        for (Task* task : tasks) {
            categoryGroups[task->getCategory()].push_back(task);
        }
        
        // Display groups in a consistent order
        std::vector<Category> categoryOrder = {
            Category::Assignment,
            Category::Exam,
            Category::Homework,
            Category::Reading
        };
        
        for (Category cat : categoryOrder) {
            if (categoryGroups.find(cat) != categoryGroups.end()) {
                QString categoryName;
                switch (cat) {
                    case Category::Assignment:
                        categoryName = "Assignment";
                        break;
                    case Category::Exam:
                        categoryName = "Exam";
                        break;
                    case Category::Homework:
                        categoryName = "Homework";
                        break;
                    case Category::Reading:
                        categoryName = "Reading";
                        break;
                }
                addGroupHeader("Category: " + categoryName);
                for (Task* task : categoryGroups[cat]) {
                    addTaskToDisplay(task);
                }
            }
        }
    } else if (groupIndex == 2) {
        // Group by Course
        std::map<std::string, std::vector<Task*>> courseGroups;
        
        for (Task* task : tasks) {
            std::string courseKey;
            if (task->getCourse()) {
                courseKey = task->getCourse()->getCourseCode();
            } else {
                courseKey = "No Course";
            }
            courseGroups[courseKey].push_back(task);
        }
        
        // Display groups (sorted by course code)
        for (const auto& pair : courseGroups) {
            addGroupHeader("Course: " + QString::fromStdString(pair.first));
            for (Task* task : pair.second) {
                addTaskToDisplay(task);
            }
        }
    }
}

void taskPage::addGroupHeader(const QString& headerText)
{
    QListWidgetItem* headerItem = new QListWidgetItem();
    headerItem->setFlags(Qt::NoItemFlags); // Make it non-selectable
    headerItem->setSizeHint(QSize(0, 40));
    
    QWidget* headerWidget = new QWidget();
    QHBoxLayout* headerLayout = new QHBoxLayout(headerWidget);
    headerLayout->setContentsMargins(12, 8, 12, 8);
    
    QLabel* headerLabel = new QLabel(headerText);
    QFont headerFont = headerLabel->font();
    headerFont.setPointSize(13);
    headerFont.setBold(true);
    headerLabel->setFont(headerFont);
    headerLabel->setStyleSheet("color: #1f2937; background: #f3f4f6; padding: 8px; border-radius: 4px;");
    
    headerLayout->addWidget(headerLabel);
    headerLayout->addStretch();
    
    headerWidget->setLayout(headerLayout);
    headerWidget->setStyleSheet("background: #f9fafb; border-bottom: 2px solid #e5e7eb;");
    
    ui->listWidget->addItem(headerItem);
    ui->listWidget->setItemWidget(headerItem, headerWidget);
}

void taskPage::on_sortComboBox_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    refreshTasks();
}

void taskPage::on_groupComboBox_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    refreshTasks();
}

void taskPage::on_hideCompletedCheckBox_toggled(bool checked)
{
    Q_UNUSED(checked);
    refreshTasks();
}

void taskPage::on_addBtn_clicked()
{
    // Always show the popup, even if InterfaceManager is not available
    CreateTask popup(m_interfaceManager, this);
    if (popup.exec() == QDialog::Accepted) {
        // Only create task if InterfaceManager is available
        if (!m_interfaceManager) {
            return;
        }
        // Get form data
        QString taskName = popup.taskName();
        if (taskName.isEmpty()) {
            return; // Don't create task with empty name
        }

        int priorityLevel = popup.priorityLevel();
        QString courseCode = popup.course();
        QString categoryStr = popup.category();
        QDateTime dueDateTime = popup.dueDateTime();
        int estimatedTimeMinutes = popup.estimatedTimeMinutes();

        // Convert category string to Category enum
        Category category;
        if (categoryStr == "Assignment") {
            category = Category::Assignment;
        } else if (categoryStr == "Quiz") {
            category = Category::Exam; // Quiz maps to Exam
        } else if (categoryStr == "Exam") {
            category = Category::Exam;
        } else {
            category = Category::Homework; // Personal maps to Homework
        }

        // Find course by code using facade
        // If courseCode is "None" or empty, set course to nullptr (task not linked to any course)
        Course* course = nullptr;
        if (!courseCode.isEmpty() && courseCode != "None") {
            course = m_interfaceManager->getCourseByCode(courseCode.toStdString());
            
            // If course doesn't exist, create it using facade
            if (!course) {
                // Create a basic course entry
                course = m_interfaceManager->addCourse(
                    courseCode.toStdString(), // courseName
                    courseCode.toStdString(), // courseCode
                    "", // lectureTimes
                    "", // term
                    ""  // instructor
                );
            }
        }
        // If courseCode is "None" or empty, course remains nullptr - task is not linked to any course

        // Convert QDateTime to std::time_t
        std::time_t dueDate = dueDateTime.toSecsSinceEpoch();

        // Use the estimated time directly from the dialog (already in minutes)
        int estimatedTime = estimatedTimeMinutes;
        
        // Only default if estimated time is zero or negative
        if (estimatedTime <= 0) {
            estimatedTime = 120; // Default to 2 hours
        }

        // Create the task
        bool isDaily = popup.isDaily();
        Task* newTask = m_interfaceManager->addTask(
            taskName.toStdString(),
            course,
            priorityLevel,
            estimatedTime,
            dueDate,
            category,
            isDaily // todo = isDaily (for daily planner)
        );

        // Set notes and subtasks if provided
        if (newTask) {
            QString notes = popup.notes();
            if (!notes.isEmpty()) {
                newTask->setNotes(notes.toStdString());
            }
            
            // Set isDaily flag
            newTask->setIsDaily(isDaily);
            
            // Add subtasks
            auto subtasks = popup.getSubtasks();
            for (const auto& subtaskPair : subtasks) {
                QString name = subtaskPair.first.trimmed();
                if (!name.isEmpty()) {
                    Subtask* subtask = new Subtask(newTask, name.toStdString());
                    subtask->setCompleted(subtaskPair.second);
                    newTask->addSubtask(subtask);
                }
            }
            
            // Save the task again to persist notes, isDaily, and subtasks
            m_interfaceManager->editTask(newTask);
        }

        // Refresh the task list
        refreshTasks();
    }
}

void taskPage::onEditTask(Task* task)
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
        m_interfaceManager->editTask(task);
        
        // Refresh the task list
        refreshTasks();
    }
}

void taskPage::onDeleteTask(Task* task)
{
    if (!task || !m_interfaceManager) {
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
        m_interfaceManager->deleteTask(task);
        
        // Refresh the task list
        refreshTasks();
    }
}

void taskPage::onToggleTaskStatus(Task* task)
{
    if (!task || !m_interfaceManager) {
        return;
    }
    
    // Toggle task completion status
    m_interfaceManager->toggleTaskStatus(task);
    
    // Refresh the task list to update the display
    refreshTasks();
}

void taskPage::onSubtaskCheckboxToggled(Task* task, Subtask* subtask, bool checked)
{
    if (!task || !subtask || !m_interfaceManager) {
        return;
    }
    
    // Update subtask completion status
    subtask->setCompleted(checked);
    
    // Save the task to persist the change
    m_interfaceManager->editTask(task);
}
