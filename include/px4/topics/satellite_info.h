// Generated from msg/SatelliteInfo.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct satellite_info_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint8_t count; ///< Number of satellites visible to the receiver
	uint8_t svid[40]; ///< Space vehicle ID [1..255], see scheme below
	uint8_t used[40]; ///< 0: Satellite not used, 1: used for navigation
	uint8_t elevation[40]; ///< Elevation (0: on the horizon or below, 90: right on top of receiver, 255: unknown) of satellite
	uint8_t azimuth[40]; ///< Direction of satellite, 0: 0 deg, 255: 360 deg.
	uint8_t snr[40]; ///< dBHz, Signal to noise ratio of satellite C/N0, range 0..99, zero when not tracking this satellite.
	uint8_t prn[40]; ///< Satellite PRN code assignment, (psuedorandom number SBAS, valid codes are 120-144)
	uint8_t _padding0[7];
#ifdef __cplusplus

	static constexpr uint8_t SAT_INFO_MAX_SATELLITES = 40;
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define SATELLITE_INFO_SAT_INFO_MAX_SATELLITES 40
#endif

#define PX4_FIELDS_satellite_info "satellite_info:uint64_t timestamp;uint8_t count;uint8_t[40] svid;uint8_t[40] used;uint8_t[40] elevation;uint8_t[40] azimuth;uint8_t[40] snr;uint8_t[40] prn;uint8_t[7] _padding0;"

PX4_TOPIC(satellite_info, satellite_info_s, 256, 1025248029u, PX4_FIELDS_satellite_info)
