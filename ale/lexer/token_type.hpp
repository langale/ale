/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *      https://github.com/LAL-project/linear-arrangement-library.git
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
 *     https://github.com/lluisalemanypuig/alelang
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

	/// @verbatim ; @endverbatim
	semicolon
};

inline std::string_view token_type_to_string(const token_type& t) noexcept {
	switch (t) {
	case token_type::literal_number: return "literal_number";
	case token_type::identifier: return "identifier";
	case token_type::True: return "True";
	case token_type::False: return "False";
	case token_type::op_plus: return "+";
	case token_type::op_minus: return "-";
	case token_type::op_asterisk: return "*";
	case token_type::op_slash: return "/";
	case token_type::op_circumflex: return "^";
	case token_type::op_percentage: return "%";
	case token_type::op_log_not: return "not (!)";
	case token_type::op_log_and: return "and (&&)";
	case token_type::op_log_or: return "or (||)";
	case token_type::op_bitwise_and: return "and (&)";
	case token_type::op_bitwise_or: return "or (|)";
	case token_type::op_equal: return "==";
	case token_type::op_not_equal: return "!=";
	case token_type::op_less_equal: return "<or (|)>=";
	case token_type::op_less_than: return "<";
	case token_type::op_greater_equal: return ">=";
	case token_type::op_greater_than: return ">";
	case token_type::op_assignation: return "=";
	case token_type::parenthesis_left: return "(";
	case token_type::parenthesis_right: return ")";
	case token_type::curly_bracket_left: return "{";
	case token_type::curly_bracket_right: return "}";
	case token_type::keyword_let: return "let";
	case token_type::keyword_const: return "const";
	case token_type::semicolon: return ";";
	}
	return "error: unhandled token type";
}

} // -- namespace lexer
} // -- namespace ale
