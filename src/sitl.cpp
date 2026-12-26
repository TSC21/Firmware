/**
 * @file sitl.cpp
 *
 * The functions of px4/sitl.h: what has to hold for each of them, and nothing else
 */

#include "instance.hpp"

#include "os.hpp"

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <filesystem>

/** One thread at a time, no exception gets out, and the reason of a failure stays in the object */
template<typename Function>
static px4_sitl_status_t guard(px4_sitl_t *sitl, Function function)
{
	if (sitl == nullptr) {
		return PX4_SITL_ERROR_ARGUMENT;
	}

	if (sitl->is_in_use.test_and_set(std::memory_order_acquire)) {
		return PX4_SITL_ERROR_BUSY; // not in sitl->error, which belongs to the other thread
	}

	px4_sitl_status_t status = PX4_SITL_OK;

	try {
		status = function();

	} catch (const Failure &failure) {
		status = failure.status;
		sitl->error = failure.what();

		if (status == PX4_SITL_ERROR_ENDED) {
			sitl->set_ended(sitl->error);
		}

	} catch (const std::out_of_range &) {
		status = PX4_SITL_ERROR_ARGUMENT;
		sitl->error = "no such subscription, publication or request";

	} catch (const std::exception &exception) {
		status = PX4_SITL_ERROR_SYSTEM;
		sitl->error = exception.what();
	}

	sitl->is_in_use.clear(std::memory_order_release);
	return status;
}

static void need(bool condition, const char *text)
{
	if (!condition) {
		throw Failure{PX4_SITL_ERROR_ARGUMENT, text};
	}
}

/*
 * Programs and this library have their own age. New members are added at the end, and zero means "as before" for each of them.
 */

static constexpr size_t OPTIONS_OF_VERSION_1 = offsetof(px4_sitl_options_t, address) + sizeof(const char *);
static constexpr size_t SENSORS_OF_VERSION_1 = offsetof(px4_sitl_sensors_t, satellites) + sizeof(uint32_t);
static constexpr size_t OUTPUTS_OF_VERSION_1 = offsetof(px4_sitl_outputs_t, actuator) + sizeof(float[16]);

// A new member in what is padding today would be ignored without a word
static_assert(sizeof(px4_sitl_options_t) == offsetof(px4_sitl_options_t, address) + sizeof(const char *), "padding at the end");
static_assert(sizeof(px4_sitl_sensors_t) == offsetof(px4_sitl_sensors_t, satellites) + sizeof(uint32_t), "padding at the end");
static_assert(sizeof(px4_sitl_outputs_t) == offsetof(px4_sitl_outputs_t, actuator) + sizeof(float[16]), "padding at the end");

static uint32_t check_size(const void *given, size_t smallest)
{
	uint32_t size = 0;
	std::memcpy(&size, given, sizeof(size));
	need(size >= smallest && size <= 4096, "struct_size is missing");
	return size;
}

/** What an older program does not know is zero here, and what a newer one knows has to be zero there */
template<typename Struct>
static Struct take(const uint8_t *given, uint32_t size)
{
	Struct result{};
	std::memcpy(&result, given, std::min<size_t>(size, sizeof(Struct)));
	need(size <= sizeof(Struct) || std::all_of(given + sizeof(Struct), given + size, [](uint8_t byte) { return byte == 0; }),
	"the program asks for something that this version of the library does not have");
	return result;
}

uint32_t px4_sitl_api_version(void) { return PX4_SITL_API_VERSION; }

