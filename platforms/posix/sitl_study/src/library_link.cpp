/**
 * @file library_link.cpp
 *
 * PX4 inside of this process: the library of platforms/posix/embed
 */

#include "failure.hpp"
#include "link.hpp"

#include <px4_embed.h>

#include <cstdlib>

#include <dlfcn.h>

namespace
{

/** The functions of the library, looked up once for the process */
struct Px4Library {
	explicit Px4Library(const std::string &px4_dir)
	{
#if defined(__APPLE__)
		const std::string path = px4_dir + "/bin/libpx4_embed.dylib";
#else
		const std::string path = px4_dir + "/bin/libpx4_embed.so";
#endif
		void *library = dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);

		if (library == nullptr) {
			throw Failure{PX4_SITL_ERROR_SYSTEM, dlerror()};
		}

		find(library, "px4_embed_start", start);
		find(library, "px4_embed_begin", begin);
		find(library, "px4_embed_end", end);
		find(library, "px4_embed_stop", stop);
	}

	template<typename Function>
	static void find(void *library, const char *name, Function &function)
	{
		function = reinterpret_cast<Function>(dlsym(library, name));

		if (function == nullptr) {
			throw Failure{PX4_SITL_ERROR_SYSTEM, dlerror()};
		}
	}

	decltype(&px4_embed_start) start;
	decltype(&px4_embed_begin) begin;
	decltype(&px4_embed_end) end;
	decltype(&px4_embed_stop) stop;
};

class LibraryLink final : public Link
{
public:
	explicit LibraryLink(const LinkOptions &options) :
		_px4(library(options.px4_dir)),
		_timeout_ms(static_cast<uint32_t>(options.timeout.count()))
	{
		const std::string etc = options.px4_dir + "/etc";
		std::vector<const char *> environment;

		for (const std::string &variable : options.environment) {
			environment.push_back(variable.c_str());
		}

		if (std::getenv("PX4_SITL_KEEP_COPY") != nullptr) {
			environment.push_back("PX4_EMBED_KEEP_COPY=1"); // loads the copy by its name, not as /proc/self/fd/N
		}

		environment.push_back(nullptr);

		px4_embed_config_t config{};
		config.struct_size = sizeof(config);
		config.instance = options.instance;
		config.etc_dir = etc.c_str();
		config.work_dir = options.work_dir.c_str();
		config.environment = environment.data();
		config.timeout_ms = _timeout_ms;
		config.network = options.network;
		char error[300] = "";

		if (const int ret = _px4.start(&config, &_vehicle, error, sizeof(error))) {
			throw Failure{ret == PX4_EMBED_ERROR_STARTUP ? PX4_SITL_ERROR_STARTUP : PX4_SITL_ERROR_SYSTEM, error};
		}
	}

	~LibraryLink() override { _px4.stop(_vehicle); }

	void send(const std::vector<uint8_t> &request) override
	{
		check(_px4.begin(_vehicle, request.data(), request.size()));
	}

	bool receive(std::vector<uint8_t> &reply) override
	{
		const uint8_t *data;
		size_t size;
		const int ret = _px4.end(_vehicle, _timeout_ms, &data, &size);

		if (ret == PX4_EMBED_ERROR_TIMEOUT) {
			return false;
		}

		check(ret);
		reply.assign(data, data + size);
		return true;
	}

private:
	static const Px4Library &library(const std::string &px4_dir)
	{
		static const Px4Library loaded{px4_dir};
		return loaded;
	}

	static void check(int ret)
	{
		if (ret == PX4_EMBED_ERROR_ENDED) {
			throw Failure{PX4_SITL_ERROR_ENDED, "PX4 has ended"};
		}

		if (ret != PX4_EMBED_OK) {
			throw Failure{PX4_SITL_ERROR_ARGUMENT, "PX4 has refused the request"};
		}
	}

	const Px4Library &_px4;
	uint32_t _timeout_ms;
	px4_embed_t *_vehicle{nullptr};
};

} // namespace

std::unique_ptr<Link> make_library_link(const LinkOptions &options)
{
	return std::make_unique<LibraryLink>(options);
}
