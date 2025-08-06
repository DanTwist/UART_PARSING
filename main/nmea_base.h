#pragma once
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define NMEA_MAX_LENGTH		82

typedef enum
{
 	NMEA_UNKNOWN,
	NMEA_GPGGA,
	NMEA_GPGLL,
	NMEA_GPGSA,
	NMEA_GPGSV,
	NMEA_GPRMC,
	NMEA_GPTXT,
	NMEA_GPVTG
} sentence_type;

typedef struct {
	double minutes;
	int degrees;
	char cardinal;
} nmea_position;

// this class is needed for using polymorph pointers for receiving objects of unknown type by user
class nmea_base
{
public:
    virtual ~nmea_base() = default;
    virtual char* GetType() const = 0;
    virtual void Show() const = 0; 
	// pointer is needed because we cant create object of virtual class
	// copy of data is needed because actual data in parser is permanently changing 
	virtual nmea_base* copy() = 0;
};