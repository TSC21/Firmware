/**
 * @file startup_script.h
 *
 * px4 runs its startup script itself, as on Windows: without /bin/sh and
 * without a process for each command.
 */

#pragma once

#include <functional>
#include <string>

int run_startup_script_in_px4(const std::string &script, int instance, const std::function<bool()> &stop);
