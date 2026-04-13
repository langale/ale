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

#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/n_ary_nodes/SubscopeModifierNode.hpp>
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
using SubscopeModifier = ast::SubscopeModifierNode;

/* -------------------------------------------------------------------------- */

ParseResult Parser::parse_element(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Element);
	}

	ALE_PRINT_LOC2(
		aleprln, "Next token to inspect is '{}'.", m_tokens[TokenType{p.i}]
	);

	// ignore semicolons that separate nothing
	while (m_tokens[TokenType{p.i}] == token_type_e::Semicolon) {
		++p.i;
	}

	ALE_PRINT_LOC2(
		aleprln,
		"Try matching a subscope modifier at token '{}'...",
		m_tokens[TokenType{p.i}]
	);
	if (m_tokens[TokenType{p.i}] == token_type_e::Curly_Bracket_Left) {
		++p.i;

		ParseResult prog_w = parse_instruction_block(p);
		if (result_is_match_error(prog_w)) {
			return append_error(
				std::move(prog_w),
				rule_e::Parse_Instruction_Block,
				error_e::Expected_Program,
				"Error when parsing a block of instructions within a subscope.",
				p.i
			);
		}

		auto prog = std::move(std::get<MatchedRule>(prog_w));
		p.i = prog.next_token;
		if (m_tokens[TokenType{p.i}] != token_type_e::Curly_Bracket_Right) {

			return make_match_error(
				std::vector{rule_e::Parse_Instruction_Block},
				std::vector{error_e::Expected_Curly_Bracket_Right},
				std::vector{msg_expected_token_t_found_token_t(
					token_type_e::Curly_Bracket_Right, m_tokens[TokenType{p.i}]
				)},
				std::vector{p.i}
			);
		}

		++p.i;
		ALE_PRINT_LOC(aleprln, "Matched a subscope modifier.");
		return make_matched_rule(std::move(prog.node), p.i, false);
	}

	ALE_PRINT_LOC2(
		aleprln,
		"Try matching an assignation at token '{}'...",
		m_tokens[TokenType{p.i}]
	);
	{
		ParseResult res_w = parse_assignation(p);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Element,
				error_e::Expected_Assignation,
				"Error when parsing an assignation.",
				p.i
			);
		}
		if (result_is_matched_rule(res_w)) {
			ALE_PRINT_LOC(aleprln, "Matched an assignation.");
			auto res = std::move(std::get<MatchedRule>(res_w));
			return make_matched_rule(
				std::move(res.node), res.next_token, false
			);
		}
	}

	ALE_PRINT_LOC2(
		aleprln,
		"Try matching a declaration at token '{}'...",
		m_tokens[TokenType{p.i}]
	);
	{
		ParseResult res_w = parse_declaration(p);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Element,
				error_e::Expected_Declaration,
				"Error when parsing a declaration.",
				p.i
			);
		}
		if (result_is_matched_rule(res_w)) {
			ALE_PRINT_LOC(aleprln, "Matched a declaration.");
			auto res = std::move(std::get<MatchedRule>(res_w));
			return make_matched_rule(
				std::move(res.node), res.next_token, false
			);
		}
	}

	ALE_PRINT_LOC2(
		aleprln,
		"Try matching a raw Boolean expression at token '{}'...",
		m_tokens[TokenType{p.i}]
	);

	{
		ParseResult res_w = parse_boolean_expression(p);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Element,
				error_e::Expected_Expression_Boolean,
				"Error when pasring a Boolean expression.",
				p.i
			);
		}
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));

			p.i = res.next_token;
			ALE_ENFORCE_TOKEN(
				aleprln, token_type_e::Semicolon, rule_e::Parse_Element
			);

			ALE_PRINT_LOC(aleprln, "Matched a raw Boolean expression.");
			return make_matched_rule(std::move(res.node), p.i + 1, false);
		}
	}

	ALE_PRINT_LOC2(
		aleprln,
		"Try matching an if statement at token '{}'...",
		m_tokens[TokenType{p.i}]
	);
	{
		ParseResult res_w = parse_if_else_statement(p);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Element,
				error_e::Expected_If_Statement,
				"Error when parsing an if statement.",
				p.i
			);
		}
		if (result_is_matched_rule(res_w)) {
			ALE_PRINT_LOC(aleprln, "Matched an if statement.");
			auto res = std::move(std::get<MatchedRule>(res_w));
			return make_matched_rule(
				std::move(res.node), res.next_token, false
			);
		}
	}

	ALE_PRINT_LOC2(
		aleprln,
		"Try matching a while loop at token '{}'...",
		m_tokens[TokenType{p.i}]
	);
	{
		ParseResult res_w = parse_while_loop_statement(p);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Element,
				error_e::Expected_While_Loop,
				"Error when parsing a while loop.",
				p.i
			);
		}
		if (result_is_matched_rule(res_w)) {
			ALE_PRINT_LOC(aleprln, "Matched a while loop statement.");
			auto res = std::move(std::get<MatchedRule>(res_w));
			return make_matched_rule(
				std::move(res.node), res.next_token, false
			);
		}
	}

	return make_unmatched_rule(rule_e::Parse_Element);
}

#define TOKEN_IS_CURLY_BRACKET_RIGHT(i)                                        \
	(m_tokens[TokenType{i}] == token_type_e::Curly_Bracket_Right)

ParseResult Parser::parse_instruction_block(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Instruction_Block);
	}

	ALE_ENFORCE_TOKEN(
		aleprln,
		token_type_e::Curly_Bracket_Left,
		rule_e::Parse_Instruction_Block
	);

	++p.i;
	auto n = std::make_unique<SubscopeModifier>();
	while (p.i < m_tokens.size() and not TOKEN_IS_CURLY_BRACKET_RIGHT(p.i)) {

		ParseResult res_w = parse_element(p);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			res_w,
			rule_e::Parse_Instruction_Block,
			error_e::Expected_Instruction_Block,
			"Error when parsing a block of instructions after '{'."
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			res_w,
			rule_e::Parse_Instruction_Block,
			std::vector{rule_e::Parse_Instruction_Block},
			std::vector{error_e::Expected_Instruction_Block},
			std::vector{"Expected an instruction block"s},
			std::vector{p.i}
		);

		auto res = std::move(std::get<MatchedRule>(res_w));
		n->push_node(std::move(res.node), false);
		p.i = res.next_token;

		ALE_PRINT_LOC2(
			aleprln, "Continue matching elements at token {}...", p.i
		);
	}

	ALE_PRINT_LOC2(
		aleprln, "About to reach end of instruction block at token {}.", p.i
	);

	if (p.i == m_tokens.size() and not TOKEN_IS_CURLY_BRACKET_RIGHT(p.i - 1)) {
		ALE_UNEXPECTED_END_OF_INPUT(
			aleprln,
			rule_e::Parse_Instruction_Block,
			"Expected more instructions before end of input."
		);
	}

	ALE_ENFORCE_TOKEN(
		aleprln,
		token_type_e::Curly_Bracket_Right,
		rule_e::Parse_Instruction_Block
	);

	return make_matched_rule(std::move(n), p.i + 1, false);
}

} // namespace parser
} // namespace ale
