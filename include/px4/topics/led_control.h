// Generated from msg/LedControl.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct led_control_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint8_t led_mask; ///< bitmask which LED(s) to control, set to 0xff for all
	uint8_t color; ///< see COLOR_*
	uint8_t mode; ///< see MODE_*
	uint8_t num_blinks; ///< how many times to blink (number of on-off cycles if mode is one of MODE_BLINK_*) . Set to 0 for infinite
	uint8_t priority; ///< priority: higher priority events will override current lower priority events (see MAX_PRIORITY)
	uint8_t _padding0[3];
#ifdef __cplusplus

	static constexpr uint8_t COLOR_OFF = 0; ///< this is only used in the drivers
	static constexpr uint8_t COLOR_RED = 1;
	static constexpr uint8_t COLOR_GREEN = 2;
	static constexpr uint8_t COLOR_BLUE = 3;
	static constexpr uint8_t COLOR_YELLOW = 4;
	static constexpr uint8_t COLOR_PURPLE = 5;
	static constexpr uint8_t COLOR_AMBER = 6;
	static constexpr uint8_t COLOR_CYAN = 7;
	static constexpr uint8_t COLOR_WHITE = 8;
	static constexpr uint8_t MODE_OFF = 0; ///< turn LED off
	static constexpr uint8_t MODE_ON = 1; ///< turn LED on
	static constexpr uint8_t MODE_DISABLED = 2; ///< disable this priority (switch to lower priority setting)
	static constexpr uint8_t MODE_BLINK_SLOW = 3;
	static constexpr uint8_t MODE_BLINK_NORMAL = 4;
	static constexpr uint8_t MODE_BLINK_FAST = 5;
	static constexpr uint8_t MODE_BREATHE = 6; ///< continuously increase & decrease brightness (solid color if driver does not support it)
	static constexpr uint8_t MODE_FLASH = 7; ///< two fast blinks (on/off) with timing as in MODE_BLINK_FAST and then off for a while
	static constexpr uint8_t MAX_PRIORITY = 2; ///< maximum priority (minimum is 0)
	static constexpr uint8_t ORB_QUEUE_LENGTH = 8; ///< needs to match BOARD_MAX_LEDS
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define LED_CONTROL_COLOR_OFF 0
#define LED_CONTROL_COLOR_RED 1
#define LED_CONTROL_COLOR_GREEN 2
#define LED_CONTROL_COLOR_BLUE 3
#define LED_CONTROL_COLOR_YELLOW 4
#define LED_CONTROL_COLOR_PURPLE 5
#define LED_CONTROL_COLOR_AMBER 6
#define LED_CONTROL_COLOR_CYAN 7
#define LED_CONTROL_COLOR_WHITE 8
#define LED_CONTROL_MODE_OFF 0
#define LED_CONTROL_MODE_ON 1
#define LED_CONTROL_MODE_DISABLED 2
#define LED_CONTROL_MODE_BLINK_SLOW 3
#define LED_CONTROL_MODE_BLINK_NORMAL 4
#define LED_CONTROL_MODE_BLINK_FAST 5
#define LED_CONTROL_MODE_BREATHE 6
#define LED_CONTROL_MODE_FLASH 7
#define LED_CONTROL_MAX_PRIORITY 2
#define LED_CONTROL_ORB_QUEUE_LENGTH 8
#endif

#define PX4_FIELDS_led_control "led_control:uint64_t timestamp;uint8_t led_mask;uint8_t color;uint8_t mode;uint8_t num_blinks;uint8_t priority;uint8_t[3] _padding0;"

PX4_TOPIC(led_control, led_control_s, 16, 3464436923u, PX4_FIELDS_led_control)
