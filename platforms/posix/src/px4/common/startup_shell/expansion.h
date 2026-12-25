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
 * @file expansion.h
 *
 * Word expansions (XCU 2.6) and patterns (XCU 2.14).
 */

#pragma once

#include "interpreter.h"

#include <cstdint>

namespace px4_shell
{

/** Where a character comes from. It decides what the later expansions do with it. */
enum Origin : char {
	Written = 'w',  ///< in the script, without quotes
	Quoted = 'q',
	Result = 'r',   ///< of an expansion, without quotes: field splitting applies
};

struct Field {
	void add(const std::string &characters, Origin origin)
	{
		text += characters;
		origins.append(characters.size(), origin);
	}

	std::string text;
	std::string origins; ///< one for each character
};

/** All expansions: a word becomes any number of fields. */
void expand_fields(Interpreter &shell, const Word &word, Words &result);

/** Without field splitting and pathname expansion: a word becomes one text. */
std::string expand_text(Interpreter &shell, const Word &word, bool assignment = false);

/** The same, as a pattern for matches(). */
std::string expand_pattern(Interpreter &shell, const Word &word);

bool matches(const std::string &pattern, const std::string &text);

/**
 * Field splitting (XCU 2.6.5).
 *
 * @param maximum  the number of fields for the read utility, whose last one takes the rest. 0 is no limit
 */
std::vector<Field> split(Interpreter &shell, const Field &field, size_t maximum = 0);

/** Arithmetic expansion (XCU 2.6.4) with integers of 64 bits. Returns false after an error. */
bool calculate(Interpreter &shell, const std::string &expression, int64_t &result);

/** Converts an integer that can have white space around it. Returns false if the text is something else. */
bool parse_integer(const std::string &text, int base, int64_t &value);

} // namespace px4_shell
