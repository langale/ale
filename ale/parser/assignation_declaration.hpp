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

#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/ParseResult.hpp>

namespace ale {
namespace parser {

/**
 * @brief Parses an assignation or a declaration of variables.
 *
 * Grammar:
@verbatim
ASSIGNATION : VAR '=' bool1
VAR : SUBSCRIPTED_VARIABLE | VARIABLE
@endverbatim
 * where
 * - 'bool1' is an @ref ale::parser::parse_boolean_expression,
 * - VARIABLE is an @ref ale::parser::parse_variable,
 *
 * This method links all nodes created to the program's memory pointed by @e mem.
 * @param tokens List of tokens.
 * @param i Where to start parsing tokens.
 * @returns Whether parsing starting at @e i resulted in a match for an assignation
 * or a declaration.
 */
[[nodiscard]] Result parse_assignation(lexer::TokenVector& tokens, size_t i);

/**
 * @brief Parses an assignation or a declaration of variables.
 *
 * Grammar:
@verbatim
DECLARATION :
	('let' | 'const') VARIABLE_LIST ':' TYPE '=' bool1 ';' |
	'declare' VARIABLE_LIST ':' TYPE ';'

VARIABLE_LIST : VARIABLE_TERM (',' VARIABLE_TERM)*
VARIABLE_TERM : VAR (',' '...' ',' VAR)?
VAR : SUBSCRIPTED_VARIABLE | VARIABLE
@endverbatim
 * where
 * - 'bool1' is an @ref ale::parser::parse_boolean_expression,
 * - SUBSCRIPTED_VARIABLE is an @ref ale::parser::parse_subscripted_variable,
 * - VARIABLE is an @ref ale::parser::parse_variable,
 * - TYPE is an identifier
 *
 * This method links all nodes created to the program's memory pointed by @e mem.
 * @param tokens List of tokens.
 * @param i Where to start parsing tokens.
 * @returns Whether parsing starting at @e i resulted in a match for an assignation
 * or a declaration.
 */
[[nodiscard]] Result parse_declaration(lexer::TokenVector& tokens, size_t i);

[[nodiscard]] Result
parse_assignation_declaration(lexer::TokenVector& tokens, const size_t i);

} // namespace parser
} // namespace ale
