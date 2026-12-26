// Generated from msg/VteAidSource3d.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct vte_aid_source3d_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint64_t timestamp_sample; ///< [us] Timestamp of the raw observation
	uint64_t time_last_predict; ///< [us] Timestamp of last filter prediction
	float observation[3]; ///< [-] [@frame NED] Sensor observation attempted to be fused
	float observation_variance[3]; ///< [-] [@frame NED] Variance of the observation attempted to be fused
	float innovation[3]; ///< [-] [@frame NED] Kalman Filter innovation (y = z - Hx)
	float innovation_variance[3]; ///< [-] [@frame NED] Kalman Filter variance of the innovation
	float test_ratio[3]; ///< [-] NIS divided by the gate threshold, so above 1 means rejected
	float time_since_meas_ms; ///< [ms] (now - timestamp_sample)
	float replay_test_ratio_max[3]; ///< [-] Highest test_ratio among those accepted before the replay (-1 if none)
	uint8_t fusion_status[3]; ///< [@enum VTE_FUSION_STATUS] Fusion status code per axis
	uint8_t history_steps; ///< [-] Number of steps replayed in OOSM (0 if current or failed)
	uint8_t replayed_count; ///< [-] Stored observations gated again after this one, most on any axis (0 if none)
	uint8_t replay_revised_count; ///< [-] Those whose gate decision changed, most on any axis (0 if none)
	uint8_t _padding0[6];
#ifdef __cplusplus

	static constexpr uint8_t STATUS_IDLE = 0; ///< No fusion attempted yet
	static constexpr uint8_t STATUS_FUSED_CURRENT = 1; ///< Fused immediately (low latency)
	static constexpr uint8_t STATUS_FUSED_OOSM = 2; ///< Fused via history buffer
	static constexpr uint8_t STATUS_REJECT_NIS = 3; ///< Rejected by Normalized Innovation Squared check
	static constexpr uint8_t STATUS_REJECT_COV = 4; ///< Rejected due to invalid/infinite covariance or numerical error; clears history if a replayed observation failed
	static constexpr uint8_t STATUS_REJECT_TOO_OLD = 5; ///< Rejected: older than buffer limit (kOosmMaxTimeUs) or the oldest snapshot a replay can use
	static constexpr uint8_t STATUS_REJECT_TOO_NEW = 6; ///< Rejected: timestamp in the future (beyond tolerance)
	static constexpr uint8_t STATUS_REJECT_STALE = 7; ///< Rejected: history was reset due to staleness/discontinuity
	static constexpr uint8_t STATUS_REJECT_EMPTY = 8; ///< Rejected: history buffer not yet populated
	static constexpr uint8_t STATUS_INITIALIZED = 9; ///< Accepted as initial state; no prior innovation or repeated fusion
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define VTE_AID_SOURCE3D_STATUS_IDLE 0
#define VTE_AID_SOURCE3D_STATUS_FUSED_CURRENT 1
#define VTE_AID_SOURCE3D_STATUS_FUSED_OOSM 2
#define VTE_AID_SOURCE3D_STATUS_REJECT_NIS 3
#define VTE_AID_SOURCE3D_STATUS_REJECT_COV 4
#define VTE_AID_SOURCE3D_STATUS_REJECT_TOO_OLD 5
#define VTE_AID_SOURCE3D_STATUS_REJECT_TOO_NEW 6
#define VTE_AID_SOURCE3D_STATUS_REJECT_STALE 7
#define VTE_AID_SOURCE3D_STATUS_REJECT_EMPTY 8
#define VTE_AID_SOURCE3D_STATUS_INITIALIZED 9
#endif

#define PX4_FIELDS_vte_aid_source3d "vte_aid_source3d:uint64_t timestamp;uint64_t timestamp_sample;uint64_t time_last_predict;float[3] observation;float[3] observation_variance;float[3] innovation;float[3] innovation_variance;float[3] test_ratio;float time_since_meas_ms;float[3] replay_test_ratio_max;uint8_t[3] fusion_status;uint8_t history_steps;uint8_t replayed_count;uint8_t replay_revised_count;uint8_t[6] _padding0;"

PX4_TOPIC(vte_aid_gps_pos_target, vte_aid_source3d_s, 112, 616358330u, PX4_FIELDS_vte_aid_source3d)
PX4_TOPIC(vte_aid_gps_pos_mission, vte_aid_source3d_s, 112, 616358330u, PX4_FIELDS_vte_aid_source3d)
PX4_TOPIC(vte_aid_gps_vel_target, vte_aid_source3d_s, 112, 616358330u, PX4_FIELDS_vte_aid_source3d)
PX4_TOPIC(vte_aid_gps_vel_uav, vte_aid_source3d_s, 112, 616358330u, PX4_FIELDS_vte_aid_source3d)
PX4_TOPIC(vte_aid_fiducial_marker, vte_aid_source3d_s, 112, 616358330u, PX4_FIELDS_vte_aid_source3d)
