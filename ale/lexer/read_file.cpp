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
#include <sstream>
#include <fstream>
#include <stack>

#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/utils/ReadResult.hpp>

namespace ale {
namespace lexer {

using Diff = std::vector<size_t>::difference_type;

ReadResult read_chars(std::istream& fin)
{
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

		const Diff s_size = static_cast<Diff>(s.size());
		const Diff line_size = static_cast<Diff>(line.size());
		std::fill(
			line_numbers.begin() + s_size,
			line_numbers.begin() + s_size + line_size,
			lineno
		);

		s += line;
	}

	{
		const Diff s_size = static_cast<Diff>(s.size());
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
				return std::unexpected{ReadError{
					.error = read_error_e::Unmatched_Comments,
					.line = line_numbers[i],
					.character_number = i
				}};
			}

			const size_t previous_open = open_ml_comment.top();
			const size_t current_close = i;
			open_ml_comment.pop();

			s = s.substr(0, previous_open) + s.substr(current_close + 2);

			const Diff start = static_cast<Diff>(previous_open);
			const Diff end = static_cast<Diff>(current_close);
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

ReadResult read_chars(const std::string& str)
{
	std::istringstream s(str);
	return read_chars(s);
}

ReadResult read_file(const std::string& filename)
{
	if (not std::filesystem::exists(filename)) {
		return std::unexpected{ReadError{
			.error = read_error_e::File_Does_Not_Exist,
			.line = 0,
			.character_number = 0
		}};
	}

	std::ifstream fin(filename);
	if (not fin.is_open()) {
		return std::unexpected{ReadError{
			.error = read_error_e::Could_Not_Open_File,
			.line = 0,
			.character_number = 0
		}};
	}

	return read_chars(fin);
}

} // namespace lexer
} // namespace ale
