#pragma once
#include "parser_base.h"

class parser_GPRMC : public parser_base
{
public:
    class nmea_GPRMC : public nmea_base {
    public:
        struct tm date_time;
        nmea_position longitude;
        nmea_position latitude;
        double gndspd_knots;
        double track_deg;
        double magvar_deg;
        char magvar_cardinal;
        char* GetType() const override { return "NMEA_GPRMC"; }
        void Show() const override;

        nmea_base* copy() override {
            nmea_GPRMC* copy = new nmea_GPRMC();
            copy->date_time = date_time;
            copy->longitude = longitude;
            copy->latitude = latitude;
            copy->gndspd_knots = gndspd_knots;
            copy->track_deg = track_deg;
            copy->magvar_cardinal=magvar_cardinal;

            return copy;
        }
    };
    nmea_GPRMC data;
    void Parse(char* data_str) override;
    sentence_type GetType() const override { return NMEA_GPRMC; }
};



class parser_GPVTG : public parser_base
{
public:
    class nmea_GPVTG : public nmea_base {
    public:
        double course_ovr_gnd; 
        double  speed_ovr_gnd_kn;
        double speed_ovr_gnd_kmh; 
        char* GetType() const override { return "NMEA_GPVTG"; }
        void Show() const override;

        nmea_base* copy() override {
            nmea_GPVTG* copy = new nmea_GPVTG();
            copy->course_ovr_gnd = course_ovr_gnd;
            copy->speed_ovr_gnd_kn = speed_ovr_gnd_kn;
            copy->speed_ovr_gnd_kmh = speed_ovr_gnd_kmh;

            return copy;
        }
    };
    nmea_GPVTG data;
    void Parse(char* data_str) override;
    sentence_type GetType() const override { return NMEA_GPVTG; }
};

class parser_GPGGA : public parser_base
{
public:
    class nmea_GPGGA : public nmea_base {
    public:
        struct tm time;
        nmea_position longitude;
        nmea_position latitude;
        int fix_status;
        int num_satellites;
        double hdop;
        double altitude;
        double sea_level_correction;
        char* GetType() const override { return "NMEA_GPGGA"; }
        void Show() const override;

        nmea_base* copy()
        {
            nmea_GPGGA* copy = new nmea_GPGGA(); 
            copy->time = time;
            copy->longitude = longitude;
            copy->latitude = latitude;
            copy->fix_status = fix_status;
            copy->num_satellites = num_satellites;
            copy->hdop = hdop;
            copy->altitude = altitude;
            copy->sea_level_correction = sea_level_correction;
        
            return copy;
        }
    };
    nmea_GPGGA data;
    void Parse(char* data_str) override;
    sentence_type GetType() const override { return NMEA_GPGGA; }
};

class parser_GPGSA : public parser_base
{
public:
    class nmea_GPGSA : public nmea_base {
    public:
        char mode;
        int fix_type;
        int satID_00;
        int satID_01;
        int satID_02;
        int satID_03;
        int satID_04;
        int satID_05;
        int satID_06;
        int satID_07;
        int satID_08;
        int satID_09;
        int satID_10;
        int satID_11;
        double pdop;
        double hdop;
        double vdop;

        char* GetType() const override { return "NMEA_GPGSA"; }
        void Show() const override;
        nmea_base* copy()
        {
            nmea_GPGSA* copy = new nmea_GPGSA(); 
            copy->mode = mode;
            copy->fix_type = fix_type;
            copy->satID_00 = satID_00;
            copy->satID_01 = satID_01;
            copy->satID_02 = satID_02;
            copy->satID_03 = satID_03;
            copy->satID_04 = satID_04;
            copy->satID_05 = satID_05;
            copy->satID_06 = satID_06;
            copy->satID_07 = satID_07;
            copy->satID_08 = satID_08;
            copy->satID_09 = satID_09;
            copy->satID_10 = satID_10;
            copy->satID_11 = satID_11;
            copy->pdop = pdop;
            copy->hdop = hdop;
            copy->vdop = vdop;
        
            return copy;
        }
        
    };
    nmea_GPGSA data;
    void Parse(char* data_str) override;
    sentence_type GetType() const override { return NMEA_GPGSA; }
};

class parser_GPGSV : public parser_base
{
public:
    class nmea_GPGSV : public nmea_base {
    public:
        int msg_num;
        int sequence_num;
        int total_satellites;
        struct {
            int satID;
            int elevation;
            int azimuth;
            int snr;
        } sat[4];
        char* GetType() const override { return "NMEA_GPGSV"; }
        void Show() const override;
        nmea_base* copy()
        {
            nmea_GPGSV* copy = new nmea_GPGSV(); 
            copy->msg_num = msg_num;
            copy->sequence_num = sequence_num;
            copy->total_satellites = total_satellites;
            for(int i=0; i < 4; i++) { copy->sat[i] = sat[i]; }
            
            return copy;
        }

    };
    nmea_GPGSV data;
    void Parse(char* data_str) override;
    sentence_type GetType() const override { return NMEA_GPGSV; }
};

class parser_GPGLL : public parser_base
{
public:
    class nmea_GPGLL : public nmea_base {
    public:
        nmea_position longitude;
        nmea_position latitude;
        struct tm time;
        char* GetType() const override { return "NMEA_GPGLL"; }
        void Show() const override;
        nmea_base* copy()
        {
            nmea_GPGLL* copy = new nmea_GPGLL(); 
            copy->longitude = longitude;
            copy->latitude = latitude;
            copy->time = time;
            
            return copy;
        }
    };
    nmea_GPGLL data;
    void Parse(char* data_str) override;
    sentence_type GetType() const override { return NMEA_GPGLL; }
};

class parser_GPTXT : public parser_base
{
public:
    class nmea_GPTXT : public nmea_base {
    public:
        int msg_num;
        int sequence_num;
        int msg_severity;
        char text[64];
        char* GetType() const override { return "NMEA_GPTXT"; }
        void Show() const override;
        nmea_base* copy()
        {
            nmea_GPTXT* copy = new nmea_GPTXT(); 
            copy->msg_num = msg_num;
            copy->sequence_num = sequence_num;
            copy->msg_severity = msg_severity;
            for(int i=0; i < 64; i++) { copy->text[i] = text[i]; }
            return copy;
        }
    };
    nmea_GPTXT data;
    void Parse(char* data_str) override;
    sentence_type GetType() const override { return NMEA_GPTXT; }
 
};
