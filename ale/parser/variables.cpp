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

#if defined DEBUG
#include <cassert>
#endif
#include <string>

#if defined ALE_LOGGING_MESSAGES
#include <ale/logger/Logger.hpp>
#include <ale/logger/AutomaticTab.hpp>
#include <ale/logger/macros.hpp>
#endif
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/utils/messages.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e

/* -------------------------------------------------------------------------- */

using NAry = ast::NAryNode;
using SubscriptedVariable = ast::SubscriptedVariableNode;

using ZeroAry = ast::ZeroAryNode;
using Variable = ast::VariableNode;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size()) {                                                  \
		return unexpected_end_of_program_error(                                \
			rule, message, tokens[TokenType{i - 1}], tokens[LineNum{i - 1}], i \
		);                                                                     \
	}

/* -------------------------------------------------------------------------- */

Result parse_subscripted_variable(lexer::TokenVector& tokens, std::size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Subscripted_Variable};
	}

	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		return UnmatchedRule{.rule = rule_e::Parse_Subscripted_Variable};
	}

	const std::string& var_id = tokens[Token{i}];

#if defined ALE_LOGGING_MESSAGES
	ALE_PRINT_LOC2(logger::println, "Found identifier '{}'.", var_id);
#endif

	++i;
	if (i == tokens.size()) {
		return UnmatchedRule{.rule = rule_e::Parse_Subscripted_Variable};
	}

	if (tokens[TokenType{i}] != token_type_e::Underscore) {
		// this is not a *subscripted* variable
		return UnmatchedRule{.rule = rule_e::Parse_Subscripted_Variable};
	}

#if defined ALE_LOGGING_MESSAGES
	ALE_PRINT_LOC(logger::println, "Past underscore");
#endif

	// past the point of ambiguity

	auto var = std::make_unique<SubscriptedVariable>();
	var->set_variable_name(var_id);

	while (i < tokens.size() and
		   tokens[TokenType{i}] == token_type_e::Underscore) {
		++i;
		UNEXPECTED_END_OF_INPUT(
			rule_e::Parse_Subscripted_Variable,
			"Unexpected end of program after underscore '_'."
		);

		if (tokens[TokenType{i}] != token_type_e::Curly_Bracket_Left) {
			return MatchError{
				.rules =
					{rule_e::Parse_Subscripted_Variable,
					 rule_e::Parse_Subscripted_Variable},
				.errors =
					{error_e::Unexpected_Token,
					 error_e::Expected_Curly_Bracket_Left},
				.messages =
					{found_unexpected_token(tokens[TokenType{i}]),
					 expected_token(
						 token_type_e::Curly_Bracket_Left, tokens[TokenType{i}]
					 )},
				.program_token_numbers = {i, i}
			};
		}

#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println, "Found start of subscript at token {}.", i
		);
#endif

		++i;
		UNEXPECTED_END_OF_INPUT(
			rule_e::Parse_Subscripted_Variable,
			"Unexpected end of program after '{'."
		);

		Result expr_w = parse_arithmetic_expression(tokens, i);
		if (result_is_match_error(expr_w)) {
			return append_error(
				std::move(expr_w),
				rule_e::Parse_Subscripted_Variable,
				error_e::Expected_Expression_Arithmetic,
				"Error when parsing an arithmetic expression.",
				i
			);
		}

#if defined DEBUG
		assert(result_is_matched_rule(expr_w));
#endif

		MatchedRule expr = std::move(std::get<MatchedRule>(expr_w));
		i = expr.next_token;
		UNEXPECTED_END_OF_INPUT(
			rule_e::Parse_Subscripted_Variable,
			"Unexpected end of program after arithmetic expression."
		);

		var->push_node(std::move(expr.node), true);

		if (tokens[TokenType{i}] != token_type_e::Curly_Bracket_Right) {
#if defined ALE_LOGGING_MESSAGES
			ALE_PRINT_LOC2(
				logger::println,
				"Found unexpected token '{}'.",
				tokens[TokenType{i}]
			);
#endif

			return MatchError{
				.rules =
					{rule_e::Parse_Subscripted_Variable,
					 rule_e::Parse_Subscripted_Variable},
				.errors =
					{error_e::Unexpected_Token,
					 error_e::Expected_Curly_Bracket_Right},
				.messages =
					{found_unexpected_token(tokens[TokenType{i}]),
					 expected_token(
						 token_type_e::Curly_Bracket_Right, tokens[TokenType{i}]
					 )},
				.program_token_numbers = {i, i}
			};
		}

#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println, "Found end of subscript at token {}.", i
		);
#endif

		++i;
	}

	return MatchedRule{
		.node = std::move(var), .next_token = i, .is_parenthesized = false
	};
}

Result parse_variable(lexer::TokenVector& tokens, const std::size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Variable};
	}

	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		return UnmatchedRule{.rule = rule_e::Parse_Variable};
	}

#if defined ALE_LOGGING_MESSAGES
	ALE_PRINT_LOC2(logger::println, "Found identifier '{}'.", tokens[Token{i}]);
#endif

	auto var = ast::make_variable_node(tokens[Token{i}]);
	return MatchedRule{
		.node = std::move(var), .next_token = i + 1, .is_parenthesized = false
	};
}

Result parse_subscripted_variable_or_variable(
	lexer::TokenVector& tokens, std::size_t i
)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{
			.rule = rule_e::Parse_Subscripted_Variable_Or_Variable
		};
	}

	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		return UnmatchedRule{
			.rule = rule_e::Parse_Subscripted_Variable_Or_Variable
		};
	}

	// Try parsing a subscripted variable first.
	Result subscript_w = parse_subscripted_variable(tokens, i);
	if (result_is_match_error(subscript_w)) {
		return append_error(
			std::move(subscript_w),
			rule_e::Parse_Subscripted_Variable_Or_Variable,
			error_e::Expected_Variable_Subscripted,
			"Error when parsing a subscripted variable.",
			i
		);
	}
	if (result_is_matched_rule(subscript_w)) {
		return subscript_w;
	}

	// Try parsing a regular variable next.
	Result variable_w = parse_variable(tokens, i);
	if (result_is_match_error(variable_w)) {
		return append_error(
			std::move(variable_w),
			rule_e::Parse_Subscripted_Variable_Or_Variable,
			error_e::Expected_Variable,
			"Error when parsing a variable.",
			i
		);
	}
	if (result_is_matched_rule(variable_w)) {
		return variable_w;
	}

	return UnmatchedRule{
		.rule = rule_e::Parse_Subscripted_Variable_Or_Variable
	};
}

} // namespace parser
} // namespace ale
