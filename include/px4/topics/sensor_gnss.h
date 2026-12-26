// Generated from msg/SensorGnss.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_gnss_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Measurement time if the driver knows it, else 0 or equal to timestamp. vehicle_gnss carries the corrected value
	double latitude; ///< [deg] Latitude, allows centimeter level RTK precision
	double longitude; ///< [deg] Longitude, allows centimeter level RTK precision
	double altitude_msl; ///< [m] Altitude above MSL, from the receiver's own geoid model
	double altitude_ellipsoid; ///< [m] Altitude above the WGS84 ellipsoid
	uint64_t time_utc_usec; ///< [us] UTC time from the receiver, 0 until known
	uint32_t device_id; ///< [-] Unique device ID for the sensor that does not change between power cycles
	float speed_accuracy; ///< [m/s] Speed accuracy estimate
	float course_accuracy; ///< [rad] Course accuracy estimate
	float eph; ///< [m] Horizontal position accuracy
	float epv; ///< [m] Vertical position accuracy
	float hdop; ///< [-] Horizontal dilution of precision
	float vdop; ///< [-] Vertical dilution of precision
	int32_t noise; ///< [-] Noise level per millisecond
	int32_t jamming_indicator; ///< [-] Jamming indicator
	float ground_speed; ///< [m/s] Ground speed
	float vel_north; ///< [m/s] North velocity
	float vel_east; ///< [m/s] East velocity
	float vel_down; ///< [m/s] Down velocity
	float course; ///< [rad] [@range -PI, PI] Course over ground, not heading
	int32_t timestamp_time_relative; ///< [us] timestamp + timestamp_time_relative = time of the UTC timestamp since system start
	uint32_t system_error; ///< [@enum SYSTEM_ERROR] Bitmask of receiver errors
	float rtcm_injection_rate; ///< [Hz] Correction injection rate
	uint16_t automatic_gain_control; ///< [-] Automatic gain control monitor
	uint8_t fix_type; ///< [@enum FIX_TYPE] Value 0 is also valid to represent no fix
	uint8_t jamming_state; ///< [@enum JAMMING_STATE]
	uint8_t spoofing_state; ///< [@enum SPOOFING_STATE]
	uint8_t authentication_state; ///< [@enum AUTHENTICATION_STATE] Combined signal authentication state (e.g. Galileo OSNMA)
	bool vel_ned_valid; ///< NED velocity is valid
	uint8_t satellites_used; ///< [-] Satellites used in the solution
	uint8_t selected_rtcm_instance; ///< [-] uORB instance used for corrections
	uint8_t corrections_protocol; ///< [@enum CORRECTIONS_PROTOCOL] Protocol of the last correction message the receiver parsed
	bool corrections_crc_failed; ///< Last correction message failed its CRC or content check
	uint8_t corrections_msg_used; ///< [@enum CORRECTIONS_MSG_USED] Whether the receiver used the last correction message
#ifdef __cplusplus

	static constexpr uint8_t FIX_TYPE_NONE = 1;
	static constexpr uint8_t FIX_TYPE_2D = 2;
	static constexpr uint8_t FIX_TYPE_3D = 3;
	static constexpr uint8_t FIX_TYPE_RTCM_CODE_DIFFERENTIAL = 4;
	static constexpr uint8_t FIX_TYPE_RTK_FLOAT = 5;
	static constexpr uint8_t FIX_TYPE_RTK_FIXED = 6;
	static constexpr uint8_t FIX_TYPE_EXTRAPOLATED = 8;
	static constexpr uint8_t JAMMING_STATE_UNKNOWN = 0;
	static constexpr uint8_t JAMMING_STATE_OK = 1;
	static constexpr uint8_t JAMMING_STATE_MITIGATED = 2;
	static constexpr uint8_t JAMMING_STATE_DETECTED = 3;
	static constexpr uint8_t SPOOFING_STATE_UNKNOWN = 0;
	static constexpr uint8_t SPOOFING_STATE_OK = 1;
	static constexpr uint8_t SPOOFING_STATE_MITIGATED = 2;
	static constexpr uint8_t SPOOFING_STATE_DETECTED = 3;
	static constexpr uint8_t AUTHENTICATION_STATE_UNKNOWN = 0;
	static constexpr uint8_t AUTHENTICATION_STATE_INITIALIZING = 1;
	static constexpr uint8_t AUTHENTICATION_STATE_ERROR = 2;
	static constexpr uint8_t AUTHENTICATION_STATE_OK = 3;
	static constexpr uint8_t AUTHENTICATION_STATE_DISABLED = 4;
	static constexpr uint32_t SYSTEM_ERROR_OK = 0;
	static constexpr uint32_t SYSTEM_ERROR_INCOMING_CORRECTIONS = 1;
	static constexpr uint32_t SYSTEM_ERROR_CONFIGURATION = 2;
	static constexpr uint32_t SYSTEM_ERROR_SOFTWARE = 4;
	static constexpr uint32_t SYSTEM_ERROR_ANTENNA = 8;
	static constexpr uint32_t SYSTEM_ERROR_EVENT_CONGESTION = 16;
	static constexpr uint32_t SYSTEM_ERROR_CPU_OVERLOAD = 32;
	static constexpr uint32_t SYSTEM_ERROR_OUTPUT_CONGESTION = 64;
	static constexpr uint8_t CORRECTIONS_PROTOCOL_UNKNOWN = 0;
	static constexpr uint8_t CORRECTIONS_PROTOCOL_RTCM3 = 1;
	static constexpr uint8_t CORRECTIONS_PROTOCOL_SPARTN = 2;
	static constexpr uint8_t CORRECTIONS_PROTOCOL_HAS = 3; ///< Galileo High Accuracy Service, received on E6
	static constexpr uint8_t CORRECTIONS_PROTOCOL_PMP = 4; ///< SPARTN over L-band (u-blox NEO-D9S)
	static constexpr uint8_t CORRECTIONS_PROTOCOL_QZSS_L6 = 5; ///< QZSS CLAS
	static constexpr uint8_t CORRECTIONS_MSG_USED_UNKNOWN = 0;
	static constexpr uint8_t CORRECTIONS_MSG_USED_NOT_USED = 1;
	static constexpr uint8_t CORRECTIONS_MSG_USED_USED = 2;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SENSOR_GNSS_FIX_TYPE_NONE 1
