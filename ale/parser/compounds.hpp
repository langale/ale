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

#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/ParseResult.hpp>

namespace ale {
namespace parser {

// Parses either:
// - a subscripted variable
// - a variable
// If none of these are matched, returns UnmatchedRule
[[nodiscard]] Result
parse_variable_literal_types(lexer::TokenVector& tokens, const size_t i);

// Parses either:
// - a simple variable sequence
// - a nested variable sequence
// If none of these are matched, returns UnmatchedRule
[[nodiscard]] Result
parse_variable_sequence_types(lexer::TokenVector& tokens, const size_t i);

// Parses either:
// - a subscripted variable
// - a variable
// - a simple variable sequence
// If none of these are matched, returns UnmatchedRule
[[nodiscard]] Result
parse_variable_list_element(lexer::TokenVector& tokens, const size_t i);

} // namespace parser
} // namespace ale
