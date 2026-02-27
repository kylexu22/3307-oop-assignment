#include "createTask.h"
#include "ui_createTask.h"
#include "InterfaceManager.h"
#include "core/Task.h"
#include "core/Category.h"
#include "core/Course.h"
#include "core/Subtask.h"
#include <QDateTime>
#include <QListWidgetItem>

CreateTask::CreateTask(QWidget *parent)
    : QDialog(parent),
    ui(new Ui::Dialog),
    m_interfaceManager(nullptr)
{
    ui->setupUi(this);
    setWindowTitle("Create Task");
    populateCombos();
    
    // Set default date to today and minimum date to today
    QDateTime now = QDateTime::currentDateTime();
    QDateTime todayStart(now.date(), QTime(12, 0, 0)); // Today at noon
    
    ui->dateTimeEdit->setMinimumDateTime(now);
    ui->dateTimeEdit->setDateTime(todayStart);
    
    // Set default estimated duration to 2 hours
    ui->hoursSpinBox->setValue(2);
    ui->minutesSpinBox->setValue(0);
    
    // Note: Qt auto-connects slots named on_<objectName>_<signalName>()
    // So on_addSubtaskButton_clicked() is automatically connected
}

CreateTask::CreateTask(InterfaceManager* iface, QWidget *parent)
    : QDialog(parent),
    ui(new Ui::Dialog),
    m_interfaceManager(iface)
{
    ui->setupUi(this);
    setWindowTitle("Create Task");
    populateCombos();
    
    // Set default date to today and minimum date to today
    QDateTime now = QDateTime::currentDateTime();
    QDateTime todayStart(now.date(), QTime(12, 0, 0)); // Today at noon
    
    ui->dateTimeEdit->setMinimumDateTime(now);
    ui->dateTimeEdit->setDateTime(todayStart);
    
    // Set default estimated duration to 2 hours
    ui->hoursSpinBox->setValue(2);
    ui->minutesSpinBox->setValue(0);
    
    // Note: Qt auto-connects slots named on_<objectName>_<signalName>()
    // So on_addSubtaskButton_clicked() is automatically connected
}

CreateTask::CreateTask(Task* task, QWidget *parent)
    : QDialog(parent),
    ui(new Ui::Dialog),
    m_interfaceManager(nullptr)
{
    ui->setupUi(this);
    setWindowTitle("Edit Task");
    populateCombos();
    
    // Note: Qt auto-connects slots named on_<objectName>_<signalName>()
    // So on_addSubtaskButton_clicked() is automatically connected
    
    if (task) {
        populateFromTask(task);
    }
}

CreateTask::CreateTask(Task* task, InterfaceManager* iface, QWidget *parent)
    : QDialog(parent),
    ui(new Ui::Dialog),
    m_interfaceManager(iface)
{
    ui->setupUi(this);
    setWindowTitle("Edit Task");
    populateCombos();
    
    // Note: Qt auto-connects slots named on_<objectName>_<signalName>()
    // So on_addSubtaskButton_clicked() is automatically connected
    
    if (task) {
        populateFromTask(task);
    }
}

CreateTask::~CreateTask()
{
    delete ui;
}

void CreateTask::populateCombos()
{
    // Clear existing items
    ui->comboBox->clear();
    
    // Always add "None" as the first option for tasks without a course
    ui->comboBox->addItem("None");
    
    // Load courses from InterfaceManager if available
    if (m_interfaceManager) {
        std::vector<Course*> courses = m_interfaceManager->getCoursesForUser();
        for (Course* course : courses) {
            // Only show non-archived courses
            if (course && !course->isArchived()) {
                QString courseCode = QString::fromStdString(course->getCourseCode());
                // Avoid duplicates
                if (ui->comboBox->findText(courseCode) == -1) {
                    ui->comboBox->addItem(courseCode);
                }
            }
        }
    } else {
        // Fallback: if no InterfaceManager, don't add any courses
        // User will only see "None" option
    }
    
    // Populate category combo box
    ui->comboBox_2->clear();
    ui->comboBox_2->addItems({"Assignment", "Quiz", "Exam", "Personal"});
}

QString CreateTask::taskName() const
{
    return ui->textEdit->toPlainText().trimmed();
}

int CreateTask::priorityLevel() const
{
    return ui->spinBox->value();
}

QString CreateTask::course() const
{
    return ui->comboBox->currentText();
}

QString CreateTask::category() const
{
    return ui->comboBox_2->currentText();
}

QDateTime CreateTask::dueDateTime() const
{
    return ui->dateTimeEdit->dateTime();
}

