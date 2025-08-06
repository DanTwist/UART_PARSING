
#include "parsers.h"

class parsers_manager
{
private:
    parser_GPRMC RMC;
    parser_GPVTG VTG;
    parser_GPGGA GGA;
    parser_GPGSA GSA;
    parser_GPGSV GSV;
    parser_GPGLL GLL;
    parser_GPTXT TXT;
public:
    bool validate(char *sentence, size_t length);
    sentence_type nmea_get_type(const char *sentence);
    uint8_t calculate_checksum(const char *sentence, size_t length);
    char* crop_sentence(char* sentence);
    nmea_base* Process(char* sentence);
};


