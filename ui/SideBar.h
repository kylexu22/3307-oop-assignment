#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>

class InterfaceManager;

/**
 * @brief Sidebar navigation component for StudyBuddy
 * Displays navigation buttons and triggers InterfaceManager page changes
 */
class SideBar : public QWidget
{
    Q_OBJECT

public:
    explicit SideBar(InterfaceManager* interfaceManager, QWidget* parent = nullptr);

private slots:
    void showDashboard();
    void showToDos();
    void showTasks();
    void showCalendar();
    void showCourses();
    void showSettings();
    void exitApp();

private:
    InterfaceManager* m_interfaceManager;

    QPushButton* m_btnDashboard;
    QPushButton* m_btnToDos;
    QPushButton* m_btnTasks;
    QPushButton* m_btnCalendar;
    QPushButton* m_btnCourses;
    QPushButton* m_btnSettings;
    QPushButton* m_btnExit;


    void setupUi();
    void styleButton(QPushButton* btn);
};

#endif
