#pragma once
#include <time.h>
#include <stdio.h>
#include "nmea_base.h"

class parser_base
{
public:
    virtual ~parser_base() = default;
    virtual sentence_type GetType() const = 0;
    virtual void Parse(char*) = 0;
    int parse_time(const char *time_str, struct tm *tm);
    int parse_date(const char *date_str, struct tm *date);
    int parse_position(const char *position_str, nmea_position *position);
};



