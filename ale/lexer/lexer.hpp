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

#pragma once

#include <string>
#include <istream>

#include <ale/lexer/utils/read-result.hpp>
#include <ale/lexer/utils/tokenize-result.hpp>

namespace ale {
namespace lexer {

/**
 * @brief Reads the contents of a stream and stores its contents including
 * whitespaces.
 *
 * Whitespace characters include blank spaces (' ') and tabulators ('\\t') but
 * not end line characters ('\\n').
 * @param fin The input stream.
 * @returns If successful, a string with the contents of all the file.
 */
[[nodiscard]] ReadResult read_chars(std::istream& fin);

/**
 * @brief Reads the characters of a string and stores its contents including
 * whitespaces.
 *
 * Whitespace characters include blank spaces (' ') and tabulators ('\\t') but
 * not end line characters ('\\n').
 * @param str The input string.
 * @returns If successful, a string with the contents of all the file.
 */
[[nodiscard]] ReadResult read_chars(const std::string& str);

/**
 * @brief Reads a whole file line by line and stores its contents including
 * whitespaces.
 *
 * Whitespace characters include blank spaces (' ') and tabulators ('\\t') but
 * not end line characters ('\\n').
 * @param filename The name of the file.
 * @returns If successful, a string with the contents of all the file.
 */
[[nodiscard]] ReadResult read_file(const std::string& filename);

/**
 * @brief Tokenizes a stream of characters.
 * @param chars The complete list of characters. This may contain blank spaces
 * (' '), tabulator characters ('\\t') but never end lines.
 */
[[nodiscard]] TokenizeResult tokenize(const SuccessfulRead& chars);

} // namespace lexer
} // namespace ale
