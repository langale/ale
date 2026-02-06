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

#include <cstdint>

namespace ale {
namespace parser {

/// The different types of parsing errors that are detected.
enum class error_e : std::uint8_t {
	Unexpected_End_Of_Program,

	Expected_Curly_Bracket_Left,
	Expected_Curly_Bracket_Right,
	Expected_Parenthesis_Left,
	Expected_Parenthesis_Right,

	Expected_Operator,
	Expected_Operator_Assignation,
	Unexpected_Operator_Assignation,
	Expected_Dotdotdot,

	Expected_Variable,
	Expected_Variable_Subscripted,
	Expected_Variable_Subscripted_Or_Variable,
	Expected_Variable_Sequence,
	Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
	Expected_Variable_Sequence_Operator_Comma,
	Expected_Variable_Sequence_Operator_Or,
	Expected_Variable_Sequence_Operator_And,
	Expected_Variable_Sequence_Operator_Equal,
	Expected_Variable_Sequence_Operator_Not_Equal,
	Expected_Variable_Sequence_Operator_Less_Than,
	Expected_Variable_Sequence_Operator_Less_Equal,
	Expected_Variable_Sequence_Operator_Greater_Than,
	Expected_Variable_Sequence_Operator_Greater_Equal,

	Expected_Expression_Boolean,
	Expected_Expression_Arithmetic,

	Expected_If_Statement,
	Expected_While_Loop,

	Expected_Declaration,
	Expected_Assignation,

	Expected_Identifier,

	Expected_Program,

	Expected_Semicolon,

	// Errors in the construction of AST nodes
	Construction_Node_Variable_Sequence,

	Unknown_Error
};

} // namespace parser
} // namespace ale
