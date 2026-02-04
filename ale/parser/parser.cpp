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
#include <ale/parser/utils/result.hpp>
#include <ale/parser/parser.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/assignation_declaration.hpp>
#include <ale/parser/if_else_statement.hpp>
#include <ale/parser/while_loop_statement.hpp>
#include <ale/ast/n_ary_nodes/SubscopeModifierNode.hpp>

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
		return result::make_null(start_i);
	}

	// ignore semicolons
	if (tokens[lexer::TokenType{i}] == lexer::token_type_t::Delimiter_Semicolon) {
		return result::make_null(i + 1, true);
	}

	if (tokens[lexer::TokenType{i}] == lexer::token_type_t::Curly_Bracket_Left) {
		++i;

		result prog = parse_program(tokens, i);
		if (prog.error) {
			error_t() << ERROR_LOCATION << '\n';
			error_t() << "    Something went wrong.\n";
			return result::make_null(start_i, prog.match, true);
		}
		if (not prog.match) {
			error_t() << ERROR_LOCATION << '\n';
			error_t()
				<< "    We required another program in Ale within the block.\n";
			return result::make_match_error(start_i);
		}

		i = prog.next;
		if (tokens[lexer::TokenType{i}] !=
			lexer::token_type_t::Curly_Bracket_Right) {
			error_t() << ERROR_LOCATION << '\n';
			error_t() << "    Unmatched left curly bracket '{'.\n";
			return result::make_match_error(start_i);
		}

		++i;
		return {
			.node = std::move(prog.node),
			.next = i,
			.match = true,
			.error = false,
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
				error_t() << "    Assignation/Declaration is not terminated with "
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
			error_t() << "    Something went wrong while parsing a while loop.\n";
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
	const size_t start_i = i;
	if (i == tokens.size<lexer::Token>()) {
		return result::make_null(start_i);
	}

	auto n = std::make_unique<subscope_modifier>();
	bool matched = false;
	do {
		result res = parse_elements(tokens, i);

		if (res.error) {
			return result::make_null(start_i, matched, true);
		}
		if (not res.match) {
			break;
		}

		if (res.node != nullptr) {
			// Even though there was no error, and there was a match, the node
			// returned can still be null. This can happen:
			// - when matching an empty scope.
			n->push_node(std::move(res.node), true);
		}
		i = res.next;
	}
	while (i < tokens.size<lexer::Token>());

	if (n->get_num_children() == 0) {
		return {
			.node = nullptr,
			.next = i,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	return {
		.node = std::move(n),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = false
	};
}

std::optional<std::vector<std::unique_ptr<ast::Node>>>
parse_program(lexer::TokenVector& tokens)
{
	std::vector<std::unique_ptr<ast::Node>> instructions;

	const result res = parse_program(tokens, 0);
	if (res.error) {
		error_t() << ERROR_LOCATION << '\n';
		error_t() << "    The program could not be parsed.\n";
		return {};
	}

	if (res.match and res.node != nullptr) {
		// Even though there is a match for an Ale program, a null node can
		// still be returned. For example, when parsing an empty file.

		auto * const n =
			dynamic_cast<ast::SubscopeModifierNode *>(res.node.get());

		std::vector<std::unique_ptr<ast::Node>>&& children =
			n->retrieve_children();
		for (std::unique_ptr<ast::Node>& v : children) {
			instructions.push_back(std::move(v));
		}
	}

	return {std::move(instructions)};
}

} // namespace parser
} // namespace ale
