#ifndef COURSESPAGE_H
#define COURSESPAGE_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QListWidget>
#include <QMessageBox>

class InterfaceManager;
class SideBar;
class Course;
class Task;
class CreateCourse;
class CoursesPage;  // Forward declaration

// Custom clickable widget for tasks
class ClickableTaskWidget : public QWidget {
    Q_OBJECT
public:
    ClickableTaskWidget(Task* task, CoursesPage* page, QWidget* parent = nullptr);
    
protected:
    void mousePressEvent(QMouseEvent* event) override;
    
private:
    Task* m_task;
    CoursesPage* m_page;
};

class CoursesPage : public QMainWindow
{
    Q_OBJECT

public:
    explicit CoursesPage(InterfaceManager* iface, QWidget *parent = nullptr);
    void refreshCourses();

private slots:
    void onCreateCourseClicked();
    void onCourseClicked(Course* course);
    void onBackToCoursesClicked();
    void onEditCourseClicked(Course* course);
    void onArchiveCourseClicked(Course* course);
    void onRestoreCourseClicked(Course* course);
    void onViewArchivedClicked();
    void onBackToActiveClicked();
    void onTaskClicked(Task* task);

private:
    void setupWithSidebar(InterfaceManager* iface);
    void setupCoursesView();
    void setupArchivedCoursesView();
    void setupCourseDetailView(Course* course);
    void displayCourses();
    void displayArchivedCourses();
    void displayCourseDetail(Course* course);
    void addCourseCard(Course* course, bool isArchived = false);
    void addTaskToDisplay(Task* task, QListWidget* listWidget);
    std::vector<Task*> getTasksForCourse(Course* course);
    void editTaskFromDialog(Task* task);
    void refreshCourseDetail();
    
    // Make onTaskClicked accessible to ClickableTaskWidget
    friend class ClickableTaskWidget;

    SideBar* m_sidebar = nullptr;
    InterfaceManager* m_interfaceManager = nullptr;
    
    // Main content widgets
    QWidget* m_contentWidget = nullptr;
    QVBoxLayout* m_mainLayout = nullptr;
    QScrollArea* m_scrollArea = nullptr;
    QWidget* m_scrollContent = nullptr;
    QVBoxLayout* m_scrollLayout = nullptr;
    
    // Header
    QHBoxLayout* m_headerLayout = nullptr;
    QLabel* m_titleLabel = nullptr;
    QPushButton* m_createCourseButton = nullptr;
    QPushButton* m_archivedButton = nullptr;
    
    // View state
    bool m_viewingArchived = false;
    
    // Course detail view widgets
    QWidget* m_courseDetailWidget = nullptr;
    QVBoxLayout* m_detailLayout = nullptr;
    QPushButton* m_backButton = nullptr;
    QLabel* m_courseDetailTitle = nullptr;
    QListWidget* m_tasksListWidget = nullptr;
    
    Course* m_currentCourse = nullptr;
};

#endif // COURSESPAGE_H
