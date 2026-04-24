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
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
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

using Node = ast::Node;
using NAry = ast::NAryNode;
using CommaSeparatedGroup = ast::CommaSeparatedGroupNode;

#define EXPECTED_VARIABLE_MSG                                                  \
	"Expected a variable sequence, or a subscripted variable, or a variable"s

#define ERROR_PARSING_VARIABLE_TYPES_MSG                                       \
	"Error when parsing a variable sequence, or a subscripted variable, or a variable"s

/* -------------------------------------------------------------------------- */

ParseResult Parser::parse_comma_list_expressions_boolean(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_num_tokens) {
		return make_end_of_program(
			rule_e::Parse_Comma_List_Expressions_Boolean
		);
	}

	ParseResult value_w = parse_compound_multiple_boolean_expressions(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		value_w,
		rule_e::Parse_Comma_List_Expressions_Boolean,
		error_e::Expected_Expression_Boolean,
		"Error when parsing a Boolean expression."
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		value_w,
		rule_e::Parse_Expression_Boolean,
		std::vector{rule_e::Parse_Comma_List_Expressions_Boolean},
		std::vector{error_e::Expected_Expression_Boolean},
		std::vector{msg_expected_x_after_token_t(
			"boolean expression", token_type_e::Equal
		)},
		std::vector{p.i}
	);

	auto value = std::move(std::get<MatchedRule>(value_w));
	p.i = value.next_token;
	if (p.i == m_tokens.size()) {
		return make_matched_rule(std::move(value.node), p.i, false);
	}

	if (get_token_type(p.i) != token_type_e::Comma) {
		return make_matched_rule(std::move(value.node), p.i, false);
	}

	ALE_PRINT_LOC(
		aleprln, "Found a comma, so expect a comma-separated list of values."
	);

	auto group = std::make_unique<CommaSeparatedGroup>();
	group->push_node(std::move(value.node), false);

	while (p.i < m_num_tokens and get_token_type(p.i) == token_type_e::Comma) {

		++p.i;
		ALE_UNEXPECTED_END_OF_INPUT(
			aleprln,
			rule_e::Parse_Comma_List_Variables,
			std::format(
				"Unexpected end of program after comma {}.", token_type_e::Comma
			)
		);

		value_w = parse_compound_multiple_boolean_expressions(p);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			value_w,
			rule_e::Parse_Comma_List_Expressions_Boolean,
			error_e::Expected_Variable_Literal_Type,
			ERROR_PARSING_VARIABLE_TYPES_MSG
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			value_w,
			"An error happened during parsing of some variable type.",
			std::vector{rule_e::Parse_Comma_List_Expressions_Boolean},
			std::vector{error_e::Expected_Identifier},
			std::vector{EXPECTED_VARIABLE_MSG},
			std::vector{p.i}
		);

		auto res = std::move(std::get<MatchedRule>(value_w));
		group->push_node(std::move(res.node), false);

		p.i = res.next_token;
	}

	return make_matched_rule(std::move(group), p.i, false);
}

} // namespace parser
} // namespace ale
