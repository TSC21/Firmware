// Generated from msg/EstimatorInnovations.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct estimator_innovations_s {
	uint64_t timestamp; ///< time since system start (microseconds)
	uint64_t timestamp_sample; ///< the timestamp of the raw data (microseconds)
	float gps_hvel[2]; ///< horizontal GPS velocity innovation (m/sec) and innovation variance ((m/sec)**2)
	float gps_vvel; ///< vertical GPS velocity innovation (m/sec) and innovation variance ((m/sec)**2)
	float gps_hpos[2]; ///< horizontal GPS position innovation (m) and innovation variance (m**2)
	float gps_vpos; ///< vertical GPS position innovation (m) and innovation variance (m**2)
	float ev_hvel[2]; ///< horizontal external vision velocity innovation (m/sec) and innovation variance ((m/sec)**2)
	float ev_vvel; ///< vertical external vision velocity innovation (m/sec) and innovation variance ((m/sec)**2)
	float ev_hpos[2]; ///< horizontal external vision position innovation (m) and innovation variance (m**2)
	float ev_vpos; ///< vertical external vision position innovation (m) and innovation variance (m**2)
	float rng_vpos; ///< range sensor height innovation (m) and innovation variance (m**2)
	float baro_vpos; ///< barometer height innovation (m) and innovation variance (m**2)
	float aux_hvel[2]; ///< horizontal auxiliary velocity innovation from landing target measurement (m/sec) and innovation variance ((m/sec)**2)
	float flow[2]; ///< flow innvoation (rad/sec) and innovation variance ((rad/sec)**2)
	float heading; ///< heading innovation (rad) and innovation variance (rad**2)
	float mag_field[3]; ///< earth magnetic field innovation (Gauss) and innovation variance (Gauss**2)
	float gravity[3]; ///< gravity innovation from accelerometerr vector (m/s**2)
	float drag[2]; ///< drag specific force innovation (m/sec**2) and innovation variance ((m/sec)**2)
	float airspeed; ///< airspeed innovation (m/sec) and innovation variance ((m/sec)**2)
	float beta; ///< synthetic sideslip innovation (rad) and innovation variance (rad**2)
	float hagl; ///< height of ground innovation (m) and innovation variance (m**2)
	float hagl_rate; ///< height of ground rate innovation (m/s) and innovation variance ((m/s)**2)
	uint8_t _padding0[4];
};

PX4_MESSAGES_END

#define PX4_FIELDS_estimator_innovations "estimator_innovations:uint64_t timestamp;uint64_t timestamp_sample;float[2] gps_hvel;float gps_vvel;float[2] gps_hpos;float gps_vpos;float[2] ev_hvel;float ev_vvel;float[2] ev_hpos;float ev_vpos;float rng_vpos;float baro_vpos;float[2] aux_hvel;float[2] flow;float heading;float[3] mag_field;float[3] gravity;float[2] drag;float airspeed;float beta;float hagl;float hagl_rate;uint8_t[4] _padding0;"

PX4_TOPIC(estimator_innovations, estimator_innovations_s, 144, 1622719395u, PX4_FIELDS_estimator_innovations)
PX4_TOPIC(estimator_innovation_variances, estimator_innovations_s, 144, 1622719395u, PX4_FIELDS_estimator_innovations)
PX4_TOPIC(estimator_innovation_test_ratios, estimator_innovations_s, 144, 1622719395u, PX4_FIELDS_estimator_innovations)
