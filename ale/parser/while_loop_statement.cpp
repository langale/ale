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

#include <ale/logger.hpp>
#include <ale/parser/utils/result.hpp>
#include <ale/parser/parser.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/ast/binary_nodes/while_loop_node.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

typedef ast::binary_node binary;
typedef ast::while_loop_node while_loop;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size<lexer::token>()) {                                    \
		return unexpected_end_of_program_error(                                \
			rule,                                                              \
			message,                                                           \
			tokens[lexer::tokentype{i - 1}],                                   \
			tokens[lexer::linenum{i - 1}],                                     \
			i                                                                  \
		);                                                                     \
	}

result parse_while_loop_statement(lexer::token_vector& tokens, size_t i)
{
	if (i == tokens.size<lexer::token>()) {
		return end_of_program_t{};
	}

	if (tokens[lexer::tokentype{i}] != lexer::token_type::keyword_while) {
		return unmatched_rule_t{};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_while_statement,
		"Unexpected end of program at 'while' keyword."
	);

	if (tokens[lexer::tokentype{i}] != lexer::token_type::parenthesis_left) {
		return match_error_t{
			.rules = {rule_t::parse_while_statement},
			.errors = {error_t::expected_parenthesis_left},
			.messages = {std::format(
				"Expected left parenthesis '(' after while token. "
				"Instead found: '{}'.",
				lexer::token_type_to_string(tokens[lexer::tokentype{i}])
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_while_statement,
		"Unexpected end of program after 'while ('."
	);

	result condition_ = parse_boolean_expression(tokens, i);
	if (result_is_match_error(condition_)) {
		return append_error(
			std::move(condition_),
			rule_t::parse_while_statement,
			error_t::expected_expression_boolean,
			"Expected boolean expression in the condition of a while loop.",
			i
		);
	}
	if (result_is_unmatched_rule(condition_)) {
		return match_error_t{
			.rules = {rule_t::parse_expression_boolean},
			.errors = {error_t::expected_expression_boolean},
			.messages = {"Expected boolean expression."},
			.program_token_numbers = {i}
		};
	}

	auto condition = std::move(std::get<matched_node_t>(condition_));
	i = condition.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_while_statement,
		"Unexpected end of program when trying to match a ')' after 'while "
		"(...'."
	);

	if (tokens[lexer::tokentype{i}] != lexer::token_type::parenthesis_right) {
		return match_error_t{
			.rules = {rule_t::parse_while_statement},
			.errors = {error_t::expected_parenthesis_right},
			.messages = {std::format(
				"Expected right parenthesis ')'. Instead found: '{}'.",
				lexer::token_type_to_string(tokens[lexer::tokentype{i}])
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_while_statement,
		"Unexpected end of program after 'while (...)'."
	);

	if (tokens[lexer::tokentype{i}] != lexer::token_type::curly_bracket_left) {
		return match_error_t{
			.rules = {rule_t::parse_while_statement},
			.errors = {error_t::expected_curly_bracket_left},
			.messages = {std::format(
				"Expected left curly bracket. Instead found: '{}'.",
				lexer::token_type_to_string(tokens[lexer::tokentype{i}])
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	result body_ = parse_program(tokens, i);
	if (result_is_match_error(body_)) {
		return append_error(
			std::move(body_),
			rule_t::parse_while_statement,
			error_t::expected_program,
			"Expected program within while loop.",
			i
		);
	}
	if (result_is_unmatched_rule(body_)) {
		return match_error_t{
			.rules = {rule_t::parse_while_statement},
			.errors = {error_t::expected_program},
			.messages = {"Expected program within while loop."},
			.program_token_numbers = {i}
		};
	}

	auto body = std::move(std::get<matched_node_t>(body_));
	i = body.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_while_statement,
		"Unexpected end of program when trying to match a '}' after while "
		"(...) {...'."
	);

	if (tokens[lexer::tokentype{i}] != lexer::token_type::curly_bracket_right) {
		return match_error_t{
			.rules = {rule_t::parse_while_statement},
			.errors = {error_t::expected_curly_bracket_right},
			.messages = {std::format(
				"Expected right curly bracket. Instead found: '{}'.",
				lexer::token_type_to_string(tokens[lexer::tokentype{i}])
			)},
			.program_token_numbers = {i}
		};
	}

	auto n = std::make_unique<while_loop>();
	n->set_left_child(std::move(condition.node));
	n->set_right_child(std::move(body.node));
	return matched_node_t{
		.node = std::move(n),
		.next_token = i + 1,
		.is_parenthesized = false
	};
}

} // namespace parser
} // namespace ale
