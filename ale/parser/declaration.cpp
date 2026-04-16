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

ParseResult Parser::parse_declaration(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_num_tokens) {
		return make_end_of_program(rule_e::Parse_Declaration);
	}

	const auto declaration_token = get_token_type(p.i);
	const bool is_declaration =
		declaration_token == token_type_e::Keyword_Const or
		declaration_token == token_type_e::Keyword_Let or
		declaration_token == token_type_e::Keyword_Declare;

	// this is not a declaration
	if (not is_declaration) {
		return make_unmatched_rule(rule_e::Parse_Declaration);
	}

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Declaration,
		"Unexpected end of program at 'const/let/declare' keyword."
	);

	ALE_ENFORCE_TOKEN(
		aleprln, token_type_e::Identifier, rule_e::Parse_Declaration
	);

	ParseResult var_list_elem_w = parse_variable_list_element(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		var_list_elem_w,
		rule_e::Parse_Declaration,
		error_e::Expected_Variable_Literal_Type,
		ERROR_PARSING_VARIABLE_TYPES_MSG
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		var_list_elem_w,
		rule_e::Parse_Variable_Literal_Types,
		std::vector{rule_e::Parse_Declaration},
		std::vector{error_e::Expected_Variable_Literal_Type},
		std::vector{EXPECTED_VARIABLE_MSG},
		std::vector{p.i}
	);

	auto var_list_elem = std::move(std::get<MatchedRule>(var_list_elem_w));
	p.i = var_list_elem.next_token;

	// construct the node now
	auto decl = make_node(declaration_token);

	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Declaration,
		"Unexpected end of program after variable sequence, or subscripted "
		"variable, or variable."
	);

	if (get_token_type(p.i) == token_type_e::Comma) {
		auto group = std::make_unique<CommaSeparatedGroup>();
		group->push_node(std::move(var_list_elem.node), false);

		while (get_token_type(p.i) == token_type_e::Comma) {
			++p.i;
			ALE_UNEXPECTED_END_OF_INPUT(
				aleprln,
				rule_e::Parse_Declaration,
				"Unexpected end of program after comma delimiter."
			);
			ALE_ENFORCE_TOKEN(
				aleprln, token_type_e::Identifier, rule_e::Parse_Declaration
			);

			var_list_elem_w = parse_variable_list_element(p);
			ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
				aleprln,
				var_list_elem_w,
				rule_e::Parse_Declaration,
				error_e::Expected_Variable_Literal_Type,
				ERROR_PARSING_VARIABLE_TYPES_MSG
			);
			ALE_RESULT_IS_UNMATCHED_RULE(
				aleprln,
				var_list_elem_w,
				"An error happened during parsing of some variable type.",
				std::vector{rule_e::Parse_Declaration},
				std::vector{error_e::Expected_Identifier},
				std::vector{EXPECTED_VARIABLE_MSG},
				std::vector{p.i}
			);

			var_list_elem = std::move(std::get<MatchedRule>(var_list_elem_w));
			group->push_node(std::move(var_list_elem.node), false);

			p.i = var_list_elem.next_token;
			ALE_UNEXPECTED_END_OF_INPUT(
				aleprln,
				rule_e::Parse_Declaration,
				"Unexpected end of program after identifier."
			);
		}

		decl->set_left_child(std::move(group));
	}
	else {
		decl->set_left_child(std::move(var_list_elem.node));
	}

	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Declaration,
		"Unexpected end of program after variable sequence, or subscripted "
		"variable, or variable."
	);
	ALE_ENFORCE_TOKEN(aleprln, token_type_e::Colon, rule_e::Parse_Declaration);

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Declaration,
		"Unexpected end of program. Expected type identifier."
	);
	ALE_ENFORCE_TOKEN(
		aleprln, token_type_e::Identifier, rule_e::Parse_Declaration
	);

	std::string variable_type = get_token(p.i);
	decl->set_variable_type(std::move(variable_type));

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Declaration,
		"Unexpected end of program after type identifier."
	);

	if (declaration_token == token_type_e::Keyword_Declare) {
		ALE_ENFORCE_TOKEN(
			aleprln, token_type_e::Semicolon, rule_e::Parse_Declaration
		);
		ALE_PRINT_LOC(aleprln, "Successfully matched a 'declare' declaration.");
		return make_matched_rule(std::move(decl), p.i + 1, false);
	}

	// ensure that next comes an '=' operator

	ALE_PRINT_LOC(aleprln, "Expect token '{}'.", token_type_e::Equal);

	ALE_ENFORCE_TOKEN(aleprln, token_type_e::Equal, rule_e::Parse_Declaration);

	ALE_PRINT_LOC(aleprln, "Expect a Boolean expression.");

	ParseResult value_assignation_w =
		parse_expression_boolean(next_params(p, p.i + 1));

	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		value_assignation_w,
		rule_e::Parse_Declaration,
		error_e::Expected_Expression_Boolean,
		"Error when parsing Boolean expression."
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		value_assignation_w,
		rule_e::Parse_Expression_Boolean,
		std::vector{rule_e::Parse_Declaration},
		std::vector{error_e::Expected_Expression_Boolean},
		std::vector{"Expected Boolean expression"s},
		std::vector{p.i}
	);

	auto value_assignation =
		std::move(std::get<MatchedRule>(value_assignation_w));

#if defined DEBUG
	assert(value_assignation.node != nullptr);
#endif

	p.i = value_assignation.next_token;

	if (get_token_type(p.i) == token_type_e::Comma) {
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
				rule_e::Parse_Declaration,
				"Unexpected end of program after comma delimiter."
			);

			value_assignation_w = parse_expression_boolean(next_params(p, p.i));

			ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
				aleprln,
				value_assignation_w,
				rule_e::Parse_Declaration,
				error_e::Expected_Expression_Boolean,
				"Error when parsing Boolean expression."
			);
			ALE_RESULT_IS_UNMATCHED_RULE(
				aleprln,
				value_assignation_w,
				rule_e::Parse_Expression_Boolean,
				std::vector{rule_e::Parse_Declaration},
				std::vector{error_e::Expected_Expression_Boolean},
				std::vector{"Expected Boolean expression"s},
				std::vector{p.i}
			);

			value_assignation =
				std::move(std::get<MatchedRule>(value_assignation_w));
			group->push_node(std::move(value_assignation.node), false);

			p.i = value_assignation.next_token;
			ALE_UNEXPECTED_END_OF_INPUT(
				aleprln,
				rule_e::Parse_Declaration,
				"Unexpected end of program after identifier."
			);
		}

		decl->set_right_child(std::move(group));
	}
	else {
		decl->set_right_child(std::move(value_assignation.node));
	}

	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Declaration,
		"Unexpected end of program after value initializer."
	);
	ALE_ENFORCE_TOKEN(
		aleprln, token_type_e::Semicolon, rule_e::Parse_Declaration
	);

	ALE_PRINT_LOC(aleprln, "Successfully matched a 'let/const' declaration.");

	return make_matched_rule(std::move(decl), p.i + 1, false);
}

} // namespace parser
} // namespace ale
