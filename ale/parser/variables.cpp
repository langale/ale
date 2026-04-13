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

using NAry = ast::NAryNode;
using SubscriptedVariable = ast::SubscriptedVariableNode;

using ZeroAry = ast::ZeroAryNode;
using Variable = ast::VariableNode;

/* -------------------------------------------------------------------------- */

ParseResult Parser::parse_variable_literal_subscripted(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Variable_Literal_Subscripted);
	}

	if (m_tokens[TokenType{p.i}] != token_type_e::Identifier) {
		return make_unmatched_rule(rule_e::Parse_Variable_Literal_Subscripted);
	}

	const auto var_id_idx = p.i;
	ALE_PRINT_LOC2(
		aleprln,
		"Found identifier '{}' at index {}.",
		m_tokens[Token{var_id_idx}],
		var_id_idx
	);

	++p.i;
	if (p.i == m_tokens.size()) {
		return make_unmatched_rule(rule_e::Parse_Variable_Literal_Subscripted);
	}

	if (m_tokens[TokenType{p.i}] != token_type_e::Underscore) {
		// this is not a *subscripted* variable
		return make_unmatched_rule(rule_e::Parse_Variable_Literal_Subscripted);
	}

	ALE_PRINT_LOC(aleprln, "Past underscore");

	auto var = std::make_unique<SubscriptedVariable>();

	while (p.i < m_tokens.size() and
		   m_tokens[TokenType{p.i}] == token_type_e::Underscore) {

		++p.i;
		ALE_UNEXPECTED_END_OF_INPUT(
			aleprln,
			rule_e::Parse_Variable_Literal_Subscripted,
			"Unexpected end of program after underscore '_'."
		);

		ALE_ENFORCE_TOKEN(
			aleprln,
			token_type_e::Curly_Bracket_Left,
			rule_e::Parse_Variable_Literal_Subscripted
		);

		ALE_PRINT_LOC2(aleprln, "Found start of subscript at token {}.", p.i);

		++p.i;
		ALE_UNEXPECTED_END_OF_INPUT(
			aleprln,
			rule_e::Parse_Variable_Literal_Subscripted,
			"Unexpected end of program after '{'."
		);

		ParseResult expr_w = parse_arithmetic_expression(p);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			expr_w,
			rule_e::Parse_Variable_Literal_Subscripted,
			error_e::Expected_Expression_Arithmetic,
			"Error when parsing an arithmetic expression."
		);

#if defined DEBUG
		assert(result_is_matched_rule(expr_w));
#endif

		MatchedRule expr = std::move(std::get<MatchedRule>(expr_w));
		p.i = expr.next_token;
		ALE_UNEXPECTED_END_OF_INPUT(
			aleprln,
			rule_e::Parse_Variable_Literal_Subscripted,
			"Unexpected end of program after arithmetic expression."
		);

		var->push_node(std::move(expr.node), false);

		ALE_ENFORCE_TOKEN(
			aleprln,
			token_type_e::Curly_Bracket_Right,
			rule_e::Parse_Variable_Literal_Subscripted
		);

		ALE_PRINT_LOC2(aleprln, "Found end of subscript at token {}.", p.i);

		++p.i;
	}

	ALE_PRINT_LOC(aleprln, "Sucessfully created a variable sequence node.");

	var->set_variable_name(m_tokens[Token{var_id_idx}]);
	var->set_default_indices_order();
	return make_matched_rule(std::move(var), p.i, false);
}

ParseResult Parser::parse_variable_literal(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Variable_Literal);
	}

	if (m_tokens[TokenType{p.i}] != token_type_e::Identifier) {
		return make_unmatched_rule(rule_e::Parse_Variable_Literal);
	}

	ALE_PRINT_LOC2(aleprln, "Found identifier '{}'.", m_tokens[Token{p.i}]);

	auto var = ast::make_variable_node(m_tokens[Token{p.i}]);
	return make_matched_rule(std::move(var), p.i + 1, false);
}

} // namespace parser
} // namespace ale
