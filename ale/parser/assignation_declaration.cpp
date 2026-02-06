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

#include <ale/Logger.hpp>
#include <ale/lexer/token_type.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/result.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/variable_sequence.hpp>
#include <ale/parser/variables.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/binary_nodes/DeclarationNode.hpp>
#include <ale/ast/binary_nodes/AssignationNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>

namespace ale {
namespace parser {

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
	if (i == tokens.size<lexer::Token>()) {                                    \
		return unexpected_end_of_program_error(                                \
			rule,                                                              \
			message,                                                           \
			tokens[lexer::TokenType{i - 1}],                                   \
			tokens[lexer::LineNum{i - 1}],                                     \
			i                                                                  \
		);                                                                     \
	}

[[nodiscard]] result
parse_variable_sequence_or_subscripted_variable_or_variable(
	lexer::TokenVector& tokens, const size_t i
)
{
	if (i == tokens.size<lexer::Token>()) {
		return UnmatchedRule{};
	}

	if (tokens[lexer::TokenType{i}] != lexer::token_type_t::Identifier) {
		return UnmatchedRule{};
	}

	result res_ = try_parse_variable_sequence(
		tokens, i, lexer::token_type_t::Delimiter_Comma
	);
	if (result_is_match_error(res_)) {
		return append_error(
			std::move(std::get<MatchError>(res_)),
			rule_t::Parse_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
			error_t::Expected_Variable_Sequence,
			"Expected a variable sequence.",
			i
		);
	}
	if (result_is_matched_node(res_)) {
		return std::move(std::get<MatchedRule>(res_));
	}

	res_ = try_parse_subscripted_variable(tokens, i);
	if (result_is_match_error(res_)) {
		return append_error(
			std::move(std::get<MatchError>(res_)),
			rule_t::Parse_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
			error_t::Expected_Variable_Subscripted,
			"Expected a subscripted variable.",
			i
		);
	}
	if (result_is_matched_node(res_)) {
		return std::move(std::get<MatchedRule>(res_));
	}

	res_ = try_parse_variable(tokens, i);
	if (result_is_match_error(res_)) {
		return append_error(
			std::move(std::get<MatchError>(res_)),
			rule_t::Parse_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
			error_t::Expected_Variable,
			"Expected a variable.",
			i
		);
	}
	if (result_is_matched_node(res_)) {
		return std::move(std::get<MatchedRule>(res_));
	}

	return UnmatchedRule{};
}

[[nodiscard]] result parse_assignation(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return UnmatchedRule{};
	}

	// first, ensure we found an identifier.
	if (tokens[lexer::TokenType{i}] != lexer::token_type_t::Identifier) {
		return UnmatchedRule{};
	}

	result var_ =
		parse_variable_sequence_or_subscripted_variable_or_variable(tokens, i);
	if (result_is_match_error(var_)) {
		return append_error(
			std::move(var_),
			rule_t::Parse_Assignation,
			error_t::
				Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
			"Expected a variable sequence, or a subscripted variable, or a "
			"variable.",
			i
		);
	}
	if (result_is_unmatched_rule(var_)) {
		return MatchError{
			.rules = {rule_t::Parse_Assignation},
			.errors =
				{
					error_t::
						Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable
				},
			.messages = {"Expected a variable sequence, or a subscripted "
						 "variable, or a variable."},
			.program_token_numbers = {i}
		};
	}

	auto var = std::move(std::get<MatchedRule>(var_));
	i = var.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_t::Parse_Assignation, "Unexpected end of program after identifier."
	);

	// check that the next tokens are part of an assignation
	if (tokens[lexer::TokenType{i}] != lexer::token_type_t::Delimiter_Comma and
		tokens[lexer::TokenType{i}] != lexer::token_type_t::Op_Assignation) {
		return MatchError{
			.rules = {rule_t::Parse_Assignation},
			.errors = {error_t::Expected_Assignation},
			.messages = {std::format(
				"Expected either '{}' or '{}'. Instead found '{}'.",
				lexer::token_type_to_string(
					lexer::token_type_t::Delimiter_Comma
				),
				lexer::token_type_to_string(
					lexer::token_type_t::Op_Assignation
				),
				lexer::token_type_to_string(tokens[lexer::TokenType{i}])
			)},
			.program_token_numbers = {i}
		};
	}

	// construct the node now
	auto assign = std::make_unique<Assignation>();

