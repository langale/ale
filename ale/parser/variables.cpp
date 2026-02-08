/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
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

#include <ale/lexer/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/utils/messages.hpp>

namespace ale {
namespace parser {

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

/* -------------------------------------------------------------------------- */

using NAry = ast::NAryNode;
using SubscriptedVariable = ast::SubscriptedVariableNode;

using ZeroAry = ast::ZeroAryNode;
using Variable = ast::VariableNode;

/* -------------------------------------------------------------------------- */

Result try_parse_subscripted_variable(lexer::TokenVector& tokens, std::size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Subscripted_Variable};
	}

	if (tokens[lexer::TokenType{i}] != lexer::token_type_e::Identifier) {
		return UnmatchedRule{.rule = rule_e::Parse_Subscripted_Variable};
	}

	const std::string& var_id = tokens[lexer::Token{i}];

	++i;
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Subscripted_Variable};
	}

	if (tokens[lexer::TokenType{i}] != lexer::token_type_e::Underscore) {
		// this is not a *subscripted* variable
		return UnmatchedRule{.rule = rule_e::Parse_Subscripted_Variable};
	}

	// past the point of ambiguity

	auto var = std::make_unique<SubscriptedVariable>();
	var->set_variable_name(var_id);

	while (i < tokens.size() and
		   tokens[lexer::TokenType{i}] == lexer::token_type_e::Underscore) {
		++i;
		UNEXPECTED_END_OF_INPUT(
			rule_e::Parse_Subscripted_Variable,
			"Unexpected end of program after underscore '_'."
		);

		if (tokens[lexer::TokenType{i}] !=
			lexer::token_type_e::Curly_Bracket_Left) {

			return MatchError{
				.rules = {rule_e::Parse_Subscripted_Variable},
				.errors = {error_e::Expected_Curly_Bracket_Left},
				.messages = {expected_token(
					lexer::token_type_e::Curly_Bracket_Left,
					tokens[lexer::TokenType{i}]
				)},
				.program_token_numbers = {i}
			};
		}

		++i;
		UNEXPECTED_END_OF_INPUT(
			rule_e::Parse_Subscripted_Variable,
			"Unexpected end of program after '{'."
		);

		Result expr = parse_arithmetic_expression(tokens, i);
		if (result_is_match_error(expr)) {
			return expr;
		}

#if defined DEBUG
		assert(result_is_matched_rule(expr));
#endif

		MatchedRule expr_res = std::move(std::get<MatchedRule>(expr));
		i = expr_res.next_token;
		UNEXPECTED_END_OF_INPUT(
			rule_e::Parse_Subscripted_Variable,
			"Unexpected end of program after arithmetic expression."
		);

		var->push_node(std::move(expr_res.node), true);

		if (tokens[lexer::TokenType{i}] !=
			lexer::token_type_e::Curly_Bracket_Right) {
			return MatchError{
				.rules = {rule_e::Parse_Subscripted_Variable},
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

	return MatchedRule{
		.node = std::move(var), .next_token = i, .is_parenthesized = false
	};
}

Result try_parse_variable(lexer::TokenVector& tokens, const std::size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Variable};
	}

	if (tokens[lexer::TokenType{i}] != lexer::token_type_e::Identifier) {
		return UnmatchedRule{.rule = rule_e::Parse_Variable};
	}

	auto var = ast::make_variable_node(tokens[lexer::Token{i}]);
	return MatchedRule{
		.node = std::move(var), .next_token = i + 1, .is_parenthesized = false
	};
}

Result try_parse_subscripted_variable_or_variable(
	lexer::TokenVector& tokens, std::size_t i
)
{
	if (i == tokens.size()) {
		return EndOfProgram{
			.rule = rule_e::Parse_Subscripted_Variable_Or_Variable
		};
	}

	if (tokens[lexer::TokenType{i}] != lexer::token_type_e::Identifier) {
		return UnmatchedRule{
			.rule = rule_e::Parse_Subscripted_Variable_Or_Variable
		};
	}

	// Try parsing a subscripted variable first.
	Result subscript = try_parse_subscripted_variable(tokens, i);
	if (result_is_match_error(subscript)) {
		return append_error(
			std::move(subscript),
			rule_e::Parse_Subscripted_Variable_Or_Variable,
			error_e::Expected_Variable_Subscripted,
			"Error when parsing a subscripted variable.",
			i
		);
	}
	if (result_is_matched_rule(subscript)) {
		return subscript;
	}

	// Try parsing a regular variable next.
	Result variable = try_parse_variable(tokens, i);
	if (result_is_match_error(variable)) {
		return append_error(
			std::move(variable),
			rule_e::Parse_Subscripted_Variable_Or_Variable,
			error_e::Expected_Variable,
			"Error when parsing a variable.",
			i
		);
	}
	if (result_is_matched_rule(variable)) {
		return variable;
	}

	return UnmatchedRule{
		.rule = rule_e::Parse_Subscripted_Variable_Or_Variable
	};
}

} // namespace parser
} // namespace ale
