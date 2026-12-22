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

#include <ale/parser/parser.hpp>

#include <string>
using namespace std::string_literals;

#include <ale/ast/structure-nodes/function-node.hpp>
#include <ale/parser/parse-params.hpp>
#include <ale/parser/utils/macros.hpp>
#include <ale/parser/utils/messages.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e

/* -------------------------------------------------------------------------- */

ParseResult Parser::parse_function(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(p.i);

	if (p.i == m_num_tokens) {
		return make_end_of_program(rule_e::Parse_Function);
	}

	if (get_token_type(p.i) != token_type_e::Keyword_Function) {
		return make_unmatched_rule(rule_e::Parse_Function);
	}

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Function,
		"Unexpected end of program at function keyword."
	);

	ALE_ENFORCE_TOKEN(token_type_e::Identifier, rule_e::Parse_Function);
	std::string function_name = std::move(get_token(p.i));

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Function,
		"Unexpected end of program at function keyword."
	);

	ALE_ENFORCE_TOKEN(token_type_e::Parenthesis_Left, rule_e::Parse_Function);
	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Function,
		"Unexpected end of program at '(' token."
	);

	/// TODO: parse parameters here

	ALE_ENFORCE_TOKEN(token_type_e::Parenthesis_Right, rule_e::Parse_Function);
	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Function,
		"Unexpected end of program at ')' token."
	);

	ALE_ENFORCE_TOKEN(token_type_e::Colon, rule_e::Parse_Function);
	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Function,
		"Unexpected end of program at ':' token."
	);

	ALE_ENFORCE_TOKEN(token_type_e::Identifier, rule_e::Parse_Function);
	std::string function_return_type = std::move(get_token(p.i));

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Function,
		"Unexpected end of program at ':' token."
	);

	ParseResult function_body_w = parse_instruction_block(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		function_body_w,
		rule_e::Parse_Function,
		error_e::Expected_Instruction_Block,
		"Error when parsing an instruction block."
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		function_body_w,
		"",
		std::vector{rule_e::Parse_Function},
		std::vector{error_e::Expected_Instruction_Block},
		std::vector{"Expected instruction block"s},
		std::vector{p.i}
	);

	auto function = std::make_unique<ast::FunctionNode>();
	function->set_name(std::move(function_name));
	function->set_return_type(std::move(function_return_type));

	auto function_body = std::move(std::get<MatchedRule>(function_body_w));
	p.i = function_body.next_token;
	function->set_body(std::move(function_body.node));

	return make_matched_rule(std::move(function), p.i, false);
}

} // namespace parser
} // namespace ale
