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

#include <format>
#include <cstdint>
#include <string_view>

namespace ale {
namespace lexer {

/**
 * @brief The different types of tokens admissible.
 *
 * These are used to tokenize the file in order to more easily parse it and
 * build the AST. Each element in the enumeration is documented with the regular
 * expression used to detect each token type.
 */
enum class token_type_e : std::uint8_t {
	/// @verbatim \d+(\.\d+)? @endverbatim
	Literal_Number,
	/// @verbatim "[^"]*" @endverbatim
	Literal_String,
	/// @verbatim true @endverbatim
	Literal_True,
	/// @verbatim false @endverbatim
	Literal_False,

	/// @verbatim [_a-zA-Z]+[_a-zA-Z0-9]* @endverbatim
	Identifier,

	/// @verbatim + @endverbatim
	Plus,
	/// @verbatim - @endverbatim
	Dash,
	/// @verbatim * @endverbatim
	Asterisk,
	/// @verbatim / @endverbatim
	Slash,
	/// @verbatim ^ @endverbatim
	Caret,
	/// @verbatim % @endverbatim
	Percentage,

	/// @verbatim !, not @endverbatim
	Not,
	/// @verbatim || , or @endverbatim
	Logical_Or,
	/// @verbatim && , and @endverbatim
	Logical_And,
	/// @verbatim | @endverbatim
	Bitwise_Or,
	/// @verbatim & @endverbatim
	Bitwise_And,

	/// @verbatim == @endverbatim
	Equal,
	/// @verbatim != @endverbatim
	Not_Equal,
	/// @verbatim <= @endverbatim
	Less_Equal,
	/// @verbatim < @endverbatim
	Less_Than,
	/// @verbatim >= @endverbatim
	Greater_Equal,
	/// @verbatim > @endverbatim
	Greater_Than,

	/// @verbatim = @endverbatim
	Assignation,
	/// @verbatim _ @endverbatim
	Underscore,

	/// @verbatim ( @endverbatim
	Parenthesis_Left,
	/// @verbatim ) @endverbatim
	Parenthesis_Right,
	/// @verbatim { @endverbatim
	Curly_Bracket_Left,
	/// @verbatim } @endverbatim
	Curly_Bracket_Right,
	/// @verbatim { @endverbatim
	Square_Bracket_Left,
	/// @verbatim } @endverbatim
	Square_Bracket_Right,

	/// @verbatim let @endverbatim
	Keyword_Let,
	/// @verbatim const @endverbatim
	Keyword_Const,
	/// @verbatim declare @endverbatim
	Keyword_Declare,
	/// @verbatim if @endverbatim
	Keyword_If,
	/// @verbatim else @endverbatim
	Keyword_Else,
	/// @verbatim while @endverbatim
	Keyword_While,

	/// @verbatim : @endverbatim
	Colon,
	/// @verbatim ; @endverbatim
	Semicolon,
	/// @verbatim , @endverbatim
	Comma,
	/// @verbatim ... @endverbatim
	Dotdotdot,
};

[[nodiscard]] constexpr std::string_view
token_type_to_string(const token_type_e& t) noexcept
{
	switch (t) {
	case token_type_e::Literal_Number:		 return "literal number";
	case token_type_e::Literal_String:		 return "literal string";
	case token_type_e::Literal_True:		 return "Literal true";
	case token_type_e::Literal_False:		 return "Literal false";
	case token_type_e::Identifier:			 return "identifier";
	case token_type_e::Plus:				 return "plus (+)";
	case token_type_e::Dash:				 return "dash (-)";
	case token_type_e::Asterisk:			 return "asterisk (*)";
	case token_type_e::Slash:				 return "slash (/)";
	case token_type_e::Caret:				 return "circumflex (^)";
	case token_type_e::Percentage:			 return "percentage (%)";
	case token_type_e::Not:					 return "not (!)";
	case token_type_e::Logical_And:			 return "logical and (&&)";
	case token_type_e::Logical_Or:			 return "logical or (||)";
	case token_type_e::Bitwise_And:			 return "bitwise and (&)";
	case token_type_e::Bitwise_Or:			 return "bitwise or (|)";
	case token_type_e::Equal:				 return "equal (==)";
	case token_type_e::Not_Equal:			 return "not equal (!=)";
	case token_type_e::Less_Equal:			 return "less equal (<=)";
	case token_type_e::Less_Than:			 return "less than (<)";
	case token_type_e::Greater_Equal:		 return "greater equal (>=)";
	case token_type_e::Greater_Than:		 return "greater than (>)";
	case token_type_e::Assignation:			 return "assignation (=)";
	case token_type_e::Parenthesis_Left:	 return "parenthesis (";
	case token_type_e::Parenthesis_Right:	 return "parenthesis )";
	case token_type_e::Curly_Bracket_Left:	 return "curly bracket {";
	case token_type_e::Curly_Bracket_Right:	 return "curly bracket }";
	case token_type_e::Square_Bracket_Left:	 return "square bracket [";
	case token_type_e::Square_Bracket_Right: return "square bracket ]";
	case token_type_e::Keyword_Let:			 return "keyword declaration 'let'";
	case token_type_e::Keyword_Const:		 return "keyword declaration 'const'";
	case token_type_e::Keyword_Declare:		 return "keyword declaration 'declare'";
	case token_type_e::Keyword_If:			 return "keyword 'if'";
	case token_type_e::Keyword_Else:		 return "keyword 'else'";
	case token_type_e::Keyword_While:		 return "keyword 'while'";
	case token_type_e::Colon:				 return "Colon (:)";
	case token_type_e::Semicolon:			 return "semicolon (;)";
	case token_type_e::Comma:				 return "comma (,)";
	case token_type_e::Dotdotdot:			 return "sequence (...)";
	case token_type_e::Underscore:			 return "underscore (_)";
	default:								 return "Error: unhandled token type";
	}
}

} // namespace lexer
} // namespace ale

template <>
struct std::formatter<ale::lexer::token_type_e> : std::formatter<std::string> {
	auto
	format(const ale::lexer::token_type_e t, std::format_context& ctx) const
	{
		return std::format_to(
			ctx.out(), "{}", ale::lexer::token_type_to_string(t)
		);
	}
};

namespace ale {
namespace lexer {

template <typename stream_t>
stream_t& operator<< (stream_t& os, const token_type_e t)
{
	os << token_type_to_string(t);
	return os;
}

} // namespace lexer
} // namespace ale
