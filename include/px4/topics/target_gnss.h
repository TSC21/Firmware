// Generated from msg/TargetGnss.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct target_gnss_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the raw observation
	double latitude_deg; ///< [deg] Latitude, allows centimeter level RTK precision
	double longitude_deg; ///< [deg] Longitude, allows centimeter level RTK precision
	float altitude_msl_m; ///< [m] Altitude above MSL
	float eph; ///< [m] GNSS horizontal position accuracy
	float epv; ///< [m] GNSS vertical position accuracy
	float vel_n_m_s; ///< [m/s] GNSS North velocity
	float vel_e_m_s; ///< [m/s] GNSS East velocity
	float vel_d_m_s; ///< [m/s] GNSS Down velocity
	float s_acc_m_s; ///< [m/s] GNSS speed accuracy estimate
	bool abs_pos_updated; ///< True if WGS84 position is updated
	bool vel_ned_updated; ///< True if NED velocity is updated
	uint8_t _padding0[2];
};

PX4_MESSAGES_END

#define PX4_FIELDS_target_gnss "target_gnss:uint64_t timestamp;uint64_t timestamp_sample;double latitude_deg;double longitude_deg;float altitude_msl_m;float eph;float epv;float vel_n_m_s;float vel_e_m_s;float vel_d_m_s;float s_acc_m_s;bool abs_pos_updated;bool vel_ned_updated;uint8_t[2] _padding0;"

PX4_TOPIC(target_gnss, target_gnss_s, 64, 46035529u, PX4_FIELDS_target_gnss)
