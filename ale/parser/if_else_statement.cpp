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

#include <ale/logger/macros.hpp>
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/ternary_nodes/IfElseNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/parser.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/utils/messages.hpp>
#include <ale/parser/utils/macros.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e

/* -------------------------------------------------------------------------- */

using Ternary = ast::TernaryNode;
using IfElse = ast::IfElseNode;

/* -------------------------------------------------------------------------- */

Result parse_if_else_statement(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_If_Statement};
	}

	if (tokens[TokenType{i}] != token_type_e::Keyword_If) {
		return UnmatchedRule{.rule = rule_e::Parse_If_Statement};
	}

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_If_Statement, "Unexpected end of program at 'if' keyword."
	);

	ALE_ENFORCE_TOKEN(
		token_type_e::Parenthesis_Left,
		rule_e::Parse_If_Statement,
		expected_token_after(
			token_type_e::Parenthesis_Left,
			std::format("token {}", token_type_e::Keyword_If)
		)
	);

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_If_Statement, "Unexpected end of program after 'if ('."
	);

	Result condition_w = parse_boolean_expression(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		condition_w,
		"Error when parsing a Boolean expression.",
		rule_e::Parse_If_Statement,
		error_e::Expected_Expression_Boolean,
		"Error when parsing a Boolean expression."
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		condition_w,
		"",
		MatchError{
			.rules = {rule_e::Parse_If_Statement},
			.errors = {error_e::Expected_Expression_Boolean},
			.messages = {"Expected Boolean expression."},
			.program_token_numbers = {i}
		}
	);

	auto condition = std::move(std::get<MatchedRule>(condition_w));
	i = condition.next_token;
	ALE_UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_If_Statement,
		"Unexpected end of program when trying to match a ')' after 'if (...'."
	);

	ALE_ENFORCE_TOKEN(
		token_type_e::Parenthesis_Right,
		rule_e::Parse_If_Statement,
		expected_token_after(
			token_type_e::Parenthesis_Right, "boolean expression"
		)
	);

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_If_Statement,
		"Unexpected end of program after 'if (...)'."
	);

	ALE_ENFORCE_TOKEN(
		token_type_e::Curly_Bracket_Left,
		rule_e::Parse_If_Statement,
		expected_token_after(
			token_type_e::Curly_Bracket_Left,
			std::format("token {}", token_type_e::Parenthesis_Right)
		)
	);

	++i;
	Result first_body_w = parse_instruction_block(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		first_body_w,
		"Error when parsing a block of instructions after '{'.",
		rule_e::Parse_If_Statement,
		error_e::Expected_Program,
		"Error when parsing a block of instructions after '{'."
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		first_body_w,
		"",
		MatchError{
			.rules = {rule_e::Parse_If_Statement},
			.errors = {error_e::Expected_Program},
			.messages = {expected_after_token(
				"program", token_type_e::Curly_Bracket_Left
			)},
			.program_token_numbers = {i}
		}
	);

	auto first_body = std::move(std::get<MatchedRule>(first_body_w));
	i = first_body.next_token;
	ALE_UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_If_Statement,
		"Unexpected end of program when trying to match a '}' after 'if (...) "
		"{...'."
	);

	ALE_ENFORCE_TOKEN(
		token_type_e::Curly_Bracket_Right,
		rule_e::Parse_If_Statement,
		expected_token_after(token_type_e::Curly_Bracket_Right, "program")
	);

	++i;

	auto conditional_if_else = std::make_unique<IfElse>();
	conditional_if_else->set_first_child(std::move(condition.node));
	conditional_if_else->set_second_child(std::move(first_body.node));

	// all input tokens were consumed
	if (i == tokens.size()) {
		return MatchedRule{
			.node = std::move(conditional_if_else),
			.next_token = i,
			.is_parenthesized = false
		};
	}

	if (tokens[TokenType{i}] == token_type_e::Keyword_Else) {

		++i;
		ALE_UNEXPECTED_END_OF_INPUT(
			rule_e::Parse_If_Statement,
			"Unexpected end of program at 'else' keyword."
		);

		if (tokens[TokenType{i}] == token_type_e::Curly_Bracket_Left) {

			++i;
			Result second_body_w = parse_instruction_block(tokens, i);
			ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
				second_body_w,
				"Error when parsing a program after else '{'.",
				rule_e::Parse_If_Statement,
				error_e::Expected_Program,
				"Error when parsing a program after else '{'."
			);
			ALE_RESULT_IS_UNMATCHED_RULE(
				second_body_w,
				"",
				MatchError{
					.rules = {rule_e::Parse_If_Statement},
					.errors = {error_e::Expected_Program},
					.messages = {expected_after_token(
						"program", token_type_e::Curly_Bracket_Left
					)},
					.program_token_numbers = {i}
				}
			);

			auto second_body = std::move(std::get<MatchedRule>(second_body_w));
			conditional_if_else->set_third_child(std::move(second_body.node));

			i = second_body.next_token;
			ALE_UNEXPECTED_END_OF_INPUT(
				rule_e::Parse_If_Statement,
				"Unexpected end of program when trying to "
				"match left curly bracket '{'."
			);

			ALE_ENFORCE_TOKEN(
				token_type_e::Curly_Bracket_Right,
				rule_e::Parse_If_Statement,
				expected_token_after(
					token_type_e::Curly_Bracket_Right, "program"
				)
			);

			++i;
		}
		else if (tokens[TokenType{i}] == token_type_e::Keyword_If) {

			Result second_body_w = parse_if_else_statement(tokens, i);
			ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
				second_body_w,
				"Error when parsing an if statement.",
				rule_e::Parse_If_Statement,
				error_e::Expected_Program,
				"Error when parsing an if statement."
			);
			ALE_RESULT_IS_UNMATCHED_RULE(
				second_body_w,
				"",
				MatchError{
					.rules = {rule_e::Parse_If_Statement},
					.errors = {error_e::Expected_Program},
					.messages = {expected_after_token(
						"if statement", token_type_e::Keyword_If
					)},
					.program_token_numbers = {i}
				}
			);

			auto second_body = std::move(std::get<MatchedRule>(second_body_w));
			conditional_if_else->set_third_child(std::move(second_body.node));
		}
		else {
			return MatchError{
				.rules = {rule_e::Parse_If_Statement},
				.errors = {error_e::Expected_Program},
				.messages = {expected_token_either_or(
					token_type_e::Keyword_If,
					token_type_e::Curly_Bracket_Left,
					token_type_e::Keyword_Else
				)},
				.program_token_numbers = {i}
			};
		}
	}

	return MatchedRule{
		.node = std::move(conditional_if_else),
		.next_token = i,
		.is_parenthesized = false
	};
}

} // namespace parser
} // namespace ale
