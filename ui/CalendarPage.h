#ifndef CALENDARPAGE_H
#define CALENDARPAGE_H

#include <QWidget>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QCheckBox>
#include <QScrollArea>
#include <QDate>
#include <vector>
#include <map>

class InterfaceManager;
class SideBar;
class Task;
class Course;
struct LectureTime;

/**
 * @brief Calendar page implementation with monthly and weekly views
 * Displays tasks on their due dates in a calendar format
 */
class CalendarPage : public QWidget {
    Q_OBJECT

public:
    explicit CalendarPage(InterfaceManager* iface, QWidget* parent = nullptr);
    ~CalendarPage();

    void refresh();  // Refresh the calendar display

private slots:
    void onPreviousMonth();
    void onNextMonth();
    void onPreviousWeek();
    void onNextWeek();
    void onViewChanged(int index);
    void onYearChanged(int year);
    void onMonthChanged(int month);
    void onDayClicked(int day, int month, int year);
    void onTaskClicked(Task* task);
    void onHideLecturesToggled(bool checked);
    void onCourseFilterChanged(int index);

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

private:
    void setupUi();
    void setupWithSidebar();
    void displayMonthly();
    void displayWeekly();
    void clearCalendar();
    
    // Helper methods for monthly view
    void populateMonthlyCalendar();
    QWidget* createDayWidget(int day, const QDate& date);
    QWidget* createTaskWidget(Task* task);
    QWidget* createLectureWidget(Course* course, const LectureTime& lectureTime);
    std::vector<Task*> getTasksForDate(const QDate& date);
    std::vector<std::pair<Course*, LectureTime>> getLecturesForDate(const QDate& date);
    
    // Helper methods for weekly view
    void populateWeeklyCalendar();
    QWidget* createWeekDayColumn(const QDate& date);
    
    // Date navigation helpers
    void updateMonthLabel();
    void updateWeekLabel();
    QDate getFirstDayOfMonth() const;
    QDate getFirstDayOfWeek() const;
    
    // UI components
    QWidget* m_sidebar;
    QWidget* m_contentWidget;
    QHBoxLayout* m_mainLayout;
    QHBoxLayout* m_topLayout;
    QGridLayout* m_calendarGrid;
    QVBoxLayout* m_weekLayout;
    QScrollArea* m_scrollArea;
    
    QPushButton* m_prevButton;
    QPushButton* m_nextButton;
    QPushButton* m_todayButton;
    QComboBox* m_viewComboBox;
    QComboBox* m_monthComboBox;
    QComboBox* m_yearComboBox;
    QCheckBox* m_hideLecturesCheckBox;
    QComboBox* m_courseFilterComboBox;
    QLabel* m_dateLabel;
    
    // State
    InterfaceManager* m_interfaceManager;
    QDate m_currentDate;
    bool m_isMonthlyView;
    bool m_hideLectures;
    QString m_filterCourseCode;  // Empty = show all, otherwise filter by course code
    
    // Calendar grid widgets (for cleanup)
    std::vector<QWidget*> m_dayWidgets;
    
    // Map to store date information for day widgets
    std::map<QWidget*, QDate> m_widgetToDate;
    
    // Helper methods for day details and task management
    void showDayDetailsDialog(const QDate& date);
    void createTaskForDate(const QDate& date);
    void editTaskFromDialog(Task* task);
};

#endif // CALENDARPAGE_H
