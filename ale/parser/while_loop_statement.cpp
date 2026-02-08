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

#include <ale/Logger.hpp>
#include <ale/ast/binary_nodes/WhileLoopNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/parser.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/utils/messages.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using Binary = ast::BinaryNode;
using while_loop = ast::WhileLoopNode;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size()) {                                                  \
		return unexpected_end_of_program_error(                                \
			rule,                                                              \
			message,                                                           \
			tokens[lexer::TokenType{i - 1}],                                   \
			tokens[lexer::LineNum{i - 1}],                                     \
			i                                                                  \
		);                                                                     \
	}

Result parse_while_loop_statement(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_While_Statement};
	}

	if (tokens[lexer::TokenType{i}] != lexer::token_type_e::Keyword_While) {
		return UnmatchedRule{.rule = rule_e::Parse_While_Statement};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_While_Statement,
		"Unexpected end of program at 'while' keyword."
	);

	if (tokens[lexer::TokenType{i}] != lexer::token_type_e::Parenthesis_Left) {
		return MatchError{
			.rules = {rule_e::Parse_While_Statement},
			.errors = {error_e::Expected_Parenthesis_Left},
			.messages = {expected_token(
				lexer::token_type_e::Parenthesis_Left,
				tokens[lexer::TokenType{i}]
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_While_Statement,
		"Unexpected end of program after 'while ('."
	);

	Result condition_ = parse_boolean_expression(tokens, i);
	if (result_is_match_error(condition_)) {
		return append_error(
			std::move(condition_),
			rule_e::Parse_While_Statement,
			error_e::Expected_Expression_Boolean,
			"Error when parsing a Boolean expression in the condition of a "
			"while loop.",
			i
		);
	}
	if (result_is_unmatched_rule(condition_)) {
		return MatchError{
			.rules = {rule_e::Parse_While_Statement},
			.errors = {error_e::Expected_Expression_Boolean},
			.messages = {"Expected Boolean expression in the condition of a "
						 "while loop."},
			.program_token_numbers = {i}
		};
	}

	auto condition = std::move(std::get<MatchedRule>(condition_));
	i = condition.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_While_Statement,
		"Unexpected end of program when trying to match a ')' after 'while "
		"(...'."
	);

	if (tokens[lexer::TokenType{i}] != lexer::token_type_e::Parenthesis_Right) {
		return MatchError{
			.rules = {rule_e::Parse_While_Statement},
			.errors = {error_e::Expected_Parenthesis_Right},
			.messages = {expected_token(
				lexer::token_type_e::Parenthesis_Right,
				tokens[lexer::TokenType{i}]
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_While_Statement,
		"Unexpected end of program after 'while (...)'."
	);

	if (tokens[lexer::TokenType{i}] !=
		lexer::token_type_e::Curly_Bracket_Left) {
		return MatchError{
			.rules = {rule_e::Parse_While_Statement},
			.errors = {error_e::Expected_Curly_Bracket_Left},
			.messages = {expected_token(
				lexer::token_type_e::Parenthesis_Left,
				tokens[lexer::TokenType{i}]
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	Result body_ = parse_instruction_block(tokens, i);
	if (result_is_match_error(body_)) {
		return append_error(
			std::move(body_),
			rule_e::Parse_While_Statement,
			error_e::Expected_Program,
			"Error when parsing an instruction block within a while loop.",
			i
		);
	}
	if (result_is_unmatched_rule(body_)) {
		return MatchError{
			.rules = {rule_e::Parse_While_Statement},
			.errors = {error_e::Expected_Program},
			.messages = {"Expected an instruction block within a while loop."},
			.program_token_numbers = {i}
		};
	}

	auto body = std::move(std::get<MatchedRule>(body_));
	i = body.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_While_Statement,
		"Unexpected end of program when trying to match a '}' after while "
		"(...) {...'."
	);

	if (tokens[lexer::TokenType{i}] !=
		lexer::token_type_e::Curly_Bracket_Right) {
		return MatchError{
			.rules = {rule_e::Parse_While_Statement},
			.errors = {error_e::Expected_Curly_Bracket_Right},
			.messages = {expected_token(
				lexer::token_type_e::Curly_Bracket_Right,
				tokens[lexer::TokenType{i}]
			)},
			.program_token_numbers = {i}
		};
	}

	auto n = std::make_unique<while_loop>();
	n->set_left_child(std::move(condition.node));
	n->set_right_child(std::move(body.node));
	return MatchedRule{
		.node = std::move(n), .next_token = i + 1, .is_parenthesized = false
	};
}

} // namespace parser
} // namespace ale
