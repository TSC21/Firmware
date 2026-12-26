// Generated from msg/PwmInput.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct pwm_input_s {
	uint64_t timestamp; ///< Time since system start (microseconds)
	uint64_t error_count; ///< Timer overcapture error flag (AUX5 or MAIN5)
	uint32_t pulse_width; ///< Pulse width, timer counts (microseconds)
	uint32_t period; ///< Period, timer counts (microseconds)
};

PX4_MESSAGES_END

#define PX4_FIELDS_pwm_input "pwm_input:uint64_t timestamp;uint64_t error_count;uint32_t pulse_width;uint32_t period;"

PX4_TOPIC(pwm_input, pwm_input_s, 24, 1592263498u, PX4_FIELDS_pwm_input)
