// Generated from msg/SensorUwb.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct sensor_uwb_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint32_t sessionid; ///< UWB SessionID
	uint32_t time_offset; ///< Time between Ranging Rounds in ms
	uint32_t counter; ///< Number of Ranges since last Start of Ranging
	float distance; ///< [m] Distance to the UWB receiver
	float aoa_azimuth_dev; ///< [deg] Angle of arrival of first incoming RX msg
	float aoa_elevation_dev; ///< [deg] Angle of arrival of first incoming RX msg
	float aoa_azimuth_resp; ///< [deg] Angle of arrival of first incoming RX msg at the responder
	float aoa_elevation_resp; ///< [deg] Angle of arrival of first incoming RX msg at the responder
	float offset_x; ///< UWB initiator offset in X axis (NED drone frame)
	float offset_y; ///< UWB initiator offset in Y axis (NED drone frame)
	float offset_z; ///< UWB initiator offset in Z axis (NED drone frame)
	uint16_t mac; ///< [-] MAC address of Initiator (controller)
	uint16_t mac_dest; ///< [-] MAC address of Responder (Controlee)
	uint16_t status; ///< [-] Ranging status code passed through from the UWB module's measurement result
	uint8_t nlos; ///< [-] Non-line-of-sight condition (y/n)
	uint8_t aoa_azimuth_fom; ///< AOA Azimuth Figure of Merit (FOM)
	uint8_t aoa_elevation_fom; ///< AOA Elevation FOM
	uint8_t aoa_dest_azimuth_fom; ///< AOA Azimuth FOM
	uint8_t aoa_dest_elevation_fom; ///< AOA Elevation FOM
	uint8_t orientation; ///< Direction the sensor faces from MAV_SENSOR_ORIENTATION enum. Standard configuration has antennas facing down and azimuth aligned in the forward direction.
};

PX4_MESSAGES_END

#define PX4_FIELDS_sensor_uwb "sensor_uwb:uint64_t timestamp;uint32_t sessionid;uint32_t time_offset;uint32_t counter;float distance;float aoa_azimuth_dev;float aoa_elevation_dev;float aoa_azimuth_resp;float aoa_elevation_resp;float offset_x;float offset_y;float offset_z;uint16_t mac;uint16_t mac_dest;uint16_t status;uint8_t nlos;uint8_t aoa_azimuth_fom;uint8_t aoa_elevation_fom;uint8_t aoa_dest_azimuth_fom;uint8_t aoa_dest_elevation_fom;uint8_t orientation;"

PX4_TOPIC(sensor_uwb, sensor_uwb_s, 64, 283823306u, PX4_FIELDS_sensor_uwb)
