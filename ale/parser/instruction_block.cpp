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
#include <ale/parser/utils/messages.hpp>
#include <ale/parser/utils/macros.hpp>
#include <ale/parser/instruction_block.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/assignation.hpp>
#include <ale/parser/declaration.hpp>
#include <ale/parser/if_else_statement.hpp>
#include <ale/parser/while_loop_statement.hpp>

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

[[nodiscard]] static ParseResult
parse_element(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Element};
	}

	ALE_PRINT_LOC2(
		logger::println, "Next token to inspect is '{}'.", tokens[TokenType{i}]
	);

	// ignore semicolons that separate nothing
	while (tokens[TokenType{i}] == token_type_e::Semicolon) {
		++i;
	}

	ALE_PRINT_LOC2(
		logger::println,
		"Try matching a subscope modifier at token '{}'...",
		tokens[TokenType{i}]
	);
	if (tokens[TokenType{i}] == token_type_e::Curly_Bracket_Left) {
		++i;

		ParseResult prog_w = parse_instruction_block(tokens, i);
		if (result_is_match_error(prog_w)) {
			return append_error(
				std::move(prog_w),
				rule_e::Parse_Instruction_Block,
				error_e::Expected_Program,
				"Error when parsing a block of instructions within a subscope.",
				i
			);
		}

		auto prog = std::move(std::get<MatchedRule>(prog_w));
		i = prog.next_token;
		if (tokens[TokenType{i}] != token_type_e::Curly_Bracket_Right) {

			return MatchError{
				.rules = {rule_e::Parse_Instruction_Block},
				.errors = {error_e::Expected_Curly_Bracket_Right},
				.messages = {msg_expected_token_t_found_token_t(
					token_type_e::Curly_Bracket_Right, tokens[TokenType{i}]
				)},
				.program_token_numbers = {i}
			};
		}

		++i;
		ALE_PRINT_LOC(logger::println, "Matched a subscope modifier.");
		return MatchedRule{
			.node = std::move(prog.node),
			.next_token = i,
			.is_parenthesized = false
		};
	}

	ALE_PRINT_LOC2(
		logger::println,
		"Try matching an assignation at token '{}'...",
		tokens[TokenType{i}]
	);
	{
		ParseResult res_w = parse_assignation(tokens, i);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Element,
				error_e::Expected_Assignation,
				"Error when parsing an assignation.",
				i
			);
		}
		if (result_is_matched_rule(res_w)) {
			ALE_PRINT_LOC(logger::println, "Matched an assignation.");
			auto res = std::move(std::get<MatchedRule>(res_w));
			return MatchedRule{
				.node = std::move(res.node),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}
	}

	ALE_PRINT_LOC2(
		logger::println,
		"Try matching a declaration at token '{}'...",
		tokens[TokenType{i}]
	);
	{
		ParseResult res_w = parse_declaration(tokens, i);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Element,
				error_e::Expected_Declaration,
				"Error when parsing a declaration.",
				i
			);
		}
		if (result_is_matched_rule(res_w)) {
			ALE_PRINT_LOC(logger::println, "Matched a declaration.");
			auto res = std::move(std::get<MatchedRule>(res_w));
			return MatchedRule{
				.node = std::move(res.node),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}
	}

	ALE_PRINT_LOC2(
		logger::println,
		"Try matching a raw Boolean expression at token '{}'...",
		tokens[TokenType{i}]
	);
	{
		ParseResult res_w = parse_boolean_expression(tokens, i);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Element,
				error_e::Expected_Expression_Boolean,
				"Error when pasring a Boolean expression.",
				i
			);
		}
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));

			i = res.next_token;
			ALE_ENFORCE_TOKEN(
				logger::println, token_type_e::Semicolon, rule_e::Parse_Element
			);

			ALE_PRINT_LOC(logger::println, "Matched a raw Boolean expression.");
			return MatchedRule{
				.node = std::move(res.node),
				.next_token = i + 1,
				.is_parenthesized = false
			};
		}
	}

	ALE_PRINT_LOC2(
		logger::println,
		"Try matching an if statement at token '{}'...",
		tokens[TokenType{i}]
	);
	{
		ParseResult res_w = parse_if_else_statement(tokens, i);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Element,
				error_e::Expected_If_Statement,
				"Error when parsing an if statement.",
				i
			);
		}
		if (result_is_matched_rule(res_w)) {
			ALE_PRINT_LOC(logger::println, "Matched an if statement.");
			auto res = std::move(std::get<MatchedRule>(res_w));
			return MatchedRule{
				.node = std::move(res.node),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}
	}

	ALE_PRINT_LOC2(
		logger::println,
		"Try matching a while loop at token '{}'...",
		tokens[TokenType{i}]
	);
	{
		ParseResult res_w = parse_while_loop_statement(tokens, i);
		if (result_is_match_error(res_w)) {
			return append_error(
				std::move(res_w),
				rule_e::Parse_Element,
				error_e::Expected_While_Loop,
				"Error when parsing a while loop.",
				i
			);
		}
		if (result_is_matched_rule(res_w)) {
			ALE_PRINT_LOC(logger::println, "Matched a while loop statement.");
			auto res = std::move(std::get<MatchedRule>(res_w));
			return MatchedRule{
				.node = std::move(res.node),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}
	}

	return UnmatchedRule{.rule = rule_e::Parse_Element};
}

#define TOKEN_IS_CURLY_BRACKET_RIGHT(i)                                        \
	(tokens[TokenType{i}] == token_type_e::Curly_Bracket_Right)

ParseResult parse_instruction_block(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Instruction_Block};
	}

	ALE_ENFORCE_TOKEN(
		logger::println,
		token_type_e::Curly_Bracket_Left,
		rule_e::Parse_Instruction_Block
	);

	++i;
	auto n = std::make_unique<SubscopeModifier>();
	while (i < tokens.size() and not TOKEN_IS_CURLY_BRACKET_RIGHT(i)) {

		ParseResult res_w = parse_element(tokens, i);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			res_w,
			rule_e::Parse_Instruction_Block,
			error_e::Expected_Instruction_Block,
			"Error when parsing a block of instructions after '{'."
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			logger::println,
			res_w,
			rule_e::Parse_Instruction_Block,
			MatchError{
				.rules = {rule_e::Parse_Instruction_Block},
				.errors = {error_e::Expected_Instruction_Block},
				.messages = {"Expected an instruction block."},
				.program_token_numbers = {i}
			}
		);

		auto res = std::move(std::get<MatchedRule>(res_w));
		n->push_node(std::move(res.node), true);
		i = res.next_token;

		ALE_PRINT_LOC2(
			logger::println, "Continue matching elements at token {}...", i
		);
	}

	ALE_PRINT_LOC2(
		logger::println,
		"About to reach end of instruction block at token {}.",
		i
	);

	if (i == tokens.size() and not TOKEN_IS_CURLY_BRACKET_RIGHT(i - 1)) {
		ALE_UNEXPECTED_END_OF_INPUT(
			logger::println,
			rule_e::Parse_Instruction_Block,
			"Expected more instructions before end of input."
		);
	}

	ALE_ENFORCE_TOKEN(
		logger::println,
		token_type_e::Curly_Bracket_Right,
		rule_e::Parse_Instruction_Block
	);

	return MatchedRule{
		.node = std::move(n), .next_token = i + 1, .is_parenthesized = false
	};
}

} // namespace parser
} // namespace ale
