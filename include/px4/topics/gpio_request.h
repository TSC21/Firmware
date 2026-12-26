// Generated from msg/GpioRequest.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gpio_request_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t device_id; ///< Device id
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_gpio_request "gpio_request:uint64_t timestamp;uint32_t device_id;uint8_t[4] _padding0;"

PX4_TOPIC(gpio_request, gpio_request_s, 16, 4128881398u, PX4_FIELDS_gpio_request)
