// Generated from msg/AdcReport.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct adc_report_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint32_t device_id; ///< [-] unique device ID for the sensor that does not change between power cycles
	int32_t raw_data[16]; ///< [-] ADC channel raw value, accept negative value, valid if channel ID is positive
	uint32_t resolution; ///< [-] ADC channel resolution
	float v_ref; ///< [V] ADC channel voltage reference, use to calculate LSB voltage(lsb=scale/resolution)
	int16_t channel_id[16]; ///< [-] ADC channel IDs, negative for non-existent, TODO: should be kept same as array index
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_adc_report "adc_report:uint64_t timestamp;uint32_t device_id;int32_t[16] raw_data;uint32_t resolution;float v_ref;int16_t[16] channel_id;uint8_t[4] _padding0;"

PX4_TOPIC(adc_report, adc_report_s, 120, 4043836420u, PX4_FIELDS_adc_report)
