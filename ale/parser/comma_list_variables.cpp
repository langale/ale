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

#include <string>
using namespace std::string_literals;

#include <ale/logger/macros.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/utils/macros.hpp>
#include <ale/parser/utils/unexpected_token.hpp>
#include <ale/parser/utils/messages.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

#define aleprln logger::println
#define token_type_e lexer::token_type_e
#define node_type_e ast::node_type_e

/* -------------------------------------------------------------------------- */

using Node = ast::Node;
using CommaSeparatedGroup = ast::CommaSeparatedGroupNode;

/* -------------------------------------------------------------------------- */

#define EXPECTED_VARIABLE_MSG                                                  \
	"Expected a variable sequence, or a subscripted variable, or a variable"s

#define ERROR_PARSING_VARIABLE_TYPES_MSG                                       \
	"Error when parsing a variable sequence, or a subscripted variable, or a variable"s

/* -------------------------------------------------------------------------- */

ParseResult Parser::parse_comma_list_variables(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_num_tokens) {
		return make_end_of_program(rule_e::Parse_Comma_List_Variables);
	}

	ParseResult variable_w = parse_compound_multiple_variables(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		variable_w,
		rule_e::Parse_Comma_List_Variables,
		error_e::Expected_Variable_Literal_Type,
		ERROR_PARSING_VARIABLE_TYPES_MSG
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		variable_w,
		rule_e::Parse_Compound_Multiple_Variable,
		std::vector{rule_e::Parse_Comma_List_Variables},
		std::vector{error_e::Expected_Variable_Literal_Type},
		std::vector{EXPECTED_VARIABLE_MSG},
		std::vector{p.i}
	);

	auto variable = std::move(std::get<MatchedRule>(variable_w));
	p.i = variable.next_token;
	if (p.i == m_tokens.size()) {
		return make_matched_rule(std::move(variable.node), p.i, false);
	}

	if (get_token_type(p.i) != token_type_e::Comma) {
		return make_matched_rule(std::move(variable.node), p.i, false);
	}

	auto group = std::make_unique<CommaSeparatedGroup>();
	group->push_node(std::move(variable.node), false);

	while (p.i < m_num_tokens and get_token_type(p.i) == token_type_e::Comma) {

		++p.i;
		ALE_UNEXPECTED_END_OF_INPUT(
			aleprln,
			rule_e::Parse_Comma_List_Variables,
			std::format(
				"Unexpected end of program after comma {}.", token_type_e::Comma
			)
		);

		variable_w = parse_compound_multiple_variables(p);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			variable_w,
			rule_e::Parse_Comma_List_Variables,
			error_e::Expected_Identifier,
			msg_expected_x_found_token_t(
				"variable of some type", get_token_type(p.i)
			)
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			variable_w,
			rule_e::Parse_Compound_Multiple_Variable,
			std::vector{rule_e::Parse_Comma_List_Variables},
			std::vector{error_e::Expected_Identifier},
			std::vector{
				msg_expected_x_found_token_t("identifier", get_token_type(p.i))
			},
			std::vector{p.i}
		);

		variable = std::move(std::get<MatchedRule>(variable_w));
		group->push_node(std::move(variable.node), false);

		p.i = variable.next_token;
	}

	return make_matched_rule(std::move(group), p.i, false);
}

} // namespace parser
} // namespace ale
