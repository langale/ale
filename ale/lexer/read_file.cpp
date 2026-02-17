/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 - 2026 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/langale/ale
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * Contact:
 *
 *     Lluís Alemany Puig
 *     lluis.alemany.puig@gmail.com
 *     https://github.com/lluisalemanypuig
 *
 ********************************************************************/

#if defined DEBUG
#include <cassert>
#endif
#include <filesystem>
#include <iostream>
#include <fstream>
#include <stack>

#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/utils/LexerResult.hpp>

namespace ale {
namespace lexer {

using diff_t = std::vector<size_t>::difference_type;

ReadResult read_file(const std::string& filename)
{
	if (not std::filesystem::exists(filename)) {
		return ReadError{
			.error = read_error_e::File_Does_Not_Exist,
			.line = 0,
			.character_number = 0
		};
	}

	std::ifstream fin(filename);
	if (not fin.is_open()) {
		return ReadError{
			.error = read_error_e::Could_Not_Open_File,
			.line = 0,
			.character_number = 0
		};
	}

	std::string s;
	std::vector<size_t> line_numbers;

	{
		std::streamoff file_size = fin.tellg();
		fin.seekg(0, std::ios::end);
		file_size = fin.tellg() - file_size;
		s.reserve(static_cast<size_t>(file_size));
		line_numbers.resize(static_cast<size_t>(file_size));
	}

	fin.seekg(0);
	std::string line;

	size_t lineno = 0;
	while (std::getline(fin, line)) {
		++lineno;

		const size_t comment = line.find("//");
		if (comment != std::string::npos) {
			line = line.substr(0, comment);
		}

		const diff_t s_size = static_cast<diff_t>(s.size());
		const diff_t line_size = static_cast<diff_t>(line.size());
		std::fill(
			line_numbers.begin() + s_size,
			line_numbers.begin() + s_size + line_size,
			lineno
		);

		s += line;
	}

	{
		const diff_t s_size = static_cast<diff_t>(s.size());
		line_numbers.erase(line_numbers.begin() + s_size, line_numbers.end());
	}

	std::stack<size_t> open_ml_comment;
	size_t i = 0;
	while (s.size() > 0 and i < s.size() - 1) {

		if (s[i] == '/' and s[i + 1] == '*') {
			open_ml_comment.push(i);
			i += 2;
		}
		else if (s[i] == '*' and s[i + 1] == '/') {
			if (open_ml_comment.size() == 0) {
				return ReadError{
					.error = read_error_e::Unmatched_Comments,
					.line = line_numbers[i],
					.character_number = i
				};
			}

			const size_t previous_open = open_ml_comment.top();
			const size_t current_close = i;
			open_ml_comment.pop();

			s = s.substr(0, previous_open) + s.substr(current_close + 2);

			const diff_t start = static_cast<diff_t>(previous_open);
			const diff_t end = static_cast<diff_t>(current_close);
			line_numbers.erase(
				line_numbers.begin() + start, line_numbers.begin() + end + 2
			);

			i = previous_open;
		}
		else {
			++i;
		}
	}

	s.shrink_to_fit();
	line_numbers.shrink_to_fit();

#if defined DEBUG
	assert(s.size() == line_numbers.size());
#endif

	return SuccessfulRead{
		.characters = std::move(s), .line_numbers = std::move(line_numbers)
	};
}

} // namespace lexer
} // namespace ale
