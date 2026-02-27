#include "createCourse.h"
#include "ui_createCourse.h"
#include "core/Course.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QTime>
#include <QColorDialog>

CreateCourse::CreateCourse(QWidget *parent)
    : QDialog(parent),
    ui(new Ui::CreateCourseDialog),
    m_lectureTimesList(nullptr),
    m_dayComboBox(nullptr),
    m_startTimeEdit(nullptr),
    m_endTimeEdit(nullptr),
    m_addButton(nullptr),
    m_removeButton(nullptr),
    m_colorButton(nullptr),
    m_selectedColor("#7c3aed")  // Default purple
{
    ui->setupUi(this);
    setWindowTitle("Create Course");
    setupLectureTimeUI();
    setupColorUI();
}

CreateCourse::CreateCourse(Course* course, QWidget *parent)
    : QDialog(parent),
    ui(new Ui::CreateCourseDialog),
    m_lectureTimesList(nullptr),
    m_dayComboBox(nullptr),
    m_startTimeEdit(nullptr),
    m_endTimeEdit(nullptr),
    m_addButton(nullptr),
    m_removeButton(nullptr),
    m_colorButton(nullptr),
    m_selectedColor("#7c3aed")  // Default purple
{
    ui->setupUi(this);
    setWindowTitle("Edit Course");
    setupLectureTimeUI();
    setupColorUI();
    
    if (course) {
        populateFromCourse(course);
    }
}

CreateCourse::~CreateCourse()
{
    delete ui;
}

void CreateCourse::setupLectureTimeUI()
{
    // Hide the old lecture time widgets
    ui->lectureTimeLabel->hide();
    ui->lectureTimeEdit->hide();
    
    // Find the layout and insert our new widgets after the hidden lecture time edit
    QVBoxLayout* mainLayout = qobject_cast<QVBoxLayout*>(layout());
    if (!mainLayout) return;
    
    // Find index of lecture time edit
    int insertIndex = mainLayout->indexOf(ui->lectureTimeEdit) + 1;
    
    // Create lecture times section
    QLabel* lectureLabel = new QLabel("Lecture Times:", this);
    lectureLabel->setStyleSheet("color: #333; font-size: 13px;");
    mainLayout->insertWidget(insertIndex++, lectureLabel);
    
    // List of added lecture times
    m_lectureTimesList = new QListWidget(this);
    m_lectureTimesList->setMaximumHeight(100);
    m_lectureTimesList->setStyleSheet(
        "QListWidget {"
        "    background-color: white;"
        "    border: 1px solid #ddd;"
        "    border-radius: 4px;"
        "    padding: 4px;"
        "}"
        "QListWidget::item {"
        "    padding: 4px;"
        "}"
        "QListWidget::item:selected {"
        "    background-color: #e3f2fd;"
        "    color: #333;"
        "}"
    );
    mainLayout->insertWidget(insertIndex++, m_lectureTimesList);
    
    // Input row for adding new lecture times
    QFrame* inputFrame = new QFrame(this);
    inputFrame->setStyleSheet("QFrame { background: transparent; }");
    QHBoxLayout* inputLayout = new QHBoxLayout(inputFrame);
    inputLayout->setContentsMargins(0, 5, 0, 5);
    inputLayout->setSpacing(8);
    
    // Day combo box
    m_dayComboBox = new QComboBox(this);
    m_dayComboBox->addItems({"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"});
    m_dayComboBox->setCurrentIndex(1); // Default to Monday
    m_dayComboBox->setStyleSheet(
        "QComboBox {"
        "    background-color: white;"
        "    border: 1px solid #ddd;"
        "    border-radius: 4px;"
        "    padding: 6px;"
        "    min-width: 90px;"
        "}"
    );
    inputLayout->addWidget(m_dayComboBox);
    
    // Start time
    m_startTimeEdit = new QTimeEdit(this);
    m_startTimeEdit->setDisplayFormat("h:mm AP");
    m_startTimeEdit->setTime(QTime(9, 0));
    m_startTimeEdit->setStyleSheet(
        "QTimeEdit {"
        "    background-color: white;"
        "    border: 1px solid #ddd;"
        "    border-radius: 4px;"
        "    padding: 6px;"
        "}"
    );
    inputLayout->addWidget(m_startTimeEdit);
    
    QLabel* toLabel = new QLabel("to", this);
    toLabel->setStyleSheet("color: #666;");
    inputLayout->addWidget(toLabel);
    
    // End time
    m_endTimeEdit = new QTimeEdit(this);
    m_endTimeEdit->setDisplayFormat("h:mm AP");
    m_endTimeEdit->setTime(QTime(10, 0));
    m_endTimeEdit->setStyleSheet(
        "QTimeEdit {"
        "    background-color: white;"
        "    border: 1px solid #ddd;"
        "    border-radius: 4px;"
        "    padding: 6px;"
        "}"
    );
    inputLayout->addWidget(m_endTimeEdit);
    
    // Add button
    m_addButton = new QPushButton("+", this);
    m_addButton->setFixedSize(32, 32);
    m_addButton->setStyleSheet(
        "QPushButton {"
        "    background-color: #4CAF50;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #45a049;"
        "}"
    );
    connect(m_addButton, &QPushButton::clicked, this, &CreateCourse::onAddLectureTime);
    inputLayout->addWidget(m_addButton);
    
    // Remove button
    m_removeButton = new QPushButton("-", this);
    m_removeButton->setFixedSize(32, 32);
    m_removeButton->setStyleSheet(
        "QPushButton {"
        "    background-color: #f44336;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #da190b;"
        "}"
    );
    connect(m_removeButton, &QPushButton::clicked, this, &CreateCourse::onRemoveLectureTime);
    inputLayout->addWidget(m_removeButton);
    
    mainLayout->insertWidget(insertIndex++, inputFrame);
}

