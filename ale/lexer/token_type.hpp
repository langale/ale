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

// C++ includes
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
enum class token_type {
	/// @verbatim \d+(\.\d+)? @endverbatim
	literal_number,
	/// @verbatim "[^"]*" @endverbatim
	literal_string,
	/// @verbatim [_a-zA-Z]+[_a-zA-Z0-9]* @endverbatim
	identifier,

	/// @verbatim true @endverbatim
	True,
	/// @verbatim false @endverbatim
	False,

	/// @verbatim + @endverbatim
	op_plus,
	/// @verbatim - @endverbatim
	op_minus,
	/// @verbatim * @endverbatim
	op_asterisk,
	/// @verbatim / @endverbatim
	op_slash,
	/// @verbatim ^ @endverbatim
	op_circumflex,
	/// @verbatim % @endverbatim
	op_percentage,

	/// @verbatim !, not @endverbatim
	op_log_not,
	/// @verbatim || , or @endverbatim
	op_log_or,
	/// @verbatim && , and @endverbatim
	op_log_and,
	/// @verbatim | @endverbatim
	op_bitwise_or,
	/// @verbatim & @endverbatim
	op_bitwise_and,

	/// @verbatim == @endverbatim
	op_equal,
	/// @verbatim != @endverbatim
	op_not_equal,
	/// @verbatim <= @endverbatim
	op_less_equal,
	/// @verbatim < @endverbatim
	op_less_than,
	/// @verbatim >= @endverbatim
	op_greater_equal,
	/// @verbatim > @endverbatim
	op_greater_than,

	/// @verbatim = @endverbatim
	op_assignation,
	/// @verbatim _ @endverbatim
	underscore,

	/// @verbatim ( @endverbatim
	parenthesis_left,
	/// @verbatim ) @endverbatim
	parenthesis_right,
	/// @verbatim { @endverbatim
	curly_bracket_left,
	/// @verbatim } @endverbatim
	curly_bracket_right,

	/// @verbatim let @endverbatim
	keyword_let,
	/// @verbatim const @endverbatim
	keyword_const,
	/// @verbatim declare @endverbatim
	keyword_declare,
	/// @verbatim if @endverbatim
	keyword_if,
	/// @verbatim else @endverbatim
	keyword_else,
	/// @verbatim while @endverbatim
	keyword_while,

	/// @verbatim ; @endverbatim
	delimiter_semicolon,
	/// @verbatim , @endverbatim
	delimiter_comma,
	/// @verbatim ... @endverbatim
	sequence_dotdotdot,
};

[[nodiscard]] constexpr inline std::string_view
token_type_to_string(const token_type& t) noexcept
{
	switch (t) {
	case token_type::literal_number:	  return "literal_number";
	case token_type::literal_string:	  return "literal_string";
	case token_type::identifier:		  return "identifier";
	case token_type::True:				  return "True";
	case token_type::False:				  return "False";
	case token_type::op_plus:			  return "op plus (+)";
	case token_type::op_minus:			  return "op minus (-)";
	case token_type::op_asterisk:		  return "op asterisk (*)";
	case token_type::op_slash:			  return "op slash (/)";
	case token_type::op_circumflex:		  return "op circumflex (^)";
	case token_type::op_percentage:		  return "op percentage (%)";
	case token_type::op_log_not:		  return "op not (!)";
	case token_type::op_log_and:		  return "op and (&&)";
	case token_type::op_log_or:			  return "op or (||)";
	case token_type::op_bitwise_and:	  return "op and (&)";
	case token_type::op_bitwise_or:		  return "op or (|)";
	case token_type::op_equal:			  return "op  equal (==)";
	case token_type::op_not_equal:		  return "op not equal (!=)";
	case token_type::op_less_equal:		  return "op less equal (<=)";
	case token_type::op_less_than:		  return "op less than (<)";
	case token_type::op_greater_equal:	  return "op greater equal (>=)";
	case token_type::op_greater_than:	  return "op greater than (>)";
	case token_type::op_assignation:	  return "op assignation (=)";
	case token_type::parenthesis_left:	  return "parenthesis (";
	case token_type::parenthesis_right:	  return "parenthesis )";
	case token_type::curly_bracket_left:  return "curly bracket {";
	case token_type::curly_bracket_right: return "curly bracket }";
	case token_type::keyword_let:		  return "declaration (let)";
	case token_type::keyword_const:		  return "declaration (const)";
	case token_type::keyword_declare:	  return "declaration (declare)";
	case token_type::keyword_if:		  return "conditional (if)";
	case token_type::keyword_else:		  return "conditional (else)";
	case token_type::keyword_while:		  return "loop (while)";
	case token_type::delimiter_semicolon: return "delimiter ;";
	case token_type::delimiter_comma:	  return "delimiter ,";
	case token_type::sequence_dotdotdot:  return "sequence (...)";
	case token_type::underscore:		  return "underscore (_)";
	}
	return "Error: unhandled token type";
}

} // namespace lexer
} // namespace ale
