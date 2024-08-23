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
#include <memory>

// ale includes
#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>
#include <ale/parser/result.hpp>

namespace ale {
namespace parser {

/**
 * @brief Parses a Boolean expression.
 *
 * Grammar:
@verbatim
bool1 : bool1.1 ( OR bool1.1 )*
bool1.1 : VAR_SEQUENCE(OR) | bool2
OR : '||' | 'or'

bool2 : bool2.1 ( AND bool2.1 )*
bool2.1 : VAR_SEQUENCE(AND) | bool3
AND : '&&' | 'and'

bool3 : bool4 ( '!=' bool4 )?

bool4 : 'not' bool1 | bool4.1 ( COMP bool4.1 )*
bool4.1 : VAR_SEQUENCE(COMP) | expr1
COMP : '==' | '<=' | '<' | '>' | '>='
@endverbatim
 * where
 * - 'expr1' is an @ref ale::parser::parse_arithmetic_expression,
 * - VAR_SEQUENCE(op) is a @ref ale::parser::parse_variable_sequence.
 *
 * This method links all nodes created to the program's memory pointed by @e mem.
 * @param tokens List of tokens.
 * @param i Where to start parsing tokens.
 * @param mem Pointer to the program's memory the result will be associated to.
 * @returns Whether parsing starting at @e i resulted in a match for
 * a Boolean expression.
 */
[[nodiscard]] result parse_boolean_expression
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept;

} // -- namespace parser
} // -- namespace ale