void CreateCourse::setupColorUI()
{
    QVBoxLayout* mainLayout = qobject_cast<QVBoxLayout*>(layout());
    if (!mainLayout) return;
    
    // Find the instructor label to insert color picker before it
    int insertIndex = mainLayout->indexOf(ui->instructorLabel);
    if (insertIndex < 0) insertIndex = mainLayout->count() - 2;  // Fallback
    
    // Create color section
    QLabel* colorLabel = new QLabel("Course Color:", this);
    colorLabel->setStyleSheet("color: #333; font-size: 13px;");
    mainLayout->insertWidget(insertIndex++, colorLabel);
    
    // Color button
    m_colorButton = new QPushButton(this);
    m_colorButton->setFixedSize(100, 32);
    m_colorButton->setCursor(Qt::PointingHandCursor);
    updateColorButton();
    connect(m_colorButton, &QPushButton::clicked, this, &CreateCourse::onColorButtonClicked);
    
    QHBoxLayout* colorLayout = new QHBoxLayout();
    colorLayout->setContentsMargins(0, 0, 0, 5);
    colorLayout->addWidget(m_colorButton);
    colorLayout->addStretch();
    
    QWidget* colorWidget = new QWidget(this);
    colorWidget->setLayout(colorLayout);
    mainLayout->insertWidget(insertIndex++, colorWidget);
}

void CreateCourse::onColorButtonClicked()
{
    QColor newColor = QColorDialog::getColor(m_selectedColor, this, "Select Course Color");
    if (newColor.isValid()) {
        m_selectedColor = newColor;
        updateColorButton();
    }
}

void CreateCourse::updateColorButton()
{
    if (!m_colorButton) return;
    m_colorButton->setStyleSheet(
        QString("QPushButton {"
                "    background-color: %1;"
                "    border: 2px solid #ccc;"
                "    border-radius: 4px;"
                "}"
                "QPushButton:hover {"
                "    border: 2px solid #999;"
                "}").arg(m_selectedColor.name())
    );
}

void CreateCourse::onAddLectureTime()
{
    LectureTime slot;
    slot.dayOfWeek = m_dayComboBox->currentIndex();
    slot.startHour = m_startTimeEdit->time().hour();
    slot.startMinute = m_startTimeEdit->time().minute();
    slot.endHour = m_endTimeEdit->time().hour();
    slot.endMinute = m_endTimeEdit->time().minute();
    
    m_lectureTimeSlots.push_back(slot);
    updateLectureTimesList();
}

void CreateCourse::onRemoveLectureTime()
{
    int currentRow = m_lectureTimesList->currentRow();
    if (currentRow >= 0 && currentRow < static_cast<int>(m_lectureTimeSlots.size())) {
        m_lectureTimeSlots.erase(m_lectureTimeSlots.begin() + currentRow);
        updateLectureTimesList();
    }
}

void CreateCourse::updateLectureTimesList()
{
    m_lectureTimesList->clear();
    for (const LectureTime& slot : m_lectureTimeSlots) {
        m_lectureTimesList->addItem(QString::fromStdString(slot.toString()));
    }
}

std::vector<LectureTime> CreateCourse::getLectureTimeSlots() const
{
    return m_lectureTimeSlots;
}

void CreateCourse::populateFromCourse(Course* course)
{
    if (!course) return;
    
    // Update title and button text for edit mode
    ui->titleLabel->setText("Edit Course");
    ui->createButton->setText("Save Changes");
    
    // Populate form fields
    ui->courseNameEdit->setText(QString::fromStdString(course->getCourseName()));
    ui->courseCodeEdit->setText(QString::fromStdString(course->getCourseCode()));
    ui->instructorEdit->setText(QString::fromStdString(course->getInstructor()));
    ui->termEdit->setText(QString::fromStdString(course->getTerm()));
    
    // Load color
    m_selectedColor = QColor(QString::fromStdString(course->getColor()));
    updateColorButton();
    
    // Load lecture time slots
    m_lectureTimeSlots = course->getLectureTimeSlots();
    updateLectureTimesList();
}

QString CreateCourse::courseName() const
{
    return ui->courseNameEdit->text().trimmed();
}

QString CreateCourse::courseCode() const
{
    return ui->courseCodeEdit->text().trimmed();
}

QString CreateCourse::lectureTime() const
{
    // Return formatted string from lecture time slots
    QString result;
    for (size_t i = 0; i < m_lectureTimeSlots.size(); ++i) {
        if (i > 0) result += ", ";
        result += QString::fromStdString(m_lectureTimeSlots[i].toString());
    }
    return result;
}

QString CreateCourse::instructor() const
{
    return ui->instructorEdit->text().trimmed();
}

QString CreateCourse::term() const
{
    return ui->termEdit->text().trimmed();
}

QString CreateCourse::color() const
{
    return m_selectedColor.name();
}

