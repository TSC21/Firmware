// Generated from msg/VehicleGnss.msg
#pragma once

#include <px4/topic.h>
#include <px4/topics/sensor_gnss.h>

PX4_MESSAGES_BEGIN

struct vehicle_gnss_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Measurement time, delay corrected. Use this rather than receiver.timestamp_sample, which holds the same value
	float antenna_offset[3]; ///< [m] [@frame FRD] Antenna position of the selected receiver
	uint16_t failed_strict_checks; ///< [@enum CHECK] Enabled checks this sample fails at the strict thresholds, evaluated on every sample
	uint16_t failed_relaxed_checks; ///< [@enum CHECK] Enabled checks this sample fails at the relaxed thresholds, evaluated on every sample
	uint8_t selected_instance; ///< [-] sensor_gnss instance of the selected receiver
	uint8_t selection_count; ///< [-] Increments when the selected receiver changes
	uint8_t selection_reason; ///< [@enum SELECTION] Why this receiver is selected
	bool usable; ///< Sample may be used: the checks that decide it have passed without a failure for long enough
	bool strict; ///< The strict checks decide usable: they haven't passed since the vehicle was disarmed on the ground, or they pass. Otherwise the relaxed checks decide
	uint8_t _padding0[3];
	struct sensor_gnss_s receiver; ///< The selected receiver's sensor_gnss sample with the corrected timestamp_sample
#ifdef __cplusplus

	static constexpr uint8_t SELECTION_PREFERRED = 0; ///< The preferred receiver
	static constexpr uint8_t SELECTION_ONLY = 1; ///< No other receiver has published
	static constexpr uint8_t SELECTION_RANKED = 2; ///< No receiver is preferred, and no other one ranks higher
	static constexpr uint8_t SELECTION_TIMEOUT = 3; ///< The previously selected or the preferred receiver stopped publishing
	static constexpr uint8_t SELECTION_UNHEALTHY = 4; ///< The previously selected or the preferred receiver failed its checks or delivered samples late, continuously or often
	static constexpr uint8_t SELECTION_STRICT = 5; ///< Passes the strict checks, which the previously selected receiver didn't
	static constexpr uint8_t SELECTION_RTK_FIXED = 6; ///< Passes the strict checks with an RTK fixed solution, and the previously selected receiver ranked lower
	static constexpr uint16_t CHECK_NSATS = 1; ///< Too few satellites
	static constexpr uint16_t CHECK_PDOP = 2; ///< Position dilution of precision too high
	static constexpr uint16_t CHECK_EPH = 4; ///< Horizontal position accuracy too low
	static constexpr uint16_t CHECK_EPV = 8; ///< Vertical position accuracy too low
	static constexpr uint16_t CHECK_SACC = 16; ///< Speed accuracy too low
	static constexpr uint16_t CHECK_HDRIFT = 32; ///< Horizontal position drift at rest too high
	static constexpr uint16_t CHECK_VDRIFT = 64; ///< Vertical position drift at rest too high
	static constexpr uint16_t CHECK_HSPEED = 128; ///< Horizontal speed at rest too high
	static constexpr uint16_t CHECK_VSPEED = 256; ///< Vertical speed at rest too high
	static constexpr uint16_t CHECK_SPOOFED = 512; ///< Receiver reports spoofing
	static constexpr uint16_t CHECK_FIX = 1024; ///< Fix type too low
	static constexpr uint16_t CHECK_JAMMED = 2048; ///< Receiver reports jamming
	static constexpr uint16_t CHECK_HKIN = 4096; ///< Horizontal position change inconsistent with velocity
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VEHICLE_GNSS_SELECTION_PREFERRED 0
#define VEHICLE_GNSS_SELECTION_ONLY 1
#define VEHICLE_GNSS_SELECTION_RANKED 2
#define VEHICLE_GNSS_SELECTION_TIMEOUT 3
#define VEHICLE_GNSS_SELECTION_UNHEALTHY 4
#define VEHICLE_GNSS_SELECTION_STRICT 5
#define VEHICLE_GNSS_SELECTION_RTK_FIXED 6
#define VEHICLE_GNSS_CHECK_NSATS 1
#define VEHICLE_GNSS_CHECK_PDOP 2
#define VEHICLE_GNSS_CHECK_EPH 4
#define VEHICLE_GNSS_CHECK_EPV 8
#define VEHICLE_GNSS_CHECK_SACC 16
#define VEHICLE_GNSS_CHECK_HDRIFT 32
#define VEHICLE_GNSS_CHECK_VDRIFT 64
#define VEHICLE_GNSS_CHECK_HSPEED 128
#define VEHICLE_GNSS_CHECK_VSPEED 256
#define VEHICLE_GNSS_CHECK_SPOOFED 512
#define VEHICLE_GNSS_CHECK_FIX 1024
#define VEHICLE_GNSS_CHECK_JAMMED 2048
#define VEHICLE_GNSS_CHECK_HKIN 4096
#endif

#define PX4_FIELDS_vehicle_gnss "vehicle_gnss:uint64_t timestamp;uint64_t timestamp_sample;float[3] antenna_offset;uint16_t failed_strict_checks;uint16_t failed_relaxed_checks;uint8_t selected_instance;uint8_t selection_count;uint8_t selection_reason;bool usable;bool strict;uint8_t[3] _padding0;sensor_gnss receiver;" "\n" PX4_FIELDS_sensor_gnss

PX4_TOPIC(vehicle_gnss, vehicle_gnss_s, 176, 2940214860u, PX4_FIELDS_vehicle_gnss)
