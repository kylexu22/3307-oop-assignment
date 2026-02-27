#ifndef CREATETASK_H
#define CREATETASK_H

#include <QDialog>
#include <QDate>

namespace Ui {
class Dialog;
}

class Task;  // Forward declaration
class InterfaceManager;  // Forward declaration
enum class Category;  // Forward declaration

class CreateTask : public QDialog
{
    Q_OBJECT
public:
    explicit CreateTask(QWidget *parent = nullptr);
    explicit CreateTask(InterfaceManager* iface, QWidget *parent = nullptr);
    explicit CreateTask(Task* task, QWidget *parent = nullptr);  // Constructor for editing
    explicit CreateTask(Task* task, InterfaceManager* iface, QWidget *parent = nullptr);  // Constructor for editing with InterfaceManager
    ~CreateTask();

    QString taskName() const;
    int priorityLevel() const;
    QString course() const;
    QString category() const;
    QDateTime dueDateTime() const;
    int estimatedTimeMinutes() const;  // Returns estimated time in minutes (hours * 60 + minutes)
    QString notes() const;
    bool isDaily() const;  // Returns true if "Mark as Daily" is checked
    std::vector<std::pair<QString, bool>> getSubtasks() const;  // Returns vector of (name, completed) pairs
    
    void populateFromTask(Task* task);  // Populate fields from existing task
    void setInitialDate(const QDate& date);  // Set initial due date when creating task from calendar

private slots:
    void on_addSubtaskButton_clicked();
    void on_removeSubtaskButton_clicked();

private:
    Ui::Dialog *ui;
    InterfaceManager* m_interfaceManager = nullptr;
    void populateCombos();
    QString categoryToString(Category category) const;
};

#endif // CREATETASK_H
