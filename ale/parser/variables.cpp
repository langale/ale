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

#if defined DEBUG
#include <cassert>
#endif
#include <string>

#include <ale/logger.hpp>
#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>
#include <ale/ast/n_ary_nodes/subscripted_variable_node.hpp>
#include <ale/ast/zero_ary_nodes/variable_node.hpp>
#include <ale/parser/utils/result.hpp>
#include <ale/parser/arithmetic_expression.hpp>

namespace ale {
namespace parser {

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size<token>()) {                                           \
		return unexpected_end_of_program_error(                                \
			rule, tokens[lexer::line_num_{i - 1}], i, message                  \
		);                                                                     \
	}

/* -------------------------------------------------------------------------- */

typedef lexer::token_type_ toktype;
typedef lexer::token_ token;

/* -------------------------------------------------------------------------- */

typedef ast::n_ary_node n_ary;
typedef ast::subscripted_variable_node subscripted_variable;

typedef ast::zero_ary_node zero_ary;
typedef ast::variable_node variable;

/* -------------------------------------------------------------------------- */

namespace detail {

result
parse_subscripted_variable(lexer::token_vector& tokens, std::size_t i) noexcept
{
#if defined DEBUG
	assert(tokens[toktype{i}] == lexer::token_type::identifier);
#endif

	const std::string& var_id = tokens[token{i}];

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_subscripted_variable,
		std::format(
			"Unexpected end of program after identifier '{}'.\n", var_id
		)
	);

	if (tokens[toktype{i}] != lexer::token_type::underscore) {
		// this is not a *subscripted* variable
		return try_next_rule_t{};
	}

	auto var = std::make_unique<subscripted_variable>();
	var->set_variable_name(var_id);

	while (i < tokens.size<token>() and
		   tokens[toktype{i}] == lexer::token_type::underscore) {
		++i;
		UNEXPECTED_END_OF_INPUT(
			rule_t::parse_subscripted_variable,
			"Unexpected end of program after underscore '_'.\n"
		);

		if (tokens[toktype{i}] != lexer::token_type::curly_bracket_left) {
			return match_error_t{
				.error = error_t::rule_not_matched,
				.rule = rule_t::parse_subscripted_variable,
				.message = "Expected left curly bracket '{'.",
				.line = tokens[lexer::line_num_{i}],
				.token_number = i
			};
		}

		++i;
		UNEXPECTED_END_OF_INPUT(
			rule_t::parse_subscripted_variable,
			"Unexpected end of program after '{'.\n"
		);

		result expr = parse_arithmetic_expression(tokens, i);
		if (result_is_match_error(expr)) {
			return expr;
		}

#if defined DEBUG
		assert(result_is_matched_node(expr));
#endif

		matched_node_t expr_res = std::move(std::get<matched_node_t>(expr));
		i = expr_res.next_token;
		UNEXPECTED_END_OF_INPUT(
			rule_t::parse_subscripted_variable,
			"Unexpected end of program after arithmetic expression.\n"
		);

		var->push_node(std::move(expr_res.node), true);

		if (tokens[toktype{i}] != lexer::token_type::curly_bracket_right) {
			return match_error_t{
				.error = error_t::rule_not_matched,
				.rule = rule_t::parse_subscripted_variable,
				.message = std::format(
					"Unmatched left curly bracket. Found '{}' instead.",
					lexer::token_type_to_string(tokens[toktype{i}])
				),
				.line = tokens[lexer::line_num_{i}],
				.token_number = i
			};
		}

		++i;
	}

	return matched_node_t{
		.node = std::move(var), .next_token = i, .is_parenthesized = false
	};
}

result parse_variable(lexer::token_vector& tokens, std::size_t i) noexcept
{
#if defined DEBUG
	assert(tokens[toktype{i}] == lexer::token_type::identifier);
#endif

	auto var = ast::make_variable_node(tokens[token{i}]);

	return matched_node_t{
		.node = std::move(var), .next_token = i + 1, .is_parenthesized = false
	};
}

} // namespace detail

result parse_subscripted_variable_or_variable(
	lexer::token_vector& tokens, std::size_t i
) noexcept
{
	if (i == tokens.size<token>()) {
		return end_of_program_t{};
	}
	if (tokens[toktype{i}] != lexer::token_type::identifier) {
		return try_next_rule_t{};
	}

	// Try parsing a subscripted variable first. If that fails, we have
	// a single variable

	result subscript = detail::parse_subscripted_variable(tokens, i);
	if (result_is_match_error(subscript)) {
		return subscript;
	}

	if (result_is_matched_node(subscript)) {
		return subscript;
	}

#if defined DEBUG
	assert(result_is_try_next_rule(subscript));
#endif

	return detail::parse_variable(tokens, i);
}

} // namespace parser
} // namespace ale
