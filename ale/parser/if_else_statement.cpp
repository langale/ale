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

// C++ includes
#if defined DEBUG
#include <cassert>
#endif

// ale includes
#include <ale/logger.hpp>

#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>

#include <ale/parser/result.hpp>
#include <ale/parser/parser.hpp>
#include <ale/parser/boolean_expression.hpp>

#include <ale/ast/ternary_nodes/if_else_node.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

typedef lexer::_token_type toktype;
typedef lexer::_token token;

/* -------------------------------------------------------------------------- */

typedef ast::ternary_node ternary;
typedef ast::if_else_node if_else;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(msg)                                           \
	if (i == tokens.size<token>()) {                                           \
		error() << ERROR_LOCATION << '\n';                                     \
		error() << "    " << msg << '\n';                                      \
		return result::make_match_error(start_i);                              \
	}

result
parse_if_else_statement(lexer::token_vector& tokens, std::size_t i) noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

	if (tokens[toktype{i}] != lexer::token_type::keyword_if) {
		return result::make_null(start_i);
	}

	++i;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program at 'if' keyword.");

	if (tokens[toktype{i}] != lexer::token_type::parenthesis_left) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Expected '(' at if statement\n";
		return result::make_match_error(start_i);
	}

	++i;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program after 'if ('.");

	result condition = parse_boolean_expression(tokens, i);
	if (not condition.match) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Expected Boolean expression.\n";
		return result::make_null(start_i, true);
	}
	if (condition.node == nullptr) {
		error() << ERROR_LOCATION << '\n';
		error() << "    A Boolean expression was matched but the node is not "
				   "valid.\n";
		return result::make_match_error(start_i);
	}

	i = condition.next;
	UNEXPECTED_END_OF_INPUT(
		"Unexpected end of program when trying to match a ')' after 'if (...'."
	);

	if (tokens[toktype{i}] != lexer::token_type::parenthesis_right) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Expected ')' at if statement\n";
		return result::make_match_error(start_i);
	}

	++i;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program after 'if (...)'.");

	if (tokens[toktype{i}] != lexer::token_type::curly_bracket_left) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Expected '{' at if statement\n";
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
							"'}' after if (...) {...'.");

	if (tokens[toktype{i}] != lexer::token_type::curly_bracket_right) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Unmatched left curly bracket '{'.\n";
		error() << "    Found '"
				<< lexer::token_type_to_string(tokens[toktype{i}])
				<< "' instead.\n";
		return result::make_match_error(start_i);
	}

	++i;

	std::unique_ptr<if_else> conditional_if_else = std::make_unique<if_else>();
	conditional_if_else->set_first_child(std::move(condition.node));
	conditional_if_else->set_second_child(std::move(first_body.node));

	// all input tokens were consumed
	if (i == tokens.size<token>()) {
		return {
			.node = std::move(conditional_if_else),
			.next = i,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	if (tokens[toktype{i}] == lexer::token_type::keyword_else) {

		++i;
		UNEXPECTED_END_OF_INPUT("Unexpected end of program at 'else' keyword.");

		if (tokens[toktype{i}] == lexer::token_type::curly_bracket_left) {

			++i;
			result second_body = parse_program(tokens, i);
			if (second_body.error) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Something went wrong.\n";
				return result::make_null(start_i, second_body.match, true);
			}
			if (not second_body.match) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Another program in Ale is required within the "
						   "block.\n";
				return result::make_match_error(start_i);
			}
			conditional_if_else->set_third_child(std::move(second_body.node));

			i = second_body.next;
			UNEXPECTED_END_OF_INPUT("Unexpected end of program when trying to "
									"match left curly bracket '{'.");

			if (tokens[toktype{i}] != lexer::token_type::curly_bracket_right) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Unmatched left curly bracket '{'.\n";
				return result::make_match_error(start_i);
			}

			++i;
		}
		else if (tokens[toktype{i}] == lexer::token_type::keyword_if) {
			result second_body = parse_if_else_statement(tokens, i);
			if (second_body.error) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Something went wrong.\n";
				return result::make_null(start_i, second_body.match, true);
			}
			if (not second_body.match) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Another program in Ale is required within the "
						   "block.\n";
				return result::make_match_error(start_i);
			}
			conditional_if_else->set_third_child(std::move(second_body.node));
			i = second_body.next;
		}
		else {
			error() << ERROR_LOCATION << '\n';
			error() << "    Expected either 'if' or '{' after 'else'.\n";
			return result::make_match_error(start_i);
		}
	}

	return {
		.node = std::move(conditional_if_else),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = false
	};
}

} // namespace parser
} // namespace ale
