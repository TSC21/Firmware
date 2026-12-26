// Generated from msg/TransponderReport.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct transponder_report_s {
	uint64_t timestamp; ///< [us] Time since system start
	double lat; ///< [deg] Latitude, validity flag: PX4_ADSB_FLAGS_VALID_COORDS
	double lon; ///< [deg] Longitude, validity flag: PX4_ADSB_FLAGS_VALID_COORDS
	uint32_t icao_address; ///< [-] ICAO address
	float altitude; ///< [m] Altitude (ASL), validity flag: PX4_ADSB_FLAGS_VALID_ALTITUDE
	float heading; ///< [rad] Course over ground, 0 to 2pi, 0 is north, validity flag: PX4_ADSB_FLAGS_VALID_HEADING
	float hor_velocity; ///< [m/s] Horizontal velocity, validity flag: PX4_ADSB_FLAGS_VALID_VELOCITY
	float ver_velocity; ///< [m/s] Vertical velocity, positive is up, validity flag: PX4_ADSB_FLAGS_VALID_VELOCITY
	uint16_t flags; ///< [@enum PX4_ADSB_FLAGS] Flags matching MAVLink's ADSB_FLAGS bitmask
	uint16_t squawk; ///< [-] Squawk code, validity flag: PX4_ADSB_FLAGS_VALID_SQUAWK
	uint8_t altitude_type; ///< Type from ADSB_ALTITUDE_TYPE enum
	char callsign[9]; ///< The callsign, 8+null, validity flag: PX4_ADSB_FLAGS_VALID_CALLSIGN
	uint8_t emitter_type; ///< [@enum ADSB_EMITTER_TYPE] Type matching MAVLink's ADSB_EMITTER_TYPE enum
	uint8_t tslc; ///< [s] Time since last communication
	uint8_t uas_id[18]; ///< [-] Unique UAS ID, not part of ADSB_VEHICLE MAVLink message
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint16_t ADSB_EMITTER_TYPE_NO_INFO = 0;
	static constexpr uint16_t ADSB_EMITTER_TYPE_LIGHT = 1;
	static constexpr uint16_t ADSB_EMITTER_TYPE_SMALL = 2;
	static constexpr uint16_t ADSB_EMITTER_TYPE_LARGE = 3;
	static constexpr uint16_t ADSB_EMITTER_TYPE_HIGH_VORTEX_LARGE = 4;
	static constexpr uint16_t ADSB_EMITTER_TYPE_HEAVY = 5;
	static constexpr uint16_t ADSB_EMITTER_TYPE_HIGHLY_MANUV = 6;
	static constexpr uint16_t ADSB_EMITTER_TYPE_ROTOCRAFT = 7;
	static constexpr uint16_t ADSB_EMITTER_TYPE_UNASSIGNED = 8;
	static constexpr uint16_t ADSB_EMITTER_TYPE_GLIDER = 9;
	static constexpr uint16_t ADSB_EMITTER_TYPE_LIGHTER_AIR = 10;
	static constexpr uint16_t ADSB_EMITTER_TYPE_PARACHUTE = 11;
	static constexpr uint16_t ADSB_EMITTER_TYPE_ULTRA_LIGHT = 12;
	static constexpr uint16_t ADSB_EMITTER_TYPE_UNASSIGNED2 = 13;
	static constexpr uint16_t ADSB_EMITTER_TYPE_UAV = 14;
	static constexpr uint16_t ADSB_EMITTER_TYPE_SPACE = 15;
	static constexpr uint16_t ADSB_EMITTER_TYPE_UNASSGINED3 = 16;
	static constexpr uint16_t ADSB_EMITTER_TYPE_EMERGENCY_SURFACE = 17;
	static constexpr uint16_t ADSB_EMITTER_TYPE_SERVICE_SURFACE = 18;
	static constexpr uint16_t ADSB_EMITTER_TYPE_POINT_OBSTACLE = 19;
	static constexpr uint16_t ADSB_EMITTER_TYPE_ENUM_END = 20;
	static constexpr uint16_t PX4_ADSB_FLAGS_VALID_COORDS = 1;
	static constexpr uint16_t PX4_ADSB_FLAGS_VALID_ALTITUDE = 2;
	static constexpr uint16_t PX4_ADSB_FLAGS_VALID_HEADING = 4;
	static constexpr uint16_t PX4_ADSB_FLAGS_VALID_VELOCITY = 8;
	static constexpr uint16_t PX4_ADSB_FLAGS_VALID_CALLSIGN = 16;
	static constexpr uint16_t PX4_ADSB_FLAGS_VALID_SQUAWK = 32;
	static constexpr uint16_t PX4_ADSB_FLAGS_SIMULATED = 64;
	static constexpr uint16_t PX4_ADSB_FLAGS_VERTICAL_VELOCITY_VALID = 128;
	static constexpr uint16_t PX4_ADSB_FLAGS_BARO_VALID = 256;
	static constexpr uint16_t PX4_ADSB_FLAGS_SOURCE_UAT = 32768;
	static constexpr uint8_t ORB_QUEUE_LENGTH = 16;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_NO_INFO 0
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_LIGHT 1
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_SMALL 2
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_LARGE 3
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_HIGH_VORTEX_LARGE 4
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_HEAVY 5
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_HIGHLY_MANUV 6
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_ROTOCRAFT 7
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_UNASSIGNED 8
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_GLIDER 9
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_LIGHTER_AIR 10
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_PARACHUTE 11
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_ULTRA_LIGHT 12
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_UNASSIGNED2 13
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_UAV 14
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_SPACE 15
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_UNASSGINED3 16
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_EMERGENCY_SURFACE 17
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_SERVICE_SURFACE 18
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_POINT_OBSTACLE 19
#define TRANSPONDER_REPORT_ADSB_EMITTER_TYPE_ENUM_END 20
#define TRANSPONDER_REPORT_PX4_ADSB_FLAGS_VALID_COORDS 1
#define TRANSPONDER_REPORT_PX4_ADSB_FLAGS_VALID_ALTITUDE 2
#define TRANSPONDER_REPORT_PX4_ADSB_FLAGS_VALID_HEADING 4
#define TRANSPONDER_REPORT_PX4_ADSB_FLAGS_VALID_VELOCITY 8
#define TRANSPONDER_REPORT_PX4_ADSB_FLAGS_VALID_CALLSIGN 16
#define TRANSPONDER_REPORT_PX4_ADSB_FLAGS_VALID_SQUAWK 32
#define TRANSPONDER_REPORT_PX4_ADSB_FLAGS_SIMULATED 64
#define TRANSPONDER_REPORT_PX4_ADSB_FLAGS_VERTICAL_VELOCITY_VALID 128
#define TRANSPONDER_REPORT_PX4_ADSB_FLAGS_BARO_VALID 256
#define TRANSPONDER_REPORT_PX4_ADSB_FLAGS_SOURCE_UAT 32768
#define TRANSPONDER_REPORT_ORB_QUEUE_LENGTH 16
#endif

#define PX4_FIELDS_transponder_report "transponder_report:uint64_t timestamp;double lat;double lon;uint32_t icao_address;float altitude;float heading;float hor_velocity;float ver_velocity;uint16_t flags;uint16_t squawk;uint8_t altitude_type;char[9] callsign;uint8_t emitter_type;uint8_t tslc;uint8_t[18] uas_id;uint8_t[2] _padding0;"

PX4_TOPIC(transponder_report, transponder_report_s, 80, 1768235590u, PX4_FIELDS_transponder_report)
