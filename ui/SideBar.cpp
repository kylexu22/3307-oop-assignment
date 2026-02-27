#include "SideBar.h"
#include "InterfaceManager.h"

#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QApplication>

SideBar::SideBar(InterfaceManager* interfaceManager, QWidget* parent)
    : QWidget(parent),
    m_interfaceManager(interfaceManager)
{
    setFixedWidth(240);
    setStyleSheet(
        "QWidget {"
        "  background: #ffffff;"
        "  border-right: 1px solid #e5e7eb;"
        "}"
    );
    setupUi();
}

void SideBar::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 24, 16, 24);
    layout->setSpacing(4);

    // Logo/Title section
    QLabel* logoLabel = new QLabel("📚 StudyBuddy", this);

    QFont logoFont = logoLabel->font();
    logoFont.setPointSize(16);
    logoFont.setBold(true);
    logoLabel->setFont(logoFont);
    logoLabel->setStyleSheet("color: #111827; padding: 8px 12px; margin-bottom: 8px;");
    layout->addWidget(logoLabel);
    
    // Add spacing
    layout->addSpacing(8);

    m_btnDashboard = new QPushButton("Dashboard", this);
    m_btnToDos   = new QPushButton("ToDos", this);
    m_btnTasks   = new QPushButton("Tasks", this);
    m_btnCalendar = new QPushButton("Calendar", this);
    m_btnCourses = new QPushButton("Courses", this);
    m_btnSettings = new QPushButton("Settings", this);
    m_btnExit    = new QPushButton("Exit", this);

    styleButton(m_btnDashboard);
    styleButton(m_btnToDos);
    styleButton(m_btnTasks);
    styleButton(m_btnCalendar);
    styleButton(m_btnCourses);
    styleButton(m_btnSettings);
    styleButton(m_btnExit);

    layout->addWidget(m_btnDashboard);
    layout->addWidget(m_btnToDos);
    layout->addWidget(m_btnTasks);
    layout->addWidget(m_btnCalendar);
    layout->addWidget(m_btnCourses);
    layout->addWidget(m_btnSettings);
    layout->addSpacing(16);
    layout->addWidget(m_btnExit);
    layout->addStretch();

    connect(m_btnDashboard, &QPushButton::clicked, this, &SideBar::showDashboard);
    connect(m_btnToDos,   &QPushButton::clicked, this, &SideBar::showToDos);
    connect(m_btnTasks,   &QPushButton::clicked, this, &SideBar::showTasks);
    connect(m_btnCalendar, &QPushButton::clicked, this, &SideBar::showCalendar);
    connect(m_btnCourses, &QPushButton::clicked, this, &SideBar::showCourses);
    connect(m_btnSettings, &QPushButton::clicked, this, &SideBar::showSettings);
    connect(m_btnExit,    &QPushButton::clicked, this, &SideBar::exitApp);
}


void SideBar::styleButton(QPushButton *btn)
{
    // Special styling for Exit button
    if (btn == m_btnExit) {
        btn->setStyleSheet(
            "QPushButton {"
            "  text-align: left;"
            "  padding: 12px 16px;"
            "  border: none;"
            "  border-radius: 8px;"
            "  background: transparent;"
            "  color: #dc2626;"
            "  font-size: 14px;"
            "  font-weight: 500;"
            "}"
            "QPushButton:hover {"
            "  background: #fef2f2;"
            "  color: #b91c1c;"
            "}"
        );
    } else {
        btn->setStyleSheet(
            "QPushButton {"
            "  text-align: left;"
            "  padding: 12px 16px;"
            "  border: none;"
            "  border-radius: 8px;"
            "  background: transparent;"
            "  color: #374151;"
            "  font-size: 14px;"
            "  font-weight: 500;"
            "}"
            "QPushButton:hover {"
            "  background: #f3f4f6;"
            "  color: #111827;"
            "}"
            "QPushButton:pressed {"
            "  background: #e5e7eb;"
            "}"
        );
    }
}


void SideBar::showDashboard()
{
    if (m_interfaceManager)
        m_interfaceManager->changePage("Dashboard");
}

void SideBar::showCalendar()
{
    if (m_interfaceManager)
        m_interfaceManager->changePage("Calendar");
}

void SideBar::showTasks()
{
    if (m_interfaceManager)
        //        m_interfaceManager->changePage("Dashboard");
        m_interfaceManager->changePage("Tasks");
}

void SideBar::showCourses()
{
    if (m_interfaceManager)
        m_interfaceManager->changePage("Courses");
}


void SideBar::showSettings()
{
    if (m_interfaceManager)
        m_interfaceManager->changePage("Settings");
}

void SideBar::showToDos()
{
    if (m_interfaceManager)
        m_interfaceManager->changePage("ToDos");
}

void SideBar::exitApp()
{
    QApplication::quit();
}
