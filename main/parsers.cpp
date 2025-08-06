#include "parsers.h"
#include <stdio.h>
#include <string.h>
#include "strtoke.c"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void parser_GPRMC::nmea_GPRMC::Show() const 
{
    printf("GPRMC Data:\n");
    printf("Date: %02d-%02d-%04d\n", date_time.tm_mday, date_time.tm_mon, date_time.tm_year);
    printf("Time: %02d:%02d:%02d\n", date_time.tm_hour, date_time.tm_min, date_time.tm_sec);
    printf("Latitude: %f %c\n", latitude.minutes + latitude.degrees, latitude.cardinal);
    printf("Longitude: %f %c\n", longitude.minutes + longitude.degrees, longitude.cardinal);
    printf("Ground Speed (knots): %.2f\n", gndspd_knots);
    printf("Track Degree: %.2f\n", track_deg);
    printf("Magnetic Variation: %.2f %c\n\n", magvar_deg, magvar_cardinal);
}

void parser_GPRMC::Parse(char* data_str) {
    char *token = strtoke(data_str, ",");
    int field_index = 0;

    while (token != NULL) {
        switch (field_index) {
            case 0: // Time
                parse_time(token, &data.date_time);
                break;
            case 1: //Status (skip)
                break;
            case 2: // Latitude
                parse_position(token, &data.latitude);
                break;
            case 3: // Latitude Cardinal
                data.latitude.cardinal = token[0]; // cardinal direction
                break;
            case 4: // Longitude
                parse_position(token, &data.longitude);
                break;
            case 5: // Longitude Cardinal
                data.longitude.cardinal = token[0]; // cardinal direction
                break;
            case 6: // Ground Speed in knots
                data.gndspd_knots = atof(token);
                break;
            case 7: // Track Degree
                data.track_deg = atof(token);
                break;
            case 8: // Date
                parse_date(token, &data.date_time);
                break;
            case 9: // Magnetic Variation
                data.magvar_deg = atof(token);
                break;
            case 10: // Magnetic Variation Cardinal
                data.magvar_cardinal = token[0]; // Last character is the cardinal direction
                break;
        }
        token = strtoke(NULL, ",");
        field_index++;
    }}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void parser_GPVTG::nmea_GPVTG::Show() const
{
    printf("GPRMC Data:\n");
    printf("True course: %.2f\n", course_ovr_gnd);
    printf("Speed: %.2f (knots) / %.2f (km/h)\n\n", speed_ovr_gnd_kn, speed_ovr_gnd_kmh);
}

