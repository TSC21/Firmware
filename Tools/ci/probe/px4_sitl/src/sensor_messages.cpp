#include "sensor_messages.hpp"

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <limits>

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
#include <common/mavlink.h>
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace px4::sitl
{

namespace
{

constexpr std::uint8_t SYSTEM = 1;
constexpr std::uint8_t COMPONENT = 200; // any: PX4 does not look at it here

constexpr float GAUSS = 1e4f;       // per tesla
constexpr float HECTOPASCAL = 1e-2f; // per pascal

bool finite(std::initializer_list<double> values)
{
	return std::all_of(values.begin(), values.end(), [](double value) { return std::isfinite(value); });
}

template<typename Integer>
Integer scaled(double value, double scale)
{
	using Limits = std::numeric_limits<Integer>;
	return static_cast<Integer>(std::clamp(std::round(value * scale), static_cast<double>(Limits::min()), static_cast<double>(Limits::max())));
}

void append(const mavlink_message_t &message, std::vector<std::uint8_t> &bytes)
{
	std::uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
	const std::uint16_t size = mavlink_msg_to_send_buffer(buffer, &message);
	bytes.insert(bytes.end(), buffer, buffer + size);
}

} // namespace

std::optional<std::string> check(const Sensors &sensors)
{
	const Imu &imu = sensors.imu;

	if (!finite({imu.acceleration.x, imu.acceleration.y, imu.acceleration.z, imu.angular_velocity.x, imu.angular_velocity.y, imu.angular_velocity.z})) {
		return "the IMU sample is not finite";
	}

	if (sensors.magnetometer) {
		const Vector3 &field = sensors.magnetometer->field;
		const float strength = std::sqrt(field.x * field.x + field.y * field.y + field.z * field.z);

		if (!(strength < 1e-2f)) { // 200 times the field of the Earth
			return "a magnetic field of " + std::to_string(strength) + " T: is this gauss?";
		}
	}

	if (sensors.barometer && !(sensors.barometer->pressure > 2000.f && sensors.barometer->pressure < 200e3f)) {
		return "an air pressure of " + std::to_string(sensors.barometer->pressure) + " Pa: is this hPa?";
	}

	if (sensors.gnss) {
		const Gnss &gnss = *sensors.gnss;

		if (!finite({gnss.velocity.x, gnss.velocity.y, gnss.velocity.z, gnss.position.altitude})
		    || !(std::abs(gnss.position.latitude) <= 90.) || !(std::abs(gnss.position.longitude) <= 180.)) {
			return "the GNSS sample is out of range";
		}
	}

	return std::nullopt;
}

void write_messages(Time time, const Sensors &sensors, std::vector<std::uint8_t> &bytes)
{
	const auto time_usec = static_cast<std::uint64_t>(time.count());
	mavlink_message_t message;

	if (sensors.gnss) {
		const Gnss &gnss = *sensors.gnss;
		mavlink_hil_gps_t gps{};
		gps.time_usec = time_usec;
		gps.fix_type = gnss.satellites >= 4 ? 3 : 0;
		gps.lat = scaled<std::int32_t>(gnss.position.latitude, 1e7);
		gps.lon = scaled<std::int32_t>(gnss.position.longitude, 1e7);
		gps.alt = scaled<std::int32_t>(gnss.position.altitude, 1e3);
		gps.eph = scaled<std::uint16_t>(static_cast<double>(gnss.horizontal_accuracy), 1e2); // PX4 reads metres, not HDOP
		gps.epv = scaled<std::uint16_t>(static_cast<double>(gnss.vertical_accuracy), 1e2);
		gps.vn = scaled<std::int16_t>(static_cast<double>(gnss.velocity.x), 1e2);
		gps.ve = scaled<std::int16_t>(static_cast<double>(gnss.velocity.y), 1e2);
		gps.vd = scaled<std::int16_t>(static_cast<double>(gnss.velocity.z), 1e2);
		gps.vel = UINT16_MAX;
		gps.cog = UINT16_MAX;
		gps.satellites_visible = scaled<std::uint8_t>(gnss.satellites, 1.);
		mavlink_msg_hil_gps_encode(SYSTEM, COMPONENT, &message, &gps);
		append(message, bytes);
	}

	if (sensors.distance) {
		mavlink_distance_sensor_t distance{};
		distance.time_boot_ms = static_cast<std::uint32_t>(time_usec / 1000);
		distance.min_distance = scaled<std::uint16_t>(static_cast<double>(sensors.distance->min_distance), 1e2);
		distance.max_distance = scaled<std::uint16_t>(static_cast<double>(sensors.distance->max_distance), 1e2);
		distance.current_distance = scaled<std::uint16_t>(static_cast<double>(sensors.distance->distance), 1e2);
		distance.orientation = MAV_SENSOR_ROTATION_PITCH_270;
		distance.covariance = UINT8_MAX;
		mavlink_msg_distance_sensor_encode(SYSTEM, COMPONENT, &message, &distance);
		append(message, bytes);
	}

	mavlink_hil_sensor_t sample{};
	sample.time_usec = time_usec;
	sample.xacc = sensors.imu.acceleration.x;
	sample.yacc = sensors.imu.acceleration.y;
	sample.zacc = sensors.imu.acceleration.z;
	sample.xgyro = sensors.imu.angular_velocity.x;
	sample.ygyro = sensors.imu.angular_velocity.y;
	sample.zgyro = sensors.imu.angular_velocity.z;
	sample.fields_updated = 0b111111;

	if (sensors.magnetometer) {
		sample.xmag = sensors.magnetometer->field.x * GAUSS;
		sample.ymag = sensors.magnetometer->field.y * GAUSS;
		sample.zmag = sensors.magnetometer->field.z * GAUSS;
		sample.fields_updated |= 0b111000000;
	}

	if (sensors.barometer) {
		sample.abs_pressure = sensors.barometer->pressure * HECTOPASCAL;
		sample.temperature = sensors.barometer->temperature;
		sample.fields_updated |= 0b1101000000000;
	}

	if (sensors.airspeed) {
		sample.diff_pressure = sensors.airspeed->differential_pressure * HECTOPASCAL;
		sample.fields_updated |= 0b10000000000;
	}

	mavlink_msg_hil_sensor_encode(SYSTEM, COMPONENT, &message, &sample);
	append(message, bytes);
}

std::optional<Actuators> read_actuators(const std::uint8_t *bytes, std::size_t size)
{
	std::optional<Actuators> actuators;
	mavlink_message_t buffer{};
	mavlink_status_t parser{};

	for (std::size_t i = 0; i < size; i++) {
		mavlink_message_t message;
		mavlink_status_t status;

		if (mavlink_frame_char_buffer(&buffer, &parser, bytes[i], &message, &status) == MAVLINK_FRAMING_OK
		    && message.msgid == MAVLINK_MSG_ID_HIL_ACTUATOR_CONTROLS) {
			mavlink_hil_actuator_controls_t controls;
			mavlink_msg_hil_actuator_controls_decode(&message, &controls);
			actuators.emplace();
			actuators->time = Time{static_cast<std::int64_t>(controls.time_usec)};
			actuators->armed = (controls.mode & MAV_MODE_FLAG_SAFETY_ARMED) != 0;
			std::copy(std::begin(controls.controls), std::end(controls.controls), actuators->output.begin());
		}
	}

	return actuators;
}

} // namespace px4::sitl
