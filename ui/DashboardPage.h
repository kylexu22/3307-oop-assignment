#ifndef DASHBOARDPAGE_H
#define DASHBOARDPAGE_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QScrollArea>
#include <QFrame>
#include <QEvent>
#include <QMouseEvent>
#include <vector>

class InterfaceManager;
class SideBar;
class Task;
class Course;

/**
 * @brief Dashboard page showing daily overview and quick access widgets
 */
class DashboardPage : public QWidget {
    Q_OBJECT

public:
    explicit DashboardPage(InterfaceManager* iface, QWidget* parent = nullptr);
    ~DashboardPage();

    void refresh();  // Refresh all dashboard data

private slots:
    void onTaskWidgetClicked();
    void onCourseWidgetClicked();
    void onCalendarWidgetClicked();
    void onTodoWidgetClicked();
    void onNotificationClicked();

private:
    void setupUi();
    void setupWithSidebar();
    void createTaskOverviewWidget();
    void createCourseOverviewWidget();
    void createQuickStatsWidget();
    void createNotificationWidget();
    void createQuickAccessWidgets();
    
    QWidget* createClickableWidget(const QString& title, const QString& description, 
                                   const QString& icon, const QString& color);
    
    // UI components
    QWidget* m_sidebar;
    QWidget* m_contentWidget;
    QHBoxLayout* m_mainLayout;
    QVBoxLayout* m_contentLayout;
    QScrollArea* m_scrollArea;
    
    // Dashboard widgets
    QWidget* m_taskOverviewWidget;
    QWidget* m_courseOverviewWidget;
    QWidget* m_quickStatsWidget;
    QWidget* m_notificationWidget;
    QWidget* m_quickAccessWidget;
    
    // Notification widget components
    QLabel* m_notificationTitle;
    QLabel* m_notificationMessage;
    QPushButton* m_notificationDismissBtn;
    QPushButton* m_notificationViewBtn;
    
    // State
    InterfaceManager* m_interfaceManager;
    
protected:
    bool eventFilter(QObject* obj, QEvent* event) override;
};

#endif // DASHBOARDPAGE_H

