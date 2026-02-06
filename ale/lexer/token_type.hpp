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
enum class token_type_t : std::uint8_t {
	/// @verbatim \d+(\.\d+)? @endverbatim
	Literal_Number,
	/// @verbatim "[^"]*" @endverbatim
	Literal_String,
	/// @verbatim [_a-zA-Z]+[_a-zA-Z0-9]* @endverbatim
	Identifier,

	/// @verbatim true @endverbatim
	True,
	/// @verbatim false @endverbatim
	False,

	/// @verbatim + @endverbatim
	Op_Plus,
	/// @verbatim - @endverbatim
	Op_Minus,
	/// @verbatim * @endverbatim
	Op_Asterisk,
	/// @verbatim / @endverbatim
	Op_Slash,
	/// @verbatim ^ @endverbatim
	Op_Circumflex,
	/// @verbatim % @endverbatim
	Op_Percentage,

	/// @verbatim !, not @endverbatim
	Op_Log_Not,
	/// @verbatim || , or @endverbatim
	Op_Log_Or,
	/// @verbatim && , and @endverbatim
	Op_Log_And,
	/// @verbatim | @endverbatim
	Op_Bitwise_Or,
	/// @verbatim & @endverbatim
	Op_Bitwise_And,

	/// @verbatim == @endverbatim
	Op_Equal,
	/// @verbatim != @endverbatim
	Op_Not_Equal,
	/// @verbatim <= @endverbatim
	Op_Less_Equal,
	/// @verbatim < @endverbatim
	Op_Less_Than,
	/// @verbatim >= @endverbatim
	Op_Greater_Equal,
	/// @verbatim > @endverbatim
	Op_Greater_Than,

	/// @verbatim = @endverbatim
	Op_Assignation,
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

	/// @verbatim ; @endverbatim
	Delimiter_Semicolon,
	/// @verbatim , @endverbatim
	Delimiter_Comma,
	/// @verbatim ... @endverbatim
	Sequence_Dotdotdot,
};

[[nodiscard]] constexpr inline std::string_view
token_type_to_string(const token_type_t& t) noexcept
{
	switch (t) {
	case token_type_t::Literal_Number:		return "literal number";
	case token_type_t::Literal_String:		return "literal string";
	case token_type_t::Identifier:			return "identifier";
	case token_type_t::True:				return "True";
	case token_type_t::False:				return "False";
	case token_type_t::Op_Plus:				return "op plus (+)";
	case token_type_t::Op_Minus:			return "op minus (-)";
	case token_type_t::Op_Asterisk:			return "op asterisk (*)";
	case token_type_t::Op_Slash:			return "op slash (/)";
	case token_type_t::Op_Circumflex:		return "op circumflex (^)";
	case token_type_t::Op_Percentage:		return "op percentage (%)";
	case token_type_t::Op_Log_Not:			return "op not (!)";
	case token_type_t::Op_Log_And:			return "op and (&&)";
	case token_type_t::Op_Log_Or:			return "op or (||)";
	case token_type_t::Op_Bitwise_And:		return "op and (&)";
	case token_type_t::Op_Bitwise_Or:		return "op or (|)";
	case token_type_t::Op_Equal:			return "op  equal (==)";
	case token_type_t::Op_Not_Equal:		return "op not equal (!=)";
	case token_type_t::Op_Less_Equal:		return "op less equal (<=)";
	case token_type_t::Op_Less_Than:		return "op less than (<)";
	case token_type_t::Op_Greater_Equal:	return "op greater equal (>=)";
	case token_type_t::Op_Greater_Than:		return "op greater than (>)";
	case token_type_t::Op_Assignation:		return "op assignation (=)";
	case token_type_t::Parenthesis_Left:	return "parenthesis (";
	case token_type_t::Parenthesis_Right:	return "parenthesis )";
	case token_type_t::Curly_Bracket_Left:	return "curly bracket {";
	case token_type_t::Curly_Bracket_Right: return "curly bracket }";
	case token_type_t::Keyword_Let:			return "declaration (let)";
	case token_type_t::Keyword_Const:		return "declaration (const)";
	case token_type_t::Keyword_Declare:		return "declaration (declare)";
	case token_type_t::Keyword_If:			return "conditional (if)";
	case token_type_t::Keyword_Else:		return "conditional (else)";
	case token_type_t::Keyword_While:		return "loop (while)";
	case token_type_t::Delimiter_Semicolon: return "delimiter ;";
	case token_type_t::Delimiter_Comma:		return "delimiter ,";
	case token_type_t::Sequence_Dotdotdot:	return "sequence (...)";
	case token_type_t::Underscore:			return "underscore (_)";
	}
	return "Error: unhandled token type";
}

} // namespace lexer
} // namespace ale

template <>
struct std::formatter<ale::lexer::token_type_t> : std::formatter<std::string> {
	auto
	format(const ale::lexer::token_type_t t, std::format_context& ctx) const
	{
		return std::format_to(
			ctx.out(), "{}", ale::lexer::token_type_to_string(t)
		);
	}
};

template <typename stream_t>
stream_t& operator<< (stream_t& os, const ale::lexer::token_type_t t)
{
	os << ale::lexer::token_type_to_string(t);
	return os;
}
