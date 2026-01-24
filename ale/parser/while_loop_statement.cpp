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
#include <ale/parser/boolean_expression.hpp>

#include <ale/ast/binary_nodes/while_loop_node.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

typedef lexer::_token_type toktype;
typedef lexer::_token token;

/* -------------------------------------------------------------------------- */

typedef ast::binary_node binary;
typedef ast::while_loop_node while_loop;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(msg)                                           \
	if (i == tokens.size<token>()) {                                           \
		error() << ERROR_LOCATION << '\n';                                     \
		error() << "    " << msg << '\n';                                      \
		return result::make_match_error(start_i);                              \
	}

result
parse_while_loop_statement(lexer::token_vector& tokens, std::size_t i) noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

	if (tokens[toktype{i}] != lexer::token_type::keyword_while) {
		return result::make_null(start_i);
	}

	++i;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program at 'while' keyword.");

	if (tokens[toktype{i}] != lexer::token_type::parenthesis_left) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Expected '(' at while statement\n";
		return result::make_match_error(start_i);
	}

	++i;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program after 'while ('.");

	result condition = parse_boolean_expression(tokens, i);
	if (not condition.match) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Expected Boolean expression.\n";
		return result::make_match_error(start_i);
	}
	if (condition.node == nullptr) {
		error() << ERROR_LOCATION << '\n';
		error() << "    A Boolean expression was matched but the node is not "
				   "valid.\n";
		return result::make_match_error(start_i);
	}

	i = condition.next;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program when trying to match a "
							"')' after 'while (...'.");

	if (tokens[toktype{i}] != lexer::token_type::parenthesis_right) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Expected ')' at while statement\n";
		return result::make_match_error(start_i);
	}

	++i;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program after 'while (...)'.");

	if (tokens[toktype{i}] != lexer::token_type::curly_bracket_left) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Expected '{' at while statement\n";
		return result::make_match_error(start_i);
	}

	++i;
	result first_body = parse_program(tokens, i);
	if (first_body.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, first_body.match, true);
	}
	if (not first_body.match) {
		error() << ERROR_LOCATION << '\n';
		error() << "    We required another program in Ale within the block.\n";
		return result::make_match_error(start_i);
	}

	i = first_body.next;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program when trying to match a "
							"'}' after while (...) {...'.");

	if (tokens[toktype{i}] != lexer::token_type::curly_bracket_right) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Unmatched left curly bracket '{'.\n";
		error() << "    Found '"
				<< lexer::token_type_to_string(tokens[toktype{i}])
				<< "' instead.\n";
		return result::make_match_error(start_i);
	}

	std::unique_ptr<while_loop> n = std::make_unique<while_loop>();
	n->set_left_child(std::move(condition.node));
	n->set_right_child(std::move(first_body.node));
	return {
		.node = std::move(n),
		.next = i + 1,
		.match = true,
		.error = false,
		.is_parenthesized = false
	};
}

} // namespace parser
} // namespace ale
