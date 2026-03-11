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

#include <ale/logger/macros.hpp>
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/arithmetic_expression.hpp>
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

using NAry = ast::NAryNode;
using SubscriptedVariable = ast::SubscriptedVariableNode;

using ZeroAry = ast::ZeroAryNode;
using Variable = ast::VariableNode;

/* -------------------------------------------------------------------------- */

ParseResult
parse_variable_literal_subscripted(lexer::TokenVector& tokens, std::size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return make_parse_result<EndOfProgram>(
			rule_e::Parse_Variable_Literal_Subscripted
		);
	}

	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		return make_parse_result<UnmatchedRule>(
			rule_e::Parse_Variable_Literal_Subscripted
		);
	}

	const auto var_id_idx = i;
	ALE_PRINT_LOC2(
		logger::println,
		"Found identifier '{}' at index {}.",
		tokens[Token{var_id_idx}],
		var_id_idx
	);

	++i;
	if (i == tokens.size()) {
		return make_parse_result<UnmatchedRule>(
			rule_e::Parse_Variable_Literal_Subscripted
		);
	}

	if (tokens[TokenType{i}] != token_type_e::Underscore) {
		// this is not a *subscripted* variable
		return make_parse_result<UnmatchedRule>(
			rule_e::Parse_Variable_Literal_Subscripted
		);
	}

	ALE_PRINT_LOC(logger::println, "Past underscore");

	auto var = std::make_unique<SubscriptedVariable>();

	while (i < tokens.size() and
		   tokens[TokenType{i}] == token_type_e::Underscore) {

		++i;
		ALE_UNEXPECTED_END_OF_INPUT(
			logger::println,
			rule_e::Parse_Variable_Literal_Subscripted,
			"Unexpected end of program after underscore '_'."
		);

		ALE_ENFORCE_TOKEN(
			logger::println,
			token_type_e::Curly_Bracket_Left,
			rule_e::Parse_Variable_Literal_Subscripted
		);

		ALE_PRINT_LOC2(
			logger::println, "Found start of subscript at token {}.", i
		);

		++i;
		ALE_UNEXPECTED_END_OF_INPUT(
			logger::println,
			rule_e::Parse_Variable_Literal_Subscripted,
			"Unexpected end of program after '{'."
		);

		ParseResult expr_w = parse_arithmetic_expression(tokens, i);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			expr_w,
			rule_e::Parse_Variable_Literal_Subscripted,
			error_e::Expected_Expression_Arithmetic,
			"Error when parsing an arithmetic expression."
		);

#if defined DEBUG
		assert(result_is_matched_rule(expr_w));
#endif

		MatchedRule expr = std::move(std::get<MatchedRule>(expr_w));
		i = expr.next_token;
		ALE_UNEXPECTED_END_OF_INPUT(
			logger::println,
			rule_e::Parse_Variable_Literal_Subscripted,
			"Unexpected end of program after arithmetic expression."
		);

		var->push_node(std::move(expr.node), true);

		ALE_ENFORCE_TOKEN(
			logger::println,
			token_type_e::Curly_Bracket_Right,
			rule_e::Parse_Variable_Literal_Subscripted
		);

		ALE_PRINT_LOC2(
			logger::println, "Found end of subscript at token {}.", i
		);

		++i;
	}

	ALE_PRINT_LOC(
		logger::println, "Sucessfully created a variable sequence node."
	);

	var->set_variable_name(tokens[Token{var_id_idx}]);
	return make_parse_result<MatchedRule>(std::move(var), i, false);
}

ParseResult
parse_variable_literal(lexer::TokenVector& tokens, const std::size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return make_parse_result<EndOfProgram>(rule_e::Parse_Variable_Literal);
	}

	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		return make_parse_result<UnmatchedRule>(rule_e::Parse_Variable_Literal);
	}

	ALE_PRINT_LOC2(logger::println, "Found identifier '{}'.", tokens[Token{i}]);

	auto var = ast::make_variable_node(tokens[Token{i}]);
	return make_parse_result<MatchedRule>(std::move(var), i + 1, false);
}

} // namespace parser
} // namespace ale
