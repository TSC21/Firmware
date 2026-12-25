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
 * @file syntax.h
 *
 * The syntax tree of a script: what the parser makes and the interpreter runs.
 */

#pragma once

#include <memory>
#include <string>
#include <vector>

namespace px4_shell
{

struct Command;
struct Part;

using CommandPointer = std::shared_ptr<const Command>;

/** A word, cut into the parts that the expansions (XCU 2.6) work on. */
using Word = std::vector<Part>;

struct Part {
	enum class Type {
		Text,       ///< characters that stand for themselves
		Parameter,  ///< $name or ${name...}
		Command,    ///< $(commands) or `commands`
		Arithmetic, ///< $((word))
	};

	Type type{Type::Text};
	bool quoted{false};     ///< safe from field splitting and pathname expansion
	std::string text;       ///< the characters, or the name of the parameter
	char operation{'\0'};   ///< of ${name-word}: one of - = ? + # %, 'l' for ${#name}, '!' for one that does not exist
	bool variant{false};    ///< with a colon (${name:-word}) or doubled (${name##word}, ${name%%word})
	Word word;              ///< the word of ${name-word}, the expression of $((word))
	CommandPointer command; ///< the commands to run, null if there are none
};

struct Redirection {
	int descriptor;
	std::string operation;        ///< the operator, "<<" also for "<<-"
	std::shared_ptr<Word> target; ///< a file, a descriptor, or the here-document, which follows after the line
};

struct Assignment {
	std::string name;
	Word value;
};

struct CaseItem {
	std::vector<Word> patterns;
	CommandPointer commands;    ///< null if there are none
	bool falls_through{false};  ///< ends with ;&
};

struct Command {
	enum class Type {
		Simple,
		Pipeline,
		Not,
		AndOr,
		Background,
		List,       ///< one after the other: a list, or { list }
		Subshell,
		If,         ///< commands: condition, commands, condition, commands, ..., commands of else
		While,      ///< commands: condition, commands
		Until,
		For,
		Case,
		Function,
	};

	Type type;
	int line;
	std::vector<Redirection> redirections;
	std::vector<CommandPointer> commands;  ///< the commands that this one consists of
	std::string operators;                 ///< of AndOr: '&' or '|' between two of its commands
	std::vector<Assignment> assignments;   ///< of Simple
	std::vector<Word> words;               ///< of Simple and For; the word that Case compares
	std::string name;                      ///< of Function, and of the variable of For
	std::vector<CaseItem> items;           ///< of Case
};

bool is_name(const std::string &text);

/** Cuts "name=" from the start of a word. Returns false and changes nothing if the word is not an assignment. */
bool split_assignment(Word &word, std::string &name);

/** Makes a count greater by one while it exists. */
class Nesting
{
public:
	explicit Nesting(int &count) : _count(count) { ++_count; }
	~Nesting() { --_count; }

	Nesting(const Nesting &) = delete;
	Nesting &operator=(const Nesting &) = delete;

private:
	int &_count;
};

} // namespace px4_shell
