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

#include <optional>

#include <ale/Logger.hpp>
#include <ale/lexer/token_type.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/n_ary_nodes/SubscopeModifierNode.hpp>
#include <ale/parser/utils/result.hpp>
#include <ale/parser/parser.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/assignation_declaration.hpp>
#include <ale/parser/if_else_statement.hpp>
#include <ale/parser/while_loop_statement.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

typedef ast::NAryNode n_ary;
typedef ast::SubscopeModifierNode subscope_modifier;

/* -------------------------------------------------------------------------- */

[[nodiscard]] result parse_elements(lexer::TokenVector& tokens, size_t i)
{
	const size_t start_i = i;
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}

	while (tokens[lexer::TokenType{i}] ==
		   lexer::token_type_t::Delimiter_Semicolon) {
		++i;
	}

	if (tokens[lexer::TokenType{i}] ==
		lexer::token_type_t::Curly_Bracket_Left) {
		++i;

		result prog_ = parse_program(tokens, i);
		if (result_is_match_error(prog_)) {
			error_t() << ERROR_LOCATION << '\n';
			error_t() << "    Something went wrong.\n";
			return result::make_null(start_i, prog_.match, true);

			return append_error(
				std::move(prog_),
				rule_t::Parse_Program,
				error_t::Expected_Program,
				"Expected a program within a subscope.",
				i
			);
		}

		auto prog = std::move(std::get<MatchedNode>(prog_));
		i = prog.next_token;
		if (tokens[lexer::TokenType{i}] !=
			lexer::token_type_t::Curly_Bracket_Right) {

			return MatchError{
				.rules = {rule_t::Parse_Program},
				.errors = {error_t::Expected_Curly_Bracket_Right},
				.messages = {std::format(
					"Expected left curly bracket. Instead found: '{}'.",
					lexer::token_type_to_string(tokens[lexer::TokenType{i}])
				)},
				.program_token_numbers = {i}
			};
		}

		++i;
		return MatchedNode{
			.node = std::move(prog.node),
			.next_token = i,
			.is_parenthesized = false
		};
	}

	{
		result res = parse_assignation_declaration(tokens, i);
		if (res.error) {
			error_t() << ERROR_LOCATION << '\n';
			error_t() << "    Something went wrong while parsing a variable "
						 "declaration/assignation.\n";
			return result::make_null(start_i, res.match, true);
		}
		if (res.match) {
			i = res.next;
			if (tokens[lexer::TokenType{i}] !=
				lexer::token_type_t::Delimiter_Semicolon) {
				error_t() << ERROR_LOCATION << '\n';
				error_t()
					<< "    Assignation/Declaration is not terminated with "
					   "a ';'.\n";
				return result::make_match_error(start_i);
			}

			return {
				.node = std::move(res.node),
				.next = i + 1,
				.match = true,
				.error = false,
				.is_parenthesized = false
			};
		}
	}

	{
		result res = parse_boolean_expression(tokens, i);
		if (res.error) {
			error_t() << ERROR_LOCATION << '\n';
			error_t() << "    Something went wrong while parsing a boolean "
						 "expression.\n";
			return result::make_null(start_i, res.match, true);
		}
		if (res.match) {

			i = res.next;
			if (tokens[lexer::TokenType{i}] !=
				lexer::token_type_t::Delimiter_Semicolon) {
				error_t() << ERROR_LOCATION << '\n';
				error_t()
					<< "    Boolean expression not terminated with a ';'.\n";
				return result::make_match_error(start_i);
			}

			return {
				.node = std::move(res.node),
				.next = i + 1,
				.match = true,
				.error = false,
				.is_parenthesized = false
			};
		}
	}

	{
		result res = try_parse_if_else_statement(tokens, i);
		if (res.error) {
			error_t() << ERROR_LOCATION << '\n';
			error_t() << "    Something went wrong while parsing an if-else "
						 "statement.\n";
			return result::make_null(start_i, res.match, true);
		}
		if (res.match) {

			i = res.next;
			return {
				.node = std::move(res.node),
				.next = i,
				.match = true,
				.error = false,
				.is_parenthesized = false
			};
		}
	}

	{
		result res = parse_while_loop_statement(tokens, i);
		if (res.error) {
			error_t() << ERROR_LOCATION << '\n';
			error_t()
				<< "    Something went wrong while parsing a while loop.\n";
			return result::make_null(start_i, res.match, true);
		}
		if (res.match) {

			i = res.next;
			return {
				.node = std::move(res.node),
				.next = i,
				.match = true,
				.error = false,
				.is_parenthesized = false
			};
		}
	}

	return result::make_null(start_i);
}

result parse_program(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}

	auto n = std::make_unique<subscope_modifier>();
	while (i < tokens.size<lexer::Token>()) {
		result res = parse_elements(tokens, i);

		if (result_is_match_error(res)) {
			return append_error(
				std::move(res),
				rule_t::Parse_Program,
				error_t::End_Of_Program,
				"Could not parse program.",
				i
			);
		}
		if (result_is_unmatched_rule(res)) {
			return MatchError{
				.rules = {rule_t::Parse_Program},
				.errors = {error_t::Expected_Program},
				.messages = {"Some was not matched after commitment point."},
				.program_token_numbers = {i}
			};
		}

		auto r = std::move(std::get<MatchedNode>(res));
		n->push_node(std::move(r.node), true);
		i = r.next_token;
	}

	if (n->get_num_children() == 0) {
		return UnmatchedRule{};
	}

	return MatchedNode{
		.node = std::move(n), .next_token = i, .is_parenthesized = false
	};
}

result parse_program(lexer::TokenVector& tokens)
{
	std::vector<std::unique_ptr<ast::Node>> instructions;

	result res = parse_program(tokens, 0);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(res),
			rule_t::Parse_Program,
			error_t::Expected_Program,
			"Program could not be parsed.",
			0
		);
	}

	if (result_is_matched_node(res)) {
		return std::move(std::get<MatchedNode>(res));
	}

	return MatchError{
		.rules = {rule_t::Parse_Program},
		.errors = {error_t::Expected_Program},
		.messages = {"Expected ALE program."},
		.program_token_numbers = {0}
	};
}

} // namespace parser
} // namespace ale
