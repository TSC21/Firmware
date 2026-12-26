// Generated from msg/GpioOut.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gpio_out_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t device_id; ///< Device id
	uint32_t mask; ///< pin mask
	uint32_t state; ///< pin state mask
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_gpio_out "gpio_out:uint64_t timestamp;uint32_t device_id;uint32_t mask;uint32_t state;uint8_t[4] _padding0;"

PX4_TOPIC(gpio_out, gpio_out_s, 24, 389356169u, PX4_FIELDS_gpio_out)
