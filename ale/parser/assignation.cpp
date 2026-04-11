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
#include <string>
using namespace std::string_literals;

#include <ale/logger/macros.hpp>
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/binary_nodes/declaration_nodes/DeclarationLetNode.hpp>
#include <ale/ast/binary_nodes/declaration_nodes/DeclarationConstNode.hpp>
#include <ale/ast/binary_nodes/declaration_nodes/DeclarationDeclareNode.hpp>
#include <ale/ast/binary_nodes/AssignationNode.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/compounds.hpp>
#include <ale/parser/utils/messages.hpp>
#include <ale/parser/utils/macros.hpp>
#include <ale/parser/utils/unexpected_token.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

#define aleprln logger::println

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

#define EXPECTED_VARIABLE_MSG                                                  \
	"Expected a variable sequence, or a subscripted variable, or a variable"s

#define ERROR_PARSING_VARIABLE_TYPES_MSG                                       \
	"Error when parsing a variable sequence, or a subscripted variable, or a variable"s

/* -------------------------------------------------------------------------- */

ParseResult parse_assignation(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, i);

	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_Assignation);
	}

	// first, ensure we found an identifier.
	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		return make_unmatched_rule(rule_e::Parse_Assignation);
	}

	ALE_PRINT_LOC(aleprln, "Try matching a variable.");

	ParseResult var_w = parse_variable_list_element(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		var_w,
		rule_e::Parse_Assignation,
		error_e::Expected_Variable_Literal_Type,
		ERROR_PARSING_VARIABLE_TYPES_MSG
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		var_w,
		rule_e::Parse_Variable_Literal_Types,
		std::vector{rule_e::Parse_Assignation},
		std::vector{error_e::Expected_Variable_Literal_Type},
		std::vector{EXPECTED_VARIABLE_MSG},
		std::vector{i}
	);

	auto var = std::move(std::get<MatchedRule>(var_w));

	ALE_PRINT_LOC2(
		aleprln,
		"Successfully parsed a variable '{}'.",
		var.node->get_node_type()
	);

	i = var.next_token;
	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Assignation,
		"Unexpected end of program after identifier."
	);

	// check that the next tokens are part of an assignation
	if (tokens[TokenType{i}] != token_type_e::Comma and
		tokens[TokenType{i}] != token_type_e::Equal) {
		return make_match_error(
			std::vector{rule_e::Parse_Assignation},
			std::vector{error_e::Expected_Assignation},
			std::vector{msg_expected_either_token_t_or_token_t_found_t(
				token_type_e::Comma, token_type_e::Equal, tokens[TokenType{i}]
			)},
			std::vector{i}
		);
	}

	ALE_PRINT_LOC(aleprln, "Past comma and assignation.");

	// construct the node now
	auto assign = std::make_unique<Assignation>();

	if (tokens[TokenType{i}] == token_type_e::Comma) {
		auto group = std::make_unique<CommaSeparatedGroup>();
		group->push_node(std::move(var.node), false);

		while (i < tokens.size() and
			   tokens[TokenType{i}] == token_type_e::Comma) {

			++i;
			ALE_UNEXPECTED_END_OF_INPUT(
				aleprln,
				rule_e::Parse_Assignation,
				"Unexpected end of program after comma delimiter."
			);

			var_w = parse_variable_list_element(tokens, i);
			ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
				aleprln,
				var_w,
				rule_e::Parse_Assignation,
				error_e::Expected_Identifier,
				msg_expected_x_found_token_t(
					"variable of some type", tokens[TokenType{i}]
				)
			);
			ALE_RESULT_IS_UNMATCHED_RULE(
				aleprln,
				var_w,
				rule_e::Parse_Variable_Literal_Types,
				std::vector{rule_e::Parse_Assignation},
				std::vector{error_e::Expected_Identifier},
				std::vector{msg_expected_x_found_token_t(
					"identifier", tokens[TokenType{i}]
				)},
				std::vector{i}
			);

			var = std::move(std::get<MatchedRule>(var_w));
			group->push_node(std::move(var.node), false);

			i = var.next_token;
			ALE_UNEXPECTED_END_OF_INPUT(
				aleprln,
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
		ALE_PRINT_LOC(aleprln, "Assign only variable to node.");

#if defined DEBUG
		assert(var.node != nullptr);
#endif

		assign->set_left_child(std::move(var.node));
	}

	// Ensure that next comes an '=' operator. If it does not contain an '='
	// operator, this may not be an Assignation. Returning an error state is
	// not Ok here.
	ALE_ENFORCE_TOKEN(aleprln, token_type_e::Equal, rule_e::Parse_Assignation);

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Assignation,
		"Unexpected end of program after Assignation operator."
	);

	ALE_PRINT_LOC2(
		aleprln, "Try matching a Boolean expression at token {}.", i
	);

	ParseResult value_to_assign_w = parse_boolean_expression(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		value_to_assign_w,
		rule_e::Parse_Assignation,
		error_e::Expected_Expression_Boolean,
		"Error when parsing a Boolean expression."
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		value_to_assign_w,
		rule_e::Parse_Expression_Boolean,
		std::vector{rule_e::Parse_Assignation},
		std::vector{error_e::Expected_Expression_Boolean},
		std::vector{msg_expected_x_after_token_t(
			"boolean expression", token_type_e::Equal
		)},
		std::vector{i}
	);

	auto value_to_assign = std::move(std::get<MatchedRule>(value_to_assign_w));
#if defined DEBUG
	assert(value_to_assign.node != nullptr);
#endif
	assign->set_right_child(std::move(value_to_assign.node));

	ALE_PRINT_LOC(aleprln, "Matched a Boolean expression.");

	i = value_to_assign.next_token;
	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Assignation,
		"Unexpected end of program after boolean expression."
	);

	ALE_ENFORCE_TOKEN(
		aleprln, token_type_e::Semicolon, rule_e::Parse_Assignation
	);

	++i;
	return make_matched_rule(std::move(assign), i, false);
}

} // namespace parser
} // namespace ale
