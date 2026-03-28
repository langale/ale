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
	case token_type_e::Literal_Number:		 return "Literal_Number";
	case token_type_e::Literal_String:		 return "Literal_String";
	case token_type_e::Literal_True:		 return "Literal_True";
	case token_type_e::Literal_False:		 return "Literal_False";
	case token_type_e::Identifier:			 return "Identifier";
	case token_type_e::Plus:				 return "Plus";
	case token_type_e::Dash:				 return "Dash";
	case token_type_e::Asterisk:			 return "Asterisk";
	case token_type_e::Slash:				 return "Slash";
	case token_type_e::Caret:				 return "Caret";
	case token_type_e::Percentage:			 return "Percentage";
	case token_type_e::Not:					 return "Not";
	case token_type_e::Logical_And:			 return "Logical_And";
	case token_type_e::Logical_Or:			 return "Logical_Or";
	case token_type_e::Bitwise_And:			 return "Bitwise_And";
	case token_type_e::Bitwise_Or:			 return "Bitwise_Or";
	case token_type_e::Equal:				 return "Equal";
	case token_type_e::Not_Equal:			 return "Not_Equal";
	case token_type_e::Less_Equal:			 return "Less_Equal";
	case token_type_e::Less_Than:			 return "Less_Than";
	case token_type_e::Greater_Equal:		 return "Greater_Equal";
	case token_type_e::Greater_Than:		 return "Greater_Than";
	case token_type_e::Assignation:			 return "Assignation";
	case token_type_e::Parenthesis_Left:	 return "Parenthesis_Left";
	case token_type_e::Parenthesis_Right:	 return "Parenthesis_Right";
	case token_type_e::Curly_Bracket_Left:	 return "Curly_Bracket_Left";
	case token_type_e::Curly_Bracket_Right:	 return "Curly_Bracket_Right";
	case token_type_e::Square_Bracket_Left:	 return "Square_Bracket_Left";
	case token_type_e::Square_Bracket_Right: return "Square_Bracket_Right";
	case token_type_e::Keyword_Let:			 return "Keyword_Let";
	case token_type_e::Keyword_Const:		 return "Keyword_Const";
	case token_type_e::Keyword_Declare:		 return "Keyword_Declare";
	case token_type_e::Keyword_If:			 return "Keyword_If";
	case token_type_e::Keyword_Else:		 return "Keyword_Else";
	case token_type_e::Keyword_While:		 return "Keyword_While";
	case token_type_e::Colon:				 return "Colon";
	case token_type_e::Semicolon:			 return "Semicolon";
	case token_type_e::Comma:				 return "Comma";
	case token_type_e::Dotdotdot:			 return "Sequence";
	case token_type_e::Underscore:			 return "Underscore";
	}
	return "?";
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
