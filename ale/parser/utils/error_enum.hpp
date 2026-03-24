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
	Unknown_Error,

	// List of Expected_Token_* errors
	Expected_Token,
	Expected_Literal,
	Expected_Literal_Number,
	Expected_Literal_String,
	Expected_Literal_True,
	Expected_Literal_False,
	Expected_Identifier,
	Expected_Plus,
	Expected_Dash,
	Expected_Asterisk,
	Expected_Slash,
	Expected_Caret,
	Expected_Percentage,
	Expected_Not,
	Expected_Logical_Or,
	Expected_Logical_And,
	Expected_Bitwise_Or,
	Expected_Bitwise_And,
	Expected_Equal,
	Expected_Not_Equal,
	Expected_Less_Equal,
	Expected_Less_Than,
	Expected_Greater_Equal,
	Expected_Greater_Than,
	Expected_Assignation,
	Expected_Underscore,
	Expected_Parenthesis_Left,
	Expected_Parenthesis_Right,
	Expected_Curly_Bracket_Left,
	Expected_Curly_Bracket_Right,
	Expected_Square_Bracket_Left,
	Expected_Square_Bracket_Right,
	Expected_Keyword_Let,
	Expected_Keyword_Const,
	Expected_Keyword_Declare,
	Expected_Keyword_If,
	Expected_Keyword_Else,
	Expected_Keyword_While,
	Expected_Colon,
	Expected_Semicolon,
	Expected_Comma,
	Expected_Dotdotdot,
	Unknown_Error_Expected,

	// List of Unexpected_Token_* errors
	Unexpected_Token,
	Unexpected_Literal,
	Unexpected_Literal_Number,
	Unexpected_Literal_String,
	Unexpected_Literal_True,
	Unexpected_Literal_False,
	Unexpected_Identifier,
	Unexpected_Plus,
	Unexpected_Dash,
	Unexpected_Asterisk,
	Unexpected_Slash,
	Unexpected_Caret,
	Unexpected_Percentage,
	Unexpected_Not,
	Unexpected_Logical_Or,
	Unexpected_Logical_And,
	Unexpected_Bitwise_Or,
	Unexpected_Bitwise_And,
	Unexpected_Equal,
	Unexpected_Not_Equal,
	Unexpected_Less_Equal,
	Unexpected_Less_Than,
	Unexpected_Greater_Equal,
	Unexpected_Greater_Than,
	Unexpected_Assignation,
	Unexpected_Underscore,
	Unexpected_Parenthesis_Left,
	Unexpected_Parenthesis_Right,
	Unexpected_Curly_Bracket_Left,
	Unexpected_Curly_Bracket_Right,
	Unexpected_Square_Bracket_Left,
	Unexpected_Square_Bracket_Right,
	Unexpected_Keyword_Let,
	Unexpected_Keyword_Const,
	Unexpected_Keyword_Declare,
	Unexpected_Keyword_If,
	Unexpected_Keyword_Else,
	Unexpected_Keyword_While,
	Unexpected_Colon,
	Unexpected_Semicolon,
	Unexpected_Comma,
	Unexpected_Dotdotdot,
	Unknown_Error_Unexpected,

	// Expected constructs
	Expected_Variable_Literal,
	Expected_Variable_Literal_Subscripted,
	Expected_Variable_Literal_Type,

	Expected_Sequence,
	Expected_Sequence_Comma,
	Expected_Sequence_Or,
	Expected_Sequence_And,
	Expected_Sequence_Equal,
	Expected_Sequence_Not_Equal,
	Expected_Sequence_Less_Than,
	Expected_Sequence_Less_Equal,
	Expected_Sequence_Greater_Than,
	Expected_Sequence_Greater_Equal,
	Expected_Sequence_Plus,
	Expected_Sequence_Dash,
	Expected_Sequence_Asterisk,
	Expected_Sequence_Slash,
	Expected_Sequence_Caret,
	Expected_Sequence_Percentage,
	Expected_Sequence_Valid_Operator,

	Expected_Sequence_Nested,
	Expected_Sequence_Nested_Comma,
	Expected_Sequence_Nested_Or,
	Expected_Sequence_Nested_And,
	Expected_Sequence_Nested_Equal,
	Expected_Sequence_Nested_Not_Equal,
	Expected_Sequence_Nested_Less_Than,
	Expected_Sequence_Nested_Less_Equal,
	Expected_Sequence_Nested_Greater_Than,
	Expected_Sequence_Nested_Greater_Equal,
	Expected_Sequence_Nested_Plus,
	Expected_Sequence_Nested_Dash,
	Expected_Sequence_Nested_Asterisk,
	Expected_Sequence_Nested_Slash,
	Expected_Sequence_Nested_Caret,
	Expected_Sequence_Nested_Percentage,

	Expected_Sequence_Type,

	Expected_Expression_Boolean,
	Expected_Expression_Arithmetic,

	Expected_If_Statement,
	Expected_While_Loop,
	Expected_Declaration,
	Expected_Instruction_Block,
	Expected_Program,

	None
};

