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
 * @file lexer.cpp
 */

#include "lexer.h"

#include <algorithm>
#include <utility>

namespace px4_shell
{

namespace
{

constexpr int maximum_depth{100}; // more than any script needs, less than the stack of a thread can take

// Like those of <ctype.h> in the POSIX locale, whatever the locale of the process is
bool is_blank(int c) { return c == ' ' || c == '\t'; }
bool is_digit(int c) { return c >= '0' && c <= '9'; }
bool is_name_start(int c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }
bool is_name_character(int c) { return is_name_start(c) || is_digit(c); }

bool is_one_of(int c, const std::string &characters)
{
	return c >= 0 && characters.find(char(c)) != std::string::npos;
}

bool is_special_parameter(int c) { return is_one_of(c, "@*#?-$!"); }

// The characters for which a backslash has a meaning in different kinds of quoted text (XCU 2.2.3)
constexpr char in_quotes[] = "$`\\\"";
constexpr char in_braces[] = "$`\\\"}";
constexpr char in_document[] = "$`\\";
constexpr const char *not_quoted = nullptr;

bool is_operator(const std::string &text)
{
	static const char *const operators[] {
		"&", "&&", "|", "||", ";", ";;", ";&", "(", ")", "<", "<<", "<<-", "<&", "<>", ">", ">>", ">&", ">|"
	};

	return std::find(std::begin(operators), std::end(operators), text) != std::end(operators);
}

void add_text(Word &word, const std::string &text, bool quoted)
{
	if (word.empty() || word.back().type != Part::Type::Text || word.back().quoted != quoted) {
		word.emplace_back();
		word.back().quoted = quoted;
	}

	word.back().text += text;
}

void add_text(Word &word, int c, bool quoted) { add_text(word, std::string(1, char(c)), quoted); }

} // namespace

bool is_name(const std::string &text)
{
	return !text.empty() && is_name_start(text[0]) && std::all_of(text.begin(), text.end(), is_name_character);
}

bool split_assignment(Word &word, std::string &name)
{
	if (word.empty() || word[0].type != Part::Type::Text || word[0].quoted) { return false; }

	std::string &text = word[0].text;
	const size_t equals = text.find('=');

	if (equals == std::string::npos || !is_name(text.substr(0, equals))) { return false; }

	name = text.substr(0, equals);
	text.erase(0, equals + 1);

	if (text.empty()) { word.erase(word.begin()); }

	return true;
}

Lexer::Lexer(std::string text, int line)
{
	text.erase(std::remove(text.begin(), text.end(), '\0'), text.end());
	_sources.push_back({std::move(text), line, {}});
}

void Lexer::fail(const std::string &message, bool unsupported, int at_line)
{
	if (!_problem) { _problem = std::make_unique<Problem>(Problem{at_line > 0 ? at_line : line(), message, unsupported}); }
}

void Lexer::limit_depth()
{
	if (_depth > maximum_depth) { fail("nesting deeper than " + std::to_string(maximum_depth) + " levels", true); }
}

int Lexer::line() const
{
	auto source = _sources.rbegin();

	while (!source->aliases.empty()) { ++source; }

	return source->line;
}

/** The next character. A backslash with a newline joins two lines, except in raw text. */
int Lexer::peek(bool raw)
{
	while (!_problem) {
		Source &source = _sources.back();

		if (source.position < source.text.size()) {
			if (raw || source.text.compare(source.position, 2, "\\\n") != 0) {
				return static_cast<unsigned char>(source.text[source.position]);
			}

			source.position += 2;
			++source.line;

		} else if (source.aliases.empty()) {
			break;

		} else {
			_after_alias = _after_alias || (!source.text.empty() && is_blank(source.text.back()));
			_sources.pop_back();
		}
	}

	return end_of_text;
}

int Lexer::next(bool raw)
{
	const int c = peek(raw);

	if (c != end_of_text) {
		++_sources.back().position;
		_sources.back().line += c == '\n';
	}

	return c;
}

void Lexer::insert_alias(const Token &token, const std::string &value)
{
	_sources.push_back({value, 0, token.aliases});
	_sources.back().aliases.push_back(token.text);
}

Token Lexer::read_token(bool delimiter)
{
	Token token;
	_after_alias = false;

	while (is_blank(peek())) { next(); }

	if (peek() == '#') {
		while (peek(true) != '\n' && peek(true) != end_of_text) { next(true); }
	}

	const int c = peek();
	token.line = line();
	token.aliases = _sources.back().aliases;
	token.after_alias = _after_alias;

	if (c == end_of_text || c == '\n') {
		next();
		read_documents();
		token.type = c == '\n' ? Token::Type::Newline : Token::Type::End;

	} else if (is_operator(std::string(1, char(c)))) {
		token.type = Token::Type::Operator;

		do {
			token.text += char(next());
		} while (peek() != end_of_text && is_operator(token.text + char(peek())));

	} else {
		token.type = Token::Type::Text;
		_delimiter = delimiter;
		read_text(token.word, end_of_word, not_quoted);
		_delimiter = false;

		if (token.word.size() == 1 && token.word[0].type == Part::Type::Text && !token.word[0].quoted) {
			token.text = token.word[0].text;

			if (is_one_of(peek(), "<>") && std::all_of(token.text.begin(), token.text.end(), is_digit)) {
				token.type = Token::Type::Number;
			}
		}
	}

	return token;
}

/** Reads the here-documents that were announced on the line before. */
void Lexer::read_documents()
{
	for (const Document &document : std::exchange(_documents, {})) {
		std::string text;
		const int first_line = line();

		for (int c = 0; c != end_of_text;) {
			std::string content;

			while (document.strip_tabs && peek(document.quoted) == '\t') { next(); }

			while ((c = next(document.quoted)) != '\n' && c != end_of_text) {
				content += char(c);

				// What follows a backslash cannot start the joining of two lines
				if (c == '\\' && !document.quoted && peek(true) != end_of_text) { content += char(next(true)); }
			}

			if (content == document.delimiter) { break; }

			text += content;

			if (c == '\n') { text += '\n'; }
		}

		if (document.quoted) {
			add_text(*document.target, text, true);

		} else {
			_sources.push_back({text, first_line, {}});
			*document.target = read_document();
			_sources.pop_back();
		}
	}
}

Word Lexer::read_document()
{
	Word word;
	read_text(word, end_of_text, in_document);
	return word;
}

/**
 * Reads text up to `end`, which can also be a character. The end itself stays unread.
 *
 * @param escapes  the characters for which a backslash has a meaning, null if the text is not quoted
 */
void Lexer::read_text(Word &word, int end, const char *escapes)
{
	const Nesting nesting(_depth);
	const bool quoted = escapes != nullptr;
	limit_depth();

	for (int parentheses = 0;;) {
		const int c = peek();

		if (c == end_of_text) {
			if (end >= 0) { fail(std::string("missing ") + char(end)); }

			return;
		}

		if (parentheses == 0 && (c == end || (end == end_of_word && is_one_of(c, " \t\n&|;()<>")))) { return; }

		next();

		if (c == '\\') {
			const int escaped = peek(true);
			const bool is_escape = escaped != end_of_text && (!quoted || is_one_of(escaped, escapes));
			add_text(word, is_escape ? next(true) : c, true);

		} else if (c == '\'' && !quoted) {
			std::string text;

			while (peek(true) != '\'' && peek(true) != end_of_text) { text += char(next(true)); }

			if (next(true) == end_of_text) { fail("missing '"); }

			add_text(word, text, true);

		} else if (c == '"' && (!quoted || end == '}')) {
			const size_t parts = word.size();
			read_text(word, '"', end == '}' ? in_braces : in_quotes);
			next();

			// "" is an empty argument, but "$@" none if there are no positional parameters
			if (word.size() == parts) { add_text(word, "", true); }

		} else if (c == '$' && !_delimiter) {
			read_dollar(word, quoted);

		} else if (c == '`' && !_delimiter) {
			read_backquotes(word, quoted);

		} else {
			if (end == ')') { parentheses += (c == '(') - (c == ')'); }

			add_text(word, c, quoted);
		}
	}
}

void Lexer::read_dollar(Word &word, bool quoted)
{
	const int c = peek();
	Part part;
	part.quoted = quoted;
	part.type = Part::Type::Parameter;

	if (c == '{') {
		next();
		read_braces(part);

	} else if (c == '(') {
		next();

		if (peek() == '(') {
			next();
			part.type = Part::Type::Arithmetic;
			read_text(part.word, ')', in_document);
			next();

			if (next() != ')') { fail("missing ))"); }

		} else {
			part.type = Part::Type::Command;
			part.command = read_commands(true);
		}

	} else if (is_name_start(c)) {
		while (is_name_character(peek())) { part.text += char(next()); }

	} else if (is_digit(c) || is_special_parameter(c)) {
		part.text = char(next());

	} else {
		if (c == '\'' && !quoted) { fail("$'...'", true); }

		add_text(word, '$', quoted);
		return;
	}

	word.push_back(std::move(part));
}

/** Reads the rest of ${name}, ${#name}, ${name-word} and so on, after the opening brace. */
void Lexer::read_braces(Part &part)
{
	int c = next();

	if (c == '#' && peek() != '}') {
		// ${#name} is a length, but ${#-word} applies an operator to $#
		c = next();

		if (is_name_character(c) || peek() == '}') {
			part.operation = 'l';

		} else {
			part.text = "#";
		}
	}

	if (part.text.empty()) {
		if (is_special_parameter(c)) {
			part.text = char(c);
			c = next();

		} else if (is_digit(c)) {
			for (; is_digit(c); c = next()) { part.text += char(c); }

		} else {
			for (; is_name_character(c); c = next()) { part.text += char(c); }
		}
	}

	if (c == '}' && !part.text.empty()) { return; }

	if (c == ':' && is_one_of(peek(), "-=?+")) {
		part.variant = true;
		c = next();
	}

	if (part.operation != '\0' || part.text.empty() || !is_one_of(c, "-=?+#%")) {
		// An error only if this is expanded
		part.operation = '!';

	} else {
		part.operation = char(c);

		if (is_one_of(c, "#%") && peek() == c) {
			part.variant = true;
			next();
		}
	}

	if (c != '}') {
		// Quotes around ${name#pattern} do not apply to the pattern
		read_text(part.word, '}', part.quoted && !is_one_of(part.operation, "#%") ? in_braces : not_quoted);
		next();
	}
}

void Lexer::read_backquotes(Word &word, bool quoted)
{
	std::string text;
	const int first_line = line();

	for (int c = next(); c != '`'; c = next()) {
		if (c == end_of_text) {
			fail("missing `");
			return;
		}

		if (c == '\\') {
			const int escaped = peek(true);

			if (is_one_of(escaped, "$`\\") || (escaped == '"' && quoted)) { c = next(true); }
		}

		text += char(c);
	}

	Part part;
	part.quoted = quoted;
	part.type = Part::Type::Command;
	_sources.push_back({text, first_line, {}});
	part.command = read_commands(false);
	_sources.pop_back();
	word.push_back(std::move(part));
}

} // namespace px4_shell
