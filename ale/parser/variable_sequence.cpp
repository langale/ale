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
#include <ale/parser/variables.hpp>
#include <ale/ast/n_ary_nodes/subscripted_variable_node.hpp>
#include <ale/ast/binary_nodes/variable_sequence_node.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

typedef ast::n_ary_node n_ary;
typedef ast::subscripted_variable_node subscripted_variable;

typedef ast::binary_node binary;
typedef ast::variable_sequence_node variable_sequence;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size<lexer::token>()) {                                    \
		return unexpected_end_of_program_error(                                \
			rule, message, tokens[lexer::linenum{i - 1}], i                    \
		);                                                                     \
	}

result try_variable_sequence(
	lexer::token_vector& tokens, size_t i, const lexer::token_type op
) noexcept
{
	if (i == tokens.size<lexer::token>()) {
		return end_of_program_t{};
	}
	if (tokens[lexer::tokentype{i}] != lexer::token_type::identifier) {
		// this is not a variable sequence
		return unmatched_rule_t{};
	}

	/* ---------------------------------------------------------------------- */
	// parse subscripted variable

	result first_var_ = try_parse_subscripted_variable(tokens, i);
	if (result_is_match_error(first_var_)) {
		return append_error(
			std::move(std::get<match_error_t>(first_var_)),
			rule_t::parse_variable_sequence,
			error_t::expected_subscripted_variable,
			"Expected to find a subscripted variable.",
			tokens[lexer::linenum{i}],
			i
		);
	}
	if (result_is_unmatched_rule(first_var_)) {
		return unmatched_rule_t{};
	}

#if defined DEBUG
	assert(result_is_matched_node(first_var_));
#endif

	auto first_var = std::move(std::get<matched_node_t>(first_var_));
	i = first_var.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_variable_sequence,
		"Unexpected end of program after subscripted variable.\n"
	);

	/* ---------------------------------------------------------------------- */
	// parse:  op '...' op

	if (tokens[lexer::tokentype{i}] != op) {
		return match_error_t{
			.rules = {rule_t::parse_variable_sequence},
			.errors = {error_t::expected_operator},
			.messages = {std::format(
				"Expected to find operator '{}'. Instead found '{}'.",
				lexer::token_type_to_string(op),
				lexer::token_type_to_string(tokens[lexer::tokentype{i}])
			)},
			.program_lines = {tokens[lexer::linenum{i}]},
			.program_token_numbers = {i}
		};
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_variable_sequence,
		std::format(
			"Unexpected end of program after '{}'.",
			lexer::token_type_to_string(op)
		)
	);

	if (tokens[lexer::tokentype{i}] != lexer::token_type::sequence_dotdotdot) {
		return match_error_t{
			.rules = {rule_t::parse_variable_sequence},
			.errors = {error_t::expected_dotdotdot},
			.messages = {std::format(
				"Expected to find '...' sequence. Instead found '{}'.",
				lexer::token_type_to_string(tokens[lexer::tokentype{i}])
			)},
			.program_lines = {tokens[lexer::linenum{i}]},
			.program_token_numbers = {i}
		};
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_variable_sequence,
		"Unexpected end of program after '...'."
	);

	if (tokens[lexer::tokentype{i}] != op) {
		return match_error_t{
			.rules = {rule_t::parse_variable_sequence},
			.errors = {error_t::expected_operator},
			.messages = {std::format(
				"Expected to find operator '{}'. Instead found '{}'.",
				lexer::token_type_to_string(op),
				lexer::token_type_to_string(tokens[lexer::tokentype{i}])
			)},
			.program_lines = {tokens[lexer::linenum{i}]},
			.program_token_numbers = {i}
		};
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::parse_variable_sequence,
		std::format(
			"Unexpected end of program after '{}'.",
			lexer::token_type_to_string(op)
		)
	);

	/* ---------------------------------------------------------------------- */

	result second_var_ = try_parse_subscripted_variable(tokens, i);
	if (result_is_match_error(second_var_)) {
		return append_error(
			std::move(std::get<match_error_t>(second_var_)),
			rule_t::parse_variable_sequence,
			error_t::expected_subscripted_variable,
			"Expected to find a subscripted variable.",
			tokens[lexer::linenum{i}],
			i
		);
	}
	if (result_is_unmatched_rule(second_var_)) {
		return match_error_t{
			.rules = {rule_t::parse_variable_sequence},
			.errors = {error_t::expected_subscripted_variable},
			.messages = {"Expected to find a subscripted variable."},
			.program_lines = {tokens[lexer::linenum{i}]},
			.program_token_numbers = {i}
		};
	}

#if defined DEBUG
	assert(result_is_matched_node(second_var_));
#endif

	auto second_var = std::move(std::get<matched_node_t>(second_var_));
	i = second_var.next_token;

	auto var_seq = std::make_unique<variable_sequence>();
	var_seq->set_left_child(std::move(first_var.node));
	var_seq->set_right_child(std::move(second_var.node));
	if (not var_seq->check_range_is_Ok()) {
		return match_error_t{
			.rules = {rule_t::parse_variable_sequence},
			.errors = {error_t::construction_node_variable_sequence},
			.messages = {"The range from the first variable to the second "
						 "variable is not Ok."},
			.program_lines = {tokens[lexer::linenum{i}]},
			.program_token_numbers = {i}
		};
	}

	return matched_node_t{
		.node = std::move(var_seq), .next_token = i, .is_parenthesized = false
	};
}

} // namespace parser
} // namespace ale
