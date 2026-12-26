// Generated from msg/PowerMonitor.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct power_monitor_s {
	uint64_t timestamp; ///< Time since system start (microseconds)
	float voltage_v; ///< Voltage in volts, 0 if unknown
	float current_a; ///< Current in amperes, -1 if unknown
	float power_w; ///< power in watts, -1 if unknown
	int16_t rconf;
	int16_t rsv;
	int16_t rbv;
	int16_t rp;
	int16_t rc;
	int16_t rcal;
	int16_t me;
	int16_t al;
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_power_monitor "power_monitor:uint64_t timestamp;float voltage_v;float current_a;float power_w;int16_t rconf;int16_t rsv;int16_t rbv;int16_t rp;int16_t rc;int16_t rcal;int16_t me;int16_t al;uint8_t[4] _padding0;"

PX4_TOPIC(power_monitor, power_monitor_s, 40, 2432533862u, PX4_FIELDS_power_monitor)
