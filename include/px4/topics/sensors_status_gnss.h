// Generated from msg/SensorsStatusGnss.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensors_status_gnss_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint32_t device_id_selected; ///< [-] Receiver that vehicle_gnss carries
	uint32_t device_ids[4]; ///< [-] One entry per receiver, 0 where unused
	float availability[4]; ///< [-] Fraction of recent time the receiver passed its checks and published without gaps, 0 to 1
	float inconsistency_horizontal[4]; ///< [m] [@invalid NaN] Horizontal distance from where the selected receiver and the antenna positions put the receiver, at the time of the selected sample. 0 for the selected receiver
	float inconsistency_vertical[4]; ///< [m] [@invalid NaN] Vertical distance from where the selected receiver and the antenna positions put the receiver, at the time of the selected sample. 0 for the selected receiver
	float drift_rate_horizontal[4]; ///< [m/s] Horizontal position drift rate at rest
	float drift_rate_vertical[4]; ///< [m/s] Vertical position drift rate at rest
	float speed_horizontal_filtered[4]; ///< [m/s] Filtered horizontal speed at rest
	float kinematic_inconsistency_horizontal[4]; ///< [m/s] Rate of change of the horizontal position minus the horizontal velocity, filtered, checked against GNSS_REQ_HKIN
	uint16_t failed_strict_checks[4]; ///< [-] Enabled checks the latest sample fails at the strict thresholds, VehicleGnss CHECK_* bits
	uint16_t failed_relaxed_checks[4]; ///< [-] Enabled checks the latest sample fails at the relaxed thresholds, VehicleGnss CHECK_* bits
	int8_t order[4]; ///< [-] Fixed position of the receiver: 0 for the preferred one, otherwise for the first to publish, then in order of first publication. Changes only with the preference, -1 until the receiver publishes
	bool healthy[4]; ///< Usable within the last 2 s: passed its checks for long enough and published without gaps. The selection fails over from a receiver that isn't
	bool strict[4]; ///< The strict checks decide whether its samples are usable, as VehicleGnss strict
#ifdef __cplusplus

	static constexpr uint8_t MAX_RECEIVERS = 4; ///< Length of the per-receiver arrays
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SENSORS_STATUS_GNSS_MAX_RECEIVERS 4
#endif

#define PX4_FIELDS_sensors_status_gnss "sensors_status_gnss:uint64_t timestamp;uint32_t device_id_selected;uint32_t[4] device_ids;float[4] availability;float[4] inconsistency_horizontal;float[4] inconsistency_vertical;float[4] drift_rate_horizontal;float[4] drift_rate_vertical;float[4] speed_horizontal_filtered;float[4] kinematic_inconsistency_horizontal;uint16_t[4] failed_strict_checks;uint16_t[4] failed_relaxed_checks;int8_t[4] order;bool[4] healthy;bool[4] strict;"

PX4_TOPIC(sensors_status_gnss, sensors_status_gnss_s, 168, 3793467041u, PX4_FIELDS_sensors_status_gnss)
