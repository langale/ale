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
#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>
#include <ale/parser/utils/result.hpp>
#include <ale/parser/parser.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/ast/ternary_nodes/if_else_node.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

typedef ast::ternary_node ternary;
typedef ast::if_else_node if_else;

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

result
try_parse_if_else_statement(lexer::token_vector& tokens, size_t i) noexcept
{
	if (i == tokens.size<lexer::token>()) {
		return end_of_program_t{};
	}

	if (tokens[lexer::tokentype{i}] != lexer::token_type::keyword_if) {
		return unmatched_rule_t{};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_if_statement, "Unexpected end of program at 'if' keyword."
	);

	if (tokens[lexer::tokentype{i}] != lexer::token_type::parenthesis_left) {
		return match_error_t{
			.rules = {rule_t::parse_if_statement},
			.errors = {error_t::expected_parenthesis_left},
			.messages = {std::format(
				"Expected right parenthesis '('. Instead found '{}'.",
				lexer::token_type_to_string(tokens[lexer::tokentype{i}])
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_if_statement, "Unexpected end of program after 'if ('."
	);

	result condition_ = parse_boolean_expression(tokens, i);
	if (result_is_match_error(condition_)) {
		return append_error(
			std::move(std::get<match_error_t>(condition_)),
			rule_t::parse_if_statement,
			error_t::expected_expression_boolean,
			"Expected Boolean expression.",
			i
		);
	}
	if (result_is_unmatched_rule(condition_)) {
		return match_error_t{
			.rules = {rule_t::parse_if_statement},
			.errors = {error_t::expected_expression_boolean},
			.messages = {"Expected Boolean expression."},
			.program_token_numbers = {i}
		};
	}

	auto condition = std::move(std::get<matched_node_t>(condition_));
	i = condition.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_if_statement,
		"Unexpected end of program when trying to match a ')' after 'if (...'."
	);

	if (tokens[lexer::tokentype{i}] != lexer::token_type::parenthesis_right) {
		return match_error_t{
			.rules = {rule_t::parse_if_statement},
			.errors = {error_t::expected_parenthesis_right},
			.messages = {std::format(
				"Expected right parenthesis ')'. Instead found '{}'.",
				lexer::token_type_to_string(tokens[lexer::tokentype{i}])
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_if_statement,
		"Unexpected end of program after 'if (...)'."
	);

	if (tokens[lexer::tokentype{i}] != lexer::token_type::curly_bracket_left) {
		return match_error_t{
			.rules = {rule_t::parse_if_statement},
			.errors = {error_t::expected_curly_bracket_left},
			.messages = {std::format(
				"Expected left curly bracket. Instead found '{}'.",
				lexer::token_type_to_string(tokens[lexer::tokentype{i}])
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	result first_body_ = parse_program(tokens, i);
	if (result_is_match_error(first_body_)) {
		return append_error(
			std::move(std::get<match_error_t>(first_body_)),
			rule_t::parse_if_statement,
			error_t::expected_program,
			"Expected to be able to parse a program a program after '{'.",
			i
		);
	}
	if (result_is_unmatched_rule(first_body_)) {
		return match_error_t{
			.rules = {rule_t::parse_if_statement},
			.errors = {error_t::expected_program},
			.messages = {"Expected to be able to parse a program after '{'."},
			.program_token_numbers = {i}
		};
	}

	auto first_body = std::move(std::get<matched_node_t>(first_body_));
	i = first_body.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_if_statement,
		"Unexpected end of program when trying to match a '}' after 'if (...) "
		"{...'."
	);

	if (tokens[lexer::tokentype{i}] != lexer::token_type::curly_bracket_right) {
		return match_error_t{
			.rules = {rule_t::parse_if_statement},
			.errors = {error_t::expected_curly_bracket_right},
			.messages = {std::format(
				"Expected right curly bracket. Instead found '{}'.",
				lexer::token_type_to_string(tokens[lexer::tokentype{i}])
			)},
			.program_token_numbers = {i}
		};
	}

	++i;

	auto conditional_if_else = std::make_unique<if_else>();
	conditional_if_else->set_first_child(std::move(condition.node));
	conditional_if_else->set_second_child(std::move(first_body.node));

	// all input tokens were consumed
	if (i == tokens.size<lexer::token>()) {
		return matched_node_t{
			.node = std::move(conditional_if_else),
			.next_token = i,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::keyword_else) {

		++i;
		UNEXPECTED_END_OF_INPUT(
			rule_t::parse_if_statement,
			"Unexpected end of program at 'else' keyword."
		);

		if (tokens[lexer::tokentype{i}] ==
			lexer::token_type::curly_bracket_left) {

			++i;
			result second_body_ = parse_program(tokens, i);
			if (result_is_match_error(second_body_)) {
				return append_error(
					std::move(std::get<match_error_t>(second_body_)),
					rule_t::parse_if_statement,
					error_t::expected_program,
					"Expected to be able to parse a program after else '{'.",
					i
				);
			}
			if (result_is_unmatched_rule(second_body_)) {
				return match_error_t{
					.rules = {rule_t::parse_if_statement},
					.errors = {error_t::expected_program},
					.messages = {"Expected to be able to parse a program after "
								 "else '{'."},
					.program_token_numbers = {i}
				};
			}

			auto second_body =
				std::move(std::get<matched_node_t>(second_body_));
			conditional_if_else->set_third_child(std::move(second_body.node));

			i = second_body.next_token;
			UNEXPECTED_END_OF_INPUT(
				rule_t::parse_if_statement,
				"Unexpected end of program when trying to "
				"match left curly bracket '{'."
			);

			if (tokens[lexer::tokentype{i}] !=
				lexer::token_type::curly_bracket_right) {
				return match_error_t{
					.rules = {rule_t::parse_if_statement},
					.errors = {error_t::expected_curly_bracket_right},
					.messages = {std::format(
						"Expected right curly bracket. Instead found '{}'.",
						lexer::token_type_to_string(tokens[lexer::tokentype{i}])
					)},
					.program_token_numbers = {i}
				};
			}

			++i;
		}
		else if (tokens[lexer::tokentype{i}] == lexer::token_type::keyword_if) {
			result second_body_ = try_parse_if_else_statement(tokens, i);
			if (result_is_match_error(second_body_)) {
				return append_error(
					std::move(std::get<match_error_t>(second_body_)),
					rule_t::parse_if_statement,
					error_t::expected_program,
					"Expected to be able to parse a program after else '{'.",
					i
				);
			}
			if (result_is_unmatched_rule(second_body_)) {
				return match_error_t{
					.rules = {rule_t::parse_if_statement},
					.errors = {error_t::expected_program},
					.messages = {"Expected to be able to parse a program after "
								 "else '{'."},
					.program_token_numbers = {i}
				};
			}

			auto second_body =
				std::move(std::get<matched_node_t>(second_body_));
			conditional_if_else->set_third_child(std::move(second_body.node));
		}
		else {
			return match_error_t{
				.rules = {rule_t::parse_if_statement},
				.errors = {error_t::expected_program},
				.messages = {"Expected either 'if' or '{' after 'else'."},
				.program_token_numbers = {i}
			};
		}
	}

	return matched_node_t{
		.node = std::move(conditional_if_else),
		.next_token = i,
		.is_parenthesized = false
	};
}

} // namespace parser
} // namespace ale
