#ifndef TASKPAGE_H
#define TASKPAGE_H

#include <QMainWindow>

class InterfaceManager;   // 👈 forward declare
class SideBar;            // 👈 forward declare
class Task;               // Forward declaration
class Subtask;            // Forward declaration

namespace Ui {
class taskPage;
}

class taskPage : public QMainWindow
{
    Q_OBJECT

public:
    // 👇 New constructor that knows about InterfaceManager
    explicit taskPage(InterfaceManager *iface, QWidget *parent = nullptr);

    // Optional: keep the old one if something still calls taskPage()
    explicit taskPage(QWidget *parent = nullptr);

    ~taskPage();

    void refreshTasks();

private slots:
    void on_addBtn_clicked();
    void onEditTask(Task* task);
    void onDeleteTask(Task* task);
    void onToggleTaskStatus(Task* task);
    void onSubtaskCheckboxToggled(Task* task, Subtask* subtask, bool checked);
    void on_sortComboBox_currentIndexChanged(int index);
    void on_groupComboBox_currentIndexChanged(int index);
    void on_hideCompletedCheckBox_toggled(bool checked);

private:
    void setupWithSidebar(InterfaceManager *iface);  // 👈 helper
    void addTaskToDisplay(Task* task);  // Helper to display a single task
    void addGroupHeader(const QString& headerText);
    void sortTasks(std::vector<Task*>& tasks);
    void groupTasks(const std::vector<Task*>& tasks);

    Ui::taskPage *ui;
    SideBar *m_sidebar = nullptr;                    // 👈 store it
    InterfaceManager* m_interfaceManager = nullptr;  // 👈 initialize to nullptr
};

#endif // TASKPAGE_H
