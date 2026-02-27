#ifndef CREATECOURSE_H
#define CREATECOURSE_H

#include <QDialog>
#include <QListWidget>
#include <QComboBox>
#include <QTimeEdit>
#include <QPushButton>
#include <QColor>
#include <vector>
#include "core/LectureTime.h"

// Forward declaration
class Course;

namespace Ui {
class CreateCourseDialog;
}

class CreateCourse : public QDialog
{
    Q_OBJECT

public:
    explicit CreateCourse(QWidget *parent = nullptr);
    explicit CreateCourse(Course* course, QWidget *parent = nullptr);
    ~CreateCourse();

    QString courseName() const;
    QString courseCode() const;
    QString lectureTime() const;  // Legacy - returns formatted string
    std::vector<LectureTime> getLectureTimeSlots() const;
    QString instructor() const;
    QString term() const;
    QString color() const;

private slots:
    void onAddLectureTime();
    void onRemoveLectureTime();
    void onColorButtonClicked();

private:
    void populateFromCourse(Course* course);
    void setupLectureTimeUI();
    void setupColorUI();
    void updateLectureTimesList();
    void updateColorButton();
    
    Ui::CreateCourseDialog *ui;
    
    // Lecture time widgets
    QListWidget* m_lectureTimesList;
    QComboBox* m_dayComboBox;
    QTimeEdit* m_startTimeEdit;
    QTimeEdit* m_endTimeEdit;
    QPushButton* m_addButton;
    QPushButton* m_removeButton;
    
    // Color picker
    QPushButton* m_colorButton;
    QColor m_selectedColor;
    
    std::vector<LectureTime> m_lectureTimeSlots;
};

#endif // CREATECOURSE_H

