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
 * @file path.cpp
 *
 * Translation of paths, the working directory, and the functions that only look at a path.
 */

#include "path.h"
#include "descriptor.h"
#include "wait.h"

#include <px4_posix/files.h>

#include <fcntl.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <string_view>

#include <userenv.h>

namespace px4_posix
{

namespace
{

/** The longest name of a file on NTFS, in UTF-16 units. */
constexpr size_t kLongestName = 255;

/** SetCurrentDirectoryW() takes no more, and in a longer one CreateProcessW() fails. */
constexpr size_t kLongestFolder = MAX_PATH - 2;

bool is_separator(wchar_t c) { return c == L'/' || c == L'\\'; }

bool is_forbidden(wchar_t c) { return c < 32 || wcschr(L"<>:\"|?*", c) != nullptr; }

/** "C:" at the start of a path, but not "C:name": a file cannot have a colon in its name. */
bool is_drive(const wchar_t *path)
{
	const wchar_t letter = path[0] | 0x20;
	return letter >= L'a' && letter <= L'z' && path[1] == L':' && (path[2] == L'\0' || is_separator(path[2]));
}

/** Calls a function of Windows that returns the length it needs if the buffer is too small. */
template<typename Function>
std::wstring text_of(Function function)
{
	std::wstring text(MAX_PATH, L'\0');

	while (true) {
		const DWORD length = function(&text[0], static_cast<DWORD>(text.size()));

		if (length < text.size()) {
			text.resize(length); // 0 if the function failed
			return text;
		}

		text.resize(length + 1);
	}
}

/** The length of \\?\C:\ or \\?\UNC\server\share\ at the start of a name. ".." does not leave it. */
size_t root_length(const std::wstring &name)
{
	if (name.compare(0, 8, L"\\\\?\\UNC\\") != 0) {
		return 7;
	}

	const size_t server = name.find(L'\\', 8);
	const size_t share = server == std::wstring::npos ? server : name.find(L'\\', server + 1);
	return share == std::wstring::npos ? name.size() : share + 1;
}

/** Takes the drive or the server off an absolute path. False if the path has neither. */
bool take_root(const wchar_t *&rest, std::wstring &root)
{
	if (is_drive(rest)) {
		root.assign(L"\\\\?\\").append(rest, 2).append(L"\\");
		rest += 2;
		return true;
	}

	if (!is_separator(rest[0]) || !is_separator(rest[1]) || rest[2] == L'\0' || is_separator(rest[2])) {
		return false;
	}

	root = L"\\\\?\\UNC\\";

	for (int part = 0; part < 2; part++) { // the server and its share
		while (is_separator(*rest)) { rest++; }

		while (*rest != L'\0' && !is_separator(*rest)) { root += *rest++; }

		root += L'\\';
	}

	return true;
}

/** The working directory in the form of Path::name. */
std::wstring working_folder()
{
	const std::wstring current = text_of([](wchar_t *text, DWORD size) { return GetCurrentDirectoryW(size, text); });
	const wchar_t *rest = current.c_str();
	std::wstring name;

	if (!take_root(rest, name)) {
		return current; // the program that started this one gave it a folder in the form of Path::name
	}

	while (is_separator(*rest)) { rest++; }

	name += rest;

	if (name.size() > root_length(name) && name.back() == L'\\') {
		name.pop_back();
	}

	return name;
}

/** What /tmp stands for, see path.h. */
const std::wstring &temporary_folder()
{
	static const std::wstring folder = [] {
		wchar_t profile[MAX_PATH] {};
		DWORD size = MAX_PATH;
		HANDLE token = nullptr;

		if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
		{
			GetUserProfileDirectoryW(token, profile, &size);
			CloseHandle(token);
		}

		std::wstring name(profile);

		for (const wchar_t *part : {L"\\AppData", L"\\Local", L"\\Temp"})
		{
			name += part;
			CreateDirectoryW(name.c_str(), nullptr); // an account that never logged on has none yet
		}

		return name;
	}();
	return folder;
}

/** Goes to the parent folder. A link is left through the real parent of the folder it leads to. */
bool leave_folder(std::wstring &name)
{
	if (name.size() <= root_length(name)) {
		return true; // the root folder is its own parent
	}

	const DWORD attributes = GetFileAttributesW(name.c_str());

	if (attributes == INVALID_FILE_ATTRIBUTES) {
		fail_path(name, GetLastError());
		return false;
	}

	if (!(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
		errno = ENOTDIR;
		return false;
	}

	if (attributes & FILE_ATTRIBUTE_REPARSE_POINT) {
		const Handle folder = open_existing(name, 0);

		if (!folder) {
			fail_path(name, GetLastError());
			return false;
		}

		const std::wstring real_name = final_name(folder.get());

		if (!real_name.empty()) {
			name = real_name;
		}
	}

	name.resize(std::max(name.rfind(L'\\'), root_length(name)));
	return true;
}

/** The folder that a relative path starts from, in the form of Path::name. */
bool start_folder(int descriptor, std::wstring &name)
{
	if (descriptor == AT_FDCWD) {
		name = working_folder();
		return true;
	}

	const Reference<Object> object = find(descriptor);

	if (!object) {
		return false;
	}

	if (object->kind != Kind::directory) {
		errno = ENOTDIR;
		return false;
	}

	name = final_name(object->handle());

	if (name.empty()) {
		fail_windows();
		return false;
	}

	return true;
}

} // namespace

bool to_wide(const char *text, std::wstring &wide)
{
	const int length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, nullptr, 0);

