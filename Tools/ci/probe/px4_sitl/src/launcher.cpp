#include "launcher.hpp"

#include <atomic>
#include <cstdlib>
#include <thread>

#if !defined(_WIN32)
#include <dlfcn.h>
#endif

namespace px4::sitl
{

namespace
{

class ProcessLauncher : public Launcher
{
public:
	bool start(const ProcessConfig &config, std::string &error) override { return _process.start(config, error); }
	std::optional<std::string> wait(std::chrono::milliseconds timeout) override { return _process.wait(timeout); }
	void kill() override { _process.kill(); }

private:
	Process _process;
};

/** PX4 keeps its folder, output and variables for the whole process, and its static objects cannot start a second time */
class LibraryLauncher : public Launcher
{
public:
	bool start(const ProcessConfig &config, std::string &error) override
	{
#if defined(_WIN32)
		(void)config;
		error = "not part of the prototype";
		return false;
#else

		if (_used.exchange(true)) {
			error = "PX4 can run only once in a process";
			return false;
		}

		for (const auto &[name, value] : config.environment) {
			::setenv(name.c_str(), value.c_str(), 1);
		}

		::setenv("PX4_SIM_STEP_FD", std::to_string(config.descriptor).c_str(), 1);

		// An app links PX4 in. Here it is a library, so that the examples can do both
		void *library = ::dlopen(config.program.c_str(), RTLD_NOW | RTLD_LOCAL);
		using Main = int (*)(int, char **);
		const auto px4_main = library ? reinterpret_cast<Main>(::dlsym(library, "px4_sitl_main")) : nullptr;

		if (px4_main == nullptr) {
			error = ::dlerror();
			return false;
		}

		// The startup script looks for px4-alias.sh next to the px4 program
		static std::vector<std::string> texts{(std::filesystem::path{config.arguments.back()}.parent_path() / "bin/px4").string()};
		texts.insert(texts.end(), config.arguments.begin(), config.arguments.end());
		std::thread{[px4_main] {
				std::vector<char *> arguments;

				for (std::string &text : texts) { arguments.push_back(text.data()); }

				const int argc = static_cast<int>(arguments.size());
				arguments.push_back(nullptr);
				_result = px4_main(argc, arguments.data());
				_ended = true;
			}}.detach();
		return true;
#endif
	}

	std::optional<std::string> wait(std::chrono::milliseconds timeout) override
	{
		for (const auto end = std::chrono::steady_clock::now() + timeout; !_ended;) {
			if (std::chrono::steady_clock::now() >= end) { return std::nullopt; }

			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}

		return "return value " + std::to_string(_result);
	}

	void kill() override {} // nobody can. Its threads wait for the next step and use no processor time

private:
	static std::atomic<bool> _used, _ended;
	static std::atomic<int> _result;
};

std::atomic<bool> LibraryLauncher::_used{false};
std::atomic<bool> LibraryLauncher::_ended{false};
std::atomic<int> LibraryLauncher::_result{0};

class NoLauncher : public Launcher
{
public:
	bool start(const ProcessConfig &, std::string &) override { return true; }
	std::optional<std::string> wait(std::chrono::milliseconds timeout) override { std::this_thread::sleep_for(timeout); return std::nullopt; }
	void kill() override {}
};

} // namespace

std::unique_ptr<Launcher> launch_process() { return std::make_unique<ProcessLauncher>(); }
std::unique_ptr<Launcher> launch_library() { return std::make_unique<LibraryLauncher>(); }
std::unique_ptr<Launcher> launch_nothing() { return std::make_unique<NoLauncher>(); }

} // namespace px4::sitl
