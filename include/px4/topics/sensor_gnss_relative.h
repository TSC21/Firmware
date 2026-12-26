// Generated from msg/SensorGnssRelative.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_gnss_relative_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< time since system start (microseconds)
	uint64_t time_utc_usec; ///< Timestamp (microseconds, UTC), this is the timestamp which comes from the gps module. It might be unavailable right after cold start, indicated by a value of 0
	uint32_t device_id; ///< unique device ID for the sensor that does not change between power cycles
	float position[3]; ///< GPS NED relative position vector (m)
	float position_accuracy[3]; ///< Accuracy of relative position (m)
	float heading; ///< Heading of the relative position vector (radians)
	float heading_accuracy; ///< Accuracy of heading of the relative position vector (radians)
	float position_length; ///< Length of the position vector (m)
	float accuracy_length; ///< Accuracy of the position length (m)
	uint16_t reference_station_id; ///< Reference Station ID
	bool gnss_fix_ok; ///< GNSS valid fix (i.e within DOP & accuracy masks)
	bool differential_solution; ///< differential corrections were applied
	bool relative_position_valid;
	bool carrier_solution_floating; ///< carrier phase range solution with floating ambiguities
	bool carrier_solution_fixed; ///< carrier phase range solution with fixed ambiguities
	bool moving_base_mode; ///< if the receiver is operating in moving base mode
	bool reference_position_miss; ///< extrapolated reference position was used to compute moving base solution this epoch
	bool reference_observations_miss; ///< extrapolated reference observations were used to compute moving base solution this epoch
	bool heading_valid;
	bool relative_position_normalized; ///< the components of the relative position vector (including the high-precision parts) are normalized
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensor_gnss_relative "sensor_gnss_relative:uint64_t timestamp;uint64_t timestamp_sample;uint64_t time_utc_usec;uint32_t device_id;float[3] position;float[3] position_accuracy;float heading;float heading_accuracy;float position_length;float accuracy_length;uint16_t reference_station_id;bool gnss_fix_ok;bool differential_solution;bool relative_position_valid;bool carrier_solution_floating;bool carrier_solution_fixed;bool moving_base_mode;bool reference_position_miss;bool reference_observations_miss;bool heading_valid;bool relative_position_normalized;"

PX4_TOPIC(sensor_gnss_relative, sensor_gnss_relative_s, 80, 3823771636u, PX4_FIELDS_sensor_gnss_relative)