	if (length == 0) {
		return false;
	}

	wide.resize(static_cast<size_t>(length));
	MultiByteToWideChar(CP_UTF8, 0, text, -1, &wide[0], length);
	wide.pop_back(); // the terminator
	return true;
}

std::string to_utf8(const wchar_t *wide, size_t length)
{
	const int units = static_cast<int>(length);
	std::string text(static_cast<size_t>(WideCharToMultiByte(CP_UTF8, 0, wide, units, nullptr, 0, nullptr, nullptr)), '\0');
	WideCharToMultiByte(CP_UTF8, 0, wide, units, &text[0], static_cast<int>(text.size()), nullptr, nullptr);
	return text;
}

std::string to_posix(std::wstring name)
{
	if (name.compare(0, 8, L"\\\\?\\UNC\\") == 0) {
		name.replace(0, 8, L"\\\\");

	} else if (name.compare(0, 4, L"\\\\?\\") == 0) {
		name.erase(0, 4);
	}

	std::replace(name.begin(), name.end(), L'\\', L'/');
	return to_utf8(name);
}

bool translate(int folder, const char *path, Path &result, Purpose purpose)
{
	if (path == nullptr || *path == '\0') {
		errno = path ? ENOENT : EFAULT;
		return false;
	}

	if (strlen(path) >= PATH_MAX) {
		errno = ENAMETOOLONG;
		return false;
	}

	result.is_folder = false;

	if (strcmp(path, "/dev/null") == 0) {
		result.name = L"\\\\.\\NUL";
		return true;
	}

	std::wstring wide;

	if (!to_wide(path, wide)) {
		errno = purpose == Purpose::create ? EILSEQ : ENOENT;
		return false;
	}

	const wchar_t *rest = wide.c_str();

	if (is_separator(rest[0]) && is_separator(rest[1]) && (rest[2] == L'.' || rest[2] == L'?') && is_separator(rest[3])) {
		// A name in the form of Windows, such as \\.\pipe\name, stays as it is
		std::replace(wide.begin(), wide.end(), L'/', L'\\');
		result.name = wide;
		return true;
	}

	if (wide.compare(0, 4, L"/tmp") == 0 && (wide.size() == 4 || is_separator(wide[4]))) {
		wide.replace(0, 4, temporary_folder());
		rest = wide.c_str();
	}

	if (!take_root(rest, result.name)) {
		if (is_separator(*rest)) {
			result.name = working_folder();
			result.name.resize(root_length(result.name));

		} else if (!start_folder(folder, result.name)) {
			return false;
		}
	}

	while (*rest != L'\0') {
		if (is_separator(*rest)) {
			rest++;
			continue;
		}

		size_t length = 0;

		while (rest[length] != L'\0' && !is_separator(rest[length])) { length++; }

		const std::wstring_view name(rest, length);
		rest += length;
		result.is_folder = *rest != L'\0' || name == L"." || name == L"..";

		if (name == L".") {
			continue;
		}

		if (name == L"..") {
			if (!leave_folder(result.name)) {
				return false;
			}

			continue;
		}

		if (length > kLongestName) {
			errno = ENAMETOOLONG;
			return false;
		}

		if (std::any_of(name.begin(), name.end(), is_forbidden)) {
			errno = purpose == Purpose::create ? EILSEQ : ENOENT;
			return false;
		}

		if (result.name.back() != L'\\') {
			result.name += L'\\';
		}

		result.name.append(name.data(), length);
	}

	return true;
}

int fail_path(const std::wstring &name, DWORD error)
{
	if (error != ERROR_PATH_NOT_FOUND) {
		return fail_windows(error);
	}

	// The first folder that exists above the file, if it is one
	for (size_t end = name.rfind(L'\\'); end != std::wstring::npos && end >= root_length(name); end = name.rfind(L'\\', end - 1)) {
		const DWORD attributes = GetFileAttributesW(name.substr(0, end).c_str());

		if (attributes != INVALID_FILE_ATTRIBUTES) {
			return fail(attributes & FILE_ATTRIBUTE_DIRECTORY ? ENOENT : ENOTDIR);
		}
	}

	return fail(ENOENT);
}

bool is_worth_another_try(int attempt)
{
	constexpr int kAttempts = 11;

	if (GetLastError() != ERROR_SHARING_VIOLATION || attempt >= kAttempts) {
		return false;
	}

	wait_for(nullptr, 0, deadline_after((int64_t{1} << attempt) * 1000000), Restart::allowed);
	return true;
}

Handle open_existing(const std::wstring &name, DWORD access, bool follow_link)
{
	const DWORD flags = FILE_FLAG_BACKUP_SEMANTICS | (follow_link ? 0 : FILE_FLAG_OPEN_REPARSE_POINT);

	for (int attempt = 0; ; attempt++) {
		const HANDLE handle = CreateFileW(name.c_str(), access, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
						  OPEN_EXISTING, flags, nullptr);

		if (handle != INVALID_HANDLE_VALUE || !is_worth_another_try(attempt)) {
			return Handle(handle);
		}
	}
}

std::wstring final_name(HANDLE handle)
{
	std::wstring name = text_of([handle](wchar_t *text, DWORD size) {
		return GetFinalPathNameByHandleW(handle, text, size, FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
	});

	if (name.size() > root_length(name) && name.back() == L'\\') {
		name.pop_back();
	}

	return name;
}

} // namespace px4_posix

using namespace px4_posix;

/** Makes a folder the working directory. @param name the path that led to it */
static int change_folder(const std::wstring &name, HANDLE folder)
{
	BY_HANDLE_FILE_INFORMATION information;

	if (!GetFileInformationByHandle(folder, &information)) {
		return fail_windows();
	}

	if (!(information.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
		return fail(ENOTDIR);
	}

	// Without links, so that getcwd() has none and ".." leads to the real parent. A folder on a
	// mapped drive keeps its drive letter, because cmd.exe does not start in //server/share
	std::wstring real_name = final_name(folder);

	if (real_name.empty() || (real_name.compare(0, 8, L"\\\\?\\UNC\\") == 0 && name.compare(0, 8, L"\\\\?\\UNC\\") != 0)) {
		real_name = name;
	}

	const std::string path = to_posix(real_name);
	to_wide(path.c_str(), real_name);

	if (real_name.size() > kLongestFolder) {
		return fail(ENAMETOOLONG);
	}

	return SetCurrentDirectoryW(real_name.c_str()) ? 0 : fail_windows();
}

int px4_posix_chdir(const char *path)
{
	Path folder;

	if (!translate(AT_FDCWD, path, folder)) {
		return -1;
	}

	const Handle handle = open_existing(folder.name, 0);
	return handle ? change_folder(folder.name, handle.get()) : fail_path(folder);
}

int px4_posix_fchdir(int fd)
{
	const Reference<Object> object = find(fd);

	if (!object) {
		return -1;
	}

	if (object->kind != Kind::directory) {
		return fail(ENOTDIR);
	}

	return change_folder(final_name(object->handle()), object->handle());
}

/** Copies a result to the caller's buffer, or to a new one if there is none. */
static char *give_text(const std::string &text, char *buffer, size_t size, int too_small)
{
	if (size <= text.size()) {
		errno = too_small;
		return nullptr;
	}

	if (buffer == nullptr) {
		buffer = static_cast<char *>(malloc(size));

		if (buffer == nullptr) {
			errno = ENOMEM;
			return nullptr;
		}
	}

	memcpy(buffer, text.c_str(), text.size() + 1);
	return buffer;
}

char *px4_posix_getcwd(char *buffer, size_t size)
{
	const std::string path = to_posix(working_folder());

	if (size == 0) {
		if (buffer != nullptr) {
			errno = EINVAL;
			return nullptr;
		}

		size = path.size() + 1; // as on Linux and macOS: as much as it takes
	}

	return give_text(path, buffer, size, ERANGE);
}

char *px4_posix_realpath(const char *path, char *resolved)
{
	Path file;

	if (path == nullptr) {
		errno = EINVAL;
		return nullptr;
	}

	if (!translate(AT_FDCWD, path, file)) {
		return nullptr;
	}

	if (file.name.compare(0, 4, L"\\\\.\\") == 0) {
		return give_text(path, resolved, PATH_MAX, ENAMETOOLONG); // a device
	}

	const Handle handle = open_existing(file.name, 0);
	BY_HANDLE_FILE_INFORMATION information;

	if (!handle || !GetFileInformationByHandle(handle.get(), &information)) {
		fail_path(file);
		return nullptr;
	}

	if (file.is_folder && !(information.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
		errno = ENOTDIR;
		return nullptr;
	}

	const std::wstring name = final_name(handle.get());
	return give_text(to_posix(name.empty() ? file.name : name), resolved, PATH_MAX, ENAMETOOLONG);
}