#define SENSOR_GNSS_FIX_TYPE_2D 2
#define SENSOR_GNSS_FIX_TYPE_3D 3
#define SENSOR_GNSS_FIX_TYPE_RTCM_CODE_DIFFERENTIAL 4
#define SENSOR_GNSS_FIX_TYPE_RTK_FLOAT 5
#define SENSOR_GNSS_FIX_TYPE_RTK_FIXED 6
#define SENSOR_GNSS_FIX_TYPE_EXTRAPOLATED 8
#define SENSOR_GNSS_JAMMING_STATE_UNKNOWN 0
#define SENSOR_GNSS_JAMMING_STATE_OK 1
#define SENSOR_GNSS_JAMMING_STATE_MITIGATED 2
#define SENSOR_GNSS_JAMMING_STATE_DETECTED 3
#define SENSOR_GNSS_SPOOFING_STATE_UNKNOWN 0
#define SENSOR_GNSS_SPOOFING_STATE_OK 1
#define SENSOR_GNSS_SPOOFING_STATE_MITIGATED 2
#define SENSOR_GNSS_SPOOFING_STATE_DETECTED 3
#define SENSOR_GNSS_AUTHENTICATION_STATE_UNKNOWN 0
#define SENSOR_GNSS_AUTHENTICATION_STATE_INITIALIZING 1
#define SENSOR_GNSS_AUTHENTICATION_STATE_ERROR 2
#define SENSOR_GNSS_AUTHENTICATION_STATE_OK 3
#define SENSOR_GNSS_AUTHENTICATION_STATE_DISABLED 4
#define SENSOR_GNSS_SYSTEM_ERROR_OK 0
#define SENSOR_GNSS_SYSTEM_ERROR_INCOMING_CORRECTIONS 1
#define SENSOR_GNSS_SYSTEM_ERROR_CONFIGURATION 2
#define SENSOR_GNSS_SYSTEM_ERROR_SOFTWARE 4
#define SENSOR_GNSS_SYSTEM_ERROR_ANTENNA 8
#define SENSOR_GNSS_SYSTEM_ERROR_EVENT_CONGESTION 16
#define SENSOR_GNSS_SYSTEM_ERROR_CPU_OVERLOAD 32
#define SENSOR_GNSS_SYSTEM_ERROR_OUTPUT_CONGESTION 64
#define SENSOR_GNSS_CORRECTIONS_PROTOCOL_UNKNOWN 0
#define SENSOR_GNSS_CORRECTIONS_PROTOCOL_RTCM3 1
#define SENSOR_GNSS_CORRECTIONS_PROTOCOL_SPARTN 2
#define SENSOR_GNSS_CORRECTIONS_PROTOCOL_HAS 3
#define SENSOR_GNSS_CORRECTIONS_PROTOCOL_PMP 4
#define SENSOR_GNSS_CORRECTIONS_PROTOCOL_QZSS_L6 5
#define SENSOR_GNSS_CORRECTIONS_MSG_USED_UNKNOWN 0
#define SENSOR_GNSS_CORRECTIONS_MSG_USED_NOT_USED 1
#define SENSOR_GNSS_CORRECTIONS_MSG_USED_USED 2
#endif

#define PX4_FIELDS_sensor_gnss "sensor_gnss:uint64_t timestamp;uint64_t timestamp_sample;double latitude;double longitude;double altitude_msl;double altitude_ellipsoid;uint64_t time_utc_usec;uint32_t device_id;float speed_accuracy;float course_accuracy;float eph;float epv;float hdop;float vdop;int32_t noise;int32_t jamming_indicator;float ground_speed;float vel_north;float vel_east;float vel_down;float course;int32_t timestamp_time_relative;uint32_t system_error;float rtcm_injection_rate;uint16_t automatic_gain_control;uint8_t fix_type;uint8_t jamming_state;uint8_t spoofing_state;uint8_t authentication_state;bool vel_ned_valid;uint8_t satellites_used;uint8_t selected_rtcm_instance;uint8_t corrections_protocol;bool corrections_crc_failed;uint8_t corrections_msg_used;"

PX4_TOPIC(sensor_gnss, sensor_gnss_s, 136, 3177580033u, PX4_FIELDS_sensor_gnss)
