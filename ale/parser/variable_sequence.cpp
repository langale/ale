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

#include <ale/Logger.hpp>
#include <ale/parser/utils/result.hpp>
#include <ale/parser/variables.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/binary_nodes/VariableSequenceNode.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using n_ary = ast::NAryNode;
using subscripted_variable = ast::SubscriptedVariableNode;

using binary = ast::BinaryNode;
using variable_sequence = ast::VariableSequenceNode;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size<lexer::Token>()) {                                    \
		return unexpected_end_of_program_error(                                \
			rule,                                                              \
			message,                                                           \
			tokens[lexer::TokenType{i - 1}],                                   \
			tokens[lexer::LineNum{i - 1}],                                     \
			i                                                                  \
		);                                                                     \
	}

result try_parse_variable_sequence(
	lexer::TokenVector& tokens, size_t i, const lexer::token_type_t op
)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}
	if (tokens[lexer::TokenType{i}] != lexer::token_type_t::Identifier) {
		// this is not a variable sequence
		return UnmatchedRule{};
	}

	/* ---------------------------------------------------------------------- */
	// parse subscripted variable

	result first_var_ = try_parse_subscripted_variable(tokens, i);
	if (result_is_match_error(first_var_)) {
		return append_error(
			std::move(first_var_),
			rule_t::Parse_Variable_Sequence,
			error_t::Expected_Variable_Subscripted,
			"Expected to find a subscripted variable.",
			i
		);
	}
	if (result_is_unmatched_rule(first_var_)) {
		return UnmatchedRule{};
	}

#if defined DEBUG
	assert(result_is_matched_node(first_var_));
#endif

	auto first_var = std::move(std::get<MatchedRule>(first_var_));
	i = first_var.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_t::Parse_Variable_Sequence,
		"Unexpected end of program after subscripted variable.\n"
	);

	/* ---------------------------------------------------------------------- */
	// parse:  op '...' op

	if (tokens[lexer::TokenType{i}] != op) {
		return MatchError{
			.rules = {rule_t::Parse_Variable_Sequence},
			.errors = {error_t::Expected_Operator},
			.messages = {std::format(
				"Expected to find operator '{}'. Instead found '{}'.",
				lexer::token_type_to_string(op),
				lexer::token_type_to_string(tokens[lexer::TokenType{i}])
			)},
			.program_token_numbers = {i}
		};
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::Parse_Variable_Sequence,
		std::format(
			"Unexpected end of program after '{}'.",
			lexer::token_type_to_string(op)
		)
	);

	if (tokens[lexer::TokenType{i}] !=
		lexer::token_type_t::Sequence_Dotdotdot) {
		return MatchError{
			.rules = {rule_t::Parse_Variable_Sequence},
			.errors = {error_t::Expected_Dotdotdot},
			.messages = {std::format(
				"Expected to find '...' sequence. Instead found '{}'.",
				lexer::token_type_to_string(tokens[lexer::TokenType{i}])
			)},
			.program_token_numbers = {i}
		};
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::Parse_Variable_Sequence,
		"Unexpected end of program after '...'."
	);

	if (tokens[lexer::TokenType{i}] != op) {
		return MatchError{
			.rules = {rule_t::Parse_Variable_Sequence},
			.errors = {error_t::Expected_Operator},
			.messages = {std::format(
				"Expected to find operator '{}'. Instead found '{}'.",
				lexer::token_type_to_string(op),
				lexer::token_type_to_string(tokens[lexer::TokenType{i}])
			)},
			.program_token_numbers = {i}
		};
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::Parse_Variable_Sequence,
		std::format(
			"Unexpected end of program after '{}'.",
			lexer::token_type_to_string(op)
		)
	);

	/* ---------------------------------------------------------------------- */

	result second_var_ = try_parse_subscripted_variable(tokens, i);
	if (result_is_match_error(second_var_)) {
		return append_error(
			std::move(second_var_),
			rule_t::Parse_Variable_Sequence,
			error_t::Expected_Variable_Subscripted,
			"Expected to find a subscripted variable.",
			i
		);
	}
	if (result_is_unmatched_rule(second_var_)) {
		return MatchError{
			.rules = {rule_t::Parse_Variable_Sequence},
			.errors = {error_t::Expected_Variable_Subscripted},
			.messages = {"Expected to find a subscripted variable."},
			.program_token_numbers = {i}
		};
	}

#if defined DEBUG
	assert(result_is_matched_node(second_var_));
#endif

	auto second_var = std::move(std::get<MatchedRule>(second_var_));
	i = second_var.next_token;

	auto var_seq = std::make_unique<variable_sequence>();
	var_seq->set_left_child(std::move(first_var.node));
	var_seq->set_right_child(std::move(second_var.node));
	if (not var_seq->check_range_is_Ok()) {
		return MatchError{
			.rules = {rule_t::Parse_Variable_Sequence},
			.errors = {error_t::Construction_Node_Variable_Sequence},
			.messages = {"The range from the first variable to the second "
						 "variable is not Ok."},
			.program_token_numbers = {i}
		};
	}

	return MatchedRule{
		.node = std::move(var_seq), .next_token = i, .is_parenthesized = false
	};
}

} // namespace parser
} // namespace ale
