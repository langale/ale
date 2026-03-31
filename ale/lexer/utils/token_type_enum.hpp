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

	None
};

} // namespace lexer
} // namespace ale
