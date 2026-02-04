/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/lluisalemanypuig/alelang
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

#include <ale/lexer/token_type.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/parser/utils/result.hpp>
#include <ale/parser/arithmetic_expression.hpp>

namespace ale {
namespace parser {

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size<lexer::Token>()) {                                    \
		return unexpected_end_of_program_error(                                \
			rule,                                                              \
			message,                                                           \
			tokens[lexer::TokenType{i - 1}],                                   \
			tokens[lexer::LineNum{i - 1}],                                     \
			i                                                                  \
		);                                                                     \
	}

/* -------------------------------------------------------------------------- */

typedef ast::NAryNode n_ary;
typedef ast::SubscriptedVariableNode subscripted_variable;

typedef ast::ZeroAryNode zero_ary;
typedef ast::VariableNode variable;

/* -------------------------------------------------------------------------- */

result
try_parse_subscripted_variable(lexer::TokenVector& tokens, std::size_t i)
{
	if (tokens[lexer::TokenType{i}] != lexer::token_type_t::Identifier) {
		return UnmatchedRule{};
	}

	const std::string& var_id = tokens[lexer::Token{i}];

	++i;
	if (i == tokens.size<lexer::Token>()) {
		return UnmatchedRule{};
	}

	if (tokens[lexer::TokenType{i}] != lexer::token_type_t::Underscore) {
		// this is not a *subscripted* variable
		return UnmatchedRule{};
	}

	// past the point of ambiguity

	auto var = std::make_unique<subscripted_variable>();
	var->set_variable_name(var_id);

	while (i < tokens.size<lexer::Token>() and
		   tokens[lexer::TokenType{i}] == lexer::token_type_t::Underscore) {
		++i;
		UNEXPECTED_END_OF_INPUT(
			rule_t::Parse_Subscripted_Variable,
			"Unexpected end of program after underscore '_'."
		);

		if (tokens[lexer::TokenType{i}] !=
			lexer::token_type_t::Curly_Bracket_Left) {

			return MatchError{
				.rules = {rule_t::Parse_Subscripted_Variable},
				.errors = {error_t::Expected_Curly_Bracket_Left},
				.messages = {"Expected left curly bracket '{'."},
				.program_token_numbers = {i}
			};
		}

		++i;
		UNEXPECTED_END_OF_INPUT(
			rule_t::Parse_Subscripted_Variable,
			"Unexpected end of program after '{'."
		);

		result expr = parse_arithmetic_expression(tokens, i);
		if (result_is_match_error(expr)) {
			return expr;
		}

#if defined DEBUG
		assert(result_is_matched_node(expr));
#endif

		MatchedNode expr_res = std::move(std::get<MatchedNode>(expr));
		i = expr_res.next_token;
		UNEXPECTED_END_OF_INPUT(
			rule_t::Parse_Subscripted_Variable,
			"Unexpected end of program after arithmetic expression."
		);

		var->push_node(std::move(expr_res.node), true);

		if (tokens[lexer::TokenType{i}] !=
			lexer::token_type_t::Curly_Bracket_Right) {
			return MatchError{
				.rules = {rule_t::Parse_Subscripted_Variable},
				.errors = {error_t::Expected_Curly_Bracket_Right},
				.messages = {std::format(
					"Unmatched right curly bracket. Found '{}' instead.",
					lexer::token_type_to_string(tokens[lexer::TokenType{i}])
				)},
				.program_token_numbers = {i}
			};
		}

		++i;
	}

	return MatchedNode{
		.node = std::move(var), .next_token = i, .is_parenthesized = false
	};
}

result try_parse_variable(lexer::TokenVector& tokens, const std::size_t i)
{
	if (tokens[lexer::TokenType{i}] != lexer::token_type_t::Identifier) {
		return UnmatchedRule{};
	}

	auto var = ast::make_variable_node(tokens[lexer::Token{i}]);
	return MatchedNode{
		.node = std::move(var), .next_token = i + 1, .is_parenthesized = false
	};
}

result try_parse_subscripted_variable_or_variable(
	lexer::TokenVector& tokens, std::size_t i
)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}
	if (tokens[lexer::TokenType{i}] != lexer::token_type_t::Identifier) {
		return UnmatchedRule{};
	}

	// Try parsing a subscripted variable first.
	result subscript = try_parse_subscripted_variable(tokens, i);
	if (result_is_match_error(subscript)) {
		return append_error(
			std::move(subscript),
			rule_t::Parse_Subscripted_Variable_Or_Variable,
			error_t::Expected_Variable_Subscripted,
			"Error forwarded from "
			"'try_parse_subscripted_variable_or_variable'.",
			i
		);
	}
	if (result_is_matched_node(subscript)) {
		return subscript;
	}

	// Try parsing a regular variable next.
	result variable = try_parse_variable(tokens, i);
	if (result_is_match_error(variable)) {
		return append_error(
			std::move(variable),
			rule_t::Parse_Subscripted_Variable_Or_Variable,
			error_t::Expected_Variable,
			"Error forwarded from "
			"'try_parse_subscripted_variable_or_variable'.",
			i
		);
	}
	if (result_is_matched_node(variable)) {
		return variable;
	}

	return UnmatchedRule{};
}

} // namespace parser
} // namespace ale
