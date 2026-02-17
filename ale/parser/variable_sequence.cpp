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

#if defined ALE_LOGGING_MESSAGES
#include <ale/logger/Logger.hpp>
#include <ale/logger/AutomaticTab.hpp>
#endif
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/binary_nodes/VariableSequenceNode.hpp>
#include <ale/ast/utils/range_correctness_enum.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/variables.hpp>
#include <ale/parser/utils/messages.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e

/* -------------------------------------------------------------------------- */

using NAry = ast::NAryNode;
using SubscriptedVariable = ast::SubscriptedVariableNode;

using Binary = ast::BinaryNode;
using VariableSequence = ast::VariableSequenceNode;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size()) {                                                  \
		return unexpected_end_of_program_error(                                \
			rule, message, tokens[TokenType{i - 1}], tokens[LineNum{i - 1}], i \
		);                                                                     \
	}

/* -------------------------------------------------------------------------- */

Result parse_variable_sequence(
	lexer::TokenVector& tokens, size_t i, const token_type_e op
)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(ale::logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Variable_Sequence};
	}
	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		// this is not a variable sequence
		return UnmatchedRule{.rule = rule_e::Parse_Variable_Sequence};
	}

	/* ---------------------------------------------------------------------- */
	// parse subscripted variable

	Result first_var_w = parse_subscripted_variable(tokens, i);
	if (result_is_match_error(first_var_w)) {
		return append_error(
			std::move(first_var_w),
			rule_e::Parse_Variable_Sequence,
			error_e::Expected_Variable_Subscripted,
			"Error when parsing a subscripted variable.",
			i
		);
	}
	if (result_is_unmatched_rule(first_var_w)) {
		return UnmatchedRule{.rule = rule_e::Parse_Variable_Sequence};
	}

#if defined DEBUG
	assert(result_is_matched_rule(first_var_w));
#endif

	auto first_var = std::move(std::get<MatchedRule>(first_var_w));
	i = first_var.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Variable_Sequence,
		"Unexpected end of program after subscripted variable.\n"
	);

	/* ---------------------------------------------------------------------- */
	// parse:  op '...' op

	if (tokens[TokenType{i}] != op) {
		return MatchError{
			.rules =
				{rule_e::Parse_Variable_Sequence,
				 rule_e::Parse_Variable_Sequence},
			.errors = {error_e::Unexpected_Token, error_e::Expected_Operator},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(op, tokens[TokenType{i}])},
			.program_token_numbers = {i, i}
		};
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Variable_Sequence,
		std::format("Unexpected end of program after '{}'.", op)
	);

	if (tokens[TokenType{i}] != token_type_e::Dotdotdot) {
		return MatchError{
			.rules =
				{rule_e::Parse_Variable_Sequence,
				 rule_e::Parse_Variable_Sequence},
			.errors = {error_e::Unexpected_Token, error_e::Expected_Dotdotdot},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(
					 token_type_e::Dotdotdot, tokens[TokenType{i}]
				 )},
			.program_token_numbers = {i, i}
		};
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Variable_Sequence,
		"Unexpected end of program after '...'."
	);

	if (tokens[TokenType{i}] != op) {
		return MatchError{
			.rules =
				{rule_e::Parse_Variable_Sequence,
				 rule_e::Parse_Variable_Sequence},
			.errors = {error_e::Unexpected_Token, error_e::Expected_Operator},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(op, tokens[TokenType{i}])},
			.program_token_numbers = {i, i}
		};
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Variable_Sequence,
		std::format("Unexpected end of program after '{}'.", op)
	);

	/* ---------------------------------------------------------------------- */

	Result second_var_w = parse_subscripted_variable(tokens, i);
	if (result_is_match_error(second_var_w)) {
		return append_error(
			std::move(second_var_w),
			rule_e::Parse_Variable_Sequence,
			error_e::Expected_Variable_Subscripted,
			"Error when parsing a subscripted variable.",
			i
		);
	}
	if (result_is_unmatched_rule(second_var_w)) {
		return MatchError{
			.rules = {rule_e::Parse_Variable_Sequence},
			.errors = {error_e::Expected_Variable_Subscripted},
			.messages = {"Expected to find a subscripted variable."},
			.program_token_numbers = {i}
		};
	}

#if defined DEBUG
	assert(result_is_matched_rule(second_var_w));
#endif

	auto second_var = std::move(std::get<MatchedRule>(second_var_w));
	i = second_var.next_token;

	auto var_seq = std::make_unique<VariableSequence>();
	var_seq->set_left_child(std::move(first_var.node));
	var_seq->set_right_child(std::move(second_var.node));

	const auto check = var_seq->check_range();
	if (check != ast::variable_sequence_node::range_correctness_e::Ok) {

		/// TODO: Move this into a semantic check
		return MatchError{
			.rules = {rule_e::Parse_Variable_Sequence},
			.errors = {error_e::Construction_Node_Variable_Sequence},
			.messages = {std::format(
				"The range from the first variable to the second variable is "
				"incorrect {}.",
				check
			)},
			.program_token_numbers = {i}
		};
	}

	return MatchedRule{
		.node = std::move(var_seq), .next_token = i, .is_parenthesized = false
	};
}

} // namespace parser
} // namespace ale
