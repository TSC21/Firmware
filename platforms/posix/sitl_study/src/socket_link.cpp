/**
 * @file socket_link.cpp
 *
 * PX4 behind a socket. That is the px4 that everybody runs, with its startup script, its
 * command server and its output, plus one variable that tells it where the program is. Or it
 * is the same code as a library in this process, or a PX4 that somebody else has started.
 */

#include "failure.hpp"
#include "link.hpp"
#include "os.hpp"

#include <sitl_link.h>

#include <atomic>
#include <cstring>
#include <thread>

namespace
{

/** px4 as a library. A process can have it once, because nothing resets what PX4 keeps in static objects */
class Px4Thread final : public Runner
{
public:
	Px4Thread(const LinkOptions &options, const std::vector<std::string> &variables, const std::string &address)
	{
		static std::atomic_flag is_used = ATOMIC_FLAG_INIT;

		if (is_used.test_and_set()) {
			throw Failure{PX4_SITL_ERROR_SYSTEM, "this process has had its PX4. Each further one needs a process of its own"};
		}

		for (const std::string &variable : variables) {
			set_variable(variable);
		}

		using Run = int (*)(int, const char *, const char *, const char *);
		const Run run = reinterpret_cast<Run>(load_function(options.px4_dir + "/bin/libpx4_main", "px4_sitl_run"));
		_thread = std::thread{[this, run, options, address] {
				_result = run(static_cast<int>(options.instance), (options.px4_dir + "/etc").c_str(), options.work_dir.c_str(), address.c_str());
				_is_running = false;
			}};
	}

	~Px4Thread() override { _thread.join(); }
	bool is_running() override { return _is_running; }
	std::string how_it_ended() const override { return "PX4 has ended with result " + std::to_string(_result); }

private:
	std::thread _thread{};
	std::atomic<bool> _is_running{true};
	std::atomic<int> _result{0};
};

class SocketLink final : public Link
{
public:
	SocketLink(const LinkOptions &options, PX4Place place)
	{
		std::string address = options.address;

		if (address.rfind("fd:", 0) == 0) { // connected already
			_stream = Stream{std::stoi(address.substr(3)), options.timeout};
			return;
		}

		Listener listener{address};

		if (place != PX4Place::Elsewhere) {
			_runner = start(options, place, address);
		}

		const auto deadline = std::chrono::steady_clock::now() + options.timeout;

		while (!listener.wait(std::chrono::milliseconds(20))) {
			if (_runner && !_runner->is_running()) {
				throw Failure{PX4_SITL_ERROR_STARTUP, _runner->how_it_ended()};
			}

			if (std::chrono::steady_clock::now() > deadline) {
				throw Failure{PX4_SITL_ERROR_TIMEOUT, "PX4 has not connected to " + address};
			}
		}

		_stream = listener.accept(options.timeout);
	}

	void send(const std::vector<uint8_t> &request) override
	{
		if (!_stream.send(request.data(), request.size())) {
			fail();
		}

		_reply.clear();
	}

	bool receive(std::vector<uint8_t> &reply) override
	{
		size_t wanted = sizeof(sitl_link::Header);

		while (true) {
			if (_reply.size() >= sizeof(sitl_link::Header)) {
				sitl_link::Header header;
				std::memcpy(&header, _reply.data(), sizeof(header));
				wanted = sizeof(header) + header.size;
			}

			const size_t have = _reply.size();

			if (have == wanted) {
				reply.swap(_reply);
				return true;
			}

			size_t received = 0;
			_reply.resize(wanted);
			const Stream::Received result = _stream.receive(_reply.data() + have, wanted - have, received);
			_reply.resize(have + received);

			if (result == Stream::Received::NothingInTime) {
				return false;

			} else if (result == Stream::Received::End) {
				fail();
			}
		}
	}

private:
	static std::unique_ptr<Runner> start(const LinkOptions &options, PX4Place place, const std::string &address)
	{
		std::vector<std::string> variables = options.environment;

		if (!options.network) {
			// The startup script finds px4-rc.mavlink through PATH and takes the first one
			const std::string folder = options.work_dir + "/startup";
			write_empty_file(folder, "px4-rc.mavlink");
			variables.push_back(prepend_to_path(folder));
			variables.push_back("PX4_ROS2_MIDDLEWARE=none");
		}

		if (place == PX4Place::ThisProcess) {
			return std::make_unique<Px4Thread>(options, variables, address);
		}

		variables.push_back("PX4_SIM_HOST=" + address);
		const std::vector<std::string> arguments{"-d", "-i", std::to_string(options.instance), "-w", options.work_dir, options.px4_dir + "/etc"};
		return std::make_unique<ChildProcess>(options.px4_dir + "/bin/px4", arguments, variables, options.work_dir + "/px4.log");
	}

	[[noreturn]] void fail()
	{
		for (int i = 0; _runner && _runner->is_running() && i < 20; i++) { // the connection closes a moment before the process has ended
			std::this_thread::sleep_for(std::chrono::milliseconds(5));
		}

		throw Failure{PX4_SITL_ERROR_ENDED, _runner && !_runner->is_running() ? _runner->how_it_ended() : "PX4 has closed the connection"};
	}

	std::unique_ptr<Runner> _runner{}; ///< outlives the stream, whose end tells PX4 to end. Null: somebody else has started PX4
	Stream _stream{};
	std::vector<uint8_t> _reply{}; ///< as far as it has arrived
};

} // namespace

std::unique_ptr<Link> make_socket_link(const LinkOptions &options, PX4Place place)
{
	return std::make_unique<SocketLink>(options, place);
}
