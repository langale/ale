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
#include <ale/ast/binary_nodes/declaration_nodes/DeclarationLetNode.hpp>
#include <ale/ast/binary_nodes/declaration_nodes/DeclarationConstNode.hpp>
#include <ale/ast/binary_nodes/declaration_nodes/DeclarationDeclareNode.hpp>
#include <ale/ast/binary_nodes/AssignationNode.hpp>
#include <ale/ast/binary_nodes/VariableSequenceNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/variable_sequence.hpp>
#include <ale/parser/variables.hpp>
#include <ale/parser/utils/messages.hpp>
#include <ale/parser/utils/macros.hpp>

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
using DeclarationLet = ast::DeclarationLetNode;
using DeclarationConst = ast::DeclarationConstNode;
using DeclarationDeclare = ast::DeclarationDeclareNode;
using Assignation = ast::AssignationNode;

using ZeroAry = ast::ZeroAryNode;
using Variable = ast::VariableNode;

static constexpr auto EXPECTED_VARIABLE =
	error_e::Expected_Variable_Sequence_Or_Subscripted_Variable_Or_Variable;
static constexpr auto PARSE_VARIABLE =
	rule_e::Parse_Variable_Sequence_Or_Subscripted_Variable_Or_Variable;

static constexpr auto EXPECTED_VARIABLE_MSG =
	"Expected a variable sequence, or a subscripted variable, or a variable.";

/* -------------------------------------------------------------------------- */

[[nodiscard]] static std::unique_ptr<ast::DeclarationNode>
make_node(const token_type_e t)
{
	if (t == token_type_e::Keyword_Const) {
		return std::make_unique<DeclarationConst>();
	}
	if (t == token_type_e::Keyword_Let) {
		return std::make_unique<DeclarationLet>();
	}
	if (t == token_type_e::Keyword_Declare) {
		return std::make_unique<DeclarationDeclare>();
	}
	return nullptr;
}

/* -------------------------------------------------------------------------- */

[[nodiscard]] Result
parse_variable_types(lexer::TokenVector& tokens, const size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = PARSE_VARIABLE};
	}

	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		return UnmatchedRule{.rule = PARSE_VARIABLE};
	}

#if defined ALE_LOGGING_MESSAGES
	ALE_PRINT_LOC(logger::println, "Trying variable sequence.");
#endif

	Result res_w = parse_variable_sequence(tokens, i);
	if (result_is_match_error(res_w)) {
		const auto& error = std::get<MatchError>(res_w);

		const auto err = error.errors.front();
		if (not(err == error_e::Expected_Variable_Sequence_Valid_Operator or
				err == error_e::Unexpected_End_Of_Program)) {

#if defined ALE_LOGGING_MESSAGES
			ALE_PRINT_LOC2(
				logger::println,
				"Error '{}' occurred during parsing of a variable.",
				error.errors.front()
			);
#endif

			return append_error(
				std::move(res_w),
				PARSE_VARIABLE,
				error_e::Expected_Variable_Sequence,
				"Error when parsing a variable sequence.",
				i
			);
		}
	}

	if (result_is_matched_rule(res_w)) {
		MatchedRule res = std::move(std::get<MatchedRule>(res_w));
		const auto n = dynamic_cast<const ast::VariableSequenceNode * const>(
			res.node.get()
		);
#if defined DEBUG
		assert(n != nullptr);
#endif

		if (n->get_operator() == nullptr) {
#if defined ALE_LOGGING_MESSAGES
			ALE_PRINT_LOC(logger::println, "The operator should exist.");
#endif

			return MatchError{
				.rules = {PARSE_VARIABLE},
				.errors = {error_e::Expected_Variable_Sequence_Comma},
				.messages = {"Operator node was not created."},
				.program_token_numbers = {i, i}
			};
		}

#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC(logger::println, "Variable sequence matched.");
#endif
		return res;
	}

#if defined ALE_LOGGING_MESSAGES
	ALE_PRINT_LOC(logger::println, "Trying subscripted variable.");
#endif

	res_w = parse_subscripted_variable(tokens, i);
	if (result_is_match_error(res_w) or result_is_end_of_program(res_w)) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC(
			logger::println,
			"An error happened during parsing of a subscripted variable."
		);
#endif

		return append_error(
			std::move(res_w),
			PARSE_VARIABLE,
			error_e::Expected_Variable_Subscripted,
			"Error when parsing a subscripted variable.",
			i
		);
	}
	if (result_is_matched_rule(res_w)) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC(logger::println, "Subscripted variable matched.");
#endif
		return res_w;
	}

#if defined ALE_LOGGING_MESSAGES
	ALE_PRINT_LOC(logger::println, "Trying variable.");
#endif

	res_w = parse_variable(tokens, i);
	if (result_is_match_error(res_w) or result_is_end_of_program(res_w)) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC(
			logger::println, "An error happened during parsing of a variable."
		);
#endif

		return append_error(
			std::move(res_w),
			PARSE_VARIABLE,
			error_e::Expected_Variable,
			"Error when parsing a variable.",
			i
		);
	}
	if (result_is_matched_rule(res_w)) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC(logger::println, "Variable matched.");
