/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *      https://github.com/LAL-project/linear-arrangement-library.git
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
 *     https://github.com/lluisalemanypuig/alelang
 *
 ********************************************************************/

#pragma once

// C++ includes
#include <memory>

// ale includes
#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>
#include <ale/parser/result.hpp>

namespace ale {
namespace parser {

/**
 * @brief Parses an arithmetic expression.
 *
 * Grammar (ANTLR format):
@verbatim
expr1 : expr2 ( "+"^|"-"^ expr2 )*
expr2 : expr3 ( "*"^|"/"^ expr3 )*
expr3 : expr4 ( "^"^|"%"^ expr4 )*
expr4 : ("-"^|"+"^|"not"^)? expr4 |
		"("! bool1 ")"! |
		NUM^ |
		VAR^ |
		"true"^ |
		"false"^

NUM : (integer or decimal number)
VAR : an alphanumeric identifier
@endverbatim
 * where 'bool1' is a @ref ale::parser::boolean_expression.
 *
 * This method links all nodes created to the program's memory pointed by @e mem.
 * @param tokens List of tokens.
 * @param i Where to start parsing tokens.
 * @param mem Pointer to the program's memory the result will be associated to.
 * @returns Whether parsing starting at @e i resulted in a match for
 * an arithmetic expression.
 */
[[nodiscard]] result parse_arithmetic_expression
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept;

} // -- namespace parser
} // -- namespace ale