	if (tokens[lexer::TokenType{i}] == lexer::token_type_t::Delimiter_Comma) {
		auto group = std::make_unique<CommaSeparatedGroup>();
		group->push_node(std::move(var.node), true);

		while (i < tokens.size<lexer::Token>() and
			   tokens[lexer::TokenType{i}] ==
				   lexer::token_type_t::Delimiter_Comma) {

			++i;
			UNEXPECTED_END_OF_INPUT(
				rule_t::Parse_Assignation,
				"Unexpected end of program after comma delimiter."
			);

			if (tokens[lexer::TokenType{i}] !=
				lexer::token_type_t::Identifier) {

				return MatchError{
					.rules = {rule_t::Parse_Assignation},
					.errors = {error_t::Expected_Identifier},
					.messages = {std::format(
						"Expected either identifier. Instead found '{}'.",
						lexer::token_type_to_string(tokens[lexer::TokenType{i}])
					)},
					.program_token_numbers = {i}
				};
			}

			var_ = parse_variable_sequence_or_subscripted_variable_or_variable(
				tokens, i
			);
			if (result_is_match_error(var_)) {
				return append_error(
					std::move(var_),
					rule_t::Parse_Assignation,
					error_t::
						Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
					"Expected a variable sequence, or a subscripted variable, "
					"or a variable.",
					i
				);
			}
			if (result_is_unmatched_rule(var_)) {
				return MatchError{
					.rules = {rule_t::Parse_Assignation},
					.errors =
						{
							error_t::
								Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable
						},
					.messages =
						{"Expected a variable sequence, or a subscripted "
						 "variable, or a variable."},
					.program_token_numbers = {i}
				};
			}

			var = std::move(std::get<MatchedRule>(var_));
			group->push_node(std::move(var.node), true);

			i = var.next_token;
			UNEXPECTED_END_OF_INPUT(
				rule_t::Parse_Assignation,
				"Unexpected end of program after identifier."
			);
		}

		assign->set_left_child(std::move(group));
	}
	else {
		var = std::move(std::get<MatchedRule>(var_));
		assign->set_left_child(std::move(var.node));
	}

