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
 * @file vehicle.h
 *
 * The PX4 side of the library. It exists once in every copy of the library,
 * which is why host.cpp loads a copy for each vehicle.
 */

#pragma once

#include "px4_embed.h"

struct VehicleApi {
	int (*start)(const px4_embed_config_t &config, char *error, size_t error_size);
	int (*step)(const uint8_t *input, size_t input_size, uint8_t *output, size_t *output_size);
	int (*command)(const char *command, uint32_t timeout_ms, int *result);
	int (*begin)(const uint8_t *request, size_t size);
	int (*end)(uint32_t timeout_ms, const uint8_t **reply, size_t *size);
	/** @return PX4_EMBED_OK if no thread of PX4 is left, so that the library can be unloaded */
	int (*stop)();
#if defined(_WIN32)
	/** @return the handle of the heap with all memory of this copy, see memory_windows.cpp */
	void *(*get_heap)();
#endif
};

extern "C" PX4_EMBED_API const VehicleApi px4_embed_vehicle;

#if defined(_WIN32)
void *get_heap();
#endif
