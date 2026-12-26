// Generated from msg/GpioConfig.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct gpio_config_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint32_t device_id; ///< Device id
	uint32_t mask; ///< Pin mask
	uint32_t state; ///< Initial pin output state
	uint32_t config;
#ifdef __cplusplus

	static constexpr uint32_t INPUT = 0; ///< 0x0000
	static constexpr uint32_t OUTPUT = 1; ///< 0x0001
	static constexpr uint32_t PULLUP = 16; ///< 0x0010
	static constexpr uint32_t PULLDOWN = 32; ///< 0x0020
	static constexpr uint32_t OPENDRAIN = 256; ///< 0x0100
	static constexpr uint32_t INPUT_FLOATING = 0; ///< 0x0000
	static constexpr uint32_t INPUT_PULLUP = 16; ///< 0x0010
	static constexpr uint32_t INPUT_PULLDOWN = 32; ///< 0x0020
	static constexpr uint32_t OUTPUT_PUSHPULL = 0; ///< 0x0000
	static constexpr uint32_t OUTPUT_OPENDRAIN = 256; ///< 0x0100
	static constexpr uint32_t OUTPUT_OPENDRAIN_PULLUP = 272; ///< 0x0110
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define GPIO_CONFIG_INPUT 0
#define GPIO_CONFIG_OUTPUT 1
#define GPIO_CONFIG_PULLUP 16
#define GPIO_CONFIG_PULLDOWN 32
#define GPIO_CONFIG_OPENDRAIN 256
#define GPIO_CONFIG_INPUT_FLOATING 0
#define GPIO_CONFIG_INPUT_PULLUP 16
#define GPIO_CONFIG_INPUT_PULLDOWN 32
#define GPIO_CONFIG_OUTPUT_PUSHPULL 0
#define GPIO_CONFIG_OUTPUT_OPENDRAIN 256
#define GPIO_CONFIG_OUTPUT_OPENDRAIN_PULLUP 272
#endif

#define PX4_FIELDS_gpio_config "gpio_config:uint64_t timestamp;uint32_t device_id;uint32_t mask;uint32_t state;uint32_t config;"

PX4_TOPIC(gpio_config, gpio_config_s, 24, 2470733796u, PX4_FIELDS_gpio_config)