void parser_GPVTG::Parse(char* data_str)
{
    char* token = strtoke(data_str, ",");
    int field_index = 0;

    while(token != NULL){
        //printf("\n");
        //printf(token);
        switch(field_index){
            case 0:
            data.course_ovr_gnd = atof(token);
            break;
            case 4:
            data.speed_ovr_gnd_kn = atof(token);
            break;
            case 6:
            data.speed_ovr_gnd_kmh = atof(token);
            break;
            default:
            break;
        }
        token = strtoke(NULL, ",");
        field_index++;
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void parser_GPGGA::nmea_GPGGA::Show() const
{
    printf("GPGGA Data:\n");
    printf("Time: %02d:%02d:%02d\n", time.tm_hour, time.tm_min, time.tm_sec);
    printf("Latitude: %d°%.4f' %c\n", latitude.degrees, latitude.minutes, latitude.cardinal);
    printf("Longitude: %d°%.4f' %c\n", longitude.degrees, longitude.minutes, longitude.cardinal);
    printf("Fix status: %d\n", fix_status);
    printf("Satellites: %d\n", num_satellites);
    printf("HDOP: %.2f\n", hdop);
    printf("Altitude: %.2f m\n", altitude);
    printf("Geoidal separation: %.2f m\n\n", sea_level_correction);
}


void parser_GPGGA::Parse(char* data_str)
{
    char* token = strtoke(data_str, ",");
    int field_index = 0;
    while (token != NULL){
        switch (field_index)
        {
        case 0:
            parse_time(token, &data.time);
            break;
        case 1:
            parse_position(token, &data.latitude);
            break;
        case 2:
            data.latitude.cardinal = token[0];
            break;
        case 3:
            parse_position(token, &data.longitude);
            break;
        case 4:
            data.longitude.cardinal = token[0];
            break;
        case 5:
            data.fix_status = atoi(token);
            break;
        case 6:
            data.num_satellites = atoi(token);
            break;
        case 7:
            data.hdop = atof(token);
            break;
        case 8:
            data.altitude = atof(token);
            break;
        case 10:
            data.sea_level_correction = atof(token);  
            break;      
        default:
            break;
        }
        token = strtoke(NULL, ",");
        field_index++;
    } 
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void parser_GPGSA::nmea_GPGSA::Show() const
{
    printf("GPGSA Data:\n");
    printf("Mode: %c\n", mode);
    printf("Fix type: %d\n", fix_type);
    printf("Satellites: %d %d %d %d %d %d %d %d %d %d %d %d\n", 
           satID_00, satID_01, satID_02, satID_03, satID_04, satID_05,
           satID_06, satID_07, satID_08, satID_09, satID_10, satID_11);
    printf("PDOP: %.2f\n", pdop);
    printf("HDOP: %.2f\n", hdop);
    printf("VDOP: %.2f\n\n", vdop);
}

void parser_GPGSA::Parse(char *data_str)
{
    char* token = strtoke(data_str, ",");
    int field_index = 0;
    while (token != NULL){    
        switch (field_index)
        {
        case 0:
            data.mode = token[0];
            break;
        case 1:
            data.fix_type = atoi(token);
            break;
        case 2:
            data.satID_00 = atoi(token);
            break;
        case 3:
            data.satID_01 = atoi(token);
            break;
        case 4:
            data.satID_02 = atoi(token);
            break;
        case 5:
            data.satID_03 = atoi(token);
            break;
        case 6:
            data.satID_04 = atoi(token);
            break;
        case 7:
            data.satID_05 = atoi(token);
            break;
        case 8:
            data.satID_06 = atoi(token);
            break;
        case 9:
            data.satID_07 = atoi(token);
            break;
        case 10:
            data.satID_08 = atoi(token);
            break;
        case 11:
            data.satID_09 = atoi(token);
            break;
        case 12:
            data.satID_10 = atoi(token);
            break;
        case 13:
            data.satID_11 = atoi(token);
            break;
        case 14:
            data.pdop = atof(token);
            break;
        case 15:
            data.hdop = atof(token);
            break;
        case 16:
            data.vdop = atof(token);
            break;
        default:
            break;
        }
        token = strtoke(NULL, ",");
        field_index++;
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void parser_GPGSV::nmea_GPGSV::Show() const
{
    printf("GPGSV Data:\n");
    printf("Message: %d/%d\n", sequence_num, msg_num);
    printf("Total satellites: %d\n", total_satellites);
    printf("Sat 1 - SatID: %d, Elev: %d°, Azim: %d°, SNR: %d dB\n", sat[0].satID, sat[0].elevation, sat[0].azimuth, sat[0].snr);
    printf("Sat 2 - SatID: %d, Elev: %d°, Azim: %d°, SNR: %d dB\n", sat[1].satID, sat[1].elevation, sat[1].azimuth, sat[1].snr);
    printf("Sat 3 - SatID: %d, Elev: %d°, Azim: %d°, SNR: %d dB\n", sat[2].satID, sat[2].elevation, sat[2].azimuth, sat[2].snr);
    printf("Sat 4 - SatID: %d, Elev: %d°, Azim: %d°, SNR: %d dB\n\n", sat[3].satID, sat[3].elevation, sat[3].azimuth, sat[3].snr);
}


void parser_GPGSV::Parse(char *data_str)
{
    char* token = strtoke(data_str, ",");
    int field_index = 0;
    int sat_index = 0;
    while (token != NULL){    
        switch (field_index){
            case 0:
                data.msg_num = atoi(token);
                break;
            case 1:
                data.sequence_num = atoi(token);
                break;
            case 2:
                data.total_satellites = atoi(token);
                break;
            case 3:
            case 7:
            case 11:
            case 15:
                if (sat_index < 4) {
                    data.sat[sat_index].satID = atoi(token);
                }
                break;
            case 4:
            case 8:
            case 12:
            case 16:
                if (sat_index < 4) {
                    data.sat[sat_index].elevation = atoi(token);
                }
                break;
            case 5:
            case 9:
            case 13:
            case 17:
                if (sat_index < 4) {
                    data.sat[sat_index].azimuth = atoi(token);
                }
                break;
            case 6:
            case 10:
            case 14:
            case 18:
                if (sat_index < 4) {
                    data.sat[sat_index].snr = atoi(token);
                    sat_index++;
                }
                break;
            default:
            break;
        }
        token = strtoke(NULL, ",");
        field_index++;
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void parser_GPGLL::nmea_GPGLL::Show() const
{
    printf("GPGLL Data:\n");
    printf("Latitude: %d°%.4f' %c\n", latitude.degrees, latitude.minutes, latitude.cardinal);
    printf("Longitude: %d°%.4f' %c\n", longitude.degrees, longitude.minutes, longitude.cardinal);
    printf("Time: %02d:%02d:%02d\n\n", time.tm_hour, time.tm_min, time.tm_sec);
}

void parser_GPGLL::Parse(char *data_str)
{
    char* token = strtoke(data_str, ",");
    int field_index = 0;
    while (token != NULL){    
        switch (field_index)
        {
            case 0:
                parse_position(token, &data.longitude);
                break;
            case 1:
                data.longitude.cardinal = token[0];
                break;
            case 2:
                parse_position(token, &data.latitude);
                break;
            case 3:
                data.latitude.cardinal = token[0];
                break;
            case 4:
                parse_time(token, &data.time);
                break;
            default:
            break;
            }
        token = strtoke(NULL, ",");
        field_index++;    
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void parser_GPTXT::nmea_GPTXT::Show() const
{
    printf("GPTXT Data:\n");
    printf("Message: %d/%d\n", sequence_num, msg_num);
    printf("Severity: %d\n", msg_severity);
    printf("Text: %s\n\n", text);
}

void parser_GPTXT::Parse(char *data_str)
{
    char* token = strtoke(data_str, ",");
    int field_index = 0;
    while (token != NULL){    
        switch (field_index)
        {
            case 0:
                data.msg_num = atoi(token);
                break;
            case 1:
                data.sequence_num = atoi(token);
                break;
            case 2:
                data.msg_severity = atoi(token);
                break;
            case 3:
                strcpy(data.text, token);
                break;
            default:
            break;            
            }
        token = strtoke(NULL, ",");
        field_index++;    
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////