#include "sensor_messages.hpp"
#include "failure.hpp"

#include <cmath>

#include <mavlink.h>

void check_sensors(const px4_sitl_sensors_t &sensors, uint64_t last_time_us)
{
	const auto refuse = [](const std::string & text) { throw Failure{PX4_SITL_ERROR_ARGUMENT, text}; };

	if (sensors.struct_size != sizeof(sensors) || !(sensors.updated & PX4_SITL_IMU)) {
		refuse("sensors need struct_size and PX4_SITL_IMU");
	}

	if (sensors.time_us < last_time_us + 100 || sensors.time_us > last_time_us + 100000) {
		refuse("a step has 0.1 to 100 ms, and this one goes from " + std::to_string(last_time_us) + " to " + std::to_string(sensors.time_us)
		       + " us. Time counts from the start of this PX4");
	}

	for (const float value : {sensors.accel_m_s2[0], sensors.accel_m_s2[1], sensors.accel_m_s2[2], sensors.gyro_rad_s[0], sensors.gyro_rad_s[1], sensors.gyro_rad_s[2]}) {
		if (!std::isfinite(value)) {
			refuse("accel_m_s2 and gyro_rad_s have to be finite");
		}
	}

	if (last_time_us == 0 && sensors.accel_m_s2[2] > 5.f) {
		refuse("accel_m_s2 points down in the first step. An accelerometer at rest measures 0, 0, -9.81 in FRD");
	}

	if ((sensors.updated & PX4_SITL_BARO) && !(sensors.baro_pressure_pa > 2000.f && sensors.baro_pressure_pa < 120000.f)) {
		refuse("baro_pressure_pa is " + std::to_string(sensors.baro_pressure_pa) + ". Sea level has 101325 Pa, which is 1013.25 hPa");
	}

	if ((sensors.updated & PX4_SITL_GNSS) && !(std::fabs(sensors.latitude_deg) <= 90. && std::fabs(sensors.longitude_deg) <= 180.)) {
		refuse("latitude_deg and longitude_deg are degrees");
	}
}

void add_sensors(const px4_sitl_sensors_t &sensors, uint8_t id, std::vector<uint8_t> &messages)
{
	const float *a = sensors.accel_m_s2;
	const float *w = sensors.gyro_rad_s;
	const float *m = sensors.mag_gauss;
	uint32_t fields = 0;
	fields |= (sensors.updated & PX4_SITL_IMU) ? 0x3f : 0;
	fields |= (sensors.updated & PX4_SITL_MAG) ? 0x1c0 : 0;
	fields |= (sensors.updated & PX4_SITL_BARO) ? 0x1a00 : 0;
	fields |= (sensors.updated & PX4_SITL_AIRSPEED) ? 0x400 : 0;

	uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
	mavlink_message_t message;
	mavlink_msg_hil_sensor_pack(1, 200, &message, sensors.time_us, a[0], a[1], a[2], w[0], w[1], w[2], m[0], m[1], m[2],
				    sensors.baro_pressure_pa * 0.01f, sensors.differential_pressure_pa * 0.01f, 0.f, sensors.baro_temperature_celsius, fields, id);
	messages.insert(messages.end(), buffer, buffer + mavlink_msg_to_send_buffer(buffer, &message));

	if (sensors.updated & PX4_SITL_GNSS) {
		const float *v = sensors.velocity_ned_m_s;
		const auto centi = [](float value) { return static_cast<int16_t>(std::lround(value * 100.f)); };
		mavlink_msg_hil_gps_pack(1, 200, &message, sensors.time_us, sensors.satellites >= 4 ? 3 : 0,
					 static_cast<int32_t>(std::llround(sensors.latitude_deg * 1e7)), static_cast<int32_t>(std::llround(sensors.longitude_deg * 1e7)),
					 static_cast<int32_t>(std::llround(sensors.altitude_msl_m * 1e3)), static_cast<uint16_t>(sensors.eph_m * 100.f),
					 static_cast<uint16_t>(sensors.epv_m * 100.f), UINT16_MAX, centi(v[0]), centi(v[1]), centi(v[2]), UINT16_MAX,
					 static_cast<uint8_t>(sensors.satellites), id, 0);
		messages.insert(messages.end(), buffer, buffer + mavlink_msg_to_send_buffer(buffer, &message));
	}
}
