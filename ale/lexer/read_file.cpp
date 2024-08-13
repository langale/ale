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
#include <filesystem>
#include <iostream>
#include <optional>
#include <fstream>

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

	std::size_t num_multiline_comment_openings = 0;

	std::size_t lineno = 0;
	while (std::getline(fin, line)) {
		++lineno;

		const diff_t begin = static_cast<diff_t>(s.size());
		const diff_t end = static_cast<diff_t>(s.size() + line.size());
		std::fill(
			line_numbers.begin() + begin,
			line_numbers.begin() + end,
			lineno
		);

		s += line;

		if (fin.peek() != -1) { s += " "; }
	}

	token_vector res;
	res.set_all_chars(std::move(s));
	res.set_all_line_numbers(std::move(line_numbers));
	return res;
}

} // -- namespace lexer
} // -- namespace ale
