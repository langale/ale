/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/lluisalemanypuig/alelang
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

// ale includes
#include <ale/logger.hpp>

#include <ale/parser/result.hpp>
#include <ale/parser/parser.hpp>
#include <ale/parser/variables.hpp>

#include <ale/ast/n_ary_nodes/subscripted_variable_node.hpp>

#include <ale/ast/binary_nodes/variable_sequence_node.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

typedef lexer::_token_type toktype;
typedef lexer::_token token;

/* -------------------------------------------------------------------------- */

typedef ast::n_ary_node n_ary;
typedef ast::subscripted_variable_node subscripted_variable;

typedef ast::binary_node binary;
typedef ast::variable_sequence_node variable_sequence;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(msg)                                           \
	if (i == tokens.size<token>()) {                                           \
		error() << ERROR_LOCATION << '\n';                                     \
		error() << "    " << msg << '\n';                                      \
		return result::make_match_error(start_i);                              \
	}

result parse_variable_sequence(
	lexer::token_vector& tokens, std::size_t i, const lexer::token_type op
) noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

	if (tokens[toktype{i}] != lexer::token_type::identifier) {
		// this is not a variable sequence
		return result::make_null(start_i);
	}

	/* ---------------------------------------------------------------------- */
	// parse subscripted variable

	result first_variable = parse_subscripted_variable(tokens, i);
	if (first_variable.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_match_error(start_i);
	}
	if (not first_variable.match) {
		// If this does not start with a subscripted variable, then this is not
		// a variable sequence.
		return result::make_null(start_i);
	}

	i = first_variable.next;
	UNEXPECTED_END_OF_INPUT(
		"Unexpected end of program after subscripted variable.\n"
	);

	/* ---------------------------------------------------------------------- */
	// parse:  op '...' op

	if (tokens[toktype{i}] != op) {
		return result::make_null(start_i);
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		"Unexpected end of program after '" << lexer::token_type_to_string(op)
											<< "'.\n"
	);

	if (tokens[toktype{i}] != lexer::token_type::sequence_dotdotdot) {
		return result::make_null(start_i);
	}
	++i;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program after '...'.\n");

	if (tokens[toktype{i}] != op) {
		return result::make_null(start_i);
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		"Unexpected end of program after '" << lexer::token_type_to_string(op)
											<< "'.\n"
	);

	/* ---------------------------------------------------------------------- */

	result second_variable = parse_subscripted_variable(tokens, i);
	if (second_variable.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_match_error(start_i);
	}
	if (not second_variable.match) {
		error() << ERROR_LOCATION << '\n';
		error(
		) << "    Expected another subscripted variable after\n"
		  << "        "
		  << lexer::token_type_to_string(lexer::token_type::sequence_dotdotdot)
		  << "        " << lexer::token_type_to_string(op);
		return result::make_match_error(start_i);
	}
	i = second_variable.next;

	std::unique_ptr<variable_sequence> var_seq =
		std::make_unique<variable_sequence>();
	var_seq->set_left_child(std::move(first_variable.node));
	var_seq->set_right_child(std::move(second_variable.node));
	if (not var_seq->check_range_is_Ok()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Range of variables is not Ok.\n";
		return result::make_match_error(start_i);
	}

	return {
		.node = std::move(var_seq),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = false
	};
}

} // namespace parser
} // namespace ale