[[nodiscard]] constexpr std::string_view
error_to_string(const error_e e) noexcept
{
	switch (e) {

	// General
	case error_e::Unexpected_End_Of_Program: return "Unexpected_End_Of_Program";
	case error_e::Unknown_Error:			 return "Unknown_Error";

	// Expected_Token_* errors
	case error_e::Expected_Token:			 return "Expected_Token";
	case error_e::Expected_Literal:			 return "Expected_Literal";
	case error_e::Expected_Literal_Number:	 return "Expected_Literal_Number";
	case error_e::Expected_Literal_String:	 return "Expected_Literal_String";
	case error_e::Expected_Literal_True:	 return "Expected_Literal_True";
	case error_e::Expected_Literal_False:	 return "Expected_Literal_False";
	case error_e::Expected_Identifier:		 return "Expected_Identifier";
	case error_e::Expected_Plus:			 return "Expected_Plus";
	case error_e::Expected_Dash:			 return "Expected_Dash";
	case error_e::Expected_Asterisk:		 return "Expected_Asterisk";
	case error_e::Expected_Slash:			 return "Expected_Slash";
	case error_e::Expected_Caret:			 return "Expected_Caret";
	case error_e::Expected_Percentage:		 return "Expected_Percentage";
	case error_e::Expected_Not:				 return "Expected_Not";
	case error_e::Expected_Logical_Or:		 return "Expected_Logical_Or";
	case error_e::Expected_Logical_And:		 return "Expected_Logical_And";
	case error_e::Expected_Bitwise_Or:		 return "Expected_Bitwise_Or";
	case error_e::Expected_Bitwise_And:		 return "Expected_Bitwise_And";
	case error_e::Expected_Equal:			 return "Expected_Equal";
	case error_e::Expected_Not_Equal:		 return "Expected_Not_Equal";
	case error_e::Expected_Less_Equal:		 return "Expected_Less_Equal";
	case error_e::Expected_Less_Than:		 return "Expected_Less_Than";
	case error_e::Expected_Greater_Equal:	 return "Expected_Greater_Equal";
	case error_e::Expected_Greater_Than:	 return "Expected_Greater_Than";
	case error_e::Expected_Assignation:		 return "Expected_Assignation";
	case error_e::Expected_Underscore:		 return "Expected_Underscore";
	case error_e::Expected_Parenthesis_Left: return "Expected_Parenthesis_Left";
	case error_e::Expected_Parenthesis_Right:
		return "Expected_Parenthesis_Right";
	case error_e::Expected_Curly_Bracket_Left:
		return "Expected_Curly_Bracket_Left";
	case error_e::Expected_Curly_Bracket_Right:
		return "Expected_Curly_Bracket_Right";
	case error_e::Expected_Square_Bracket_Left:
		return "Expected_Square_Bracket_Left";
	case error_e::Expected_Square_Bracket_Right:
		return "Expected_Square_Bracket_Right";
	case error_e::Expected_Keyword_Let:		 return "Expected_Keyword_Let";
	case error_e::Expected_Keyword_Const:	 return "Expected_Keyword_Const";
	case error_e::Expected_Keyword_Declare:	 return "Expected_Keyword_Declare";
	case error_e::Expected_Keyword_If:		 return "Expected_Keyword_If";
	case error_e::Expected_Keyword_Else:	 return "Expected_Keyword_Else";
	case error_e::Expected_Keyword_While:	 return "Expected_Keyword_While";
	case error_e::Expected_Colon:			 return "Expected_Colon";
	case error_e::Expected_Semicolon:		 return "Expected_Semicolon";
	case error_e::Expected_Comma:			 return "Expected_Comma";
	case error_e::Expected_Dotdotdot:		 return "Expected_Dotdotdot";
	case error_e::Unknown_Error_Expected:	 return "Unknown_Error_Expected";

	// Unexpected_Token_* errors
	case error_e::Unexpected_Token:			 return "Unexpected_Token";
	case error_e::Unexpected_Literal:		 return "Unexpected_Literal";
	case error_e::Unexpected_Literal_Number: return "Unexpected_Literal_Number";
	case error_e::Unexpected_Literal_String: return "Unexpected_Literal_String";
	case error_e::Unexpected_Literal_True:	 return "Unexpected_Literal_True";
	case error_e::Unexpected_Literal_False:	 return "Unexpected_Literal_False";
	case error_e::Unexpected_Identifier:	 return "Unexpected_Identifier";
	case error_e::Unexpected_Plus:			 return "Unexpected_Plus";
	case error_e::Unexpected_Dash:			 return "Unexpected_Dash";
	case error_e::Unexpected_Asterisk:		 return "Unexpected_Asterisk";
	case error_e::Unexpected_Slash:			 return "Unexpected_Slash";
	case error_e::Unexpected_Caret:			 return "Unexpected_Caret";
	case error_e::Unexpected_Percentage:	 return "Unexpected_Percentage";
	case error_e::Unexpected_Not:			 return "Unexpected_Not";
	case error_e::Unexpected_Logical_Or:	 return "Unexpected_Logical_Or";
	case error_e::Unexpected_Logical_And:	 return "Unexpected_Logical_And";
	case error_e::Unexpected_Bitwise_Or:	 return "Unexpected_Bitwise_Or";
	case error_e::Unexpected_Bitwise_And:	 return "Unexpected_Bitwise_And";
	case error_e::Unexpected_Equal:			 return "Unexpected_Equal";
	case error_e::Unexpected_Not_Equal:		 return "Unexpected_Not_Equal";
	case error_e::Unexpected_Less_Equal:	 return "Unexpected_Less_Equal";
	case error_e::Unexpected_Less_Than:		 return "Unexpected_Less_Than";
	case error_e::Unexpected_Greater_Equal:	 return "Unexpected_Greater_Equal";
	case error_e::Unexpected_Greater_Than:	 return "Unexpected_Greater_Than";
	case error_e::Unexpected_Assignation:	 return "Unexpected_Assignation";
	case error_e::Unexpected_Underscore:	 return "Unexpected_Underscore";
	case error_e::Unexpected_Parenthesis_Left:
		return "Unexpected_Parenthesis_Left";
	case error_e::Unexpected_Parenthesis_Right:
		return "Unexpected_Parenthesis_Right";
	case error_e::Unexpected_Curly_Bracket_Left:
		return "Unexpected_Curly_Bracket_Left";
	case error_e::Unexpected_Curly_Bracket_Right:
		return "Unexpected_Curly_Bracket_Right";
	case error_e::Unexpected_Square_Bracket_Left:
		return "Unexpected_Square_Bracket_Left";
	case error_e::Unexpected_Square_Bracket_Right:
		return "Unexpected_Square_Bracket_Right";
	case error_e::Unexpected_Keyword_Let:	return "Unexpected_Keyword_Let";
	case error_e::Unexpected_Keyword_Const: return "Unexpected_Keyword_Const";
	case error_e::Unexpected_Keyword_Declare:
		return "Unexpected_Keyword_Declare";
	case error_e::Unexpected_Keyword_If:	 return "Unexpected_Keyword_If";
	case error_e::Unexpected_Keyword_Else:	 return "Unexpected_Keyword_Else";
	case error_e::Unexpected_Keyword_While:	 return "Unexpected_Keyword_While";
	case error_e::Unexpected_Colon:			 return "Unexpected_Colon";
	case error_e::Unexpected_Semicolon:		 return "Unexpected_Semicolon";
	case error_e::Unexpected_Comma:			 return "Unexpected_Comma";
	case error_e::Unexpected_Dotdotdot:		 return "Unexpected_Dotdotdot";
	case error_e::Unknown_Error_Unexpected:	 return "Unknown_Error_Unexpected";

	// Expected constructs
	case error_e::Expected_Variable_Literal: return "Expected_Variable";
	case error_e::Expected_Variable_Literal_Subscripted:
		return "Expected_Variable_Subscripted";
	case error_e::Expected_Variable_Literal_Type:
		return "Expected_Variable_Type";

	case error_e::Expected_Sequence:	   return "Expected_Variable_Sequence";
	case error_e::Expected_Sequence_Comma: return "Expected_Sequence_Comma";
	case error_e::Expected_Sequence_Or:	   return "Expected_Sequence_Or";
	case error_e::Expected_Sequence_And:   return "Expected_Sequence_And";
	case error_e::Expected_Sequence_Equal: return "Expected_Sequence_Equal";
	case error_e::Expected_Sequence_Not_Equal:
		return "Expected_Sequence_Not_Equal";
	case error_e::Expected_Sequence_Less_Than:
		return "Expected_Sequence_Less_Than";
	case error_e::Expected_Sequence_Less_Equal:
		return "Expected_Sequence_Less_Equal";
	case error_e::Expected_Sequence_Greater_Than:
		return "Expected_Sequence_Greater_Than";
	case error_e::Expected_Sequence_Greater_Equal:
		return "Expected_Sequence_Greater_Equal";
	case error_e::Expected_Sequence_Plus: return "Expected_Sequence_Plus";
	case error_e::Expected_Sequence_Dash: return "Expected_Sequence_Dash";
	case error_e::Expected_Sequence_Asterisk:
		return "Expected_Sequence_Asterisk";
	case error_e::Expected_Sequence_Slash: return "Expected_Sequence_Slash";
	case error_e::Expected_Sequence_Caret: return "Expected_Sequence_Caret";
	case error_e::Expected_Sequence_Percentage:
		return "Expected_Sequence_Percentage";

	case error_e::Expected_Sequence_Nested: return "Expected_Sequence_Nested";
	case error_e::Expected_Sequence_Nested_Comma:
		return "Expected_Sequence_Nested_Comma";
	case error_e::Expected_Sequence_Nested_Or:
		return "Expected_Sequence_Nested_Or";
	case error_e::Expected_Sequence_Nested_And:
		return "Expected_Sequence_Nested_And";
	case error_e::Expected_Sequence_Nested_Equal:
		return "Expected_Sequence_Nested_Equal";
	case error_e::Expected_Sequence_Nested_Not_Equal:
		return "Expected_Sequence_Nested_Not_Equal";
	case error_e::Expected_Sequence_Nested_Less_Than:
		return "Expected_Sequence_Nested_Less_Than";
	case error_e::Expected_Sequence_Nested_Less_Equal:
		return "Expected_Sequence_Nested_Less_Equal";
	case error_e::Expected_Sequence_Nested_Greater_Than:
		return "Expected_Sequence_Nested_Greater_Than";
	case error_e::Expected_Sequence_Nested_Greater_Equal:
		return "Expected_Sequence_Nested_Greater_Equal";
	case error_e::Expected_Sequence_Nested_Plus:
		return "Expected_Sequence_Nested_Plus";
	case error_e::Expected_Sequence_Nested_Dash:
		return "Expected_Sequence_Nested_Dash";
	case error_e::Expected_Sequence_Nested_Asterisk:
		return "Expected_Sequence_Nested_Asterisk";
	case error_e::Expected_Sequence_Nested_Slash:
		return "Expected_Sequence_Nested_Slash";
	case error_e::Expected_Sequence_Nested_Caret:
		return "Expected_Sequence_Nested_Caret";
	case error_e::Expected_Sequence_Nested_Percentage:
		return "Expected_Sequence_Nested_Percentage";

	case error_e::Expected_Sequence_Type: return "Expected_Sequence_Type";

	case error_e::Expected_Expression_Boolean:
		return "Expected_Expression_Boolean";
	case error_e::Expected_Expression_Arithmetic:
		return "Expected_Expression_Arithmetic";

	case error_e::Expected_If_Statement: return "Expected_If_Statement";
	case error_e::Expected_While_Loop:	 return "Expected_While_Loop";

	case error_e::Expected_Declaration:	 return "Expected_Declaration";
	case error_e::Expected_Instruction_Block:
		return "Expected_Instruction_Block";
	case error_e::Expected_Program: return "Expected_Program";
	case error_e::None:				return "None";
	default:						return "?";
	}
}

[[nodiscard]] constexpr std::optional<error_e>
is_string_error(const std::string_view name, const error_e t)
{
	if (name == error_to_string(t)) {
		return std::optional{t};
	}
	return {};
}

/// Converts a string to a node type.
[[nodiscard]] constexpr std::optional<error_e>
string_to_error(const std::string_view s) noexcept
{
	static constexpr auto N = std::to_underlying(error_e::None);

	for (size_t i = 0; i < N; ++i) {
		const error_e t = static_cast<error_e>(i);
		auto res = is_string_error(s, t);
		if (res) {
			return res;
		}
	}
	return {};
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

namespace ale {
namespace parser {

template <typename stream_t>
stream_t& operator<< (stream_t& os, const error_e t)
{
	os << error_to_string(t);
	return os;
}

} // namespace parser
} // namespace ale
