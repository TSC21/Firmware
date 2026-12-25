/****************************************************************************
 *
 *   Copyright (c) 2026 PX4 Development Team. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 * 3. Neither the name PX4 nor the names of its contributors may be
 *    used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 * OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 * AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

/**
 * @file host.cpp
 *
 * The functions of px4_embed.h.
 *
 * PX4 keeps its state in static objects, which start fresh only when the code
 * is loaded. Game engines keep a plug-in loaded for the whole session, and
 * macOS never unloads a library that has thread-local variables. So the copy
 * that the program has loaded never runs PX4: for every vehicle this file
 * loads a private copy of the library and unloads it afterwards.
 */

#include "vehicle.h"

#include <algorithm>
#include <errno.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

#if defined(_WIN32)
#include <dirent.h>
#include <windows.h>
#endif

struct px4_embed {
	void *library;
	const VehicleApi *api;
	std::string file; ///< of the copy, if it has to be removed when that is unloaded
};

namespace
{

constexpr const char *copy_name = ".px4_embed-";

void set_error(char *error, size_t error_size, const std::string &text)
{
	if (error != nullptr && error_size > 0) {
		snprintf(error, error_size, "%s", text.c_str());
	}
}

/** Programs for Windows write a path with backslashes, PX4 with slashes. Windows allows neither in a name. */
std::string get_path(const char *path)
{
	std::string result{path};
#if defined(_WIN32)
	std::replace(result.begin(), result.end(), '\\', '/');
#endif
	return result;
}

bool make_folder(const std::string &path)
{
	for (size_t i = 1; i < path.size(); i++) {
		if (path[i] == '/') {
			mkdir(path.substr(0, i).c_str(), 0777); // most exist, and some cannot be created, such as //server
		}
	}

	return mkdir(path.c_str(), 0777) == 0 || errno == EEXIST;
}

#if defined(_WIN32)
/** Those of programs that have ended without px4_embed_stop(). Windows removes no file of a library that is in use. */
void remove_old_copies(const std::string &folder)
{
	DIR *const dir = opendir(folder.c_str());

	while (const dirent *const entry = (dir != nullptr) ? readdir(dir) : nullptr) {
		if (strncmp(entry->d_name, copy_name, strlen(copy_name)) == 0) {
			unlink((folder + '/' + entry->d_name).c_str());
		}
	}

	if (dir != nullptr) {
		closedir(dir);
	}
}
#endif

/**
 * Copy the file of this library into the folder and load it from there
 * @param keep leave the copy in the folder, so that debuggers and profilers find it
 * @param file gets the path of the copy if it has to be removed later
 */
void *load_copy(const std::string &folder, bool keep, std::string &file, std::string &problem)
{
	Dl_info self{};

	if (dladdr(reinterpret_cast<void *>(&px4_embed_start), &self) == 0) {
		problem = "cannot find the library file";
		return nullptr;
	}

#if defined(_WIN32)
	remove_old_copies(folder);
#endif

	std::string path = folder + '/' + copy_name + "XXXXXX";
	const int from = open(self.dli_fname, O_RDONLY);
	int to = mkstemp(&path[0]);
	bool copied = (from >= 0) && (to >= 0);
	std::vector<char> buffer(1 << 16); // several vehicles can start at the same time

	while (copied) {
		const ssize_t size = read(from, buffer.data(), buffer.size());

		if (size == 0) {
			break;
		}

		copied = (size > 0) && (write(to, buffer.data(), static_cast<size_t>(size)) == size);
	}

	if (!copied) {
		problem = std::string{"cannot copy "} + self.dli_fname + " to " + path + ": " + strerror(errno);
	}

	void *library = nullptr;

	if (copied) {
#if defined(__linux__)
		// The open file, so that nobody can put another one in its place
		const std::string open_file = "/proc/self/fd/" + std::to_string(to);
#else
		const std::string open_file = path;
		close(to); // Windows does not load a file that somebody can write to
		to = -1;
#endif
		library = dlopen(keep ? path.c_str() : open_file.c_str(), RTLD_NOW | RTLD_LOCAL);

		if (library == nullptr) {
			problem = dlerror();
		}
	}

	if (from >= 0) {
		close(from);
	}

	if (to >= 0) {
		close(to);
	}

	// Windows does not remove the file of a library that is loaded
	if (!keep && unlink(path.c_str()) != 0) {
		file = path;
	}

	return library;
}

/** Nothing of the vehicle may run any more */
void unload_copy(const px4_embed &vehicle)
{
#if defined(_WIN32)
	void *const heap = vehicle.api->get_heap();
	dlclose(vehicle.library);
	HeapDestroy(heap);
#else
	dlclose(vehicle.library);
#endif

	if (!vehicle.file.empty()) {
		unlink(vehicle.file.c_str());
	}
}

} // namespace