px4_sitl_status_t px4_sitl_start(const px4_sitl_options_t *options, px4_sitl_t **sitl)
{
	if (sitl == nullptr) {
		return PX4_SITL_ERROR_ARGUMENT;
	}

	*sitl = new (std::nothrow) px4_sitl{};
	return guard(*sitl, [&] {
		need(options != nullptr, "options are missing");
		auto complete = take<px4_sitl_options_t>(reinterpret_cast<const uint8_t *>(options), check_size(options, OPTIONS_OF_VERSION_1));
		need(complete.model &&complete.work_dir && *complete.work_dir &&complete.where <= PX4_SITL_ATTACH,
		     "options need model, work_dir and a value of where that exists");
		const std::filesystem::path wanted = std::filesystem::absolute(std::filesystem::u8path(complete.work_dir));
		std::filesystem::create_directories(wanted); // throws with the reason
		const std::string work_dir = std::filesystem::canonical(wanted).generic_u8string();
		const std::string px4_dir = std::filesystem::absolute(std::filesystem::u8path(complete.px4_dir ? complete.px4_dir : find_own_folder() + "/.."))
		.generic_u8string(); // PX4 works in another folder
		complete.work_dir = work_dir.c_str();
		complete.px4_dir = px4_dir.c_str();
		complete.timeout_ms = complete.timeout_ms ? complete.timeout_ms : 30000;
		(*sitl)->start(complete);
		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_stop(px4_sitl_t *sitl)
{
	return guard(sitl, [&] { sitl->stop(); return PX4_SITL_OK; });
}

void px4_sitl_free(px4_sitl_t *sitl) { delete sitl; }

const char *px4_sitl_error(const px4_sitl_t *sitl) { return sitl ? sitl->error.c_str() : "there is no PX4"; }

px4_sitl_status_t px4_sitl_step_begin(px4_sitl_t *sitl, const px4_sitl_sensors_t *sensors, uint32_t count)
{
	return guard(sitl, [&] {
		need(sensors != nullptr || count == 0, "sensors are missing");
		std::vector<px4_sitl_sensors_t> all;

		for (uint32_t i = 0; i < count; i++)   // the distance between two of them is the size that the program knows
		{
			const uint32_t size = check_size(sensors, SENSORS_OF_VERSION_1);
			all.push_back(take<px4_sitl_sensors_t>(reinterpret_cast<const uint8_t *>(sensors) + i * size_t{size}, size));
		}

		sitl->begin_step(all);
		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_step_end(px4_sitl_t *sitl, px4_sitl_outputs_t *outputs)
{
	return guard(sitl, [&] {
		const uint32_t size = outputs ? check_size(outputs, OUTPUTS_OF_VERSION_1) : 0;
		px4_sitl_outputs_t result = sitl->end_step();

		if (outputs != nullptr)
		{
			result.struct_size = size;
			std::memset(outputs, 0, size);
			std::memcpy(outputs, &result, std::min<size_t>(size, sizeof(result)));
		}

		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_subscribe(px4_sitl_t *sitl, const px4_topic_t *topic, uint32_t instance, uint32_t *subscription)
{
	return guard(sitl, [&] {
		need(topic &&subscription, "topic or subscription is missing");
		*subscription = sitl->open_topic(*topic, Topics::Direction::FromPx4, instance);
		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_advertise(px4_sitl_t *sitl, const px4_topic_t *topic, uint32_t instance, uint32_t *publication)
{
	return guard(sitl, [&] {
		need(topic &&publication, "topic or publication is missing");
		*publication = sitl->open_topic(*topic, Topics::Direction::ToPx4, instance);
		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_read(px4_sitl_t *sitl, uint32_t subscription, void *message, size_t size)
{
	return guard(sitl, [&] {
		need(message != nullptr, "message is missing");
		return sitl->read(subscription, message, size) ? PX4_SITL_OK : PX4_SITL_NOTHING_NEW;
	});
}

px4_sitl_status_t px4_sitl_publish(px4_sitl_t *sitl, uint32_t publication, const void *message, size_t size)
{
	return guard(sitl, [&] {
		need(message != nullptr, "message is missing");
		sitl->publish(publication, message, size);
		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_topic_fields(px4_sitl_t *sitl, const char *name, const char **fields)
{
	return guard(sitl, [&] {
		need(name &&fields, "name or fields is missing");
		*fields = sitl->topic_fields(name);
		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_get_parameter(px4_sitl_t *sitl, const char *name, px4_sitl_value_t *value)
{
	return guard(sitl, [&] {
		need(name &&value, "name or value is missing");
		*value = sitl->parameter(name, nullptr);
		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_set_parameter(px4_sitl_t *sitl, const char *name, const px4_sitl_value_t *value)
{
	return guard(sitl, [&] {
		need(name &&value, "name or value is missing");
		sitl->parameter(name, value);
		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_command(px4_sitl_t *sitl, uint32_t command, const double parameters[7], uint32_t *request)
{
	return guard(sitl, [&] {
		need(parameters &&request, "parameters or request is missing");
		double all[7];
		std::copy(parameters, parameters + 7, all);
		*request = sitl->command(command, all);
		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_takeoff(px4_sitl_t *sitl, uint32_t *request)
{
	return guard(sitl, [&] {
		need(request != nullptr, "request is missing");
		*request = sitl->takeoff();
		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_shell(px4_sitl_t *sitl, const char *line, uint32_t *request)
{
	return guard(sitl, [&] {
		need(line &&request, "line or request is missing");
		*request = sitl->shell(line);
		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_result(px4_sitl_t *sitl, uint32_t request, int32_t *result, const char **text)
{
	return guard(sitl, [&] {
		const Requests::Request &asked = sitl->request(request);

		if (result != nullptr)
		{
			*result = asked.result;
		}

		if (text != nullptr)
		{
			*text = asked.text.c_str();
		}

		return PX4_SITL_OK;
	});
}

px4_sitl_status_t px4_sitl_log(px4_sitl_t *sitl, const char **text)
{
	return guard(sitl, [&] {
		need(text != nullptr, "text is missing");
		*text = sitl->log();
		return PX4_SITL_OK;
	});
}