int CreateTask::estimatedTimeMinutes() const
{
    int hours = ui->hoursSpinBox->value();
    int minutes = ui->minutesSpinBox->value();
    return (hours * 60) + minutes;
}

QString CreateTask::notes() const
{
    return ui->notesTextEdit->toPlainText().trimmed();
}

bool CreateTask::isDaily() const
{
    return ui->radioButton->isChecked();
}

QString CreateTask::categoryToString(Category category) const
{
    switch (category) {
        case Category::Assignment:
            return "Assignment";
        case Category::Exam:
            return "Exam";
        case Category::Homework:
            return "Personal";  // Map Homework to Personal for UI
        case Category::Reading:
            return "Personal";  // Map Reading to Personal for UI
        default:
            return "Personal";
    }
}

void CreateTask::populateFromTask(Task* task)
{
    if (!task) return;
    
    // Set task name
    ui->textEdit->setPlainText(QString::fromStdString(task->getTaskName()));
    
    // Set priority
    ui->spinBox->setValue(task->getPriorityLevel());
    
    // Set course
    if (task->getCourse()) {
        QString courseCode = QString::fromStdString(task->getCourse()->getCourseCode());
        int index = ui->comboBox->findText(courseCode);
        if (index >= 0) {
            ui->comboBox->setCurrentIndex(index);
        } else {
            // Add course if not in list
            ui->comboBox->addItem(courseCode);
            ui->comboBox->setCurrentText(courseCode);
        }
    }
    
    // Set category
    QString categoryStr = categoryToString(task->getCategory());
    int catIndex = ui->comboBox_2->findText(categoryStr);
    if (catIndex >= 0) {
        ui->comboBox_2->setCurrentIndex(catIndex);
    }
    
    // Set due date
    std::time_t dueDate = task->getDeadline();
    QDateTime qDueDate = QDateTime::fromSecsSinceEpoch(dueDate);
    ui->dateTimeEdit->setDateTime(qDueDate);
    
    // Set estimated duration (hours and minutes from estimated time)
    int estimatedTimeMinutes = task->getEstimatedTime();
    int hours = estimatedTimeMinutes / 60;
    int minutes = estimatedTimeMinutes % 60;
    ui->hoursSpinBox->setValue(hours);
    ui->minutesSpinBox->setValue(minutes);
    
    // Set notes
    ui->notesTextEdit->setPlainText(QString::fromStdString(task->getNotes()));
    
    // Set "Mark as Daily" checkbox
    ui->radioButton->setChecked(task->getIsDaily());
    
    // Load subtasks
    ui->subtasksListWidget->clear();
    for (auto* subtask : task->getSubtasks()) {
        QString name = QString::fromStdString(subtask->getName());
        bool completed = subtask->getCompleted();
        
        QListWidgetItem* item = new QListWidgetItem(name);
        item->setCheckState(completed ? Qt::Checked : Qt::Unchecked);
        item->setFlags(item->flags() | Qt::ItemIsEditable);
        ui->subtasksListWidget->addItem(item);
    }
}

std::vector<std::pair<QString, bool>> CreateTask::getSubtasks() const
{
    std::vector<std::pair<QString, bool>> subtasks;
    for (int i = 0; i < ui->subtasksListWidget->count(); ++i) {
        QListWidgetItem* item = ui->subtasksListWidget->item(i);
        QString name = item->text().trimmed();
        if (!name.isEmpty()) {
            bool completed = (item->checkState() == Qt::Checked);
            subtasks.push_back({name, completed});
        }
    }
    return subtasks;
}

void CreateTask::on_addSubtaskButton_clicked()
{
    QListWidgetItem* item = new QListWidgetItem("New subtask");
    item->setCheckState(Qt::Unchecked);
    item->setFlags(item->flags() | Qt::ItemIsEditable);
    ui->subtasksListWidget->addItem(item);
    ui->subtasksListWidget->editItem(item);  // Start editing immediately
}

void CreateTask::on_removeSubtaskButton_clicked()
{
    QListWidgetItem* currentItem = ui->subtasksListWidget->currentItem();
    if (currentItem) {
        delete currentItem;
    }
}

void CreateTask::setInitialDate(const QDate& date)
{
    // Set the due date to the selected date at noon
    QDateTime defaultDateTime(date, QTime(12, 0, 0));
    
    // Ensure the date is not in the past
    QDateTime now = QDateTime::currentDateTime();
    if (defaultDateTime < now) {
        defaultDateTime = now;
    }
    
    ui->dateTimeEdit->setMinimumDateTime(now);
    ui->dateTimeEdit->setDateTime(defaultDateTime);
    
    // Set default estimated duration to 2 hours
    ui->hoursSpinBox->setValue(2);
    ui->minutesSpinBox->setValue(0);
}
