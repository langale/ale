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
	Expected_Comma_List_Variables,
	Expected_Comma_List_Expressions_Boolean,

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

} // namespace parser
} // namespace ale
