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
	Number,
	/// @verbatim "[^"]*" @endverbatim
	String,
	/// @verbatim true @endverbatim
	True,
	/// @verbatim false @endverbatim
	False,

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

	/// @verbatim ! @endverbatim
	Exclamation_Mark,
	/// @verbatim || @endverbatim
	Pipe2,
	/// @verbatim | @endverbatim
	Pipe,
	/// @verbatim && @endverbatim
	Ampersand2,
	/// @verbatim & @endverbatim
	Ampersand,

	/// @verbatim not @endverbatim
	Not,
	/// @verbatim and @endverbatim
	And,
	/// @verbatim or @endverbatim
	Or,

	/// @verbatim == @endverbatim
	Equal2,
	/// @verbatim != @endverbatim
	Not_Equal,
	/// @verbatim <= @endverbatim
	Less_Than_Equal,
	/// @verbatim < @endverbatim
	Less_Than,
	/// @verbatim >= @endverbatim
	Greater_Than_Equal,
	/// @verbatim > @endverbatim
	Greater_Than,

	/// @verbatim = @endverbatim
	Equal,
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
	/// @verbatim fn @endverbatim
	Keyword_Function,

	/// @verbatim : @endverbatim
	Colon,
	/// @verbatim ; @endverbatim
	Semicolon,
	/// @verbatim , @endverbatim
	Comma,
	/// @verbatim ... @endverbatim
	Dot3,

	None
};

} // namespace lexer
} // namespace ale
