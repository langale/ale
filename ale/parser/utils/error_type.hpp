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

namespace ale {
namespace parser {

/// The different types of parsing errors that are detected.
enum class error_t {
	// The program ends here unexpectedly
	end_of_program,

	// Unmatched rules
	expected_curly_bracket_left,
	expected_curly_bracket_right,
	expected_parenthesis_left,
	expected_parenthesis_right,

	expected_operator,
	expected_dotdotdot,

	expected_variable_subscripted,
	expected_variable_sequence,
	expected_variable_sequence_operator_coma,
	expected_variable_sequence_operator_or,
	expected_variable_sequence_operator_and,
	expected_variable,

	expected_expression_boolean,
	expected_expression_arithmetic,

	expected_declaration,
	expected_assignation,

	expected_identifier,

	expected_program,

	// Errors in the construction of AST nodes
	construction_node_variable_sequence
};

} // namespace parser
} // namespace ale
