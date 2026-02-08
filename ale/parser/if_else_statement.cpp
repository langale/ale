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
#include <ale/lexer/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/ternary_nodes/IfElseNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/parser.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/utils/messages.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using Ternary = ast::TernaryNode;
using IfElse = ast::IfElseNode;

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

Result try_parse_if_else_statement(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_If_Statement};
	}

	if (tokens[lexer::TokenType{i}] != lexer::token_type_e::Keyword_If) {
		return UnmatchedRule{.rule = rule_e::Parse_If_Statement};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_If_Statement, "Unexpected end of program at 'if' keyword."
	);

	if (tokens[lexer::TokenType{i}] != lexer::token_type_e::Parenthesis_Left) {
		return MatchError{
			.rules = {rule_e::Parse_If_Statement},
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
		rule_e::Parse_If_Statement, "Unexpected end of program after 'if ('."
	);

	Result condition_ = parse_boolean_expression(tokens, i);
	if (result_is_match_error(condition_)) {
		return append_error(
			std::move(condition_),
			rule_e::Parse_If_Statement,
			error_e::Expected_Expression_Boolean,
			"Error when parsing a Boolean expression.",
			i
		);
	}
	if (result_is_unmatched_rule(condition_)) {
		return MatchError{
			.rules = {rule_e::Parse_If_Statement},
			.errors = {error_e::Expected_Expression_Boolean},
			.messages = {"Expected Boolean expression."},
			.program_token_numbers = {i}
		};
	}

	auto condition = std::move(std::get<MatchedRule>(condition_));
	i = condition.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_If_Statement,
		"Unexpected end of program when trying to match a ')' after 'if (...'."
	);

	if (tokens[lexer::TokenType{i}] != lexer::token_type_e::Parenthesis_Right) {
		return MatchError{
			.rules = {rule_e::Parse_If_Statement},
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
		rule_e::Parse_If_Statement,
		"Unexpected end of program after 'if (...)'."
	);

	if (tokens[lexer::TokenType{i}] !=
		lexer::token_type_e::Curly_Bracket_Left) {

		return MatchError{
			.rules = {rule_e::Parse_If_Statement},
			.errors = {error_e::Expected_Curly_Bracket_Left},
			.messages = {expected_token(
				lexer::token_type_e::Curly_Bracket_Left,
				tokens[lexer::TokenType{i}]
			)},
			.program_token_numbers = {i}
		};
	}

	++i;
	Result first_body_ = parse_instruction_block(tokens, i);
	if (result_is_match_error(first_body_)) {
		return append_error(
			std::move(first_body_),
			rule_e::Parse_If_Statement,
			error_e::Expected_Program,
			"Error when parsing a block of instructions after '{'.",
			i
		);
	}
	if (result_is_unmatched_rule(first_body_)) {
		return MatchError{
			.rules = {rule_e::Parse_If_Statement},
			.errors = {error_e::Expected_Program},
			.messages = {expected_after_token(
				"program", lexer::token_type_e::Curly_Bracket_Left
			)},
			.program_token_numbers = {i}
		};
	}

	auto first_body = std::move(std::get<MatchedRule>(first_body_));
	i = first_body.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_If_Statement,
		"Unexpected end of program when trying to match a '}' after 'if (...) "
		"{...'."
	);

	if (tokens[lexer::TokenType{i}] !=
		lexer::token_type_e::Curly_Bracket_Right) {
		return MatchError{
			.rules = {rule_e::Parse_If_Statement},
			.errors = {error_e::Expected_Curly_Bracket_Right},
			.messages = {expected_token(
				lexer::token_type_e::Curly_Bracket_Right,
				tokens[lexer::TokenType{i}]
			)},
			.program_token_numbers = {i}
		};
	}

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

	if (tokens[lexer::TokenType{i}] == lexer::token_type_e::Keyword_Else) {

		++i;
		UNEXPECTED_END_OF_INPUT(
			rule_e::Parse_If_Statement,
			"Unexpected end of program at 'else' keyword."
		);

		if (tokens[lexer::TokenType{i}] ==
			lexer::token_type_e::Curly_Bracket_Left) {

			++i;
			Result second_body_ = parse_instruction_block(tokens, i);
			if (result_is_match_error(second_body_)) {
				return append_error(
					std::move(second_body_),
					rule_e::Parse_If_Statement,
					error_e::Expected_Program,
					"Error when parsing a program after else '{'.",
					i
				);
			}
			if (result_is_unmatched_rule(second_body_)) {
				return MatchError{
					.rules = {rule_e::Parse_If_Statement},
					.errors = {error_e::Expected_Program},
					.messages = {expected_after_token(
						"program", lexer::token_type_e::Curly_Bracket_Left
					)},
					.program_token_numbers = {i}
				};
			}

			auto second_body = std::move(std::get<MatchedRule>(second_body_));
			conditional_if_else->set_third_child(std::move(second_body.node));

			i = second_body.next_token;
			UNEXPECTED_END_OF_INPUT(
				rule_e::Parse_If_Statement,
				"Unexpected end of program when trying to "
				"match left curly bracket '{'."
			);

			if (tokens[lexer::TokenType{i}] !=
				lexer::token_type_e::Curly_Bracket_Right) {
				return MatchError{
					.rules = {rule_e::Parse_If_Statement},
					.errors = {error_e::Expected_Curly_Bracket_Right},
					.messages = {expected_token(
						lexer::token_type_e::Curly_Bracket_Right,
						tokens[lexer::TokenType{i}]
					)},
					.program_token_numbers = {i}
				};
			}

			++i;
		}
		else if (tokens[lexer::TokenType{i}] ==
				 lexer::token_type_e::Keyword_If) {

			Result second_body_ = try_parse_if_else_statement(tokens, i);
			if (result_is_match_error(second_body_)) {
				return append_error(
					std::move(second_body_),
					rule_e::Parse_If_Statement,
					error_e::Expected_Program,
					"Error when parsing an if statement.",
					i
				);
			}
			if (result_is_unmatched_rule(second_body_)) {
				return MatchError{
					.rules = {rule_e::Parse_If_Statement},
					.errors = {error_e::Expected_Program},
					.messages = {expected_after_token(
						"if statement", lexer::token_type_e::Keyword_If
					)},
					.program_token_numbers = {i}
				};
			}

			auto second_body = std::move(std::get<MatchedRule>(second_body_));
			conditional_if_else->set_third_child(std::move(second_body.node));
		}
		else {
			return MatchError{
				.rules = {rule_e::Parse_If_Statement},
				.errors = {error_e::Expected_Program},
				.messages = {expected_token_either_or(
					lexer::token_type_e::Keyword_If,
					lexer::token_type_e::Curly_Bracket_Left,
					lexer::token_type_e::Keyword_Else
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
