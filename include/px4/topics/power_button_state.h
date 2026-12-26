// Generated from msg/PowerButtonState.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct power_button_state_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint8_t event; ///< one of PWR_BUTTON_STATE_*
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t PWR_BUTTON_STATE_IDEL = 0; ///< Button went up without meeting shutdown button down time (delete event)
	static constexpr uint8_t PWR_BUTTON_STATE_DOWN = 1; ///< Button went Down
	static constexpr uint8_t PWR_BUTTON_STATE_UP = 2; ///< Button went Up
	static constexpr uint8_t PWR_BUTTON_STATE_REQUEST_SHUTDOWN = 3; ///< Button went Up after meeting shutdown button down time
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define POWER_BUTTON_STATE_PWR_BUTTON_STATE_IDEL 0
#define POWER_BUTTON_STATE_PWR_BUTTON_STATE_DOWN 1
#define POWER_BUTTON_STATE_PWR_BUTTON_STATE_UP 2
#define POWER_BUTTON_STATE_PWR_BUTTON_STATE_REQUEST_SHUTDOWN 3
#endif

#define PX4_FIELDS_power_button_state "power_button_state:uint64_t timestamp;uint8_t event;uint8_t[7] _padding0;"

PX4_TOPIC(power_button_state, power_button_state_s, 16, 535510701u, PX4_FIELDS_power_button_state)
