#include "parsers_manager.h"

sentence_type parsers_manager::nmea_get_type(const char *sentence)
{
    if (NULL == sentence) {
		return NMEA_UNKNOWN;
	}
    char type[6];
    memcpy(type, sentence + 1, 5);
    type[5]='\0';
    if(strcmp(type, "GPGGA") == 0){
        return NMEA_GPGGA;
    }
    else if(strcmp(type, "GPGLL") == 0){
        return NMEA_GPGLL;
    }
    else if(strcmp(type, "GPGSA") == 0){
        return NMEA_GPGSA;
    }
    else if(strcmp(type, "GPGSV") == 0){
        return NMEA_GPGSV;
    }
    else if(strcmp(type, "GPRMC") == 0){
        return NMEA_GPRMC;
    }
    else if(strcmp(type, "GPTXT") == 0){
        return NMEA_GPTXT;
    }
    else if(strcmp(type, "GPVTG") == 0){
        return NMEA_GPVTG;
    }
    
    return NMEA_UNKNOWN;
}


uint8_t parsers_manager::calculate_checksum(const char *sentence, size_t length)
{
    uint8_t checksum = 0;
    for (size_t i = 1; i < length - 5; i++) {
        checksum ^= sentence[i];
    }
    return checksum;
}

bool parsers_manager::validate(char *sentence, size_t length)
{
    if(length < 9 || length > 82){
        return 0;
    }
    if ('$' != *sentence) {
		return 0;
	}
    if ('\n' != sentence[length - 1] || '\r' != sentence[length - 2]) {
		return 0;
	}

    char checksum_str[3];
    checksum_str[0] = sentence[length - 4];
    checksum_str[1] = sentence[length - 3];
    checksum_str[2] = '\0';
    uint8_t checksum = calculate_checksum(sentence, length);
    uint8_t expected_checksum = (uint8_t) strtol(checksum_str, NULL, 16);
    if (checksum != expected_checksum) {
        return 0;
    }
    return 1;
}

char* parsers_manager::crop_sentence(char* sentence)
{
    // crop part that is following after '*' and before first comma
    char *start = strchr(sentence, ',');
    if (!start) {
        return NULL;
    }
    start++;
    
    char *end = strchr(start, '*');
    if (!end) {
        return NULL;
    }
    *end = '\0';

    return start;
}

/*
int split_sentence(char *sentence, char **value_array, int lenght)
{
    char *start = strchr(sentence, ',');
    char *end = strchr(sentence, '*');
    
    if (!start || !end) return 0;
    
    start++;
    *end = '\0';
    
	int i = 0;
	value_array[i++] = start;
	while (i < lenght && NULL != (start = strchr(start, ','))) {
		*start = '\0';
		value_array[i++] = ++start;
	}

	return i;
}
*/

nmea_base* parsers_manager::Process(char* sentence)
{
    
    size_t length = strlen(sentence);
    sentence_type type;

    if(NULL == sentence) {
        return NULL;
    }

    if(!validate(sentence, length)){
        return NULL;  
    }

    type = nmea_get_type(sentence);
    if(type == NMEA_UNKNOWN) {
        return NULL;    
    }

    sentence = crop_sentence(sentence);
    if(NULL == sentence) {
        return NULL;   
    }

    switch (type) {
        case NMEA_GPRMC: {
            RMC.Parse(sentence);
            return RMC.data.copy();
        }
        case NMEA_GPVTG: {
            VTG.Parse(sentence);
            return VTG.data.copy();
        }
        case NMEA_GPGGA: {
            GGA.Parse(sentence);
            return GGA.data.copy();
        }
        case NMEA_GPGSA: {
            GSA.Parse(sentence);
            return GSA.data.copy();
        }
        case NMEA_GPGSV: {
            GSV.Parse(sentence);
            return GSV.data.copy();
        }
        case NMEA_GPGLL: {
            GLL.Parse(sentence);
            return GLL.data.copy();
        }
        case NMEA_GPTXT: {
            TXT.Parse(sentence);
            return TXT.data.copy();
        }
        default:
            return NULL; // Unsupported sentence type
    }
}
