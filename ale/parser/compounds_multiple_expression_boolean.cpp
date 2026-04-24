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

#include <string>
using namespace std::string_literals;

#include <ale/parser/Parser.hpp>

#include <ale/logger/macros.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/utils/macros.hpp>
#include <ale/parser/utils/unexpected_token.hpp>
#include <ale/parser/utils/messages.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

#define aleprln logger::println
#define token_type_e lexer::token_type_e
#define node_type_e ast::node_type_e

/* -------------------------------------------------------------------------- */

ParseResult Parser::parse_compound_multiple_boolean_expressions(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_num_tokens) {
		return make_end_of_program(
			rule_e::Parse_Compound_Multiple_Expressions_Boolean
		);
	}

	ParseResult res_left_w = parse_expression_boolean(p);

	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		res_left_w,
		rule_e::Parse_Compound_Multiple_Expressions_Boolean,
		error_e::Expected_Expression_Boolean,
		"Error when parsing a boolean expression"
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		res_left_w,
		rule_e::Parse_Expression_Boolean,
		std::vector{rule_e::Parse_Compound_Multiple_Expressions_Boolean},
		std::vector{error_e::Expected_Expression_Boolean},
		std::vector{"Expected Boolean expression"s},
		std::vector{p.i}
	);

	auto res_left = std::move(std::get<MatchedRule>(res_left_w));
	p.i = res_left.next_token;

	if (p.i == m_num_tokens or get_token_type(p.i) != token_type_e::Comma) {
		return make_matched_rule(std::move(res_left.node), p.i, false);
	}
	ALE_ENFORCE_TOKEN(
		aleprln,
		token_type_e::Comma,
		rule_e::Parse_Compound_Multiple_Expressions_Boolean
	);

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Compound_Multiple_Expressions_Boolean,
		"Unexpected end of program after comma."
	);
	if (p.i < m_num_tokens and get_token_type(p.i) != token_type_e::Dot3) {
		return make_matched_rule(std::move(res_left.node), p.i - 1, false);
	}
	ALE_ENFORCE_TOKEN(
		aleprln,
		token_type_e::Dot3,
		rule_e::Parse_Compound_Multiple_Expressions_Boolean
	);

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Compound_Multiple_Expressions_Boolean,
		"Unexpected end of program after (...)."
	);
	ALE_ENFORCE_TOKEN(
		aleprln,
		token_type_e::Comma,
		rule_e::Parse_Compound_Multiple_Expressions_Boolean
	);

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		aleprln,
		rule_e::Parse_Compound_Multiple_Expressions_Boolean,
		"Unexpected end of program after (...)."
	);

	ParseResult res_right_w = parse_expression_boolean(p);

	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		res_right_w,
		rule_e::Parse_Compound_Multiple_Expressions_Boolean,
		error_e::Expected_Expression_Boolean,
		"Error when parsing a boolean expression."
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		res_right_w,
		rule_e::Parse_Expression_Boolean,
		std::vector{rule_e::Parse_Compound_Multiple_Expressions_Boolean},
		std::vector{error_e::Expected_Expression_Boolean},
		std::vector{"Expected Boolean expression"s},
		std::vector{p.i}
	);

	auto res_right = std::move(std::get<MatchedRule>(res_right_w));

	auto seq = std::make_unique<ast::SequenceNode>();
	seq->set_operator_type(node_type_e::Comma_Separated_Group);
	seq->set_left_child(std::move(res_left.node));
	seq->set_right_child(std::move(res_right.node));

	return make_matched_rule(std::move(seq), res_right.next_token, false);
}

} // namespace parser
} // namespace ale
