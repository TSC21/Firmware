// Generated from msg/RcParameterMap.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct rc_parameter_map_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	int32_t param_index[3]; ///< corresponding param index, this field is ignored if set to -1, in this case param_id will be used
	float scale[3]; ///< scale to map the RC input [-1, 1] to a parameter value
	float value0[3]; ///< initial value around which the parameter value is changed
	float value_min[3]; ///< minimal parameter value
	float value_max[3]; ///< minimal parameter value
	bool valid[3]; ///< true for RC-Param channels which are mapped to a param
	char param_id[51]; ///< MAP_NCHAN * (ID_LEN + 1) chars, corresponding param id, null terminated
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t RC_PARAM_MAP_NCHAN = 3; ///< This limit is also hardcoded in the enum RCUpdate::Function in rc_update.h
	static constexpr uint8_t PARAM_ID_LEN = 16; ///< corresponds to MAVLINK_MSG_PARAM_VALUE_FIELD_PARAM_ID_LEN
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define RC_PARAMETER_MAP_RC_PARAM_MAP_NCHAN 3
#define RC_PARAMETER_MAP_PARAM_ID_LEN 16
#endif

#define PX4_FIELDS_rc_parameter_map "rc_parameter_map:uint64_t timestamp;int32_t[3] param_index;float[3] scale;float[3] value0;float[3] value_min;float[3] value_max;bool[3] valid;char[51] param_id;uint8_t[6] _padding0;"

PX4_TOPIC(rc_parameter_map, rc_parameter_map_s, 128, 2679690595u, PX4_FIELDS_rc_parameter_map)
