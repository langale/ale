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

#include <optional>
#include <string>

#include <ale/lexer/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>

namespace ale {
namespace lexer {

/**
 * @brief Reads a whole file line by line and stores its contents including
 * whitespaces.
 *
 * Whitespace characters include blank spaces (' ') and tabulators ('\\t') but
 * not end line characters ('\\n').
 * @param filename The name of the file.
 * @returns A string with the contents of all the file.
 */
[[nodiscard]] std::optional<TokenVector> read_file(const std::string& filename);

/**
 * @brief Tokenizes a stream of characters.
 * @param tokens The complete list of characters. This may contain blank spaces
 * (' '), tabulator characters ('\\t') but never end lines.
 */
[[nodiscard]] bool tokenize(TokenVector& tokens);

} // namespace lexer
} // namespace ale
