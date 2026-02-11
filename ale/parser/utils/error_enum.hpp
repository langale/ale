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

#include <string_view>
#include <cstdint>
#include <format>

namespace ale {
namespace parser {

/// The different types of parsing errors that are detected.
enum class error_e : std::uint8_t {
	Unexpected_End_Of_Program,

	Unexpected_Token,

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

[[nodiscard]] constexpr inline std::string_view
error_to_string(const error_e e) noexcept
{
	switch (e) {
	case error_e::Unexpected_End_Of_Program: return "Unexpected_End_Of_Program";
	case error_e::Unexpected_Token:			 return "Unexpected_Token";
	case error_e::Expected_Curly_Bracket_Left:
		return "Expected_Curly_Bracket_Left";
	case error_e::Expected_Curly_Bracket_Right:
		return "Expected_Curly_Bracket_Right";
	case error_e::Expected_Parenthesis_Left: return "Expected_Parenthesis_Left";
	case error_e::Expected_Parenthesis_Right:
		return "Expected_Parenthesis_Right";
	case error_e::Expected_Operator: return "Expected_Operator";
	case error_e::Expected_Operator_Assignation:
		return "Expected_Operator_Assignation";
	case error_e::Unexpected_Operator_Assignation:
		return "Unexpected_Operator_Assignation";
	case error_e::Expected_Dotdotdot: return "Expected_Dotdotdot";
	case error_e::Expected_Variable:  return "Expected_Variable";
	case error_e::Expected_Variable_Subscripted:
		return "Expected_Variable_Subscripted";
	case error_e::Expected_Variable_Subscripted_Or_Variable:
		return "Expected_Variable_Subscripted_Or_Variable";
	case error_e::Expected_Variable_Sequence:
		return "Expected_Variable_Sequence";
	case error_e::
		Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable:
		return "Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable";
	case error_e::Expected_Variable_Sequence_Operator_Comma:
		return "Expected_Variable_Sequence_Operator_Comma";
	case error_e::Expected_Variable_Sequence_Operator_Or:
		return "Expected_Variable_Sequence_Operator_Or";
	case error_e::Expected_Variable_Sequence_Operator_And:
		return "Expected_Variable_Sequence_Operator_And";
	case error_e::Expected_Variable_Sequence_Operator_Equal:
		return "Expected_Variable_Sequence_Operator_Equal";
	case error_e::Expected_Variable_Sequence_Operator_Not_Equal:
		return "Expected_Variable_Sequence_Operator_Not_Equal";
	case error_e::Expected_Variable_Sequence_Operator_Less_Than:
		return "Expected_Variable_Sequence_Operator_Less_Than";
	case error_e::Expected_Variable_Sequence_Operator_Less_Equal:
		return "Expected_Variable_Sequence_Operator_Less_Equal";
	case error_e::Expected_Variable_Sequence_Operator_Greater_Than:
		return "Expected_Variable_Sequence_Operator_Greater_Than";
	case error_e::Expected_Variable_Sequence_Operator_Greater_Equal:
		return "Expected_Variable_Sequence_Operator_Greater_Equal";
	case error_e::Expected_Expression_Boolean:
		return "Expected_Expression_Boolean";
	case error_e::Expected_Expression_Arithmetic:
		return "Expected_Expression_Arithmetic";
	case error_e::Expected_If_Statement: return "Expected_If_Statement";
	case error_e::Expected_While_Loop:	 return "Expected_While_Loop";
	case error_e::Expected_Declaration:	 return "Expected_Declaration";
	case error_e::Expected_Assignation:	 return "Expected_Assignation";
	case error_e::Expected_Identifier:	 return "Expected_Identifier";
	case error_e::Expected_Program:		 return "Expected_Program";
	case error_e::Expected_Semicolon:	 return "Expected_Semicolon";
	case error_e::Construction_Node_Variable_Sequence:
		return "Construction_Node_Variable_Sequence";
	case error_e::Unknown_Error: return "Unknown_Error";
	default:					 return "?";
	};
}

} // namespace parser
} // namespace ale

template <>
struct std::formatter<ale::parser::error_e> : std::formatter<std::string> {
	auto format(const ale::parser::error_e t, std::format_context& ctx) const
	{
		return std::format_to(ctx.out(), "{}", ale::parser::error_to_string(t));
	}
};

template <typename stream_t>
stream_t& operator<< (stream_t& os, const ale::parser::error_e t)
{
	os << ale::parser::error_to_string(t);
	return os;
}
