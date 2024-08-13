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

#pragma once

// C++ includes
#include <optional>

// ale includes
#include <ale/program.hpp>
#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>

namespace ale {
namespace parser {

/**
 * @brief Parses a list of tokens and builds.
 *
 * The grammar (in ANTLR format) of ALE is as follows:
@verbatim
PROGRAM : (assignation ';')* |
		  (bool1 ';')* |
		  '{' PROGRAM '}'
@endverbatim
 * where 'bool1' is a @ref ale::parser::boolean_expression.
 *
 * This method links all nodes created to the program's memory.
 * @param tokens The tokens of the program.
 * @returns An executable program.
 */
[[nodiscard]]
std::optional<program> parse_program(lexer::token_vector& tokens) noexcept;

} // -- namespace parser
} // -- namespace ale
