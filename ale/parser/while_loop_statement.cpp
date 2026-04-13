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
#include <ale/ast/binary_nodes/WhileLoopNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/utils/messages.hpp>
#include <ale/parser/utils/macros.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

#define aleprln logger::println

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e

/* -------------------------------------------------------------------------- */

using Binary = ast::BinaryNode;
using WhileLoop = ast::WhileLoopNode;

/* -------------------------------------------------------------------------- */

ParseResult Parser::parse_while_loop_statement(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_While_Statement);
	}

	if (m_tokens[TokenType{p.i}] != token_type_e::Keyword_While) {
		return make_unmatched_rule(rule_e::Parse_While_Statement);
	}

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_While_Statement,
		"Unexpected end of program at 'while' keyword."
	);

	ALE_ENFORCE_TOKEN(
		logger::println,
		token_type_e::Parenthesis_Left,
		rule_e::Parse_While_Statement
	);

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_While_Statement,
		"Unexpected end of program after 'while ('."
	);

	ParseResult condition_w = parse_boolean_expression(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		condition_w,
		rule_e::Parse_While_Statement,
		error_e::Expected_Expression_Boolean,
		"Error when parsing a Boolean expression in the condition of a "
		"while loop."
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		logger::println,
		condition_w,
		"",
		std::vector{rule_e::Parse_While_Statement},
		std::vector{error_e::Expected_Expression_Boolean},
		std::vector{
			"Expected Boolean expression in the condition of a while loop"s
		},
		std::vector{p.i}
	);

	auto condition = std::move(std::get<MatchedRule>(condition_w));
	p.i = condition.next_token;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_While_Statement,
		"Unexpected end of program when trying to match a ')' after 'while "
		"(...'."
	);

	ALE_ENFORCE_TOKEN(
		logger::println,
		token_type_e::Parenthesis_Right,
		rule_e::Parse_While_Statement
	);

	++p.i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_While_Statement,
		"Unexpected end of program after 'while (...)'."
	);

	ALE_ENFORCE_TOKEN(
		logger::println,
		token_type_e::Curly_Bracket_Left,
		rule_e::Parse_While_Statement
	);

	++p.i;
	ParseResult body_w = parse_instruction_block(p);
	if (result_is_match_error(body_w)) {
		return append_error(
			std::move(body_w),
			rule_e::Parse_While_Statement,
			error_e::Expected_Program,
			"Error when parsing an instruction block within a while loop.",
			p.i
		);
	}
	if (result_is_unmatched_rule(body_w)) {
		return make_match_error(
			std::vector{rule_e::Parse_While_Statement},
			std::vector{error_e::Expected_Program},
			std::vector{"Expected an instruction block within a while loop"s},
			std::vector{p.i}
		);
	}

	auto body = std::move(std::get<MatchedRule>(body_w));
	p.i = body.next_token;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_While_Statement,
		"Unexpected end of program when trying to match a '}' after while "
		"(...) {...'."
	);

	ALE_ENFORCE_TOKEN(
		logger::println,
		token_type_e::Curly_Bracket_Right,
		rule_e::Parse_While_Statement
	);

	auto n = std::make_unique<WhileLoop>();
	n->set_left_child(std::move(condition.node));
	n->set_right_child(std::move(body.node));
	return make_matched_rule(std::move(n), p.i + 1, false);
}

} // namespace parser
} // namespace ale
