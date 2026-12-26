// Generated from msg/GpioIn.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gpio_in_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t device_id; ///< Device id
	uint32_t state; ///< pin state mask
#ifdef __cplusplus

	static constexpr uint8_t MAX_INSTANCES = 8;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GPIO_IN_MAX_INSTANCES 8
#endif

#define PX4_FIELDS_gpio_in "gpio_in:uint64_t timestamp;uint32_t device_id;uint32_t state;"

PX4_TOPIC(gpio_in, gpio_in_s, 16, 1620818904u, PX4_FIELDS_gpio_in)