	// Ensure that next comes an '=' operator. If it does not contain an '='
	// operator, this may not be an Assignation. Returning an error state is
	// not Ok here.
	if (tokens[lexer::TokenType{i}] != lexer::token_type_t::Op_Assignation) {
		return MatchError{
			.rules = {rule_t::Parse_Assignation},
			.errors = {error_t::Expected_Assignation_Operator},
			.messages = {std::format(
				"Expected assignation operator '{}'. Instead found '{}'.",
				lexer::token_type_to_string(
					lexer::token_type_t::Op_Assignation
				),
				lexer::token_type_to_string(tokens[lexer::TokenType{i}])
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::Parse_Assignation,
		"Unexpected end of program after Assignation operator."
	);

	result value_to_assign_ = parse_boolean_expression(tokens, i);
	if (result_is_match_error(value_to_assign_)) {
		return append_error(
			std::move(value_to_assign_),
			rule_t::Parse_Assignation,
			error_t::Expected_Expression_Boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_unmatched_rule(value_to_assign_)) {
		return MatchError{
			.rules = {rule_t::Parse_Assignation},
			.errors = {error_t::Expected_Expression_Boolean},
			.messages = {std::format(
				"Expected boolean expression after assignation operator '{}'.",
				lexer::token_type_to_string(lexer::token_type_t::Op_Assignation)
			)},
			.program_token_numbers = {i}
		};
	}

	auto value_to_assign = std::move(std::get<MatchedRule>(value_to_assign_));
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

[[nodiscard]] result parse_declaration(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}

	const bool is_declaration =
		tokens[lexer::TokenType{i}] == lexer::token_type_t::Keyword_Const or
		tokens[lexer::TokenType{i}] == lexer::token_type_t::Keyword_Let or
		tokens[lexer::TokenType{i}] == lexer::token_type_t::Keyword_Declare;

	const bool is_initializer =
		tokens[lexer::TokenType{i}] == lexer::token_type_t::Keyword_Const or
		tokens[lexer::TokenType{i}] == lexer::token_type_t::Keyword_Let;

	const bool is_constant =
		tokens[lexer::TokenType{i}] == lexer::token_type_t::Keyword_Const;

	// this is not a declaration
	if (not is_declaration) {
		return UnmatchedRule{};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_t::Parse_Declaration,
		"Unexpected end of program at 'const/let/declare' keyword."
	);

	if (tokens[lexer::TokenType{i}] != lexer::token_type_t::Identifier) {
		return MatchError{
			.rules = {rule_t::Parse_Declaration},
			.errors = {error_t::Expected_Identifier},
			.messages = {std::format(
				"Expected identifier. Instead found: '{}'.",
				lexer::token_type_to_string(tokens[lexer::TokenType{i}])
			)},
			.program_token_numbers = {i}
		};
	}

	result varseq_or_var_ =
		parse_variable_sequence_or_subscripted_variable_or_variable(tokens, i);
	if (result_is_match_error(varseq_or_var_)) {
		return append_error(
			std::move(std::get<MatchError>(varseq_or_var_)),
			rule_t::Parse_Declaration,
			error_t::
				Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
			"Expected a variable sequence, or a subscripted variable, or a "
			"variable.",
			i
		);
	}
	if (result_is_unmatched_rule(varseq_or_var_)) {
		return MatchError{
			.rules = {rule_t::Parse_Declaration},
			.errors = {error_t::Expected_Identifier},
			.messages = {"Expected a variable sequence, or a subscripted "
						 "variable, or a variable."},
			.program_token_numbers = {i}
		};
	}

	auto varseq_or_var = std::move(std::get<MatchedRule>(varseq_or_var_));
	i = varseq_or_var.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_t::Parse_Declaration, "Unexpected end of program after identifier."
	);

	// construct the node now
	auto decl = std::make_unique<Declaration>();
	decl->set_is_constant(is_constant);

	if (tokens[lexer::TokenType{i}] == lexer::token_type_t::Delimiter_Comma) {
		auto group = std::make_unique<CommaSeparatedGroup>();
		group->push_node(std::move(varseq_or_var.node), true);

		while (tokens[lexer::TokenType{i}] ==
			   lexer::token_type_t::Delimiter_Comma) {
			++i;
			UNEXPECTED_END_OF_INPUT(
				rule_t::Parse_Declaration,
				"Unexpected end of program after comma delimiter."
			);

			if (tokens[lexer::TokenType{i}] !=
				lexer::token_type_t::Identifier) {
				return MatchError{
					.rules = {rule_t::Parse_Declaration},
					.errors = {error_t::Expected_Identifier},
					.messages = {std::format(
						"Expected identifier. Instead found: '{}'.",
						lexer::token_type_to_string(tokens[lexer::TokenType{i}])
					)},
					.program_token_numbers = {i}
				};
			}

			varseq_or_var_ =
				parse_variable_sequence_or_subscripted_variable_or_variable(
					tokens, i
				);
			if (result_is_match_error(varseq_or_var_)) {
				return append_error(
					std::move(std::get<MatchError>(varseq_or_var_)),
					rule_t::Parse_Declaration,
					error_t::
						Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable,
					"Expected a variable sequence, or a subscripted variable, "
					"or a variable.",
					i
				);
			}
			if (result_is_unmatched_rule(varseq_or_var_)) {
				return MatchError{
					.rules = {rule_t::Parse_Declaration},
					.errors = {error_t::Expected_Identifier},
					.messages = {"Expected a variable sequence, or a "
								 "subscripted variable, or a variable."},
					.program_token_numbers = {i}
				};
			}

			varseq_or_var = std::move(std::get<MatchedRule>(varseq_or_var_));
			i = varseq_or_var.next_token;
			UNEXPECTED_END_OF_INPUT(
				rule_t::Parse_Declaration,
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
		if (tokens[lexer::TokenType{i}] ==
			lexer::token_type_t::Op_Assignation) {
			return MatchError{
				.rules = {rule_t::Parse_Declaration},
				.errors = {error_t::Expected_Identifier},
				.messages = {"Declaration 'declare' should not contain a '=' "
							 "operator."},
				.program_token_numbers = {i}
			};
		}

		return MatchedRule{
			.node = std::move(decl), .next_token = i, .is_parenthesized = false
		};
	}

	// ensure that next comes an '=' operator

	if (tokens[lexer::TokenType{i}] != lexer::token_type_t::Op_Assignation) {
		return MatchError{
			.rules = {rule_t::Parse_Declaration},
			.errors = {error_t::Expected_Identifier},
			.messages = {std::format(
				"Declaration does not contain a '=' operator. Instead found: "
				"'{}'.",
				lexer::token_type_to_string(tokens[lexer::TokenType{i}])
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	result value_to_assign_ = parse_boolean_expression(tokens, i);
	if (result_is_match_error(value_to_assign_)) {
		return append_error(
			std::move(std::get<MatchError>(value_to_assign_)),
			rule_t::Parse_Declaration,
			error_t::Expected_Expression_Boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_unmatched_rule(value_to_assign_)) {
		return MatchError{
			.rules = {rule_t::Parse_Declaration},
			.errors = {error_t::Expected_Expression_Boolean},
			.messages = {"Expected boolean expression."},
			.program_token_numbers = {i}
		};
	}

	auto value_to_assign = std::move(std::get<MatchedRule>(value_to_assign_));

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

result parse_assignation_declaration(lexer::TokenVector& tokens, const size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}

	{
		result res = parse_declaration(tokens, i);
		if (result_is_match_error(res)) {
			return append_error(
				std::move(std::get<MatchError>(res)),
				rule_t::Parse_Declaration,
				error_t::Expected_Declaration,
				"Expected declaration.",
				i
			);
		}
		if (result_is_matched_node(res)) {
			return std::move(std::get<MatchedRule>(res));
		}
	}

	{
		result res = parse_assignation(tokens, i);
		if (result_is_match_error(res)) {
			return append_error(
				std::move(std::get<MatchError>(res)),
				rule_t::Parse_Assignation,
				error_t::Expected_Assignation,
				"Expected declaration.",
				i
			);
		}
		if (result_is_matched_node(res)) {
			return std::move(std::get<MatchedRule>(res));
		}
	}

	return UnmatchedRule{};
}

} // namespace parser
} // namespace ale
