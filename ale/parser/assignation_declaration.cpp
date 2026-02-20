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

#if defined DEBUG
#include <cassert>
#endif

#if defined ALE_LOGGING_MESSAGES
#include <ale/logger/Logger.hpp>
#include <ale/logger/AutomaticTab.hpp>
#include <ale/logger/macros.hpp>
#endif
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/binary_nodes/DeclarationNode.hpp>
#include <ale/ast/binary_nodes/AssignationNode.hpp>
#include <ale/ast/binary_nodes/VariableSequenceNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/variable_sequence.hpp>
#include <ale/parser/variables.hpp>
#include <ale/parser/utils/messages.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e
#define node_type_e ast::node_type_e

/* -------------------------------------------------------------------------- */

using NAry = ast::NAryNode;
using CommaSeparatedGroup = ast::CommaSeparatedGroupNode;
using SubscriptedVariable = ast::SubscriptedVariableNode;

using Binary = ast::BinaryNode;
using Declaration = ast::DeclarationNode;
using Assignation = ast::AssignationNode;

using ZeroAry = ast::ZeroAryNode;
using Variable = ast::VariableNode;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size()) {                                                  \
		return unexpected_end_of_program_error(                                \
			rule, message, tokens[TokenType{i - 1}], tokens[LineNum{i - 1}], i \
		);                                                                     \
	}

/* -------------------------------------------------------------------------- */

[[nodiscard]] Result
parse_variable_sequence_or_subscripted_variable_or_variable(
	lexer::TokenVector& tokens, const size_t i
)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{
			.rule = rule_e::
				Parse_Variable_Sequence_Or_Subscripted_Variable_Or_Variable
		};
	}

	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		return UnmatchedRule{
			.rule = rule_e::
				Parse_Variable_Sequence_Or_Subscripted_Variable_Or_Variable
		};
	}

	Result res_w = parse_variable_sequence(tokens, i);
	if (result_is_match_error(res_w) or result_is_end_of_program(res_w)) {
		return append_error(
			std::move(res_w),
			rule_e::Parse_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
			error_e::Expected_Variable_Sequence,
			"Error when parsing a variable sequence.",
			i
		);
	}
	if (result_is_matched_rule(res_w)) {
		MatchedRule res = std::move(std::get<MatchedRule>(res_w));
		const auto n = dynamic_cast<const ast::VariableSequenceNode * const>(
			res.node.get()
		);
#if defined DEBUG
		assert(n != nullptr);
#endif
		if (n->get_operator() != nullptr) {
			return MatchError{
				.rules =
					{
						rule_e::
							Parse_Variable_Sequence_Or_Subscripted_Variable_Or_Variable
					},
				.errors = {error_e::Expected_Variable_Sequence_Comma},
				.messages = {std::format(
					"A variable sequence was matched, but its operator is not "
					"null (which is what you get when you parse with '{}').",
					token_type_e::Comma
				)},
				.program_token_numbers = {i, i}
			};
		}

		return res;
	}

	res_w = parse_subscripted_variable(tokens, i);
	if (result_is_match_error(res_w) or result_is_end_of_program(res_w)) {
		return append_error(
			std::move(res_w),
			rule_e::Parse_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
			error_e::Expected_Variable_Subscripted,
			"Error when parsing a subscripted variable.",
			i
		);
	}
	if (result_is_matched_rule(res_w)) {
		return res_w;
	}

	res_w = parse_variable(tokens, i);
	if (result_is_match_error(res_w) or result_is_end_of_program(res_w)) {
		return append_error(
			std::move(res_w),
			rule_e::Parse_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
			error_e::Expected_Variable,
			"Error when parsing a variable.",
			i
		);
	}
	if (result_is_matched_rule(res_w)) {
		return res_w;
	}

	return UnmatchedRule{
		.rule =
			rule_e::Parse_Variable_Sequence_Or_Subscripted_Variable_Or_Variable
	};
}

