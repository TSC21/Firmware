// Generated from msg/EstimatorSelectorStatus.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct estimator_selector_status_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t last_instance_change;
	uint32_t instance_changed_count;
	uint32_t accel_device_id;
	uint32_t baro_device_id;
	uint32_t gyro_device_id;
	uint32_t mag_device_id;
	float combined_test_ratio[9];
	float relative_test_ratio[9];
	uint8_t primary_instance;
	uint8_t instances_available;
	bool healthy[9];
	uint8_t _padding0[1];
};

PX4_MESSAGES_END

#define PX4_FIELDS_estimator_selector_status "estimator_selector_status:uint64_t timestamp;uint64_t last_instance_change;uint32_t instance_changed_count;uint32_t accel_device_id;uint32_t baro_device_id;uint32_t gyro_device_id;uint32_t mag_device_id;float[9] combined_test_ratio;float[9] relative_test_ratio;uint8_t primary_instance;uint8_t instances_available;bool[9] healthy;uint8_t[1] _padding0;"

PX4_TOPIC(estimator_selector_status, estimator_selector_status_s, 120, 630220376u, PX4_FIELDS_estimator_selector_status)
