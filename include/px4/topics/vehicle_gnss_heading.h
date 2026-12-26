// Generated from msg/VehicleGnssHeading.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vehicle_gnss_heading_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< time since system start (microseconds) - actual measurement time
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float heading; ///< body-frame heading rel to NED from dual antenna array (rad, [-PI, PI])
	float heading_accuracy; ///< 1-sigma heading accuracy (rad)
	float heading_offset; ///< yaw of the configured antenna baseline in the body frame; heading + heading_offset is the measured baseline heading (rad, [-PI, PI])
	float baseline_length; ///< antenna baseline length reported by the receiver, NaN if it doesn't report one (m)
	uint8_t jamming_state; ///< jamming_state of the receiver providing the heading, values as in SensorGnss (0: Unknown, 1: OK, 2: Mitigated, 3: Detected)
	uint8_t spoofing_state; ///< spoofing_state of the receiver providing the heading, values as in SensorGnss (0: Unknown, 1: OK, 2: Mitigated, 3: Detected)
	bool usable; ///< heading may be used: its receiver reports no spoofing or jamming that the enabled checks reject
	uint8_t _padding0[1];
};

PX4_MESSAGES_END

#define PX4_FIELDS_vehicle_gnss_heading "vehicle_gnss_heading:uint64_t timestamp;uint64_t timestamp_sample;uint32_t device_id;float heading;float heading_accuracy;float heading_offset;float baseline_length;uint8_t jamming_state;uint8_t spoofing_state;bool usable;uint8_t[1] _padding0;"

PX4_TOPIC(vehicle_gnss_heading, vehicle_gnss_heading_s, 40, 1621748099u, PX4_FIELDS_vehicle_gnss_heading)
