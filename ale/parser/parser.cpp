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

#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/n_ary_nodes/SubscopeModifierNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/parser.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/assignation.hpp>
#include <ale/parser/declaration.hpp>
#include <ale/parser/if_else_statement.hpp>
#include <ale/parser/while_loop_statement.hpp>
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
using SubscopeModifier = ast::SubscopeModifierNode;

/* -------------------------------------------------------------------------- */

[[nodiscard]] static ParseResult parse_element(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Element};
	}

	// ignore semicolons that separate nothing
	while (tokens[TokenType{i}] == token_type_e::Semicolon) {
		++i;
	}

	if (tokens[TokenType{i}] == token_type_e::Curly_Bracket_Left) {
		++i;

		ParseResult prog_w = parse_instruction_block(tokens, i);
		if (result_is_match_error(prog_w)) {
			return append_error(
				std::move(prog_w),
				rule_e::Parse_Program,
				error_e::Expected_Program,
				"Error when parsing a block of instructions within a subscope.",
				i
			);
		}

		auto prog = std::move(std::get<MatchedRule>(prog_w));
		i = prog.next_token;
		if (tokens[TokenType{i}] != token_type_e::Curly_Bracket_Right) {

			return MatchError{
				.rules = {rule_e::Parse_Program},
				.errors = {error_e::Expected_Curly_Bracket_Right},
				.messages = {msg_expected_token_t_found_token_t(
					token_type_e::Curly_Bracket_Right, tokens[TokenType{i}]
				)},
				.program_token_numbers = {i}
			};
		}

		++i;
		return MatchedRule{
			.node = std::move(prog.node),
			.next_token = i,
			.is_parenthesized = false
		};
	}

	{
		ParseResult res_w = parse_assignation(tokens, i);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Program,
				error_e::Expected_Assignation,
				"Error when parsing an assignation.",
				i
			);
		}
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			return MatchedRule{
				.node = std::move(res.node),
				.next_token = res.next_token + 1,
				.is_parenthesized = false
			};
		}
	}

	{
		ParseResult res_w = parse_declaration(tokens, i);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Program,
				error_e::Expected_Declaration,
				"Error when parsing a declaration.",
				i
			);
		}
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			return MatchedRule{
				.node = std::move(res.node),
				.next_token = res.next_token + 1,
				.is_parenthesized = false
			};
		}
	}

	{
		ParseResult res_w = parse_boolean_expression(tokens, i);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Program,
				error_e::Expected_Expression_Boolean,
				"Error when pasring a Boolean expression.",
				i
			);
		}
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));

			i = res.next_token;
			if (tokens[TokenType{i}] != token_type_e::Semicolon) {
				return MatchError{
					.rules = {rule_e::Parse_Program},
					.errors = {error_e::Expected_Semicolon},
					.messages = {msg_expected_token_t_found_token_t(
						token_type_e::Semicolon, tokens[TokenType{i}]
					)},
					.program_token_numbers = {i}
				};
			}

			return MatchedRule{
				.node = std::move(res.node),
				.next_token = i + 1,
				.is_parenthesized = false
			};
		}
	}

	{
		ParseResult res_w = parse_if_else_statement(tokens, i);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Program,
				error_e::Expected_If_Statement,
				"Error when parsing an if statement.",
				i
			);
		}
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			return MatchedRule{
				.node = std::move(res.node),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}
	}

	{
		ParseResult res_w = parse_while_loop_statement(tokens, i);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Program,
				error_e::Expected_While_Loop,
				"Error when parsing a while loop.",
				i
			);
		}
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			return MatchedRule{
				.node = std::move(res.node),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}
	}

	return UnmatchedRule{};
}

ParseResult parse_instruction_block(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Instruction_Block};
	}

	auto n = std::make_unique<SubscopeModifier>();
	while (i < tokens.size()) {

		ParseResult res = parse_element(tokens, i);
		if (result_is_match_error(res)) {
			return append_error(
				std::move(res),
				rule_e::Parse_Program,
				error_e::Unexpected_End_Of_Program,
				"Error when trying to parse an instruction.",
				i
			);
		}
		if (result_is_unmatched_rule(res)) {
			return MatchError{
				.rules = {rule_e::Parse_Program},
				.errors = {error_e::Expected_Program},
				.messages =
					{"Something was not matched after commitment point."},
				.program_token_numbers = {i}
			};
		}

		auto r = std::move(std::get<MatchedRule>(res));
		n->push_node(std::move(r.node), true);
		i = r.next_token;
	}

	if (n->get_num_children() == 0) {
		return UnmatchedRule{.rule = rule_e::Parse_Program};
	}

	return MatchedRule{
		.node = std::move(n), .next_token = i, .is_parenthesized = false
	};
}

ParseResult parse_program(lexer::TokenVector& tokens)
{
	ParseResult res = parse_instruction_block(tokens, 0);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(res),
			rule_e::Parse_Program,
			error_e::Expected_Program,
			"Error when parsing an ALE program.",
			0
		);
	}

	if (result_is_matched_rule(res)) {
		return std::move(std::get<MatchedRule>(res));
	}

	return MatchError{
		.rules = {rule_e::Parse_Program},
		.errors = {error_e::Expected_Program},
		.messages = {"Expected ALE program."},
		.program_token_numbers = {0}
	};
}

} // namespace parser
} // namespace ale
