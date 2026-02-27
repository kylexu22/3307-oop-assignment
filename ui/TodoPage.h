#ifndef TODOPAGE_H
#define TODOPAGE_H

#include <QWidget>
#include <string>
#include <ctime>
#include "core/Category.h"

class Course;
class Task;
class Subtask;
class InterfaceManager;

namespace Ui {            // just added
class TodoPage;                // just added
}    // just added

class TodoPage : public QWidget {
    Q_OBJECT
public:
    explicit TodoPage(InterfaceManager *iface, QWidget *parent = nullptr);
    ~TodoPage();

    // optional helper if you still want to add tasks from UI later
    void addTask(const std::string& name, Course* course, int priorityLevel,
                 int estimatedTime, std::time_t dueDate, Category category, bool todo);
    
    void refreshDailyTasks();  // Refresh the list of daily tasks

private slots:
    void onQuickTodoEntered();  // Handle Enter key press in quick todo input
    void onEditTask(Task* task);
    void onDeleteTask(Task* task);
    void onToggleTaskStatus(Task* task);
    void onSubtaskCheckboxToggled(Task* task, Subtask* subtask, bool checked);
    void onRemoveFromDaily(Task* task);

private:
    bool isSimpleQuickTodo(Task* task);  // Check if task is a simple quick todo
    void addSimpleTodoToDisplay(Task* task);  // Display simple todo (just checkbox + name)
    void addTaskToDisplay(Task* task);  // Helper to display a full task with all details

    InterfaceManager *m_iface;
    Ui::TodoPage *ui;          // ⬅️ ADD THIS
};

#endif // TODOPAGE_H
