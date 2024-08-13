/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/lluisalemanypuig/alelang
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

// C++ includes
#if defined DEBUG
#include <cassert>
#endif
#include <filesystem>
#include <iostream>
#include <optional>
#include <fstream>
#include <stack>

// ale includes
#include <ale/detail/macros.hpp>
#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>
#include <ale/logger.hpp>

namespace ale {
namespace lexer {

typedef std::vector<std::size_t>::difference_type diff_t;

std::optional<token_vector> read_file(const std::string& filename) noexcept {
	if (not std::filesystem::exists(filename)) { return {}; }

	std::ifstream fin(filename);
	if (not fin.is_open()) { return {}; }

	std::string s;
	std::vector<std::size_t> line_numbers;

	{
	std::streamoff file_size = fin.tellg();
	fin.seekg( 0, std::ios::end );
	file_size = fin.tellg() - file_size;
	s.reserve(static_cast<std::size_t>(file_size));
	line_numbers.resize(static_cast<std::size_t>(file_size));
	}

	fin.seekg(0);
	std::string line;

	std::size_t lineno = 0;
	while (std::getline(fin, line)) {
		++lineno;

		const std::size_t comment = line.find("//");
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

	std::stack<std::size_t> open_ml_comment;
	std::size_t i = 0;
	while (s.size() > 0 and i < s.size() - 1) {

		if (s[i] == '/' and s[i + 1] == '*') {
			open_ml_comment.push(i);
			i += 2;
		}
		else if (s[i] == '*' and s[i + 1] == '/') {
			if (open_ml_comment.size() == 0) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Unmatched comment close '*/' at line "
						<< line_numbers[i] << ".\n";

				const std::size_t start = (i < 5 ? 0 : i - 5);
				const std::size_t end = std::min(i + 5, s.size());
				error() << s.substr(start, end) << '\n';
				error() << std::string(i - start, ' ') << "^\n";
				return {};
			}

			const std::size_t previous_open = open_ml_comment.top();
			const std::size_t current_close = i;
			open_ml_comment.pop();

			s = s.substr(0, previous_open) + s.substr(current_close + 2);

			const diff_t start = static_cast<diff_t>(previous_open);
			const diff_t end = static_cast<diff_t>(current_close);
			line_numbers.erase(line_numbers.begin() + start, line_numbers.begin() + end + 2);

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

	for (std::size_t j = 0; j < s.size(); ++j) {
		output() << s[j] << " : " << line_numbers[j] << '\n';
	}

	token_vector res;
	res.set_all_chars(std::move(s));
	res.set_all_line_numbers(std::move(line_numbers));
	return res;
}

} // -- namespace lexer
} // -- namespace ale
