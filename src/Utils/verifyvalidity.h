#include <ctime>
#include <iostream>
using namespace std;

bool isLeapYear(int year){
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool isValidDate(int day, int month, int year){
    if (year  < 1900 || month < 1 || month > 12 || day < 1){
        return false;
    } 
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if(month == 2 && isLeapYear(year)){
        daysInMonth[1]=29;
        return day <= daysInMonth[month - 1];
    }
    
    }
    bool isValidFutureDate(int day, int month, int year, int hour,int minute){
        if (!isValidDate(day, month, year)){
            return false;
        }
        
        if(hour < 0 || hour > 23 || minute < 0 || minute > 59){
            return false;
        

        }
        tm target={};
        target.tm_year = year - 1900;
        target.tm_mon = month - 1;
        target.tm_mday = day;
        target.tm_hour = hour;
        target.tm_min = minute;
        target.tm_sec = 0;

time_t targetTime = mktime(&target);
if (targetTime == -1){
    return false;
}
return difftime(targetTime, now)>= 0;
    }


