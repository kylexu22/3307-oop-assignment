#ifndef LECTURETIME_H
#define LECTURETIME_H

#include <string>

/**
 * @brief Represents a lecture time slot for a course
 */
struct LectureTime {
    int dayOfWeek;      // 0 = Sunday, 1 = Monday, ..., 6 = Saturday
    int startHour;      // 0-23
    int startMinute;    // 0-59
    int endHour;        // 0-23
    int endMinute;      // 0-59
    
    LectureTime() 
        : dayOfWeek(1), startHour(9), startMinute(0), endHour(10), endMinute(0) {}
    
    LectureTime(int day, int sHour, int sMin, int eHour, int eMin)
        : dayOfWeek(day), startHour(sHour), startMinute(sMin), 
          endHour(eHour), endMinute(eMin) {}
    
    // Get day name
    std::string getDayName() const {
        switch (dayOfWeek) {
            case 0: return "Sunday";
            case 1: return "Monday";
            case 2: return "Tuesday";
            case 3: return "Wednesday";
            case 4: return "Thursday";
            case 5: return "Friday";
            case 6: return "Saturday";
            default: return "Unknown";
        }
    }
    
    // Get short day name
    std::string getShortDayName() const {
        switch (dayOfWeek) {
            case 0: return "Sun";
            case 1: return "Mon";
            case 2: return "Tue";
            case 3: return "Wed";
            case 4: return "Thu";
            case 5: return "Fri";
            case 6: return "Sat";
            default: return "???";
        }
    }
    
    // Format time as string (e.g., "9:00 AM - 10:30 AM")
    std::string getTimeString() const {
        auto formatTime = [](int hour, int minute) -> std::string {
            std::string period = (hour >= 12) ? "PM" : "AM";
            int displayHour = hour % 12;
            if (displayHour == 0) displayHour = 12;
            
            char buffer[16];
            snprintf(buffer, sizeof(buffer), "%d:%02d %s", displayHour, minute, period.c_str());
            return std::string(buffer);
        };
        
        return formatTime(startHour, startMinute) + " - " + formatTime(endHour, endMinute);
    }
    
    // Format full string (e.g., "Monday 9:00 AM - 10:30 AM")
    std::string toString() const {
        return getDayName() + " " + getTimeString();
    }
};

#endif // LECTURETIME_H

