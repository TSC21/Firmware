// Generated from msg/DeviceInformation.msg
#pragma once

#include <px4/topic.h>

PX4_MESSAGES_BEGIN

struct device_information_s {
	uint64_t timestamp; ///< [us] Time since system start
	uint32_t device_id; ///< [-] [@invalid 0 if not available] Unique device ID for the sensor. Does not change between power cycles.
	uint8_t device_type; ///< [@enum DEVICE_TYPE] Type of the device. Matches MAVLink DEVICE_TYPE enum
	char name[80]; ///< Name of device e.g. DroneCAN node name
	char firmware_version[24]; ///< [-] [@invalid empty if not available] Firmware version.
	char hardware_version[24]; ///< [-] [@invalid empty if not available] Hardware version.
	char serial_number[33]; ///< [-] [@invalid empty if not available] Device serial number or unique identifier.
	uint8_t _padding0[2];
#ifdef __cplusplus

	static constexpr uint8_t DEVICE_TYPE_GENERIC = 0; ///< Generic/unknown sensor
	static constexpr uint8_t DEVICE_TYPE_AIRSPEED = 1; ///< Airspeed sensor
	static constexpr uint8_t DEVICE_TYPE_ESC = 2; ///< ESC
	static constexpr uint8_t DEVICE_TYPE_SERVO = 3; ///< Servo
	static constexpr uint8_t DEVICE_TYPE_GPS = 4; ///< GPS
	static constexpr uint8_t DEVICE_TYPE_MAGNETOMETER = 5; ///< Magnetometer
	static constexpr uint8_t DEVICE_TYPE_PARACHUTE = 6; ///< Parachute
	static constexpr uint8_t DEVICE_TYPE_RANGEFINDER = 7; ///< 1D Rangefinder
	static constexpr uint8_t DEVICE_TYPE_WINCH = 8; ///< Winch
	static constexpr uint8_t DEVICE_TYPE_BAROMETER = 9; ///< Barometer
	static constexpr uint8_t DEVICE_TYPE_OPTICAL_FLOW = 10; ///< Optical flow
	static constexpr uint8_t DEVICE_TYPE_ACCELEROMETER = 11; ///< Accelerometer
	static constexpr uint8_t DEVICE_TYPE_GYROSCOPE = 12; ///< Gyroscope
	static constexpr uint8_t DEVICE_TYPE_DIFFERENTIAL_PRESSURE = 13; ///< Differential pressure
	static constexpr uint8_t DEVICE_TYPE_BATTERY = 14; ///< Battery
	static constexpr uint8_t DEVICE_TYPE_HYGROMETER = 15; ///< Hygrometer
	static constexpr uint8_t DEVICE_TYPE_TRAFFIC_AVOIDANCE = 16; ///< Traffic Avoidance system (ADSB)
	static constexpr uint8_t DEVICE_TYPE_COMPUTE = 17; ///< Compute boards
	static constexpr uint8_t DEVICE_TYPE_LIDAR = 18; ///< 3D scanning / multi-beam Lidar
	static constexpr uint8_t DEVICE_TYPE_STEREO_CAMERA = 19; ///< stereo/depth camera
#endif
};

PX4_MESSAGES_END

#ifndef __cplusplus
#define DEVICE_INFORMATION_DEVICE_TYPE_GENERIC 0
#define DEVICE_INFORMATION_DEVICE_TYPE_AIRSPEED 1
#define DEVICE_INFORMATION_DEVICE_TYPE_ESC 2
#define DEVICE_INFORMATION_DEVICE_TYPE_SERVO 3
#define DEVICE_INFORMATION_DEVICE_TYPE_GPS 4
#define DEVICE_INFORMATION_DEVICE_TYPE_MAGNETOMETER 5
#define DEVICE_INFORMATION_DEVICE_TYPE_PARACHUTE 6
#define DEVICE_INFORMATION_DEVICE_TYPE_RANGEFINDER 7
#define DEVICE_INFORMATION_DEVICE_TYPE_WINCH 8
#define DEVICE_INFORMATION_DEVICE_TYPE_BAROMETER 9
#define DEVICE_INFORMATION_DEVICE_TYPE_OPTICAL_FLOW 10
#define DEVICE_INFORMATION_DEVICE_TYPE_ACCELEROMETER 11
#define DEVICE_INFORMATION_DEVICE_TYPE_GYROSCOPE 12
#define DEVICE_INFORMATION_DEVICE_TYPE_DIFFERENTIAL_PRESSURE 13
#define DEVICE_INFORMATION_DEVICE_TYPE_BATTERY 14
#define DEVICE_INFORMATION_DEVICE_TYPE_HYGROMETER 15
#define DEVICE_INFORMATION_DEVICE_TYPE_TRAFFIC_AVOIDANCE 16
#define DEVICE_INFORMATION_DEVICE_TYPE_COMPUTE 17
#define DEVICE_INFORMATION_DEVICE_TYPE_LIDAR 18
#define DEVICE_INFORMATION_DEVICE_TYPE_STEREO_CAMERA 19
#endif

#define PX4_FIELDS_device_information "device_information:uint64_t timestamp;uint32_t device_id;uint8_t device_type;char[80] name;char[24] firmware_version;char[24] hardware_version;char[33] serial_number;uint8_t[2] _padding0;"

PX4_TOPIC(device_information, device_information_s, 176, 725821471u, PX4_FIELDS_device_information)
