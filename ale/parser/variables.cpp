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
#include <string>

// ale includes
#include <ale/logger.hpp>

#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>

#include <ale/parser/result.hpp>
#include <ale/parser/arithmetic_expression.hpp>

#include <ale/ast/n_ary_nodes/subscripted_variable_node.hpp>

#include <ale/ast/zero_ary_nodes/variable_node.hpp>

namespace ale {
namespace parser {

#define UNEXPECTED_END_OF_INPUT(msg)                                           \
	if (i == tokens.size<token>()) {                                           \
		error() << ERROR_LOCATION << '\n';                                     \
		error() << "    " << msg << '\n';                                      \
		return result::make_match_error(start_i);                              \
	}

/* -------------------------------------------------------------------------- */

typedef lexer::_token_type toktype;
typedef lexer::_token token;

/* -------------------------------------------------------------------------- */

typedef ast::n_ary_node n_ary;
typedef ast::subscripted_variable_node subscripted_variable;

typedef ast::zero_ary_node zero_ary;
typedef ast::variable_node variable;

/* -------------------------------------------------------------------------- */

result
parse_subscripted_variable(lexer::token_vector& tokens, std::size_t i) noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

#if defined DEBUG
	assert(tokens[toktype{i}] == lexer::token_type::identifier);
#endif

	const std::string& var_id = tokens[token{i}];

	++i;
	if (i == tokens.size<token>()) {
		// Program ends here. This is not a subscripted variable
		return result::make_null(start_i);
	}

	if (tokens[toktype{i}] != lexer::token_type::underscore) {
		// this is not a *subscripted* variable
		return result::make_null(start_i);
	}

	std::unique_ptr<subscripted_variable> var =
		std::make_unique<subscripted_variable>();
	var->set_variable_name(var_id);

	while (i < tokens.size<token>() and
		   tokens[toktype{i}] == lexer::token_type::underscore) {
		++i;
		UNEXPECTED_END_OF_INPUT(
			"Unexpected end of program after underscore '_'.\n"
		);

		if (tokens[toktype{i}] != lexer::token_type::curly_bracket_left) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Expected left curly bracket '{'.\n";
			return result::make_match_error(start_i);
		}

		++i;
		UNEXPECTED_END_OF_INPUT("Unexpected end of program after '{'.\n");

		result expr = parse_arithmetic_expression(tokens, i);
		if (expr.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_match_error(start_i);
		}
		if (not expr.match) {
			error() << ERROR_LOCATION << '\n';
			error() << "    No arithmetic expression could be matched.\n";
			return result::make_match_error(start_i);
		}
		i = expr.next;
		UNEXPECTED_END_OF_INPUT(
			"Unexpected end of program after arithmetic expression.\n"
		);

		var->push_node(std::move(expr.node), true);

		if (tokens[toktype{i}] != lexer::token_type::curly_bracket_right) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Unmatched left curly bracket '{'.\n";
			error() << "    Found '"
					<< lexer::token_type_to_string(tokens[toktype{i}])
					<< "'.\n";
			return result::make_match_error(start_i);
		}

		++i;
	}

	return {
		.node = std::move(var),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = false
	};
}

result parse_variable(lexer::token_vector& tokens, std::size_t i) noexcept
{
	if (i == tokens.size<token>()) {
		return result::make_null(i);
	}

#if defined DEBUG
	assert(tokens[toktype{i}] == lexer::token_type::identifier);
#endif

	std::unique_ptr<variable> var;
	var = ast::make_variable_node(tokens[token{i}]);

	return {
		.node = std::move(var),
		.next = i + 1,
		.match = true,
		.error = false,
		.is_parenthesized = false
	};
}

result parse_subscripted_variable__or__variable(
	lexer::token_vector& tokens, std::size_t i
) noexcept
{
	if (i == tokens.size<token>()) {
		return result::make_null(i);
	}
	const std::size_t start_i = i;

#if defined DEBUG
	assert(tokens[toktype{i}] == lexer::token_type::identifier);
#endif

	// Try parsing a subscripted variable first. If that fails, we have
	// a single variable

	result subscript = parse_subscripted_variable(tokens, i);
	if (subscript.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, subscript.match, true);
	}
	if (subscript.match) {
		return {
			.node = std::move(subscript.node),
			.next = subscript.next,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	return parse_variable(tokens, i);
}

} // namespace parser
} // namespace ale
