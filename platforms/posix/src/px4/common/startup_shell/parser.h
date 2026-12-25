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
 * @file parser.h
 *
 * Makes the syntax tree of a script from its tokens, after the grammar in XCU 2.10.2.
 */

#pragma once

#include "lexer.h"

#include <map>
#include <utility>

namespace px4_shell
{

using Aliases = std::map<std::string, std::string>;

class Parser : public Lexer
{
public:
	/** @param line  the number of the first line, for messages */
	Parser(std::string text, const Aliases &aliases, int line = 1) : Lexer(std::move(text), line), _aliases(aliases) {}

	/**
	 * Reads the next complete command, which has to run before the one after it is read: it can change the aliases.
	 *
	 * @return null at the end of the text and after a problem
	 */
	CommandPointer next_command();

	using Lexer::read_document;

private:
	using NewCommand = std::shared_ptr<Command>;

	CommandPointer read_commands(bool parenthesized) override;

	void advance() { _token = read_token(); }
	void skip_newlines();
	void replace_aliases();
	bool accept(const char *text);
	void expect(bool found);
	void unexpected();
	NewCommand start(Command::Type type) const;

	// The productions of the grammar, except those that are only a list of alternatives or a repetition
	NewCommand list(bool one_line);
	CommandPointer compound_list();
	CommandPointer and_or();
	CommandPointer pipeline();
	CommandPointer pipe_sequence();
	CommandPointer command();
	NewCommand compound_command();
	NewCommand if_clause();
	NewCommand while_clause(Command::Type type);
	NewCommand for_clause();
	NewCommand case_clause();
	CaseItem case_item();
	CommandPointer do_group();
	NewCommand simple_command();
	NewCommand function_definition(const std::string &name);
	bool io_redirect(Command &command);

	const Aliases &_aliases;
	Token _token; ///< the next one that no production has used yet
};

} // namespace px4_shell