uint32_t px4_embed_abi(void)
{
	return PX4_EMBED_ABI;
}

int px4_embed_start(const px4_embed_config_t *config, px4_embed_t **vehicle, char *error, size_t error_size)
{
	px4_embed_config_t complete{};

	if (config == nullptr || vehicle == nullptr || config->struct_size < offsetof(px4_embed_config_t, log)
	    || config->struct_size > sizeof(complete) || config->etc_dir == nullptr || config->work_dir == nullptr) {
		set_error(error, error_size, "config needs struct_size, etc_dir and work_dir");
		return PX4_EMBED_ERROR_ARGUMENT;
	}

	memcpy(&complete, config, config->struct_size);

	if (complete.timeout_ms == 0) {
		complete.timeout_ms = 30000;
	}

	const std::string wanted_work_dir = get_path(complete.work_dir);
	char etc_dir[PATH_MAX];
	char work_dir[PATH_MAX];

	if (!make_folder(wanted_work_dir) || realpath(wanted_work_dir.c_str(), work_dir) == nullptr) {
		set_error(error, error_size, std::string{"cannot create "} + complete.work_dir + ": " + strerror(errno));
		return PX4_EMBED_ERROR_SYSTEM;
	}

	if (realpath(get_path(complete.etc_dir).c_str(), etc_dir) == nullptr) {
		set_error(error, error_size, std::string{"cannot open "} + complete.etc_dir + ": " + strerror(errno));
		return PX4_EMBED_ERROR_ARGUMENT;
	}

	complete.etc_dir = etc_dir;
	complete.work_dir = work_dir;

	bool keep = false;

	for (const char *const *variable = complete.environment; variable && *variable; variable++) {
		keep |= strcmp(*variable, "PX4_EMBED_KEEP_COPY=1") == 0;
	}

	std::string file;
	std::string problem;
	void *library = load_copy(work_dir, keep, file, problem);

	if (library == nullptr) {
		set_error(error, error_size, problem);
		return PX4_EMBED_ERROR_SYSTEM;
	}

	const VehicleApi *api = static_cast<const VehicleApi *>(dlsym(library, "px4_embed_vehicle"));
	const px4_embed loaded{library, api, file};
	const int ret = api->start(complete, error, error_size);

	if (ret == PX4_EMBED_OK) {
		*vehicle = new px4_embed{loaded};

	} else if (api->stop() == PX4_EMBED_OK) {
		unload_copy(loaded);
	}

	return ret;
}

int px4_embed_step(px4_embed_t *vehicle, const uint8_t *input, size_t input_size, uint8_t *output, size_t *output_size)
{
	return vehicle ? vehicle->api->step(input, input_size, output, output_size) : PX4_EMBED_ERROR_ARGUMENT;
}

int px4_embed_command(px4_embed_t *vehicle, const char *command, uint32_t timeout_ms, int *result)
{
	return (vehicle && command) ? vehicle->api->command(command, timeout_ms, result) : PX4_EMBED_ERROR_ARGUMENT;
}

int px4_embed_begin(px4_embed_t *vehicle, const uint8_t *request, size_t size)
{
	return vehicle ? vehicle->api->begin(request, size) : PX4_EMBED_ERROR_ARGUMENT;
}

int px4_embed_end(px4_embed_t *vehicle, uint32_t timeout_ms, const uint8_t **reply, size_t *size)
{
	return vehicle ? vehicle->api->end(timeout_ms, reply, size) : PX4_EMBED_ERROR_ARGUMENT;
}

int px4_embed_stop(px4_embed_t *vehicle)
{
	if (vehicle == nullptr) {
		return PX4_EMBED_ERROR_ARGUMENT;
	}

	const int ret = vehicle->api->stop();

	if (ret == PX4_EMBED_OK) {
		unload_copy(*vehicle);
	}

	delete vehicle;
	return ret;
}
