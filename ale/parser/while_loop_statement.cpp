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

#include <ale/logger/macros.hpp>
#include <ale/ast/binary_nodes/WhileLoopNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/instruction_block.hpp>
#include <ale/parser/boolean_expression.hpp>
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

ParseResult parse_while_loop_statement(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_While_Statement);
	}

	if (tokens[TokenType{i}] != token_type_e::Keyword_While) {
		return make_unmatched_rule(rule_e::Parse_While_Statement);
	}

	++i;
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

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_While_Statement,
		"Unexpected end of program after 'while ('."
	);

	ParseResult condition_w = parse_boolean_expression(tokens, i);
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
		std::vector{i}
	);

	auto condition = std::move(std::get<MatchedRule>(condition_w));
	i = condition.next_token;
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

	++i;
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

	++i;
	ParseResult body_w = parse_instruction_block(tokens, i);
	if (result_is_match_error(body_w)) {
		return append_error(
			std::move(body_w),
			rule_e::Parse_While_Statement,
			error_e::Expected_Program,
			"Error when parsing an instruction block within a while loop.",
			i
		);
	}
	if (result_is_unmatched_rule(body_w)) {
		return make_match_error(
			std::vector{rule_e::Parse_While_Statement},
			std::vector{error_e::Expected_Program},
			std::vector{"Expected an instruction block within a while loop"s},
			std::vector{i}
		);
	}

	auto body = std::move(std::get<MatchedRule>(body_w));
	i = body.next_token;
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
	return make_matched_rule(std::move(n), i + 1, false);
}

} // namespace parser
} // namespace ale
