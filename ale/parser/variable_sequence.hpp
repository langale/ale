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
 * @brief Parses a variable sequence.
 *
 * Grammar:
@verbatim
VARIABLE_SEQUENCE :
	SUBSCRIPTED_VARIABLE op '...' op SUBSCRIPTED_VARIABLE
@endverbatim
 * where
 * - 'SUBSCRIPTED_VARIABLE' is a @ref ale::parser::parse_subscripted_variable.
 *
 * The operator @e op is inferred by this rule.
 * @param tokens List of tokens.
 * @param i Where to start parsing tokens.
 * @returns Whether parsing starting at @e i resulted in a match for a variable
 * sequence.
 */
[[nodiscard]] Result
parse_variable_sequence(lexer::TokenVector& tokens, size_t i);

/**
 * @brief Parses a nested variable sequence.
 *
 * Grammar:
@verbatim
NESTED_VARIABLE_SEQUENCE :
	'(' NESTED_VARIABLE_SEQUENCE_1 ')' op '...' op '(' NESTED_VARIABLE_SEQUENCE_2 ')'
	|
	VARIABLE_SEQUENCE
@endverbatim
 * where
 * - 'SUBSCRIPTED_VARIABLE' is a @ref ale::parser::parse_subscripted_variable.
 *
 * The operator @e op is inferred by this rule.
 * @param tokens List of tokens.
 * @param i Where to start parsing tokens.
 * @returns Whether parsing starting at @e i resulted in a match for a variable
 * sequence.
 */
[[nodiscard]] Result
parse_nested_variable_sequence(lexer::TokenVector& tokens, size_t i);

} // namespace parser
} // namespace ale