#endif
		return res_w;
	}

#if defined ALE_LOGGING_MESSAGES
	ALE_PRINT_LOC(logger::println, "Could not match any type of variable.");
#endif

	return UnmatchedRule{.rule = PARSE_VARIABLE};
}

Result parse_assignation(lexer::TokenVector& tokens, size_t i)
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

	Result var_w = parse_variable_types(tokens, i);
	if (result_is_match_error(var_w) or result_is_end_of_program(var_w)) {
		return append_error(
			std::move(var_w),
			rule_e::Parse_Assignation,
			EXPECTED_VARIABLE,
			EXPECTED_VARIABLE_MSG,
			i
		);
	}
	if (result_is_unmatched_rule(var_w)) {
		return MatchError{
			.rules = {rule_e::Parse_Assignation},
			.errors = {EXPECTED_VARIABLE},
			.messages = {EXPECTED_VARIABLE_MSG},
			.program_token_numbers = {i}
		};
	}

	auto var = std::move(std::get<MatchedRule>(var_w));
	i = var.next_token;
	ALE_UNEXPECTED_END_OF_INPUT(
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
			ALE_UNEXPECTED_END_OF_INPUT(
				rule_e::Parse_Assignation,
				"Unexpected end of program after comma delimiter."
			);

			var_w = parse_variable_types(tokens, i);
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
			ALE_UNEXPECTED_END_OF_INPUT(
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
	ALE_UNEXPECTED_END_OF_INPUT(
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

Result parse_declaration(lexer::TokenVector& tokens, size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Declaration};
	}

	const auto declaration_token = tokens[TokenType{i}];
	const bool is_declaration =
		declaration_token == token_type_e::Keyword_Const or
		declaration_token == token_type_e::Keyword_Let or
		declaration_token == token_type_e::Keyword_Declare;

	const bool is_initializer =
		declaration_token == token_type_e::Keyword_Const or
		declaration_token == token_type_e::Keyword_Let;

	// this is not a declaration
	if (not is_declaration) {
		return UnmatchedRule{.rule = rule_e::Parse_Declaration};
	}

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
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

	Result varseq_or_var_w = parse_variable_types(tokens, i);

	if (result_is_match_error(varseq_or_var_w) or
		result_is_end_of_program(varseq_or_var_w)) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC(
			logger::println,
			"An error happened during parsing of a variable sequence, "
			"subscripted variable or variable."
		);
#endif

		return append_error(
			std::move(varseq_or_var_w),
			rule_e::Parse_Declaration,
			EXPECTED_VARIABLE,
			EXPECTED_VARIABLE_MSG,
			i
		);
	}
	if (result_is_unmatched_rule(varseq_or_var_w)) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC(
			logger::println,
			"An error happened during parsing of some variable type."
		);
#endif

		return MatchError{
			.rules = {rule_e::Parse_Declaration},
			.errors = {EXPECTED_VARIABLE},
			.messages = {EXPECTED_VARIABLE_MSG},
			.program_token_numbers = {i}
		};
	}

	auto varseq_or_var = std::move(std::get<MatchedRule>(varseq_or_var_w));
	i = varseq_or_var.next_token;

	// construct the node now
	auto decl = make_node(declaration_token);

	if (i == tokens.size()) {
		if (declaration_token == token_type_e::Keyword_Declare) {
#if defined ALE_LOGGING_MESSAGES
			ALE_PRINT_LOC(
				logger::println,
				"Consumed all tokens after variable identifier for a 'declare' "
				"declaration."
			);
#endif

			decl->set_left_child(std::move(varseq_or_var.node));
			return MatchedRule{
				.node = std::move(decl),
				.next_token = i,
				.is_parenthesized = false
			};
		}

		ALE_UNEXPECTED_END_OF_INPUT(
			rule_e::Parse_Declaration,
			"Unexpected end of program after variable sequence, or subscripted "
			"variable, or variable."
		);
	}

	if (tokens[TokenType{i}] == token_type_e::Comma) {
		auto group = std::make_unique<CommaSeparatedGroup>();
		group->push_node(std::move(varseq_or_var.node), true);

		while (tokens[TokenType{i}] == token_type_e::Comma) {
			++i;
			ALE_UNEXPECTED_END_OF_INPUT(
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

			varseq_or_var_w = parse_variable_types(tokens, i);
			if (result_is_match_error(varseq_or_var_w) or
				result_is_end_of_program(varseq_or_var_w)) {
				return append_error(
					std::move(varseq_or_var_w),
					rule_e::Parse_Declaration,
					EXPECTED_VARIABLE,
					EXPECTED_VARIABLE_MSG,
					i
				);
			}
			if (result_is_unmatched_rule(varseq_or_var_w)) {
				return MatchError{
					.rules = {rule_e::Parse_Declaration},
					.errors = {error_e::Expected_Identifier},
					.messages = {EXPECTED_VARIABLE_MSG},
					.program_token_numbers = {i}
				};
			}

			varseq_or_var = std::move(std::get<MatchedRule>(varseq_or_var_w));
			i = varseq_or_var.next_token;
			ALE_UNEXPECTED_END_OF_INPUT(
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
