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

#include <ale/parser/Parser.hpp>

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
#include <ale/parser/utils/messages.hpp>
#include <ale/parser/utils/macros.hpp>
#include <ale/parser/utils/unexpected_token.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

#define aleprln logger::println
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

ParseResult Parser::parse_assignation(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_num_tokens) {
		return make_end_of_program(rule_e::Parse_Assignation);
	}

	// first, ensure we found an identifier.
	if (get_token_type(p.i) != token_type_e::Identifier) {
		return make_unmatched_rule(rule_e::Parse_Assignation);
	}

	ALE_PRINT_LOC(aleprln, "Try matching a variable.");

	ParseResult var_w = parse_variable_list_element(p);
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
		std::vector{p.i}
	);

	auto var = std::move(std::get<MatchedRule>(var_w));

	ALE_PRINT_LOC(
		aleprln,
		"Successfully parsed a variable '{}'.",
		var.node->get_node_type()
	);

	p.i = var.next_token;
	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Assignation,
		"Unexpected end of program after identifier."
	);

	// check that the next m_tokens are part of an assignation
	if (get_token_type(p.i) != token_type_e::Comma and
		get_token_type(p.i) != token_type_e::Equal) {
		return make_match_error(
			std::vector{rule_e::Parse_Assignation},
			std::vector{error_e::Expected_Assignation},
			std::vector{msg_expected_either_token_t_or_token_t_found_t(
				token_type_e::Comma, token_type_e::Equal, get_token_type(p.i)
			)},
			std::vector{p.i}
		);
	}

	ALE_PRINT_LOC(aleprln, "Past comma and assignation.");

	// construct the node now
	auto assign = std::make_unique<Assignation>();

	if (get_token_type(p.i) == token_type_e::Comma) {
		auto group = std::make_unique<CommaSeparatedGroup>();
		group->push_node(std::move(var.node), false);

		while (p.i < m_num_tokens and
			   get_token_type(p.i) == token_type_e::Comma) {

			++p.i;
			ALE_UNEXPECTED_END_OF_INPUT(
				aleprln,
				rule_e::Parse_Assignation,
				"Unexpected end of program after comma delimiter."
			);

			var_w = parse_variable_list_element(p);
			ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
				aleprln,
				var_w,
				rule_e::Parse_Assignation,
				error_e::Expected_Identifier,
				msg_expected_x_found_token_t(
					"variable of some type", get_token_type(p.i)
				)
			);
			ALE_RESULT_IS_UNMATCHED_RULE(
				aleprln,
				var_w,
				rule_e::Parse_Variable_Literal_Types,
				std::vector{rule_e::Parse_Assignation},
				std::vector{error_e::Expected_Identifier},
				std::vector{msg_expected_x_found_token_t(
					"identifier", get_token_type(p.i)
				)},
				std::vector{p.i}
			);

			var = std::move(std::get<MatchedRule>(var_w));
			group->push_node(std::move(var.node), false);

			p.i = var.next_token;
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

	ALE_ENFORCE_TOKEN(aleprln, token_type_e::Equal, rule_e::Parse_Assignation);

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Assignation,
		"Unexpected end of program after = operator."
	);

	ParseResult value_to_assign_w = parse_boolean_expressions(p);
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
		std::vector{p.i}
	);

	auto value_assignation =
		std::move(std::get<MatchedRule>(value_to_assign_w));
	p.i = value_assignation.next_token;

	if (p.i < m_num_tokens and get_token_type(p.i) == token_type_e::Comma) {
		ALE_PRINT_LOC(
			aleprln,
			"Found a comma, so expect a comma-separated list of values."
		);

		auto group = std::make_unique<CommaSeparatedGroup>();
		group->push_node(std::move(value_assignation.node), false);

		while (get_token_type(p.i) == token_type_e::Comma) {
			++p.i;
			ALE_UNEXPECTED_END_OF_INPUT(
				aleprln,
				rule_e::Parse_Assignation,
				"Unexpected end of program after comma delimiter."
			);

			auto res_w = parse_boolean_expressions(next_params(p, p.i));
			ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
				aleprln,
				res_w,
				rule_e::Parse_Assignation,
				error_e::Expected_Variable_Literal_Type,
				ERROR_PARSING_VARIABLE_TYPES_MSG
			);
			ALE_RESULT_IS_UNMATCHED_RULE(
				aleprln,
				res_w,
				"An error happened during parsing of some variable type.",
				std::vector{rule_e::Parse_Assignation},
				std::vector{error_e::Expected_Identifier},
				std::vector{EXPECTED_VARIABLE_MSG},
				std::vector{p.i}
			);

			auto res = std::move(std::get<MatchedRule>(res_w));
			group->push_node(std::move(res.node), false);

			p.i = res.next_token;
			ALE_UNEXPECTED_END_OF_INPUT(
				aleprln,
				rule_e::Parse_Assignation,
				"Unexpected end of program after identifier."
			);
		}

		assign->set_right_child(std::move(group));
	}
	else {
		assign->set_right_child(std::move(value_assignation.node));
	}

	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Assignation,
		"Unexpected end of program after value initializer."
	);
	ALE_ENFORCE_TOKEN(
		aleprln, token_type_e::Semicolon, rule_e::Parse_Assignation
	);

	++p.i;
	return make_matched_rule(std::move(assign), p.i, false);
}

} // namespace parser
} // namespace ale