[[nodiscard]] Result parse_assignation(lexer::TokenVector& tokens, size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Assignation};
	}

	// first, ensure we found an identifier.
	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		return UnmatchedRule{.rule = rule_e::Parse_Assignation};
	}

	Result var_w =
		parse_variable_sequence_or_subscripted_variable_or_variable(tokens, i);
	if (result_is_match_error(var_w) or result_is_end_of_program(var_w)) {
		return append_error(
			std::move(var_w),
			rule_e::Parse_Assignation,
			error_e::
				Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
			"Error when parsing a variable sequence, a subscripted variable, "
			"or a variable.",
			i
		);
	}
	if (result_is_unmatched_rule(var_w)) {
		return MatchError{
			.rules = {rule_e::Parse_Assignation},
			.errors =
				{
					error_e::
						Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable
				},
			.messages = {"Expected a variable sequence, or a subscripted "
						 "variable, or a variable."},
			.program_token_numbers = {i}
		};
	}

	auto var = std::move(std::get<MatchedRule>(var_w));
	i = var.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Assignation, "Unexpected end of program after identifier."
	);

	// check that the next tokens are part of an assignation
	if (tokens[TokenType{i}] != token_type_e::Comma and
		tokens[TokenType{i}] != token_type_e::Assignation) {
		return MatchError{
			.rules = {rule_e::Parse_Assignation},
			.errors = {error_e::Expected_Assignation},
			.messages = {expected_token_either_or(
				token_type_e::Comma,
				token_type_e::Assignation,
				tokens[TokenType{i}]
			)},
			.program_token_numbers = {i}
		};
	}

	// construct the node now
	auto assign = std::make_unique<Assignation>();

	if (tokens[TokenType{i}] == token_type_e::Comma) {
		auto group = std::make_unique<CommaSeparatedGroup>();
		group->push_node(std::move(var.node), true);

		while (i < tokens.size() and
			   tokens[TokenType{i}] == token_type_e::Comma) {

			++i;
			UNEXPECTED_END_OF_INPUT(
				rule_e::Parse_Assignation,
				"Unexpected end of program after comma delimiter."
			);

			var_w = parse_variable_sequence_or_subscripted_variable_or_variable(
				tokens, i
			);
			if (result_is_match_error(var_w) or
				result_is_end_of_program(var_w)) {
				return append_error(
					std::move(var_w),
					rule_e::Parse_Assignation,
					error_e::Expected_Identifier,
					expected_token("identifier", tokens[TokenType{i}]),
					i
				);
			}
			if (result_is_unmatched_rule(var_w)) {
				return MatchError{
					.rules = {rule_e::Parse_Assignation},
					.errors = {error_e::Expected_Identifier},
					.messages = {expected_token(
						"identifier", tokens[TokenType{i}]
					)},
					.program_token_numbers = {i}
				};
			}

			var = std::move(std::get<MatchedRule>(var_w));
			group->push_node(std::move(var.node), true);

			i = var.next_token;
			UNEXPECTED_END_OF_INPUT(
				rule_e::Parse_Assignation,
				std::format(
					"Unexpected end of program after comma {}.",
					token_type_e::Comma
				)
			);
		}

		assign->set_left_child(std::move(group));
	}
	else {
		var = std::move(std::get<MatchedRule>(var_w));
		assign->set_left_child(std::move(var.node));
	}

	// Ensure that next comes an '=' operator. If it does not contain an '='
	// operator, this may not be an Assignation. Returning an error state is
	// not Ok here.
	if (tokens[TokenType{i}] != token_type_e::Assignation) {
		return MatchError{
			.rules = {rule_e::Parse_Assignation},
			.errors = {error_e::Expected_Assignation},
			.messages = {expected_token(
				token_type_e::Assignation, tokens[TokenType{i}]
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Assignation,
		"Unexpected end of program after Assignation operator."
	);

	Result value_to_assign_w = parse_boolean_expression(tokens, i);
	if (result_is_match_error(value_to_assign_w) or
		result_is_end_of_program(value_to_assign_w)) {
		return append_error(
			std::move(value_to_assign_w),
			rule_e::Parse_Assignation,
			error_e::Expected_Expression_Boolean,
			"Error when parsing a Boolean expression.",
			i
		);
	}
	if (result_is_unmatched_rule(value_to_assign_w)) {
		return MatchError{
			.rules = {rule_e::Parse_Assignation},
			.errors = {error_e::Expected_Expression_Boolean},
			.messages = {expected_after_token(
				"boolean expression", token_type_e::Assignation
			)},
			.program_token_numbers = {i}
		};
	}

	auto value_to_assign = std::move(std::get<MatchedRule>(value_to_assign_w));
#if defined DEBUG
	assert(value_to_assign.node != nullptr);
#endif

	assign->set_right_child(std::move(value_to_assign.node));

	return MatchedRule{
		.node = std::move(value_to_assign.node),
		.next_token = value_to_assign.next_token,
		.is_parenthesized = false
	};
}

[[nodiscard]] Result parse_declaration(lexer::TokenVector& tokens, size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Declaration};
	}

	const bool is_declaration =
		tokens[TokenType{i}] == token_type_e::Keyword_Const or
		tokens[TokenType{i}] == token_type_e::Keyword_Let or
		tokens[TokenType{i}] == token_type_e::Keyword_Declare;

	const bool is_initializer =
		tokens[TokenType{i}] == token_type_e::Keyword_Const or
		tokens[TokenType{i}] == token_type_e::Keyword_Let;

	const bool is_constant =
		tokens[TokenType{i}] == token_type_e::Keyword_Const;

	// this is not a declaration
	if (not is_declaration) {
		return UnmatchedRule{.rule = rule_e::Parse_Declaration};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Declaration,
		"Unexpected end of program at 'const/let/declare' keyword."
	);

	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		return MatchError{
			.rules = {rule_e::Parse_Declaration},
			.errors = {error_e::Expected_Identifier},
			.messages = {expected_token("identifier", tokens[TokenType{i}])},
			.program_token_numbers = {i}
		};
	}

	Result varseq_or_var_w =
		parse_variable_sequence_or_subscripted_variable_or_variable(tokens, i);
	if (result_is_match_error(varseq_or_var_w) or
		result_is_end_of_program(varseq_or_var_w)) {
		return append_error(
			std::move(varseq_or_var_w),
			rule_e::Parse_Declaration,
			error_e::
				Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
			"Error when parsing a variable sequence, a subscripted variable, "
			"or a variable.",
			i
		);
	}
	if (result_is_unmatched_rule(varseq_or_var_w)) {
		return MatchError{
			.rules = {rule_e::Parse_Declaration},
			.errors = {error_e::Expected_Identifier},
			.messages = {"Expected a variable sequence, or a subscripted "
						 "variable, or a variable."},
			.program_token_numbers = {i}
		};
	}

	auto varseq_or_var = std::move(std::get<MatchedRule>(varseq_or_var_w));
	i = varseq_or_var.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Declaration,
		"Unexpected end of program after variable sequence, or subscripted "
		"variable, or variable."
	);

	// construct the node now
	auto decl = std::make_unique<Declaration>();
	decl->set_is_constant(is_constant);

	if (tokens[TokenType{i}] == token_type_e::Comma) {
		auto group = std::make_unique<CommaSeparatedGroup>();
		group->push_node(std::move(varseq_or_var.node), true);

		while (tokens[TokenType{i}] == token_type_e::Comma) {
			++i;
			UNEXPECTED_END_OF_INPUT(
				rule_e::Parse_Declaration,
				"Unexpected end of program after comma delimiter."
			);

			if (tokens[TokenType{i}] != token_type_e::Identifier) {
				return MatchError{
					.rules = {rule_e::Parse_Declaration},
					.errors = {error_e::Expected_Identifier},
					.messages = {expected_token(
						"identifier", tokens[TokenType{i}]
					)},
					.program_token_numbers = {i}
				};
			}

			varseq_or_var_w =
				parse_variable_sequence_or_subscripted_variable_or_variable(
					tokens, i
				);
			if (result_is_match_error(varseq_or_var_w) or
				result_is_end_of_program(varseq_or_var_w)) {
				return append_error(
					std::move(varseq_or_var_w),
					rule_e::Parse_Declaration,
					error_e::
						Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
					"Error when parsing a variable sequence, a subscripted "
					"variable, or a variable.",
					i
				);
			}
			if (result_is_unmatched_rule(varseq_or_var_w)) {
				return MatchError{
					.rules = {rule_e::Parse_Declaration},
					.errors = {error_e::Expected_Identifier},
					.messages = {"Expected a variable sequence, or a "
								 "subscripted variable, or a variable."},
					.program_token_numbers = {i}
				};
			}

			varseq_or_var = std::move(std::get<MatchedRule>(varseq_or_var_w));
			i = varseq_or_var.next_token;
			UNEXPECTED_END_OF_INPUT(
				rule_e::Parse_Declaration,
				"Unexpected end of program after identifier."
			);

			group->push_node(std::move(varseq_or_var.node), true);
		}

		decl->set_left_child(std::move(group));
	}
	else {
		decl->set_left_child(std::move(varseq_or_var.node));
	}

	if (not is_initializer) {

		// this is the case for 'declare'. Now we should not have a '='.
		if (tokens[TokenType{i}] == token_type_e::Assignation) {

			return MatchError{
				.rules = {rule_e::Parse_Declaration},
				.errors = {error_e::Unexpected_Assignation},
				.messages = {std::format(
					"Found unexpected '{}' within 'declare'.",
					token_type_e::Assignation
				)},
				.program_token_numbers = {i}
			};
		}

		return MatchedRule{
			.node = std::move(decl), .next_token = i, .is_parenthesized = false
		};
	}

	// ensure that next comes an '=' operator

	if (tokens[TokenType{i}] != token_type_e::Assignation) {
		return MatchError{
			.rules = {rule_e::Parse_Declaration},
			.errors = {error_e::Expected_Identifier},
			.messages = {expected_token(
				token_type_e::Assignation, tokens[TokenType{i}]
			)},
			.program_token_numbers = {i}
		};
	}

	Result value_to_assign_w = parse_boolean_expression(tokens, i + 1);
	if (result_is_match_error(value_to_assign_w) or
		result_is_end_of_program(value_to_assign_w)) {
		return append_error(
			std::move(value_to_assign_w),
			rule_e::Parse_Declaration,
			error_e::Expected_Expression_Boolean,
			"Error when parsing Boolean expression.",
			i
		);
	}
	if (result_is_unmatched_rule(value_to_assign_w)) {
		return MatchError{
			.rules = {rule_e::Parse_Declaration},
			.errors = {error_e::Expected_Expression_Boolean},
			.messages = {"Expected Boolean expression."},
			.program_token_numbers = {i}
		};
	}

	auto value_to_assign = std::move(std::get<MatchedRule>(value_to_assign_w));

#if defined DEBUG
	assert(value_to_assign.node != nullptr);
#endif

	decl->set_right_child(std::move(value_to_assign.node));

	return MatchedRule{
		.node = std::move(decl),
		.next_token = value_to_assign.next_token,
		.is_parenthesized = false
	};
}

Result parse_assignation_declaration(lexer::TokenVector& tokens, const size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Assignation_Declaration};
	}

	{
		Result res_w = parse_declaration(tokens, i);
		if (result_is_match_error(res_w) or result_is_end_of_program(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Declaration,
				error_e::Expected_Declaration,
				"Error when parsing declaration.",
				i
			);
		}
		if (result_is_matched_rule(res_w)) {
			return res_w;
		}
	}

	{
		Result res_w = parse_assignation(tokens, i);
		if (result_is_match_error(res_w) or result_is_end_of_program(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Assignation,
				error_e::Expected_Assignation,
				"Error when parsing assignation.",
				i
			);
		}
		if (result_is_matched_rule(res_w)) {
			return res_w;
		}
	}

	return UnmatchedRule{.rule = rule_e::Parse_Assignation_Declaration};
}

} // namespace parser
} // namespace ale
