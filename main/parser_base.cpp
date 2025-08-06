#include "parser_base.h"

int parser_base::parse_time(const char *time_str, struct tm *tm)
{
    if (strlen(time_str) < 6) {
        return -1;
    }
    int hour, minute, second;
    sscanf(time_str, "%2d%2d%2d", &hour, &minute, &second);
    if(hour < 0 || hour > 23 || minute < 0 || minute > 59 || second < 0 || second > 59) {
        return -1;
    }
    tm->tm_hour = hour;
    tm->tm_min = minute;
    tm->tm_sec = second;
    return 0;
}

int parser_base::parse_date(const char *date_str, struct tm *date)
{
    if (strlen(date_str) < 6) {
        return -1;
    }
    int day, month, year;
    sscanf(date_str, "%2d%2d%2d", &day, &month, &year);
    if(day < 1 || day > 31 || month < 1 || month > 12 || year < 0 || year > 99) {
        return -1;
    }
    date->tm_mday = day;
    date->tm_mon = month - 1; 
    date->tm_year = year + 100; 
    return 0;
}

int parser_base::parse_position(const char *position_str, nmea_position *position)
{
    if (strlen(position_str) < 9) {
        return -1;
    }

    double minutes;
    int degrees;

    char *ptr = strchr(position_str, '.');
    ptr -= 2;
    minutes = atof(ptr);
    *ptr = '\0';
    degrees = atoi(position_str);

    if(degrees < 0 || degrees > 180 || minutes < 0.0 || minutes >= 60.0) {
        return -1;
    }

    position->degrees = degrees;
    position->minutes = minutes;

    return 0;
}
